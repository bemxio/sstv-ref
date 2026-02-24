#include "vis.h"
#include "waveform.h"
#include <stdio.h>
#include <math.h>

int generate_vis_header(float *buffer, int mode_id, float sample_rate, float *phase) {
    double current_time_ms = 0.0;
    int current_sample = 0;

    // Frequencies (Hz)
    const float FREQ_LEADER = 1900.0f;
    const float FREQ_BREAK = 1200.0f;
    const float FREQ_START = 1200.0f;
    const float FREQ_BIT_0 = 1300.0f;
    const float FREQ_BIT_1 = 1100.0f;
    const float FREQ_STOP = 1200.0f;

    // Durations (ms)
    const double DUR_LEADER_1 = 300.0;
    const double DUR_BREAK = 10.0;
    const double DUR_LEADER_2 = 300.0;
    const double DUR_BIT = 30.0;

    double durations[] = {
        DUR_LEADER_1, DUR_BREAK, DUR_LEADER_2, DUR_BIT, // Leader and Start bit
        DUR_BIT, DUR_BIT, DUR_BIT, DUR_BIT, DUR_BIT, DUR_BIT, DUR_BIT, // 7 Data bits
        DUR_BIT, // Parity bit
        DUR_BIT  // Stop bit
    };

    float freqs[13];
    freqs[0] = FREQ_LEADER;
    freqs[1] = FREQ_BREAK;
    freqs[2] = FREQ_LEADER;
    freqs[3] = FREQ_START;

    int ones_count = 0;
    for (int i = 0; i < 7; i++) {
        int bit = (mode_id >> i) & 1;
        freqs[4 + i] = bit ? FREQ_BIT_1 : FREQ_BIT_0;
        if (bit) ones_count++;
    }

    int parity = (ones_count % 2 != 0) ? 1 : 0;
    freqs[11] = parity ? FREQ_BIT_1 : FREQ_BIT_0;
    freqs[12] = FREQ_STOP;

    for (int i = 0; i < 13; i++) {
        int start_sample = (int)round(current_time_ms * sample_rate / 1000.0);
        current_time_ms += durations[i];
        int end_sample = (int)round(current_time_ms * sample_rate / 1000.0);
        int len = end_sample - start_sample;
        
        generate_sine(&buffer[start_sample], len, freqs[i], sample_rate, phase);
        current_sample += len;
    }

    return current_sample;
}
