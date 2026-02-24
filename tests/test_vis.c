#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "../src/vis.h"

int main() {
    printf("Testing VIS header generation...\n");

    const float sample_rate = 44100.0f;
    const int mode_id = 44; // Martin M1
    
    // Total duration: 300 + 10 + 300 + 30 + (8 * 30) + 30 = 910ms
    int expected_samples = (int)(910.0f * sample_rate / 1000.0f);
    float *buffer = (float *)calloc(expected_samples + 1000, sizeof(float));
    assert(buffer != NULL);

    float phase = 0.0f;
    int samples_generated = generate_vis_header(buffer, mode_id, sample_rate, &phase);

    printf("Samples generated: %d, expected: %d\n", samples_generated, expected_samples);
    assert(samples_generated == expected_samples);

    // Frequency check at 460ms (should be in second Leader pulse at 1900 Hz)
    // 0.460 * 44100 = 20286
    int check_idx = (int)(460.0f * sample_rate / 1000.0f);
    
    // Simple zero-crossing check around that point
    int crossings = 0;
    int window = 441; // 10ms
    for (int i = check_idx; i < check_idx + window - 1; i++) {
        if ((buffer[i] > 0 && buffer[i+1] <= 0) || (buffer[i] < 0 && buffer[i+1] >= 0)) {
            crossings++;
        }
    }
    float freq = (crossings / 2.0f) / (10.0f / 1000.0f);
    printf("Estimated frequency at 460ms: %.1f Hz\n", freq);
    assert(fabs(freq - 1900.0f) < 100.0f);

    free(buffer);
    printf("VIS header generation tests PASSED\n");
    return 0;
}
