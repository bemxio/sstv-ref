#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/waveform.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main() {
    printf("Testing waveform generation...
");

    const float sample_rate = 44100.0;
    const float frequency = 1000.0; // 1kHz
    const int num_samples = 441;   // 10ms
    float buffer[num_samples];
    float phase = 0.0;

    generate_sine(buffer, num_samples, frequency, sample_rate, &phase);

    // Basic checks
    for (int i = 0; i < num_samples; i++) {
        assert(buffer[i] >= -1.01 && buffer[i] <= 1.01);
    }

    // Phase continuity check
    // After 10ms (10 cycles exactly if sample_rate was multiple of freq)
    // 441 / 44100 = 0.01s. 1000 Hz * 0.01s = 10 cycles.
    // Phase should be back to 0 (or multiple of 2*PI).
    // The internal phase in the function might be tracked in radians.
    
    // Check first sample is sin(0) = 0
    assert(fabs(buffer[0] - 0.0) < 0.001);

    // Check sample at 1/4 cycle (250Hz period is 4ms, 1000Hz period is 1ms)
    // 1ms is 44.1 samples. 0.25ms is 11.025 samples.
    // Buffer[11] should be near sin(pi/2) = 1.0
    assert(buffer[11] > 0.9);

    printf("Waveform generation tests PASSED
");
    return 0;
}
