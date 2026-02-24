#ifndef VIS_H
#define VIS_H

/**
 * Generates the standard SSTV VIS header into the buffer.
 * @param buffer Output buffer for samples.
 * @param mode_id Mode identifier (7 bits).
 * @param sample_rate Sample rate in Hz.
 * @param phase Pointer to the current phase, updated by the function.
 * @return Number of samples generated.
 */
int generate_vis_header(float *buffer, int mode_id, float sample_rate, float *phase);

#endif // VIS_H
