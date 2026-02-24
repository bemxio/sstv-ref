#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "../src/vis.h"

void test_mode(int mode_id) {
    printf("Testing VIS header for mode %d...\n", mode_id);
    const float sample_rate = 44100.0f;
    const int expected_samples = (int)(910.0f * sample_rate / 1000.0f);
    float *buffer = (float *)calloc(expected_samples + 1000, sizeof(float));
    assert(buffer != NULL);

    float phase = 0.0f;
    int samples_generated = generate_vis_header(buffer, mode_id, sample_rate, &phase);

    printf("Samples generated: %d, expected: %d\n", samples_generated, expected_samples);
    assert(samples_generated == expected_samples);

    // Basic frequency check in bit sequence (e.g. at 700ms)
    // 0.700 * 44100 = 30870
    int check_idx = (int)(700.0f * sample_rate / 1000.0f);
    int crossings = 0;
    int window = 441; // 10ms
    for (int i = check_idx; i < check_idx + window - 1; i++) {
        if ((buffer[i] > 0 && buffer[i+1] <= 0) || (buffer[i] < 0 && buffer[i+1] >= 0)) {
            crossings++;
        }
    }
    float freq = (crossings / 2.0f) / (10.0f / 1000.0f);
    printf("Estimated frequency at 700ms: %.1f Hz\n", freq);
    // At 700ms, we are in the bit sequence. Depending on mode_id bit, freq should be 1100 or 1300.
    
    free(buffer);
}

int main() {
    printf("Testing VIS header generation for Martin modes...\n");
    test_mode(44); // M1
    test_mode(40); // M2
    test_mode(36); // M3
    test_mode(32); // M4
    printf("VIS header generation tests PASSED\n");
    return 0;
}
