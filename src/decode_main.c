#include <stdio.h>
#include <stdlib.h>
#include "wav.h"

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s input.wav\n", progname);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    float *samples = NULL;
    int num_samples = 0;
    int sample_rate = 0;

    printf("Reading WAV file: %s\n", input_file);
    if (read_wav(input_file, &samples, &num_samples, &sample_rate) != 0) {
        fprintf(stderr, "Error: Could not read WAV file %s\n", input_file);
        return 1;
    }

    printf("Loaded %d samples at %d Hz.\n", num_samples, sample_rate);

    // TODO: Implement frequency detection and VIS search

    free(samples);
    return 0;
}
