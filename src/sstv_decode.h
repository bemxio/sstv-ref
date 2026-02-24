#ifndef SSTV_DECODE_H
#define SSTV_DECODE_H

#include <stdbool.h>
#include "color.h"

/**
 * Result of VIS detection.
 */
typedef struct {
    bool found;
    int mode_id;
    int start_sample;
} VISResult;

/**
 * Searches for a valid SSTV VIS header in the sample buffer.
 */
VISResult find_vis_header(float *samples, int num_samples, float sample_rate);

/**
 * Decodes Martin SSTV signal from samples.
 */
int decode_martin(float *samples, int num_samples, float sample_rate, int width, int height, double color_ms, unsigned char *out_image);

/**
 * Decodes Scottie SSTV signal from samples.
 */
int decode_scottie(float *samples, int num_samples, float sample_rate, int width, int height, double color_ms, unsigned char *out_image);

/**
 * Decodes Robot Color SSTV signal from samples.
 */
int decode_robot_color(float *samples, int num_samples, float sample_rate, int width, int height, const char *mode_name, unsigned char *out_image);

/**
 * Decodes Robot B&W SSTV signal from samples.
 */
int decode_robot_bw(float *samples, int num_samples, float sample_rate, int width, int height, double y_ms, double porch_ms, double sync_ms, unsigned char *out_image);

/**
 * Decodes PD SSTV signal from samples.
 */
int decode_pd(float *samples, int num_samples, float sample_rate, int width, int height, double component_ms, unsigned char *out_image);

#endif // SSTV_DECODE_H
