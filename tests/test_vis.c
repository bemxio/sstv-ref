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
    
    free(buffer);
}

int main() {
    printf("Testing VIS header generation for all supported modes...\n");
    printf("--- Martin ---\n");
    test_mode(44); // M1
    test_mode(40); // M2
    test_mode(36); // M3
    test_mode(32); // M4
    printf("--- Scottie ---\n");
    test_mode(60); // S1
    test_mode(56); // S2
    test_mode(52); // S3
    test_mode(48); // S4
    printf("--- Robot Color ---\n");
    test_mode(0);  // R12
    test_mode(4);  // R24
    test_mode(8);  // R36
    test_mode(12); // R72
    printf("--- Robot B&W ---\n");
    test_mode(2);  // RB8
    test_mode(6);  // RB12
    test_mode(10); // RB24
    test_mode(14); // RB36
    printf("--- PD ---\n");
    test_mode(93); // PD50
    test_mode(99); // PD90
    test_mode(95); // PD120
    test_mode(98); // PD160
    test_mode(96); // PD180
    test_mode(97); // PD240
    printf("VIS header generation tests PASSED\n");
    return 0;
}
