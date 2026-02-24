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
    int num_samples = (int)(910.0f * sample_rate / 1000.0f);
    float *buffer = (float *)calloc(num_samples, sizeof(float));
    assert(buffer != NULL);

    float phase = 0.0f;
    int samples_generated = generate_vis_header(buffer, mode_id, sample_rate, &phase);

    assert(samples_generated <= num_samples);

    // Check the buffer is not all zeros
    int non_zero = 0;
    for (int i = 0; i < samples_generated; i++) {
        if (buffer[i] != 0.0f) {
            non_zero = 1;
            break;
        }
    }
    assert(non_zero);

    free(buffer);
    printf("VIS header generation tests PASSED\n");
    return 0;
}
