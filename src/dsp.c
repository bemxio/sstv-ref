#include "dsp.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float goertzel_power(float *samples, int num_samples, float target_freq, float sample_rate) {
    float k = (int)(0.5f + ((float)num_samples * target_freq) / sample_rate);
    float omega = (2.0f * M_PI * k) / (float)num_samples;
    float sine = sinf(omega);
    float cosine = cosf(omega);
    float coeff = 2.0f * cosine;

    float q0 = 0, q1 = 0, q2 = 0;
    for (int i = 0; i < num_samples; i++) {
        q0 = coeff * q1 - q2 + samples[i];
        q2 = q1;
        q1 = q0;
    }

    return q1 * q1 + q2 * q2 - q1 * q2 * coeff;
}

float estimate_frequency(float *samples, int num_samples, float sample_rate) {
    float max_power = -1.0f;
    float best_freq = 0.0f;

    // Scan the SSTV range in 10Hz steps
    for (float f = 1100.0f; f <= 2300.0f; f += 10.0f) {
        float p = goertzel_power(samples, num_samples, f, sample_rate);
        if (p > max_power) {
            max_power = p;
            best_freq = f;
        }
    }

    return best_freq;
}
