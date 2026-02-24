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

#endif // SSTV_DECODE_H
