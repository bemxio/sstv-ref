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

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s input.ppm output.wav\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    int width, height;
    unsigned char *image_data = NULL;
    if (read_ppm(input_file, &width, &height, &image_data) != 0) {
        fprintf(stderr, "Error: Could not read PPM file %s\n", input_file);
        return 1;
    }

    // Default to M1 for now
    if (width != MARTIN_M1_WIDTH || height != MARTIN_M1_HEIGHT) {
        fprintf(stderr, "Error: Input image must be %dx%d for Martin M1\n", MARTIN_M1_WIDTH, MARTIN_M1_HEIGHT);
        free(image_data);
        return 1;
    }

    // Calculate timings accurately using doubles
    double line_duration_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * MARTIN_M1_COLOR_MS);
    double vis_duration_ms = 910.0;
    double total_duration_ms = vis_duration_ms + (line_duration_ms * MARTIN_M1_HEIGHT);
    int total_samples = (int)ceil(total_duration_ms * SAMPLE_RATE / 1000.0) + 100;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    if (!audio_buffer) {
        fprintf(stderr, "Error: Could not allocate audio buffer\n");
        free(image_data);
        return 1;
    }

    float phase = 0.0f;
    double current_time_ms = 0.0;

    printf("Generating VIS header (Mode 44 - Martin M1)...\n");
    generate_vis_header(audio_buffer, MARTIN_M1_VIS, (float)SAMPLE_RATE, &phase);
    current_time_ms = 910.0;

    printf("Encoding Martin M1 SSTV signal...\n");

    double pixel_duration_ms = MARTIN_M1_COLOR_MS / MARTIN_M1_WIDTH;

    for (int y = 0; y < MARTIN_M1_HEIGHT; y++) {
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

            for (int x = 0; x < MARTIN_M1_WIDTH; x++) {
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
