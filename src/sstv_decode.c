#include "sstv_decode.h"
#include "dsp.h"
#include "martin_modes.h"
#include "scottie_modes.h"
#include "robot_modes.h"
#include "robot_bw_modes.h"
#include "pd_modes.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

VISResult find_vis_header(float *samples, int num_samples, float sample_rate) {
    VISResult result = {false, -1, 0};
    
    int window_size = (int)(0.030f * sample_rate); // 30ms window
    int step_size = (int)(0.010f * sample_rate);   // 10ms steps

    for (int i = 0; i < num_samples - (int)(1.5f * sample_rate); i += step_size) {
        float f = estimate_frequency(&samples[i], window_size, sample_rate);
        
        if (fabs(f - 1900.0f) < 50.0f) {
            for (int j = i + (int)(0.1f * sample_rate); j < i + (int)(1.0f * sample_rate) && j < num_samples - window_size; j += step_size) {
                float fj = estimate_frequency(&samples[j], window_size, sample_rate);
                if (fabs(fj - 1200.0f) < 50.0f) {
                    int mode_id = 0;
                    bool possible = true;
                    for (int bit = 0; bit < 7; bit++) {
                        int bit_sample = j + (bit + 1) * (int)(0.030f * sample_rate);
                        if (bit_sample + window_size >= num_samples) { possible = false; break; }
                        
                        float f_bit = estimate_frequency(&samples[bit_sample], window_size, sample_rate);
                        if (fabs(f_bit - 1100.0f) < 50.0f) {
                            mode_id |= (1 << bit);
                        } else if (fabs(f_bit - 1300.0f) > 50.0f) {
                            possible = false;
                            break;
                        }
                    }
                    
                    if (possible) {
                        result.found = true;
                        result.mode_id = mode_id;
                        result.start_sample = j + 10 * (int)(0.030f * sample_rate); // After stop bit
                        return result;
                    }
                }
            }
        }
    }

    return result;
}

void decode_component(float *samples, int num_samples, float sample_rate, double start_ms, double duration_ms, int width, unsigned char *out, int step) {
    double pixel_duration_ms = duration_ms / width;
    int window_size = (int)(0.0015f * sample_rate); // 1.5ms window for sharpness
    if (window_size < 1) window_size = 1;

    for (int x = 0; x < width; x++) {
        double pixel_start_ms = start_ms + x * pixel_duration_ms;
        int start_sample = (int)round(pixel_start_ms * sample_rate / 1000.0);
        
        if (start_sample < 0) start_sample = 0;
        if (start_sample + window_size >= num_samples) break;
        
        float f = estimate_frequency(&samples[start_sample], window_size, sample_rate);
        float val = (f - 1500.0f) / 800.0f;
        if (val < 0) val = 0;
        if (val > 1.0f) val = 1.0f;
        out[x * step] = (unsigned char)(val * 255.0f);
    }
}

int decode_martin(float *samples, int num_samples, float sample_rate, int width, int height, double color_ms, unsigned char *out_image) {
    double first_gap_start_ms = -1;

    int search_limit = (int)(0.050f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.005f * sample_rate); i++) {
        float f1 = estimate_frequency(&samples[i], (int)(0.002f * sample_rate), sample_rate);
        float f2 = estimate_frequency(&samples[i + (int)(0.002f * sample_rate)], (int)(0.002f * sample_rate), sample_rate);
        
        if (f1 < 1350.0f && f2 > 1350.0f) {
            for (int j = i; j < i + (int)(0.002f * sample_rate); j++) {
                float fj = estimate_frequency(&samples[j], (int)(0.001f * sample_rate), sample_rate);
                if (fj > 1350.0f) {
                    first_gap_start_ms = (j * 1000.0) / sample_rate;
                    break;
                }
            }
            if (first_gap_start_ms >= 0) break;
        }
    }

    if (first_gap_start_ms < 0) return 1;

    double line_duration_ms = MARTIN_SYNC_MS + (4 * MARTIN_GAP_MS) + (3 * color_ms);

    for (int y = 0; y < height; y++) {
        double line_sync_end_ms = first_gap_start_ms + y * line_duration_ms;
        double t = line_sync_end_ms;
        
        t += MARTIN_GAP_MS;
        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 1], 3);
        t += color_ms + MARTIN_GAP_MS;

        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 2], 3);
        t += color_ms + MARTIN_GAP_MS;

        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 0], 3);
    }

    return 0;
}

int decode_scottie(float *samples, int num_samples, float sample_rate, int width, int height, double color_ms, unsigned char *out_image) {
    double first_line_start_ms = -1;

    int search_limit = (int)(0.050f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.005f * sample_rate); i++) {
        float f = estimate_frequency(&samples[i], (int)(0.002f * sample_rate), sample_rate);
        if (fabs(f - 1500.0f) < 50.0f) {
            first_line_start_ms = (i * 1000.0) / sample_rate;
            break;
        }
    }

    if (first_line_start_ms < 0) return 1;

    double line_duration_ms = SCOTTIE_SYNC_MS + (3 * SCOTTIE_GAP_MS) + (3 * color_ms);

    for (int y = 0; y < height; y++) {
        double t = first_line_start_ms + y * line_duration_ms;
        
        t += SCOTTIE_GAP_MS;
        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 1], 3); // G
        t += color_ms + SCOTTIE_GAP_MS;

        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 2], 3); // B
        t += color_ms + SCOTTIE_SYNC_MS + SCOTTIE_GAP_MS;

        decode_component(samples, num_samples, sample_rate, t, color_ms, width, &out_image[(y * width) * 3 + 0], 3); // R
    }

    return 0;
}

int decode_robot_color(float *samples, int num_samples, float sample_rate, int width, int height, const char *mode_name, unsigned char *out_image) {
    double first_line_start_ms = -1;

    int search_limit = (int)(0.050f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.010f * sample_rate); i++) {
        float f1 = estimate_frequency(&samples[i], (int)(0.002f * sample_rate), sample_rate);
        float f2 = estimate_frequency(&samples[i + (int)(0.005f * sample_rate)], (int)(0.002f * sample_rate), sample_rate);
        if (f1 < 1350.0f && f2 > 1350.0f) {
            first_line_start_ms = ((i + (int)(0.005f * sample_rate)) * 1000.0) / sample_rate; // End of sync
            break;
        }
    }

    if (first_line_start_ms < 0) return 1;

    double sync_ms, porch_ms, y_ms, c_ms, sep_ms, sep_porch_ms = 0;
    bool is_r36 = false, is_r72 = false, is_r12 = false, is_r24 = false;

    if (strcmp(mode_name, "r12") == 0) {
        sync_ms = ROBOT_12_SYNC_MS; porch_ms = ROBOT_12_PORCH_MS; y_ms = ROBOT_12_Y_MS; c_ms = ROBOT_12_C_MS; is_r12 = true;
    } else if (strcmp(mode_name, "r24") == 0) {
        sync_ms = ROBOT_24_SYNC_MS; porch_ms = ROBOT_24_PORCH_MS; y_ms = ROBOT_24_Y_MS; c_ms = ROBOT_24_C_MS; sep_ms = ROBOT_24_SEP_MS; is_r24 = true;
    } else if (strcmp(mode_name, "r36") == 0) {
        sync_ms = ROBOT_36_SYNC_MS; porch_ms = ROBOT_36_PORCH_MS; y_ms = ROBOT_36_Y_MS; c_ms = ROBOT_36_C_MS; sep_ms = ROBOT_36_SEP_MS; sep_porch_ms = ROBOT_36_SEP_PORCH_MS; is_r36 = true;
    } else if (strcmp(mode_name, "r72") == 0) {
        sync_ms = ROBOT_72_SYNC_MS; porch_ms = ROBOT_72_PORCH_MS; y_ms = ROBOT_72_Y_MS; c_ms = ROBOT_72_C_MS; sep_ms = ROBOT_72_SEP_MS; sep_porch_ms = ROBOT_72_SEP_PORCH_MS; is_r72 = true;
    } else return 1;

    double line_duration_ms;
    if (is_r12) line_duration_ms = sync_ms + porch_ms + y_ms + c_ms;
    else if (is_r24) line_duration_ms = sync_ms + porch_ms + y_ms + sep_ms + 2*c_ms;
    else if (is_r36) line_duration_ms = sync_ms + porch_ms + y_ms + sep_ms + sep_porch_ms + c_ms;
    else line_duration_ms = sync_ms + porch_ms + y_ms + 2*(sep_ms + sep_porch_ms + c_ms);

    unsigned char *y_buf = (unsigned char *)malloc(width);
    unsigned char *cb_buf = (unsigned char *)malloc(width);
    unsigned char *cr_buf = (unsigned char *)malloc(width);

    memset(cb_buf, 128, width);
    memset(cr_buf, 128, width);

    for (int y = 0; y < height; y++) {
        double line_sync_end_ms = first_line_start_ms + y * line_duration_ms;
        double t = line_sync_end_ms;
        
        t += porch_ms;
        decode_component(samples, num_samples, sample_rate, t, y_ms, width, y_buf, 1);
        t += y_ms;

        if (is_r12 || is_r36) {
            t += sep_ms + sep_porch_ms;
            if (y % 2 == 0) decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cr_buf, 1);
            else decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cb_buf, 1);
            
            for (int i = 0; i < width; i++) {
                RGB rgb = ycrcb_to_rgb(y_buf[i], cb_buf[i/2], cr_buf[i/2]);
                out_image[(y * width + i) * 3 + 0] = rgb.r;
                out_image[(y * width + i) * 3 + 1] = rgb.g;
                out_image[(y * width + i) * 3 + 2] = rgb.b;
            }
        } else if (is_r24) {
            t += sep_ms;
            decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cr_buf, 1);
            t += c_ms;
            decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cb_buf, 1);
            for (int i = 0; i < width; i++) {
                RGB rgb = ycrcb_to_rgb(y_buf[i], cb_buf[i/2], cr_buf[i/2]);
                out_image[(y * width + i) * 3 + 0] = rgb.r;
                out_image[(y * width + i) * 3 + 1] = rgb.g;
                out_image[(y * width + i) * 3 + 2] = rgb.b;
            }
        } else { // r72
            t += sep_ms + sep_porch_ms;
            decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cr_buf, 1);
            t += c_ms + sep_ms + sep_porch_ms;
            decode_component(samples, num_samples, sample_rate, t, c_ms, width/2, cb_buf, 1);
            for (int i = 0; i < width; i++) {
                RGB rgb = ycrcb_to_rgb(y_buf[i], cb_buf[i/2], cr_buf[i/2]);
                out_image[(y * width + i) * 3 + 0] = rgb.r;
                out_image[(y * width + i) * 3 + 1] = rgb.g;
                out_image[(y * width + i) * 3 + 2] = rgb.b;
            }
        }
    }

    free(y_buf); free(cb_buf); free(cr_buf);
    return 0;
}

int decode_robot_bw(float *samples, int num_samples, float sample_rate, int width, int height, double y_ms, double porch_ms, double sync_ms, unsigned char *out_image) {
    double first_line_start_ms = -1;

    int search_limit = (int)(0.050f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.010f * sample_rate); i++) {
        float f1 = estimate_frequency(&samples[i], (int)(0.002f * sample_rate), sample_rate);
        float f2 = estimate_frequency(&samples[i + (int)(0.005f * sample_rate)], (int)(0.002f * sample_rate), sample_rate);
        if (f1 < 1350.0f && f2 > 1350.0f) {
            first_line_start_ms = ((i + (int)(0.005f * sample_rate)) * 1000.0) / sample_rate; // End of sync
            break;
        }
    }

    if (first_line_start_ms < 0) return 1;

    double line_duration_ms = sync_ms + porch_ms + y_ms;

    for (int y = 0; y < height; y++) {
        double line_sync_end_ms = first_line_start_ms + y * line_duration_ms;
        double t = line_sync_end_ms + porch_ms;
        
        unsigned char *y_buf = (unsigned char *)malloc(width);
        decode_component(samples, num_samples, sample_rate, t, y_ms, width, y_buf, 1);
        
        for (int i = 0; i < width; i++) {
            out_image[(y * width + i) * 3 + 0] = y_buf[i];
            out_image[(y * width + i) * 3 + 1] = y_buf[i];
            out_image[(y * width + i) * 3 + 2] = y_buf[i];
        }
        free(y_buf);
    }

    return 0;
}

int decode_pd(float *samples, int num_samples, float sample_rate, int width, int height, double component_ms, unsigned char *out_image) {
    double first_gap_start_ms = -1;

    // PD starts with a 20ms Sync (1200Hz) then a 2.08ms Gap (1500Hz)
    int search_limit = (int)(0.100f * sample_rate);
    for (int i = 0; i < search_limit && i < num_samples - (int)(0.025f * sample_rate); i++) {
        float f1 = estimate_frequency(&samples[i], (int)(0.010f * sample_rate), sample_rate);
        float f2 = estimate_frequency(&samples[i + (int)(0.020f * sample_rate)], (int)(0.002f * sample_rate), sample_rate);
        if (f1 < 1350.0f && f2 > 1350.0f) {
            first_gap_start_ms = ((i + (int)(0.020f * sample_rate)) * 1000.0) / sample_rate; // Start of gap
            break;
        }
    }

    if (first_gap_start_ms < 0) return 1;

    double line_duration_ms = PD_SYNC_MS + PD_GAP_MS + (4 * component_ms);

    unsigned char *y1_buf = (unsigned char *)malloc(width);
    unsigned char *y2_buf = (unsigned char *)malloc(width);
    unsigned char *cb_buf = (unsigned char *)malloc(width);
    unsigned char *cr_buf = (unsigned char *)malloc(width);

    for (int y = 0; y < height; y += 2) {
        double line_sync_end_ms = first_gap_start_ms + (y / 2) * line_duration_ms;
        double t = line_sync_end_ms;
        
        t += PD_GAP_MS;
        decode_component(samples, num_samples, sample_rate, t, component_ms, width, y1_buf, 1);
        t += component_ms;
        decode_component(samples, num_samples, sample_rate, t, component_ms, width, cr_buf, 1);
        t += component_ms;
        decode_component(samples, num_samples, sample_rate, t, component_ms, width, cb_buf, 1);
        t += component_ms;
        decode_component(samples, num_samples, sample_rate, t, component_ms, width, y2_buf, 1);

        for (int i = 0; i < width; i++) {
            RGB rgb1 = ycrcb_to_rgb(y1_buf[i], cb_buf[i], cr_buf[i]);
            out_image[(y * width + i) * 3 + 0] = rgb1.r;
            out_image[(y * width + i) * 3 + 1] = rgb1.g;
            out_image[(y * width + i) * 3 + 2] = rgb1.b;

            RGB rgb2 = ycrcb_to_rgb(y2_buf[i], cb_buf[i], cr_buf[i]);
            out_image[((y + 1) * width + i) * 3 + 0] = rgb2.r;
            out_image[((y + 1) * width + i) * 3 + 1] = rgb2.g;
            out_image[((y + 1) * width + i) * 3 + 2] = rgb2.b;
        }
    }

    free(y1_buf); free(y2_buf); free(cb_buf); free(cr_buf);
    return 0;
}
