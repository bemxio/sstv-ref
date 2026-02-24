#include "dsp.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float goertzel_power(float *samples, int num_samples, float target_freq, float sample_rate) {
    float omega = (2.0f * M_PI * target_freq) / sample_rate;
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

    // Coarse scan: 20Hz steps
    for (float f = 1100.0f; f <= 2300.0f; f += 20.0f) {
        float p = goertzel_power(samples, num_samples, f, sample_rate);
        if (p > max_power) {
            max_power = p;
            best_freq = f;
        }
    }

    // Fine scan around the best coarse frequency: 5Hz steps
    float coarse_best = best_freq;
    for (float f = coarse_best - 15.0f; f <= coarse_best + 15.0f; f += 5.0f) {
        if (f < 1100.0f || f > 2300.0f) continue;
        float p = goertzel_power(samples, num_samples, f, sample_rate);
        if (p > max_power) {
            max_power = p;
            best_freq = f;
        }
    }

    return best_freq;
}
