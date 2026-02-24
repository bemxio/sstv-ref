#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wav.h"
#include "sstv_decode.h"
#include "ppm.h"
#include "martin_modes.h"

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

    VISResult vis = find_vis_header(samples, num_samples, (float)sample_rate);
    if (!vis.found) {
        fprintf(stderr, "Error: No SSTV signal detected.\n");
        free(samples);
        return 1;
    }

    printf("Detected Mode ID: %d\n", vis.mode_id);

    if (vis.mode_id == 44) {
        printf("Decoding Martin M1...\n");
        int width = MARTIN_M1_WIDTH;
        int height = MARTIN_M1_HEIGHT;
        unsigned char *image = (unsigned char *)malloc(width * height * 3);
        
        if (decode_martin_m1(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, image) == 0) {
            const char *out_name = "martin_m1.ppm";
            printf("Writing decoded image to %s\n", out_name);
            write_ppm(out_name, width, height, image);
        } else {
            fprintf(stderr, "Error: Decoding failed.\n");
        }
        free(image);
    } else {
        fprintf(stderr, "Error: Unsupported mode ID %d.\n", vis.mode_id);
        free(samples);
        return 1;
    }

    free(samples);
    return 0;
}
