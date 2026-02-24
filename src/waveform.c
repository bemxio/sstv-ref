#include "waveform.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void generate_sine(float *buffer, int num_samples, float frequency, float sample_rate, float *phase) {
    float phase_increment = (2.0f * M_PI * frequency) / sample_rate;
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = sinf(*phase);
        *phase += phase_increment;
        // Keep phase in [0, 2*PI] to avoid precision issues over long durations
        if (*phase >= 2.0f * M_PI) {
            *phase -= 2.0f * M_PI;
        }
    }
}
