#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "martin_modes.h"
#include "scottie_modes.h"
#include "ppm.h"
#include "waveform.h"
#include "wav.h"
#include "vis.h"

#define SAMPLE_RATE 44100.0

typedef enum {
    SYSTEM_MARTIN,
    SYSTEM_SCOTTIE
} SSTVSystem;

typedef struct {
    const char *name;
    SSTVSystem system;
    int width;
    int height;
    double color_ms;
    int vis_code;
} SSTVMode;

SSTVMode all_modes[] = {
    {"m1", SYSTEM_MARTIN, MARTIN_M1_WIDTH, MARTIN_M1_HEIGHT, MARTIN_M1_COLOR_MS, MARTIN_M1_VIS},
    {"m2", SYSTEM_MARTIN, MARTIN_M2_WIDTH, MARTIN_M2_HEIGHT, MARTIN_M2_COLOR_MS, MARTIN_M2_VIS},
    {"m3", SYSTEM_MARTIN, MARTIN_M3_WIDTH, MARTIN_M3_HEIGHT, MARTIN_M3_COLOR_MS, MARTIN_M3_VIS},
    {"m4", SYSTEM_MARTIN, MARTIN_M4_WIDTH, MARTIN_M4_HEIGHT, MARTIN_M4_COLOR_MS, MARTIN_M4_VIS},
    {"s1", SYSTEM_SCOTTIE, SCOTTIE_S1_WIDTH, SCOTTIE_S1_HEIGHT, SCOTTIE_S1_COLOR_MS, SCOTTIE_S1_VIS},
    {"s2", SYSTEM_SCOTTIE, SCOTTIE_S2_WIDTH, SCOTTIE_S2_HEIGHT, SCOTTIE_S2_COLOR_MS, SCOTTIE_S2_VIS},
    {"s3", SYSTEM_SCOTTIE, SCOTTIE_S3_WIDTH, SCOTTIE_S3_HEIGHT, SCOTTIE_S3_COLOR_MS, SCOTTIE_S3_VIS},
    {"s4", SYSTEM_SCOTTIE, SCOTTIE_S4_WIDTH, SCOTTIE_S4_HEIGHT, SCOTTIE_S4_COLOR_MS, SCOTTIE_S4_VIS}
};

#define NUM_MODES (sizeof(all_modes) / sizeof(SSTVMode))

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [--mode name] input.ppm output.wav\n", progname);
    fprintf(stderr, "Supported modes:");
    for (size_t i = 0; i < NUM_MODES; i++) fprintf(stderr, " %s", all_modes[i].name);
    fprintf(stderr, "\n");
}

void encode_component(float *buffer, double *current_time_ms, int y, int width, int color_idx, double duration_ms, unsigned char *image_data, float *phase) {
    double pixel_duration_ms = duration_ms / width;
    for (int x = 0; x < width; x++) {
        int start_sample = (int)round(*current_time_ms * SAMPLE_RATE / 1000.0);
        *current_time_ms += pixel_duration_ms;
        int end_sample = (int)round(*current_time_ms * SAMPLE_RATE / 1000.0);
        
        unsigned char val = image_data[(y * width + x) * 3 + color_idx];
        float freq = 1500.0f + (val / 255.0f) * 800.0f;
        generate_sine(&buffer[start_sample], end_sample - start_sample, freq, (float)SAMPLE_RATE, phase);
    }
}

void encode_tone(float *buffer, double *current_time_ms, double duration_ms, float freq, float *phase) {
    int start_sample = (int)round(*current_time_ms * SAMPLE_RATE / 1000.0);
    *current_time_ms += duration_ms;
    int end_sample = (int)round(*current_time_ms * SAMPLE_RATE / 1000.0);
    generate_sine(&buffer[start_sample], end_sample - start_sample, freq, (float)SAMPLE_RATE, phase);
}

int main(int argc, char **argv) {
    const char *input_file = NULL;
    const char *output_file = NULL;
    SSTVMode *mode = &all_modes[0]; // Default to M1

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--mode") == 0) {
            if (i + 1 < argc) {
                const char *mode_name = argv[++i];
                int found = 0;
                for (size_t j = 0; j < NUM_MODES; j++) {
                    if (strcmp(mode_name, all_modes[j].name) == 0) {
                        mode = &all_modes[j];
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    fprintf(stderr, "Error: Unknown mode %s\n", mode_name);
                    return 1;
                }
            } else {
                fprintf(stderr, "Error: --mode requires an argument\n");
                return 1;
            }
        } else if (input_file == NULL) {
            input_file = argv[i];
        } else if (output_file == NULL) {
            output_file = argv[i];
        }
    }

    if (!input_file || !output_file) {
        print_usage(argv[0]);
        return 1;
    }

    int img_width, img_height;
    unsigned char *image_data = NULL;
    if (read_ppm(input_file, &img_width, &img_height, &image_data) != 0) {
        fprintf(stderr, "Error: Could not read PPM file %s\n", input_file);
        return 1;
    }

    if (img_width != mode->width || img_height != mode->height) {
        fprintf(stderr, "Error: Input image must be %dx%d for mode %s\n", mode->width, mode->height, mode->name);
        free(image_data);
        return 1;
    }

    // Calculate total duration for buffer allocation
    double line_ms;
    if (mode->system == SYSTEM_MARTIN) {
        line_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * mode->color_ms);
    } else {
        line_ms = SCOTTIE_SYNC_MS + (3 * SCOTTIE_GAP_MS) + (3 * mode->color_ms);
    }
    
    double vis_duration_ms = 910.0;
    double total_duration_ms = vis_duration_ms + (line_ms * mode->height);
    int total_samples = (int)ceil(total_duration_ms * SAMPLE_RATE / 1000.0) + 1000;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    if (!audio_buffer) {
        fprintf(stderr, "Error: Could not allocate audio buffer\n");
        free(image_data);
        return 1;
    }

    float phase = 0.0f;
    double current_time_ms = 0.0;

    printf("Generating VIS header (Mode %d - %s)...\n", mode->vis_code, mode->name);
    generate_vis_header(audio_buffer, mode->vis_code, (float)SAMPLE_RATE, &phase);
    current_time_ms = 910.0;

    printf("Encoding %s SSTV signal...\n", mode->name);

    for (int y = 0; y < mode->height; y++) {
        if (mode->system == SYSTEM_MARTIN) {
            // Martin: Sync -> Gap -> Green -> Gap -> Blue -> Gap -> Red -> Gap
            encode_tone(audio_buffer, &current_time_ms, MARTIN_SYNC_MS, 1200.0f, &phase);
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 1, mode->color_ms, image_data, &phase); // G
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 2, mode->color_ms, image_data, &phase); // B
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 0, mode->color_ms, image_data, &phase); // R
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, &phase);
        } else {
            // Scottie: Gap -> Green -> Gap -> Blue -> Sync -> Gap -> Red
            // Note: The first scan-line in Scottie usually has a 9ms sync pulse *before* everything else,
            // but the handbook says "After vertical synchronization, the sequence of scan-lines is; a 1.5ms short gap..."
            // Let's follow the standard per-line sequence.
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 1, mode->color_ms, image_data, &phase); // G
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 2, mode->color_ms, image_data, &phase); // B
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_SYNC_MS, 1200.0f, &phase);
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, &phase);
            encode_component(audio_buffer, &current_time_ms, y, mode->width, 0, mode->color_ms, image_data, &phase); // R
        }
    }

    int actual_total_samples = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
    if (write_wav(output_file, audio_buffer, actual_total_samples, (int)SAMPLE_RATE) != 0) {
        fprintf(stderr, "Error: Could not write WAV file %s\n", output_file);
        free(audio_buffer);
        free(image_data);
        return 1;
    }

    printf("Successfully encoded %s to %s\n", input_file, output_file);

    free(audio_buffer);
    free(image_data);
    return 0;
}
