#include "sstv_decode.h"
#include "dsp.h"
#include <stdio.h>
#include <math.h>

VISResult find_vis_header(float *samples, int num_samples, float sample_rate) {
    VISResult result = {false, -1, 0};
    
    int window_size = (int)(0.030f * sample_rate); // 30ms window
    int step_size = (int)(0.010f * sample_rate);   // 10ms steps

    printf("Searching for VIS header...\n");

    for (int i = 0; i < num_samples - (int)(1.0f * sample_rate); i += step_size) {
        float f = estimate_frequency(&samples[i], window_size, sample_rate);
        
        // Look for 1900 Hz leader
        if (fabs(f - 1900.0f) < 50.0f) {
            // Search ahead for the 1200Hz start bit
            for (int j = i; j < i + (int)(1.0f * sample_rate) && j < num_samples - window_size; j += step_size) {
                float fj = estimate_frequency(&samples[j], window_size, sample_rate);
                if (fabs(fj - 1200.0f) < 50.0f) {
                    // Start decoding bits immediately after the start bit (30ms)
                    int vis_start = j + (int)(0.030f * sample_rate);
                    int mode_id = 0;
                    
                    for (int bit = 0; bit < 7; bit++) {
                        int bit_sample = vis_start + bit * (int)(0.030f * sample_rate);
                        if (bit_sample + window_size >= num_samples) break;
                        
                        float f_bit = estimate_frequency(&samples[bit_sample], window_size, sample_rate);
                        if (fabs(f_bit - 1100.0f) < 50.0f) {
                            mode_id |= (1 << bit);
                        }
                    }
                    
                    if (mode_id > 0) {
                        result.found = true;
                        result.mode_id = mode_id;
                        result.start_sample = vis_start + 9 * (int)(0.030f * sample_rate); // End of VIS bits
                        return result;
                    }
                }
            }
        }
    }

    return result;
}
