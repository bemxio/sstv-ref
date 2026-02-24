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

#endif // WAV_H
