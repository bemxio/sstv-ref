#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "../src/dsp.h"
#include "../src/waveform.h"

void test_freq(float target, float sample_rate) {
    int num_samples = (int)(0.030f * sample_rate); // 30ms window
    float *samples = (float *)malloc(num_samples * sizeof(float));
    float phase = 0;
    generate_sine(samples, num_samples, target, sample_rate, &phase);

    float estimate = estimate_frequency(samples, num_samples, sample_rate);
    printf("Target: %.1f Hz, Estimate: %.1f Hz\n", target, estimate);
    
    assert(fabs(estimate - target) < 20.0f);
    free(samples);
}

int main() {
    printf("Testing frequency estimation...\n");
    float sr = 11025.0f;

    test_freq(1200.0f, sr);
    test_freq(1500.0f, sr);
    test_freq(1900.0f, sr);
    test_freq(2300.0f, sr);

    printf("DSP tests PASSED\n");
    return 0;
}
