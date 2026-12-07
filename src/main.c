#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "martin_modes.h"
#include "scottie_modes.h"
#include "robot_modes.h"
#include "robot_bw_modes.h"
#include "pd_modes.h"
#include "ppm.h"
#include "waveform.h"
#include "wav.h"
#include "vis.h"
#include "color.h"
#include "utils.h"

#define DEFAULT_SAMPLE_RATE 11025.0

typedef enum {
    SYSTEM_MARTIN,
    SYSTEM_SCOTTIE,
    SYSTEM_ROBOT,
    SYSTEM_ROBOT_BW,
    SYSTEM_PD
} SSTVSystem;

typedef struct {
    const char *name;
    SSTVSystem system;
    int width;
    int height;
    double color_ms;
    int vis_code;
    SubsamplingMode subsampling;
    double sync_ms;
    double porch_ms;
} SSTVMode;

SSTVMode all_modes[] = {
    {"m1",    SYSTEM_MARTIN,   MARTIN_M1_WIDTH,  MARTIN_M1_HEIGHT, MARTIN_M1_COLOR_MS,  MARTIN_M1_VIS, SUBSAMPLING_422, MARTIN_SYNC_MS, MARTIN_GAP_MS},
    {"m2",    SYSTEM_MARTIN,   MARTIN_M2_WIDTH,  MARTIN_M2_HEIGHT, MARTIN_M2_COLOR_MS,  MARTIN_M2_VIS, SUBSAMPLING_422, MARTIN_SYNC_MS, MARTIN_GAP_MS},
    {"m3",    SYSTEM_MARTIN,   MARTIN_M3_WIDTH,  MARTIN_M3_HEIGHT, MARTIN_M3_COLOR_MS,  MARTIN_M3_VIS, SUBSAMPLING_422, MARTIN_SYNC_MS, MARTIN_GAP_MS},
    {"m4",    SYSTEM_MARTIN,   MARTIN_M4_WIDTH,  MARTIN_M4_HEIGHT, MARTIN_M4_COLOR_MS,  MARTIN_M4_VIS, SUBSAMPLING_422, MARTIN_SYNC_MS, MARTIN_GAP_MS},
    {"s1",    SYSTEM_SCOTTIE,  SCOTTIE_S1_WIDTH, SCOTTIE_S1_HEIGHT, SCOTTIE_S1_COLOR_MS, SCOTTIE_S1_VIS, SUBSAMPLING_422, SCOTTIE_SYNC_MS, SCOTTIE_GAP_MS},
    {"s2",    SYSTEM_SCOTTIE,  SCOTTIE_S2_WIDTH, SCOTTIE_S2_HEIGHT, SCOTTIE_S2_COLOR_MS, SCOTTIE_S2_VIS, SUBSAMPLING_422, SCOTTIE_SYNC_MS, SCOTTIE_GAP_MS},
    {"s3",    SYSTEM_SCOTTIE,  SCOTTIE_S3_WIDTH, SCOTTIE_S3_HEIGHT, SCOTTIE_S3_COLOR_MS, SCOTTIE_S3_VIS, SUBSAMPLING_422, SCOTTIE_SYNC_MS, SCOTTIE_GAP_MS},
    {"s4",    SYSTEM_SCOTTIE,  SCOTTIE_S4_WIDTH, SCOTTIE_S4_HEIGHT, SCOTTIE_S4_COLOR_MS, SCOTTIE_S4_VIS, SUBSAMPLING_422, SCOTTIE_SYNC_MS, SCOTTIE_GAP_MS},
    {"r12",   SYSTEM_ROBOT,    ROBOT_12_WIDTH,   ROBOT_12_HEIGHT,  ROBOT_12_C_MS,       ROBOT_12_VIS, SUBSAMPLING_420, ROBOT_12_SYNC_MS, ROBOT_12_PORCH_MS},
    {"r24",   SYSTEM_ROBOT,    ROBOT_24_WIDTH,   ROBOT_24_HEIGHT,  ROBOT_24_C_MS,       ROBOT_24_VIS, SUBSAMPLING_422, ROBOT_24_SYNC_MS, ROBOT_24_PORCH_MS},
    {"r36",   SYSTEM_ROBOT,    ROBOT_36_WIDTH,   ROBOT_36_HEIGHT,  ROBOT_36_C_MS,       ROBOT_36_VIS, SUBSAMPLING_420, 10.5, 4.5},
    {"r72",   SYSTEM_ROBOT,    ROBOT_72_WIDTH,   ROBOT_72_HEIGHT,  ROBOT_72_C_MS,       ROBOT_72_VIS, SUBSAMPLING_422, 12.0, 3.0},
    {"rb8",   SYSTEM_ROBOT_BW, ROBOT_BW8_WIDTH,  ROBOT_BW8_HEIGHT, ROBOT_BW8_Y_MS,      ROBOT_BW8_VIS, SUBSAMPLING_422, ROBOT_BW8_SYNC_MS, ROBOT_BW8_PORCH_MS},
    {"rb12",  SYSTEM_ROBOT_BW, ROBOT_BW12_WIDTH, ROBOT_BW12_HEIGHT, ROBOT_BW12_Y_MS,     ROBOT_BW12_VIS, SUBSAMPLING_422, ROBOT_BW12_SYNC_MS, ROBOT_BW12_PORCH_MS},
    {"rb24",  SYSTEM_ROBOT_BW, ROBOT_BW24_WIDTH, ROBOT_BW24_HEIGHT, ROBOT_BW24_Y_MS,     ROBOT_BW24_VIS, SUBSAMPLING_422, ROBOT_BW24_SYNC_MS, ROBOT_BW24_PORCH_MS},
    {"rb36",  SYSTEM_ROBOT_BW, ROBOT_BW36_WIDTH, ROBOT_BW36_HEIGHT, ROBOT_BW36_Y_MS,     ROBOT_BW36_VIS, SUBSAMPLING_422, ROBOT_BW36_SYNC_MS, ROBOT_BW36_PORCH_MS},
    {"pd50",  SYSTEM_PD,       PD50_WIDTH,       PD50_HEIGHT,      PD50_COMPONENT_MS,   PD50_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS},
    {"pd90",  SYSTEM_PD,       PD90_WIDTH,       PD90_HEIGHT,      PD90_COMPONENT_MS,   PD90_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS},
    {"pd120", SYSTEM_PD,       PD120_WIDTH,      PD120_HEIGHT,     PD120_COMPONENT_MS,  PD120_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS},
    {"pd160", SYSTEM_PD,       PD160_WIDTH,      PD160_HEIGHT,     PD160_COMPONENT_MS,  PD160_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS},
    {"pd180", SYSTEM_PD,       PD180_WIDTH,      PD180_HEIGHT,     PD180_COMPONENT_MS,  PD180_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS},
    {"pd240", SYSTEM_PD,       PD240_WIDTH,      PD240_HEIGHT,     PD240_COMPONENT_MS,  PD240_VIS, SUBSAMPLING_420, PD_SYNC_MS, PD_GAP_MS}
};

#define NUM_MODES (sizeof(all_modes) / sizeof(SSTVMode))

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [--mode name] [-s samplerate] [-q/--quiet] input.ppm output.wav\n", progname);
    fprintf(stderr, "Supported modes:");
    for (size_t i = 0; i < NUM_MODES; i++) fprintf(stderr, " %s", all_modes[i].name);
    fprintf(stderr, "\n");
    fprintf(stderr, "Supported sample rates: 8000, 11025, 16000, 22050, 32000, 44100, 48000\n");
    fprintf(stderr, "Default sample rate: %d Hz\n", (int)DEFAULT_SAMPLE_RATE);
}

void encode_tone(float *buffer, double *current_time_ms, double duration_ms, float freq, float sample_rate, float *phase) {
    int start_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
    *current_time_ms += duration_ms;
    int end_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
    generate_sine(&buffer[start_sample], end_sample - start_sample, freq, sample_rate, phase);
}

void encode_component(float *buffer, double *current_time_ms, double duration_ms, int width, unsigned char *data, float sample_rate, float *phase) {
    double pixel_duration_ms = duration_ms / width;
    for (int x = 0; x < width; x++) {
        int start_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
        *current_time_ms += pixel_duration_ms;
        int end_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
        
        float val = data[x] / 255.0f;
        float freq = 1500.0f + val * 800.0f;
        generate_sine(&buffer[start_sample], end_sample - start_sample, freq, sample_rate, phase);
    }
}

int main(int argc, char **argv) {
    const char *input_file = NULL;
    const char *output_file = NULL;
    SSTVMode *mode = &all_modes[0]; // Default to M1
    double sample_rate = DEFAULT_SAMPLE_RATE;
    bool quiet = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--mode") == 0) {
            if (i + 1 < argc) {
                const char *mode_name = argv[++i];
                int found = 0;
                for (size_t j = 0; j < NUM_MODES; j++) {
                    if (strcmp(mode_name, all_modes[j].name) == 0) {
                        mode = &all_modes[j];
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    fprintf(stderr, "Error: Unknown mode %s\n", mode_name);
                    return 1;
                }
            } else {
                fprintf(stderr, "Error: --mode requires an argument\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-s") == 0) {
            if (i + 1 < argc) {
                int rate = atoi(argv[++i]);
                if (is_standard_rate(rate)) {
                    sample_rate = (double)rate;
                } else {
                    fprintf(stderr, "Error: Invalid or non-standard sample rate %d\n", rate);
                    return 1;
                }
            } else {
                fprintf(stderr, "Error: -s requires an argument\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else if (input_file == NULL) {
            input_file = argv[i];
        } else if (output_file == NULL) {
            output_file = argv[i];
        }
    }

    if (!input_file || !output_file) {
        print_usage(argv[0]);
        return 1;
    }

    int img_width, img_height;
    unsigned char *image_data = NULL;
    if (read_ppm(input_file, &img_width, &img_height, &image_data) != 0) {
        fprintf(stderr, "Error: Could not read PPM file %s\n", input_file);
        return 1;
    }

    if (img_width != mode->width || img_height != mode->height) {
        fprintf(stderr, "Error: Input image must be %dx%d for mode %s\n", mode->width, mode->height, mode->name);
        free(image_data);
        return 1;
    }

    // Convert whole image to YCrCb
    YCrCb *ycrcb_data = (YCrCb *)malloc(img_width * img_height * sizeof(YCrCb));
    for (int i = 0; i < img_width * img_height; i++) {
        ycrcb_data[i] = rgb_to_ycrcb(image_data[i*3], image_data[i*3+1], image_data[i*3+2]);
    }

    // Calculate total duration for buffer allocation
    double line_ms = 0.0;
    int num_transmitted_lines = mode->height;
    if (mode->system == SYSTEM_MARTIN) {
        line_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * mode->color_ms);
    } else if (mode->system == SYSTEM_SCOTTIE) {
        line_ms = SCOTTIE_SYNC_MS + (3 * SCOTTIE_GAP_MS) + (3 * mode->color_ms);
    } else if (mode->system == SYSTEM_ROBOT) {
        if (strcmp(mode->name, "r12") == 0) line_ms = ROBOT_12_SYNC_MS + ROBOT_12_PORCH_MS + ROBOT_12_Y_MS + ROBOT_12_C_MS;
        else if (strcmp(mode->name, "r24") == 0) line_ms = ROBOT_24_SYNC_MS + ROBOT_24_PORCH_MS + ROBOT_24_Y_MS + ROBOT_24_SEP_MS + 2*ROBOT_24_C_MS;
        else if (strcmp(mode->name, "r36") == 0) line_ms = ROBOT_36_SYNC_MS + ROBOT_36_PORCH_MS + ROBOT_36_Y_MS + ROBOT_36_SEP_MS + ROBOT_36_SEP_PORCH_MS + ROBOT_36_C_MS;
        else if (strcmp(mode->name, "r72") == 0) line_ms = ROBOT_72_SYNC_MS + ROBOT_72_PORCH_MS + ROBOT_72_Y_MS + 2*(ROBOT_72_SEP_MS + ROBOT_72_SEP_PORCH_MS + ROBOT_72_C_MS);
        else line_ms = 300.0;
    } else if (mode->system == SYSTEM_ROBOT_BW) {
        line_ms = mode->sync_ms + mode->porch_ms + mode->color_ms;
    } else if (mode->system == SYSTEM_PD) {
        line_ms = mode->sync_ms + mode->porch_ms + (4 * mode->color_ms);
        num_transmitted_lines = mode->height / 2;
    }
    
    double vis_duration_ms = 910.0;
    double total_duration_ms = vis_duration_ms + (line_ms * num_transmitted_lines);
    int total_samples = (int)ceil(total_duration_ms * sample_rate / 1000.0) + 10000;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    if (!audio_buffer) {
        fprintf(stderr, "Error: Could not allocate audio buffer\n");
        free(image_data);
        free(ycrcb_data);
        return 1;
    }

    float phase = 0.0f;
    double current_time_ms = 0.0;

    if (!quiet) fprintf(stderr, "Generating VIS header (Mode %d - %s) at %.0f Hz...\n", mode->vis_code, mode->name, sample_rate);
    generate_vis_header(audio_buffer, mode->vis_code, (float)sample_rate, &phase);
    current_time_ms = 910.0;

    if (!quiet) fprintf(stderr, "Encoding %s SSTV signal...\n", mode->name);

    unsigned char *y_buf = (unsigned char *)malloc(mode->width);
    unsigned char *c_buf = (unsigned char *)malloc(mode->width);

    for (int y = 0; y < mode->height; y++) {
        if (mode->system == SYSTEM_MARTIN) {
            encode_tone(audio_buffer, &current_time_ms, MARTIN_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+1];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // G
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+2];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // B
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+0];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // R
            encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
        } else if (mode->system == SYSTEM_SCOTTIE) {
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+1];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // G
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+2];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // B
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
            encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = image_data[(y*mode->width+x)*3+0];
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // R
        } else if (mode->system == SYSTEM_ROBOT) {
            if (strcmp(mode->name, "r12") == 0) {
                encode_tone(audio_buffer, &current_time_ms, ROBOT_12_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_12_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, ROBOT_12_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                if (y % 2 == 0) {
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr + ycrcb_data[(y+1)*mode->width+2*x].cr + ycrcb_data[(y+1)*mode->width+2*x+1].cr) / 4;
                    encode_component(audio_buffer, &current_time_ms, ROBOT_12_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                } else {
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb + ycrcb_data[(y-1)*mode->width+2*x].cb + ycrcb_data[(y-1)*mode->width+2*x+1].cb) / 4;
                    encode_component(audio_buffer, &current_time_ms, ROBOT_12_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                }
            } else if (strcmp(mode->name, "r36") == 0) {
                encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_36_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, ROBOT_36_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                if (y % 2 == 0) {
                    encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                    encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr + ycrcb_data[(y+1)*mode->width+2*x].cr + ycrcb_data[(y+1)*mode->width+2*x+1].cr) / 4;
                    encode_component(audio_buffer, &current_time_ms, ROBOT_36_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                } else {
                    encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_MS, 2300.0f, (float)sample_rate, &phase);
                    encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb + ycrcb_data[(y-1)*mode->width+2*x].cb + ycrcb_data[(y-1)*mode->width+2*x+1].cb) / 4;
                    encode_component(audio_buffer, &current_time_ms, ROBOT_36_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                }
            } else if (strcmp(mode->name, "r24") == 0) {
                encode_tone(audio_buffer, &current_time_ms, ROBOT_24_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_24_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, ROBOT_24_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_24_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr) / 2;
                encode_component(audio_buffer, &current_time_ms, ROBOT_24_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb) / 2;
                encode_component(audio_buffer, &current_time_ms, ROBOT_24_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
            } else if (strcmp(mode->name, "r72") == 0) {
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, ROBOT_72_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr) / 2;
                encode_component(audio_buffer, &current_time_ms, ROBOT_72_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_MS, 2300.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb) / 2;
                encode_component(audio_buffer, &current_time_ms, ROBOT_72_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
            }
        } else if (mode->system == SYSTEM_ROBOT_BW) {
            encode_tone(audio_buffer, &current_time_ms, mode->sync_ms, 1200.0f, (float)sample_rate, &phase);
            if (mode->porch_ms > 0) encode_tone(audio_buffer, &current_time_ms, mode->porch_ms, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
            encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
        } else if (mode->system == SYSTEM_PD) {
            if (y % 2 == 0) {
                encode_tone(audio_buffer, &current_time_ms, mode->sync_ms, 1200.0f, (float)sample_rate, &phase);
                encode_tone(audio_buffer, &current_time_ms, mode->porch_ms, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) c_buf[x] = (ycrcb_data[y*mode->width+x].cr + ycrcb_data[(y+1)*mode->width+x].cr) / 2;
                encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) c_buf[x] = (ycrcb_data[y*mode->width+x].cb + ycrcb_data[(y+1)*mode->width+x].cb) / 2;
                encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[(y+1)*mode->width+x].y;
                encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
            }
        }
    }

    int actual_total_samples = (int)round(current_time_ms * sample_rate / 1000.0);
    if (write_wav(output_file, audio_buffer, actual_total_samples, (int)sample_rate) != 0) {
        fprintf(stderr, "Error: Could not write WAV file %s\n", output_file);
        free(audio_buffer);
        free(image_data);
        free(ycrcb_data);
        free(y_buf);
        free(c_buf);
        return 1;
    }

    if (!quiet) fprintf(stderr, "Successfully encoded %s to %s\n", input_file, output_file);

    free(audio_buffer);
    free(image_data);
    free(ycrcb_data);
    free(y_buf);
    free(c_buf);
    return 0;
}
