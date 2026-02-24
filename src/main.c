#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "martin_m1.h"
#include "ppm.h"
#include "waveform.h"
#include "wav.h"
#include "vis.h"

#define SAMPLE_RATE 44100.0f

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

    if (width != MARTIN_M1_WIDTH || height != MARTIN_M1_HEIGHT) {
        fprintf(stderr, "Error: Input image must be %dx%d for Martin M1\n", MARTIN_M1_WIDTH, MARTIN_M1_HEIGHT);
        free(image_data);
        return 1;
    }

    // Calculate timings
    int samples_per_line = (int)((MARTIN_M1_SYNC_MS + (4 * MARTIN_M1_GAP_MS) + (3 * MARTIN_M1_COLOR_DURATION_MS)) * SAMPLE_RATE / 1000.0);
    int image_samples = samples_per_line * MARTIN_M1_HEIGHT;
    
    // VIS Header: 710ms
    int vis_samples = (int)(710.0f * SAMPLE_RATE / 1000.0f);
    int total_samples = vis_samples + image_samples;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    if (!audio_buffer) {
        fprintf(stderr, "Error: Could not allocate audio buffer\n");
        free(image_data);
        return 1;
    }

    float phase = 0.0f;
    int current_sample = 0;

    printf("Generating VIS header (Mode 44 - Martin M1)...\n");
    current_sample += generate_vis_header(audio_buffer, 44, SAMPLE_RATE, &phase);

    printf("Encoding Martin M1 SSTV signal...\n");

    for (int y = 0; y < MARTIN_M1_HEIGHT; y++) {
        // 1. Sync pulse (1200 Hz)
        int sync_len = (int)(MARTIN_M1_SYNC_MS * SAMPLE_RATE / 1000.0);
        generate_sine(&audio_buffer[current_sample], sync_len, 1200.0f, SAMPLE_RATE, &phase);
        current_sample += sync_len;

        // 2. Initial Gap (1500 Hz)
        int gap_len = (int)(MARTIN_M1_GAP_MS * SAMPLE_RATE / 1000.0);
        generate_sine(&audio_buffer[current_sample], gap_len, 1500.0f, SAMPLE_RATE, &phase);
        current_sample += gap_len;

        // 3. Color components G, B, R
        for (int c = 0; c < 3; c++) {
            // Sequence: G, B, R
            // Indices: G=1, B=2, R=0 (Standard PPM is RGB)
            int color_idx;
            if (c == 0) color_idx = 1;      // Green
            else if (c == 1) color_idx = 2; // Blue
            else color_idx = 0;             // Red

            int pixel_duration_samples = (int)(MARTIN_M1_PIXEL_DURATION_MS * SAMPLE_RATE / 1000.0);
            for (int x = 0; x < MARTIN_M1_WIDTH; x++) {
                unsigned char val = image_data[(y * width + x) * 3 + color_idx];
                float freq = 1500.0f + (val / 255.0f) * 800.0f; // 1500-2300 Hz
                generate_sine(&audio_buffer[current_sample], pixel_duration_samples, freq, SAMPLE_RATE, &phase);
                current_sample += pixel_duration_samples;
            }

            // Gap after each component
            generate_sine(&audio_buffer[current_sample], gap_len, 1500.0f, SAMPLE_RATE, &phase);
            current_sample += gap_len;
        }
    }

    if (write_wav(output_file, audio_buffer, total_samples, (int)SAMPLE_RATE) != 0) {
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
