#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "martin_modes.h"
#include "ppm.h"
#include "waveform.h"
#include "wav.h"
#include "vis.h"

#define SAMPLE_RATE 44100.0

typedef struct {
    const char *name;
    int width;
    int height;
    double color_ms;
    int vis_code;
} MartinMode;

MartinMode martin_modes[] = {
    {"m1", MARTIN_M1_WIDTH, MARTIN_M1_HEIGHT, MARTIN_M1_COLOR_MS, MARTIN_M1_VIS},
    {"m2", MARTIN_M2_WIDTH, MARTIN_M2_HEIGHT, MARTIN_M2_COLOR_MS, MARTIN_M2_VIS},
    {"m3", MARTIN_M3_WIDTH, MARTIN_M3_HEIGHT, MARTIN_M3_COLOR_MS, MARTIN_M3_VIS},
    {"m4", MARTIN_M4_WIDTH, MARTIN_M4_HEIGHT, MARTIN_M4_COLOR_MS, MARTIN_M4_VIS}
};

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [--mode m1|m2|m3|m4] input.ppm output.wav\n", progname);
}

int main(int argc, char **argv) {
    const char *input_file = NULL;
    const char *output_file = NULL;
    MartinMode *mode = &martin_modes[0]; // Default to M1

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--mode") == 0) {
            if (i + 1 < argc) {
                const char *mode_name = argv[++i];
                int found = 0;
                for (int j = 0; j < 4; j++) {
                    if (strcmp(mode_name, martin_modes[j].name) == 0) {
                        mode = &martin_modes[j];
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

    int width, height;
    unsigned char *image_data = NULL;
    if (read_ppm(input_file, &width, &height, &image_data) != 0) {
        fprintf(stderr, "Error: Could not read PPM file %s\n", input_file);
        return 1;
    }

    if (width != mode->width || height != mode->height) {
        fprintf(stderr, "Error: Input image must be %dx%d for Martin %s\n", mode->width, mode->height, mode->name);
        free(image_data);
        return 1;
    }

    // Calculate timings accurately using doubles
    double line_duration_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * mode->color_ms);
    double vis_duration_ms = 910.0;
    double total_duration_ms = vis_duration_ms + (line_duration_ms * mode->height);
    int total_samples = (int)ceil(total_duration_ms * SAMPLE_RATE / 1000.0) + 100;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    if (!audio_buffer) {
        fprintf(stderr, "Error: Could not allocate audio buffer\n");
        free(image_data);
        return 1;
    }

    float phase = 0.0f;
    double current_time_ms = 0.0;

    printf("Generating VIS header (Mode %d - Martin %s)...\n", mode->vis_code, mode->name);
    generate_vis_header(audio_buffer, mode->vis_code, (float)SAMPLE_RATE, &phase);
    current_time_ms = 910.0;

    printf("Encoding Martin %s SSTV signal...\n", mode->name);

    double pixel_duration_ms = mode->color_ms / mode->width;

    for (int y = 0; y < mode->height; y++) {
        // 1. Sync pulse (1200 Hz)
        int start_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
        current_time_ms += MARTIN_SYNC_MS;
        int end_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
        generate_sine(&audio_buffer[start_sample], end_sample - start_sample, 1200.0f, (float)SAMPLE_RATE, &phase);

        // 2. Initial Gap (1500 Hz)
        start_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
        current_time_ms += MARTIN_GAP_MS;
        end_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
        generate_sine(&audio_buffer[start_sample], end_sample - start_sample, 1500.0f, (float)SAMPLE_RATE, &phase);

        // 3. Color components G, B, R
        for (int c = 0; c < 3; c++) {
            // Sequence: G, B, R
            // Indices: G=1, B=2, R=0 (Standard PPM is RGB)
            int color_idx;
            if (c == 0) color_idx = 1;      // Green
            else if (c == 1) color_idx = 2; // Blue
            else color_idx = 0;             // Red

            for (int x = 0; x < mode->width; x++) {
                start_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
                current_time_ms += pixel_duration_ms;
                end_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
                
                unsigned char val = image_data[(y * width + x) * 3 + color_idx];
                float freq = 1500.0f + (val / 255.0f) * 800.0f; // 1500-2300 Hz
                generate_sine(&audio_buffer[start_sample], end_sample - start_sample, freq, (float)SAMPLE_RATE, &phase);
            }

            // Gap after each component
            start_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
            current_time_ms += MARTIN_GAP_MS;
            end_sample = (int)round(current_time_ms * SAMPLE_RATE / 1000.0);
            generate_sine(&audio_buffer[start_sample], end_sample - start_sample, 1500.0f, (float)SAMPLE_RATE, &phase);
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
