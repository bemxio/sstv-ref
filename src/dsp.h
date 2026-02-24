#ifndef DSP_H
#define DSP_H

/**
 * Estimates the dominant frequency in a block of samples using the Goertzel algorithm.
 * @param samples Input samples.
 * @param num_samples Number of samples in the block.
 * @param target_freq Frequency to check for (optional optimization).
 * @param sample_rate Audio sample rate.
 * @return Estimated frequency in Hz.
 */
float estimate_frequency(float *samples, int num_samples, float sample_rate);

#endif // DSP_H
