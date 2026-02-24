#ifndef SSTV_DECODE_H
#define SSTV_DECODE_H

#include <stdbool.h>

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
 * @param samples Input samples.
 * @param num_samples Total number of samples.
 * @param sample_rate Audio sample rate.
 * @return VISResult containing detection status and mode details.
 */
VISResult find_vis_header(float *samples, int num_samples, float sample_rate);

/**
 * Decodes Martin M1 SSTV signal from samples.
 * @param samples Audio samples starting AFTER VIS header.
 * @param num_samples Remaining number of samples.
 * @param sample_rate Audio sample rate.
 * @param out_image Buffer to store RGB pixel data (320x256*3).
 * @return 0 on success, non-zero on error.
 */
int decode_martin_m1(float *samples, int num_samples, float sample_rate, unsigned char *out_image);

#endif // SSTV_DECODE_H
