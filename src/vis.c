#include "vis.h"
#include "waveform.h"
#include <stdio.h>

int generate_vis_header(float *buffer, int mode_id, float sample_rate, float *phase) {
    int current_sample = 0;

    // Frequencies (Hz)
    const float FREQ_LEADER = 1900.0f;
    const float FREQ_BREAK = 1200.0f;
    const float FREQ_START = 1200.0f;
    const float FREQ_BIT_0 = 1300.0f;
    const float FREQ_BIT_1 = 1100.0f;
    const float FREQ_STOP = 1200.0f;

    // Durations (ms)
    const float DUR_LEADER_1 = 300.0f;
    const float DUR_BREAK = 10.0f;
    const float DUR_LEADER_2 = 300.0f;
    const float DUR_BIT = 30.0f;

    // 1. Leader Tone (300 ms)
    int len = (int)(DUR_LEADER_1 * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, FREQ_LEADER, sample_rate, phase);
    current_sample += len;

    // 2. Break (10 ms)
    len = (int)(DUR_BREAK * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, FREQ_BREAK, sample_rate, phase);
    current_sample += len;

    // 3. Leader Tone (100 ms)
    len = (int)(DUR_LEADER_2 * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, FREQ_LEADER, sample_rate, phase);
    current_sample += len;

    // 4. Start Bit (30 ms)
    len = (int)(DUR_BIT * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, FREQ_START, sample_rate, phase);
    current_sample += len;

    // 5. Data Bits (7 bits, LSB first)
    int ones_count = 0;
    for (int i = 0; i < 7; i++) {
        int bit = (mode_id >> i) & 1;
        float freq = bit ? FREQ_BIT_1 : FREQ_BIT_0;
        if (bit) ones_count++;
        
        len = (int)(DUR_BIT * sample_rate / 1000.0f);
        generate_sine(&buffer[current_sample], len, freq, sample_rate, phase);
        current_sample += len;
    }

    // 6. Parity Bit (Even parity)
    int parity = (ones_count % 2 != 0) ? 1 : 0;
    float parity_freq = parity ? FREQ_BIT_1 : FREQ_BIT_0;
    len = (int)(DUR_BIT * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, parity_freq, sample_rate, phase);
    current_sample += len;

    // 7. Stop Bit (30 ms)
    len = (int)(DUR_BIT * sample_rate / 1000.0f);
    generate_sine(&buffer[current_sample], len, FREQ_STOP, sample_rate, phase);
    current_sample += len;

    return current_sample;
}
