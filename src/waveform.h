#ifndef WAVEFORM_H
#define WAVEFORM_H

/**
 * Generates sine wave samples into the buffer.
 * @param buffer Output buffer for samples.
 * @param num_samples Number of samples to generate.
 * @param frequency Frequency of the sine wave in Hz.
 * @param sample_rate Sample rate in Hz.
 * @param phase Pointer to the current phase (in radians), updated by the function.
 */
void generate_sine(float *buffer, int num_samples, float frequency, float sample_rate, float *phase);

#endif // WAVEFORM_H
