#include <emscripten.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "sstv_decode.h"
#include "martin_modes.h"
#include "scottie_modes.h"
#include "robot_modes.h"
#include "robot_bw_modes.h"
#include "pd_modes.h"
#include "waveform.h"
#include "vis.h"
#include "color.h"
#include "utils.h"

// Note: We need to define the SSTVMode and all_modes from main.c
// but in a more accessible way for the WASM bridge.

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

static SSTVMode wasm_modes[] = {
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
    {"r36",   SYSTEM_ROBOT,    ROBOT_36_WIDTH,   ROBOT_36_HEIGHT,  ROBOT_36_C_MS,       ROBOT_36_VIS, SUBSAMPLING_420, ROBOT_36_SYNC_MS, ROBOT_36_PORCH_MS},
    {"r72",   SYSTEM_ROBOT,    ROBOT_72_WIDTH,   ROBOT_72_HEIGHT,  ROBOT_72_C_MS,       ROBOT_72_VIS, SUBSAMPLING_422, ROBOT_72_SYNC_MS, ROBOT_72_PORCH_MS},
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

#define NUM_WASM_MODES (sizeof(wasm_modes) / sizeof(SSTVMode))

// Helper for encoding (copied/adapted from main.c)
static void bridge_encode_tone(float *buffer, double *current_time_ms, double duration_ms, float freq, float sample_rate, float *phase) {
    int start_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
    *current_time_ms += duration_ms;
    int end_sample = (int)round(*current_time_ms * sample_rate / 1000.0);
    generate_sine(&buffer[start_sample], end_sample - start_sample, freq, sample_rate, phase);
}

static void bridge_encode_component(float *buffer, double *current_time_ms, double duration_ms, int width, unsigned char *data, float sample_rate, float *phase) {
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

EMSCRIPTEN_KEEPALIVE
uint8_t* wasm_encode(uint8_t* rgb_data, const char* mode_name, int sample_rate, int* out_size) {
    SSTVMode *mode = NULL;
    for (size_t i = 0; i < NUM_WASM_MODES; i++) {
        if (strcmp(mode_name, wasm_modes[i].name) == 0) {
            mode = &wasm_modes[i];
            break;
        }
    }
    if (!mode) return NULL;

    // Logic from main.c
    double line_ms = 0.0;
    int num_transmitted_lines = mode->height;
    if (mode->system == SYSTEM_MARTIN) {
        line_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * mode->color_ms);
    } else if (mode->system == SYSTEM_SCOTTIE) {
        line_ms = SCOTTIE_SYNC_MS + (3 * SCOTTIE_GAP_MS) + (3 * mode->color_ms);
    } else if (mode->system == SYSTEM_ROBOT) {
        if (mode->vis_code == 0) line_ms = ROBOT_12_SYNC_MS + ROBOT_12_PORCH_MS + ROBOT_12_Y_MS + ROBOT_12_C_MS;
        else if (mode->vis_code == 4) line_ms = ROBOT_24_SYNC_MS + ROBOT_24_PORCH_MS + ROBOT_24_Y_MS + ROBOT_24_SEP_MS + 2*ROBOT_24_C_MS;
        else if (mode->vis_code == 8) line_ms = ROBOT_36_SYNC_MS + ROBOT_36_PORCH_MS + ROBOT_36_Y_MS + ROBOT_36_SEP_MS + ROBOT_36_SEP_PORCH_MS + ROBOT_36_C_MS;
        else if (mode->vis_code == 12) line_ms = ROBOT_72_SYNC_MS + ROBOT_72_PORCH_MS + ROBOT_72_Y_MS + 2*(ROBOT_72_SEP_MS + ROBOT_72_SEP_PORCH_MS + ROBOT_72_C_MS);
    } else if (mode->system == SYSTEM_ROBOT_BW) {
        line_ms = mode->sync_ms + mode->porch_ms + mode->color_ms;
    } else if (mode->system == SYSTEM_PD) {
        line_ms = mode->sync_ms + mode->porch_ms + (4 * mode->color_ms);
        num_transmitted_lines = mode->height / 2;
    }

    double vis_duration_ms = 910.0;
    double total_duration_ms = vis_duration_ms + (line_ms * num_transmitted_lines);
    int total_samples = (int)ceil(total_duration_ms * (double)sample_rate / 1000.0) + 10000;

    float *audio_buffer = (float *)calloc(total_samples, sizeof(float));
    float phase = 0.0f;
    double current_time_ms = 0.0;

    generate_vis_header(audio_buffer, mode->vis_code, (float)sample_rate, &phase);
    current_time_ms = 910.0;

    unsigned char *y_buf = (unsigned char *)malloc(mode->width);
    unsigned char *c_buf = (unsigned char *)malloc(mode->width);
    
    YCrCb *ycrcb_data = NULL;
    if (mode->system == SYSTEM_ROBOT || mode->system == SYSTEM_ROBOT_BW || mode->system == SYSTEM_PD) {
        ycrcb_data = (YCrCb *)malloc(mode->width * mode->height * sizeof(YCrCb));
        for (int i = 0; i < mode->width * mode->height; i++) {
            ycrcb_data[i] = rgb_to_ycrcb(rgb_data[i*3], rgb_data[i*3+1], rgb_data[i*3+2]);
        }
    }

    for (int y = 0; y < mode->height; y++) {
        if (mode->system == SYSTEM_MARTIN) {
            bridge_encode_tone(audio_buffer, &current_time_ms, MARTIN_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
            bridge_encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+1];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // G
            bridge_encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+2];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // B
            bridge_encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+0];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // R
            bridge_encode_tone(audio_buffer, &current_time_ms, MARTIN_GAP_MS, 1500.0f, (float)sample_rate, &phase);
        } else if (mode->system == SYSTEM_SCOTTIE) {
            bridge_encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+1];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // G
            bridge_encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+2];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // B
            bridge_encode_tone(audio_buffer, &current_time_ms, SCOTTIE_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
            bridge_encode_tone(audio_buffer, &current_time_ms, SCOTTIE_GAP_MS, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = rgb_data[(y*mode->width+x)*3+0];
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase); // R
        } else if (mode->system == SYSTEM_ROBOT) {
            if (strcmp(mode->name, "r12") == 0) {
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_12_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_12_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_12_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                if (y % 2 == 0) {
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr + ycrcb_data[(y+1)*mode->width+2*x].cr + ycrcb_data[(y+1)*mode->width+2*x+1].cr) / 4;
                    bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_12_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                } else {
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb + ycrcb_data[(y-1)*mode->width+2*x].cb + ycrcb_data[(y-1)*mode->width+2*x+1].cb) / 4;
                    bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_12_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                }
            } else if (strcmp(mode->name, "r36") == 0) {
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_36_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                if (y % 2 == 0) {
                    bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                    bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr + ycrcb_data[(y+1)*mode->width+2*x].cr + ycrcb_data[(y+1)*mode->width+2*x+1].cr) / 4;
                    bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_36_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                } else {
                    bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_MS, 2300.0f, (float)sample_rate, &phase);
                    bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_36_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                    for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb + ycrcb_data[(y-1)*mode->width+2*x].cb + ycrcb_data[(y-1)*mode->width+2*x+1].cb) / 4;
                    bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_36_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                }
            } else if (strcmp(mode->name, "r24") == 0) {
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_24_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_24_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_24_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_24_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_24_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_24_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
            } else if (strcmp(mode->name, "r72") == 0) {
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SYNC_MS, 1200.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_PORCH_MS, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_72_Y_MS, mode->width, y_buf, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_MS, 1500.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cr + ycrcb_data[y*mode->width+2*x+1].cr) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_72_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_MS, 2300.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, ROBOT_72_SEP_PORCH_MS, 1900.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width/2; x++) c_buf[x] = (ycrcb_data[y*mode->width+2*x].cb + ycrcb_data[y*mode->width+2*x+1].cb) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, ROBOT_72_C_MS, mode->width/2, c_buf, (float)sample_rate, &phase);
            }
        } else if (mode->system == SYSTEM_ROBOT_BW) {
            bridge_encode_tone(audio_buffer, &current_time_ms, mode->sync_ms, 1200.0f, (float)sample_rate, &phase);
            if (mode->porch_ms > 0) bridge_encode_tone(audio_buffer, &current_time_ms, mode->porch_ms, 1500.0f, (float)sample_rate, &phase);
            for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
            bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
        } else if (mode->system == SYSTEM_PD) {
            if (y % 2 == 0) {
                bridge_encode_tone(audio_buffer, &current_time_ms, mode->sync_ms, 1200.0f, (float)sample_rate, &phase);
                bridge_encode_tone(audio_buffer, &current_time_ms, mode->porch_ms, 1500.0f, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[y*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) c_buf[x] = (ycrcb_data[y*mode->width+x].cr + ycrcb_data[(y+1)*mode->width+x].cr) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) c_buf[x] = (ycrcb_data[y*mode->width+x].cb + ycrcb_data[(y+1)*mode->width+x].cb) / 2;
                bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, c_buf, (float)sample_rate, &phase);
                for(int x=0; x<mode->width; x++) y_buf[x] = ycrcb_data[(y+1)*mode->width+x].y;
                bridge_encode_component(audio_buffer, &current_time_ms, mode->color_ms, mode->width, y_buf, (float)sample_rate, &phase);
            }
        }
    }

    int actual_total_samples = (int)round(current_time_ms * (double)sample_rate / 1000.0);
    
    // Convert to 16-bit PCM for WAV format (Logic from wav.c)
    int wav_data_size = actual_total_samples * 2;
    uint8_t *wav_pcm = (uint8_t *)malloc(wav_data_size);
    int16_t *pcm_ptr = (int16_t *)wav_pcm;
    for (int i = 0; i < actual_total_samples; i++) {
        float s = audio_buffer[i];
        if (s > 1.0f) s = 1.0f;
        if (s < -1.0f) s = -1.0f;
        pcm_ptr[i] = (int16_t)(s * 32767.0f);
    }

    free(audio_buffer);
    free(y_buf);
    free(c_buf);
    if (ycrcb_data) free(ycrcb_data);

    *out_size = wav_data_size;
    return wav_pcm;
}

EMSCRIPTEN_KEEPALIVE
uint8_t* wasm_decode(uint8_t* pcm_data, int pcm_size, int* out_width, int* out_height, int* out_vis) {
    int num_samples = pcm_size / 2;
    float *samples = (float *)malloc(num_samples * sizeof(float));
    int16_t *pcm_ptr = (int16_t *)pcm_data;
    for (int i = 0; i < num_samples; i++) {
        samples[i] = pcm_ptr[i] / 32767.0f;
    }

    // Fixed for now, but should ideally be passed in or detected
    float sample_rate = 11025.0f; 

    VISResult vis = find_vis_header(samples, num_samples, sample_rate);
    if (!vis.found) {
        free(samples);
        return NULL;
    }

    *out_vis = vis.mode_id;
    int width = 0, height = 0;
    double color_ms = 0;
    int system = -1;

    switch (vis.mode_id) {
        case MARTIN_M1_VIS: width = MARTIN_M1_WIDTH; height = MARTIN_M1_HEIGHT; color_ms = MARTIN_M1_COLOR_MS; system = 0; break;
        case MARTIN_M2_VIS: width = MARTIN_M2_WIDTH; height = MARTIN_M2_HEIGHT; color_ms = MARTIN_M2_COLOR_MS; system = 0; break;
        case MARTIN_M3_VIS: width = MARTIN_M3_WIDTH; height = MARTIN_M3_HEIGHT; color_ms = MARTIN_M3_COLOR_MS; system = 0; break;
        case MARTIN_M4_VIS: width = MARTIN_M4_WIDTH; height = MARTIN_M4_HEIGHT; color_ms = MARTIN_M4_COLOR_MS; system = 0; break;
        case SCOTTIE_S1_VIS: width = SCOTTIE_S1_WIDTH; height = SCOTTIE_S1_HEIGHT; color_ms = SCOTTIE_S1_COLOR_MS; system = 1; break;
        case SCOTTIE_S2_VIS: width = SCOTTIE_S2_WIDTH; height = SCOTTIE_S2_HEIGHT; color_ms = SCOTTIE_S2_COLOR_MS; system = 1; break;
        case SCOTTIE_S3_VIS: width = SCOTTIE_S3_WIDTH; height = SCOTTIE_S3_HEIGHT; color_ms = SCOTTIE_S3_COLOR_MS; system = 1; break;
        case SCOTTIE_S4_VIS: width = SCOTTIE_S4_WIDTH; height = SCOTTIE_S4_HEIGHT; color_ms = SCOTTIE_S4_COLOR_MS; system = 1; break;
        case ROBOT_12_VIS: width = ROBOT_12_WIDTH; height = ROBOT_12_HEIGHT; system = 2; break;
        case ROBOT_24_VIS: width = ROBOT_24_WIDTH; height = ROBOT_24_HEIGHT; system = 2; break;
        case 8: width = ROBOT_36_WIDTH; height = ROBOT_36_HEIGHT; system = 2; break;
        case 12: width = ROBOT_72_WIDTH; height = ROBOT_72_HEIGHT; system = 2; break;
        case ROBOT_BW8_VIS: width = ROBOT_BW8_WIDTH; height = ROBOT_BW8_HEIGHT; color_ms = ROBOT_BW8_Y_MS; system = 3; break;
        case ROBOT_BW12_VIS: width = ROBOT_BW12_WIDTH; height = ROBOT_BW12_HEIGHT; color_ms = ROBOT_BW12_Y_MS; system = 3; break;
        case ROBOT_BW24_VIS: width = ROBOT_BW24_WIDTH; height = ROBOT_BW24_HEIGHT; color_ms = ROBOT_BW24_Y_MS; system = 3; break;
        case ROBOT_BW36_VIS: width = ROBOT_BW36_WIDTH; height = ROBOT_BW36_HEIGHT; color_ms = ROBOT_BW36_Y_MS; system = 3; break;
        case PD50_VIS: width = PD50_WIDTH; height = PD50_HEIGHT; color_ms = PD50_COMPONENT_MS; system = 4; break;
        case PD90_VIS: width = PD90_WIDTH; height = PD90_HEIGHT; color_ms = PD90_COMPONENT_MS; system = 4; break;
        case PD120_VIS: width = PD120_WIDTH; height = PD120_HEIGHT; color_ms = PD120_COMPONENT_MS; system = 4; break;
        case PD160_VIS: width = PD160_WIDTH; height = PD160_HEIGHT; color_ms = PD160_COMPONENT_MS; system = 4; break;
        case PD180_VIS: width = PD180_WIDTH; height = PD180_HEIGHT; color_ms = PD180_COMPONENT_MS; system = 4; break;
        case PD240_VIS: width = PD240_WIDTH; height = PD240_HEIGHT; color_ms = PD240_COMPONENT_MS; system = 4; break;
    }

    if (system == -1) {
        free(samples);
        return NULL;
    }

    uint8_t *rgb_image = (uint8_t *)malloc(width * height * 3);
    int res = -1;
    float *sstv_samples = &samples[vis.start_sample];
    int sstv_num_samples = num_samples - vis.start_sample;

    if (system == 0) res = decode_martin(sstv_samples, sstv_num_samples, sample_rate, width, height, color_ms, rgb_image);
    else if (system == 1) res = decode_scottie(sstv_samples, sstv_num_samples, sample_rate, width, height, color_ms, rgb_image);
    else if (system == 2) {
        const char* mshort = "r36"; // Default
        if (vis.mode_id == 0) mshort = "r12";
        else if (vis.mode_id == 4) mshort = "r24";
        else if (vis.mode_id == 12) mshort = "r72";
        res = decode_robot_color(sstv_samples, sstv_num_samples, sample_rate, width, height, mshort, rgb_image);
    }
    else if (system == 3) {
        double sms = 12.0;
        if (vis.mode_id == 2) sms = ROBOT_BW8_SYNC_MS;
        else if (vis.mode_id == 6) sms = ROBOT_BW12_SYNC_MS;
        else if (vis.mode_id == 10) sms = ROBOT_BW24_SYNC_MS;
        else if (vis.mode_id == 14) sms = ROBOT_BW36_SYNC_MS;
        res = decode_robot_bw(sstv_samples, sstv_num_samples, sample_rate, width, height, color_ms, 0.0, sms, rgb_image);
    }
    else if (system == 4) res = decode_pd(sstv_samples, sstv_num_samples, sample_rate, width, height, color_ms, rgb_image);

    free(samples);
    if (res != 0) {
        free(rgb_image);
        return NULL;
    }

    *out_width = width;
    *out_height = height;
    return rgb_image;
}

EMSCRIPTEN_KEEPALIVE
void wasm_free(void* ptr) {
    free(ptr);
}
