#include "sstv_decode.h"
#include "dsp.h"
#include "martin_modes.h"
#include <stdio.h>
#include <math.h>

VISResult find_vis_header(float *samples, int num_samples, float sample_rate) {
    VISResult result = {false, -1, 0};
    
    int window_size = (int)(0.030f * sample_rate); // 30ms window
    int step_size = (int)(0.010f * sample_rate);   // 10ms steps

    printf("Searching for VIS header...\n");

    for (int i = 0; i < num_samples - (int)(1.5f * sample_rate); i += step_size) {
        float f = estimate_frequency(&samples[i], window_size, sample_rate);
        
        // Look for 1900 Hz leader (should be 300ms)
        if (fabs(f - 1900.0f) < 50.0f) {
            // Found a 1900Hz segment. Now look for the 1200Hz start bit after it.
            // The gap between 1900 leader 1 and start bit is approx 310ms.
            // Let's just search for the NEXT 1200Hz segment that looks like a start bit.
            
            for (int j = i + (int)(0.1f * sample_rate); j < i + (int)(1.0f * sample_rate) && j < num_samples - window_size; j += step_size) {
                float fj = estimate_frequency(&samples[j], window_size, sample_rate);
                if (fabs(fj - 1200.0f) < 50.0f) {
                    // Potential start bit at j.
                    // VIS bits (7 + parity + stop) follow.
                    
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
                        printf("VIS Found! Mode %d at sample %d\n", mode_id, j);
                        return result;
                    }
                }
            }
        }
    }

    return result;
}

void decode_component(float *samples, int num_samples, float sample_rate, double duration_ms, int width, unsigned char *out, int step) {
    double pixel_duration_ms = duration_ms / width;
    int pixel_samples = (int)(pixel_duration_ms * sample_rate / 1000.0);
    if (pixel_samples < 1) pixel_samples = 1;

    for (int x = 0; x < width; x++) {
        int start = (int)(x * pixel_duration_ms * sample_rate / 1000.0);
        if (start + pixel_samples >= num_samples) break;
        
        float f = estimate_frequency(&samples[start], pixel_samples, sample_rate);
        float val = (f - 1500.0f) / 800.0f;
        if (val < 0) val = 0;
        if (val > 1.0f) val = 1.0f;
        out[x * step] = (unsigned char)(val * 255.0f);
    }
}

int decode_martin_m1(float *samples, int num_samples, float sample_rate, unsigned char *out_image) {
    int current_sample = 0;
    int width = MARTIN_M1_WIDTH;
    int height = MARTIN_M1_HEIGHT;

    // The encoder doesn't add silence, so sync should be IMMEDIATELY here.
    // Let's search a tiny bit just in case.
    bool sync_found = false;
    for (; current_sample < num_samples && current_sample < (int)(0.1f * sample_rate); current_sample += (int)(0.001f * sample_rate)) {
        float f = estimate_frequency(&samples[current_sample], (int)(0.004f * sample_rate), sample_rate);
        if (fabs(f - 1200.0f) < 100.0f) {
            printf("Found initial sync at relative %d (f=%.1f)\n", current_sample, f);
            sync_found = true;
            break;
        }
    }

    if (!sync_found) {
        // Fallback: assume it starts at 0 if we missed it
        printf("Sync search failed, assuming start at 0.\n");
        current_sample = 0;
    }

    for (int y = 0; y < height; y++) {
        double t = 0;
        
        // Skip Sync (4.862ms) and first Gap (0.572ms)
        t += MARTIN_SYNC_MS + MARTIN_GAP_MS;
        
        // Green
        decode_component(&samples[current_sample + (int)(t * sample_rate / 1000.0)], 
                         num_samples - current_sample, sample_rate, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 1], 3);
        t += MARTIN_M1_COLOR_MS + MARTIN_GAP_MS;

        // Blue
        decode_component(&samples[current_sample + (int)(t * sample_rate / 1000.0)], 
                         num_samples - current_sample, sample_rate, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 2], 3);
        t += MARTIN_M1_COLOR_MS + MARTIN_GAP_MS;

        // Red
        decode_component(&samples[current_sample + (int)(t * sample_rate / 1000.0)], 
                         num_samples - current_sample, sample_rate, MARTIN_M1_COLOR_MS, width, &out_image[(y * width) * 3 + 0], 3);
        t += MARTIN_M1_COLOR_MS + MARTIN_GAP_MS;

        current_sample += (int)(t * sample_rate / 1000.0);
        if (current_sample >= num_samples) break;
    }

    return 0;
}
