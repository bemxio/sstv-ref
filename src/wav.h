#ifndef WAV_H
#define WAV_H

/**
 * Writes a mono 16-bit PCM WAV file.
 * @param filename Path to the output WAV file.
 * @param samples Input buffer of samples in range [-1.0, 1.0].
 * @param num_samples Number of samples to write.
 * @param sample_rate Sample rate in Hz.
 * @return 0 on success, non-zero on error.
 */
int write_wav(const char *filename, float *samples, int num_samples, int sample_rate);

/**
 * Reads a 16-bit PCM WAV file and converts it to mono floats.
 * @param filename Path to the input WAV file.
 * @param samples Pointer to buffer pointer (allocated by function).
 * @param num_samples Pointer to store number of samples read.
 * @param sample_rate Pointer to store sample rate.
 * @return 0 on success, non-zero on error.
 */
int read_wav(const char *filename, float **samples, int *num_samples, int *sample_rate);

#endif // WAV_H
