#include "sstv_decode.h"
#include "dsp.h"
#include "martin_modes.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

VISResult find_vis_header(float *samples, int num_samples, float sample_rate) {
    VISResult result = {false, -1, 0};
    
    int window_size = (int)(0.030f * sample_rate); // 30ms window
    int step_size = (int)(0.010f * sample_rate);   // 10ms steps

    for (int i = 0; i < num_samples - (int)(1.5f * sample_rate); i += step_size) {
        float f = estimate_frequency(&samples[i], window_size, sample_rate);
        
        if (fabs(f - 1900.0f) < 50.0f) {
            for (int j = i + (int)(0.1f * sample_rate); j < i + (int)(1.0f * sample_rate) && j < num_samples - window_size; j += step_size) {
                float fj = estimate_frequency(&samples[j], window_size, sample_rate);
                if (fabs(fj - 1200.0f) < 50.0f) {
                    int mode_id = 0;
                    bool possible = true;
                    for (int bit = 0; bit < 7; bit++) {
                        int bit_sample = j + (bit + 1) * (int)(0.030f * sample_rate);
                        if (bit_sample + window_size >= num_samples) { possible = false; break; }
                        
                        float f_bit = estimate_frequency(&samples[bit_sample], window_size, sample_rate);
                        if (fabs(f_bit - 1100.0f) < 50.0f) {
                            mode_id |= (1 << bit);
                        } else if (fabs(f_bit - 1300.0f) > 50.0f) {
                            possible = false;
                            break;
                        }
                    }
                    
                    if (possible && mode_id > 0) {
                        result.found = true;
                        result.mode_id = mode_id;
                        result.start_sample = j + 10 * (int)(0.030f * sample_rate); // After stop bit
                        return result;
                    }
                }
            }
        }
    }

    return result;
}

void decode_component(float *samples, int num_samples, float sample_rate, double start_ms, double duration_ms, int width, unsigned char *out, int step) {
    double pixel_duration_ms = duration_ms / width;
    int window_size = (int)(0.0015f * sample_rate); // 1.5ms window for sharpness
    if (window_size < 1) window_size = 1;

    for (int x = 0; x < width; x++) {
        double pixel_start_ms = start_ms + x * pixel_duration_ms;
        int start_sample = (int)round(pixel_start_ms * sample_rate / 1000.0);
        
        if (start_sample < 0) start_sample = 0;
        if (start_sample + window_size >= num_samples) break;
        
        float f = estimate_frequency(&samples[start_sample], window_size, sample_rate);
        float val = (f - 1500.0f) / 800.0f;
        if (val < 0) val = 0;
        if (val > 1.0f) val = 1.0f;
        out[x * step] = (unsigned char)(val * 255.0f);
    }
}

int decode_martin_m1(float *samples, int num_samples, float sample_rate, unsigned char *out_image) {
    int width = MARTIN_M1_WIDTH;
    int height = MARTIN_M1_HEIGHT;
    double first_gap_start_ms = -1;

    // 1. Find the first 1200 -> 1500 transition (End of Sync / Start of Gap)
    // The VIS header ends exactly at the start of the first sync pulse.
    // Sync pulse is 4.862ms. We search around there.
    int search_limit = (int)(0.050f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.005f * sample_rate); i++) {
        float f1 = estimate_frequency(&samples[i], (int)(0.002f * sample_rate), sample_rate);
        float f2 = estimate_frequency(&samples[i + (int)(0.002f * sample_rate)], (int)(0.002f * sample_rate), sample_rate);
        
        if (f1 < 1350.0f && f2 > 1350.0f) {
            // Found approximate transition, refine to exact sample
            for (int j = i; j < i + (int)(0.002f * sample_rate); j++) {
                float fj = estimate_frequency(&samples[j], (int)(0.001f * sample_rate), sample_rate);
                if (fj > 1350.0f) {
                    first_gap_start_ms = (j * 1000.0) / sample_rate;
                    break;
                }
            }
            if (first_gap_start_ms >= 0) break;
        }
    }

    if (first_gap_start_ms < 0) {
        fprintf(stderr, "Error: Could not find initial Martin M1 sync transition.\n");
        return 1;
    }

    // Martin M1 line duration is exactly 446.446ms
    double line_duration_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * MARTIN_M1_COLOR_MS);

    for (int y = 0; y < height; y++) {
        double line_sync_end_ms = first_gap_start_ms + y * line_duration_ms;
        double t = line_sync_end_ms;
        
        // Martin M1 Sequence after Sync End: Gap -> G -> Gap -> B -> Gap -> R -> Gap
        
        // Green
        t += MARTIN_GAP_MS;
        decode_component(samples, num_samples, sample_rate, t, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 1], 3);
        t += MARTIN_M1_COLOR_MS + MARTIN_GAP_MS;

        // Blue
        decode_component(samples, num_samples, sample_rate, t, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 2], 3);
        t += MARTIN_M1_COLOR_MS + MARTIN_GAP_MS;

        // Red
        decode_component(samples, num_samples, sample_rate, t, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 0], 3);
    }

    return 0;
}
