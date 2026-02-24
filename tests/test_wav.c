#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../src/wav.h"

int main() {
    printf("Testing WAV export...\n");

    const int sample_rate = 44100;
    const int num_samples = 44100; // 1 second
    float *samples = (float *)malloc(num_samples * sizeof(float));
    assert(samples != NULL);

    // Fill with some data (e.g. 1kHz sine wave)
    for (int i = 0; i < num_samples; i++) {
        samples[i] = 0.5f; // Constant for simplicity of size check
    }

    int result = write_wav("tests/test_output.wav", samples, num_samples, sample_rate);
    assert(result == 0);

    // Check file size
    // Header (44 bytes) + Data (num_samples * 2 bytes for 16-bit)
    FILE *fp = fopen("tests/test_output.wav", "rb");
    assert(fp != NULL);
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);

    assert(size == 44 + (num_samples * 2));

    free(samples);
    printf("WAV export tests PASSED\n");
    return 0;
}
