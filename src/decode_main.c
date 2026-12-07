#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wav.h"
#include "sstv_decode.h"
#include "ppm.h"
#include "martin_modes.h"
#include "scottie_modes.h"
#include "robot_modes.h"
#include "robot_bw_modes.h"
#include "pd_modes.h"

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [-q/--quiet] input.wav output.ppm\n", progname);
}

int main(int argc, char **argv) {
    const char *input_file = NULL;
    const char *output_file = NULL;
    bool quiet = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else if (input_file == NULL) {
            input_file = argv[i];
        } else if (output_file == NULL) {
            output_file = argv[i];
        }
    }

    if (input_file == NULL || output_file == NULL) {
        print_usage(argv[0]);
        return 1;
    }

    float *samples = NULL;
    int num_samples = 0;
    int sample_rate = 0;

    if (!quiet) fprintf(stderr, "Reading WAV file: %s\n", input_file);
    if (read_wav(input_file, &samples, &num_samples, &sample_rate) != 0) {
        fprintf(stderr, "Error: Could not read WAV file %s\n", input_file);
        return 1;
    }

    if (!quiet) fprintf(stderr, "Loaded %d samples at %d Hz.\n", num_samples, sample_rate);

    VISResult vis = find_vis_header(samples, num_samples, (float)sample_rate);
    if (!vis.found) {
        fprintf(stderr, "Error: No SSTV signal detected.\n");
        free(samples);
        return 1;
    }

    if (!quiet) fprintf(stderr, "Detected Mode ID: %d\n", vis.mode_id);

    int width = 0, height = 0;
    double color_ms = 0;
    const char *mode_name = "unknown";
    const char *mode_short = "";
    int system = 0; // 0: martin, 1: scottie, 2: robot color, 3: robot bw, 4: pd

    switch (vis.mode_id) {
        case MARTIN_M1_VIS:
            mode_name = "Martin M1"; mode_short = "m1";
            width = MARTIN_M1_WIDTH; height = MARTIN_M1_HEIGHT; color_ms = MARTIN_M1_COLOR_MS;
            system = 0;
            break;
        case MARTIN_M2_VIS:
            mode_name = "Martin M2"; mode_short = "m2";
            width = MARTIN_M2_WIDTH; height = MARTIN_M2_HEIGHT; color_ms = MARTIN_M2_COLOR_MS;
            system = 0;
            break;
        case MARTIN_M3_VIS:
            mode_name = "Martin M3"; mode_short = "m3";
            width = MARTIN_M3_WIDTH; height = MARTIN_M3_HEIGHT; color_ms = MARTIN_M3_COLOR_MS;
            system = 0;
            break;
        case MARTIN_M4_VIS:
            mode_name = "Martin M4"; mode_short = "m4";
            width = MARTIN_M4_WIDTH; height = MARTIN_M4_HEIGHT; color_ms = MARTIN_M4_COLOR_MS;
            system = 0;
            break;
        case SCOTTIE_S1_VIS:
            mode_name = "Scottie S1"; mode_short = "s1";
            width = SCOTTIE_S1_WIDTH; height = SCOTTIE_S1_HEIGHT; color_ms = SCOTTIE_S1_COLOR_MS;
            system = 1;
            break;
        case SCOTTIE_S2_VIS:
            mode_name = "Scottie S2"; mode_short = "s2";
            width = SCOTTIE_S2_WIDTH; height = SCOTTIE_S2_HEIGHT; color_ms = SCOTTIE_S2_COLOR_MS;
            system = 1;
            break;
        case SCOTTIE_S3_VIS:
            mode_name = "Scottie S3"; mode_short = "s3";
            width = SCOTTIE_S3_WIDTH; height = SCOTTIE_S3_HEIGHT; color_ms = SCOTTIE_S3_COLOR_MS;
            system = 1;
            break;
        case SCOTTIE_S4_VIS:
            mode_name = "Scottie S4"; mode_short = "s4";
            width = SCOTTIE_S4_WIDTH; height = SCOTTIE_S4_HEIGHT; color_ms = SCOTTIE_S4_COLOR_MS;
            system = 1;
            break;
        case ROBOT_12_VIS:
            mode_name = "Robot 12"; mode_short = "r12";
            width = ROBOT_12_WIDTH; height = ROBOT_12_HEIGHT;
            system = 2;
            break;
        case ROBOT_24_VIS:
            mode_name = "Robot 24"; mode_short = "r24";
            width = ROBOT_24_WIDTH; height = ROBOT_24_HEIGHT;
            system = 2;
            break;
        case 8: // ROBOT_36_VIS
            mode_name = "Robot 36"; mode_short = "r36";
            width = ROBOT_36_WIDTH; height = ROBOT_36_HEIGHT;
            system = 2;
            break;
        case 12: // ROBOT_72_VIS
            mode_name = "Robot 72"; mode_short = "r72";
            width = ROBOT_72_WIDTH; height = ROBOT_72_HEIGHT;
            system = 2;
            break;
        case ROBOT_BW8_VIS:
            mode_name = "Robot BW8"; mode_short = "rb8";
            width = ROBOT_BW8_WIDTH; height = ROBOT_BW8_HEIGHT; color_ms = ROBOT_BW8_Y_MS;
            system = 3;
            break;
        case ROBOT_BW12_VIS:
            mode_name = "Robot BW12"; mode_short = "rb12";
            width = ROBOT_BW12_WIDTH; height = ROBOT_BW12_HEIGHT; color_ms = ROBOT_BW12_Y_MS;
            system = 3;
            break;
        case ROBOT_BW24_VIS:
            mode_name = "Robot BW24"; mode_short = "rb24";
            width = ROBOT_BW24_WIDTH; height = ROBOT_BW24_HEIGHT; color_ms = ROBOT_BW24_Y_MS;
            system = 3;
            break;
        case ROBOT_BW36_VIS:
            mode_name = "Robot BW36"; mode_short = "rb36";
            width = ROBOT_BW36_WIDTH; height = ROBOT_BW36_HEIGHT; color_ms = ROBOT_BW36_Y_MS;
            system = 3;
            break;
        case PD50_VIS:
            mode_name = "PD50"; mode_short = "pd50";
            width = PD50_WIDTH; height = PD50_HEIGHT; color_ms = PD50_COMPONENT_MS;
            system = 4;
            break;
        case PD90_VIS:
            mode_name = "PD90"; mode_short = "pd90";
            width = PD90_WIDTH; height = PD90_HEIGHT; color_ms = PD90_COMPONENT_MS;
            system = 4;
            break;
        case PD120_VIS:
            mode_name = "PD120"; mode_short = "pd120";
            width = PD120_WIDTH; height = PD120_HEIGHT; color_ms = PD120_COMPONENT_MS;
            system = 4;
            break;
        case PD160_VIS:
            mode_name = "PD160"; mode_short = "pd160";
            width = PD160_WIDTH; height = PD160_HEIGHT; color_ms = PD160_COMPONENT_MS;
            system = 4;
            break;
        case PD180_VIS:
            mode_name = "PD180"; mode_short = "pd180";
            width = PD180_WIDTH; height = PD180_HEIGHT; color_ms = PD180_COMPONENT_MS;
            system = 4;
            break;
        case PD240_VIS:
            mode_name = "PD240"; mode_short = "pd240";
            width = PD240_WIDTH; height = PD240_HEIGHT; color_ms = PD240_COMPONENT_MS;
            system = 4;
            break;
        default:
            fprintf(stderr, "Error: Unsupported mode ID %d.\n", vis.mode_id);
            free(samples);
            return 1;
    }

    if (!quiet) fprintf(stderr, "Decoding %s...\n", mode_name);
    unsigned char *image = (unsigned char *)malloc(width * height * 3);
    if (!image) {
        fprintf(stderr, "Error: Could not allocate image buffer.\n");
        free(samples);
        return 1;
    }

    int res = -1;
    if (system == 0) {
        res = decode_martin(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, width, height, color_ms, image);
    } else if (system == 1) {
        res = decode_scottie(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, width, height, color_ms, image);
    } else if (system == 2) {
        res = decode_robot_color(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, width, height, mode_short, image);
    } else if (system == 3) {
        double sync_ms = 0;
        if (strcmp(mode_short, "rb8") == 0) sync_ms = ROBOT_BW8_SYNC_MS;
        else if (strcmp(mode_short, "rb12") == 0) sync_ms = ROBOT_BW12_SYNC_MS;
        else if (strcmp(mode_short, "rb24") == 0) sync_ms = ROBOT_BW24_SYNC_MS;
        else if (strcmp(mode_short, "rb36") == 0) sync_ms = ROBOT_BW36_SYNC_MS;
        res = decode_robot_bw(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, width, height, color_ms, 0.0, sync_ms, image);
    } else if (system == 4) {
        res = decode_pd(&samples[vis.start_sample], num_samples - vis.start_sample, (float)sample_rate, width, height, color_ms, image);
    }

    if (res == 0) {
        if (!quiet) fprintf(stderr, "Writing decoded image to %s\n", output_file);
        write_ppm(output_file, width, height, image);
    } else {
        fprintf(stderr, "Error: Decoding failed.\n");
    }

    free(image);
    free(samples);
    return 0;
}
