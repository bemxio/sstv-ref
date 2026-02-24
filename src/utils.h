#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/**
 * Checks if the given sample rate is a standard one supported by the encoder.
 * @param rate Sample rate in Hz.
 * @return 1 if standard, 0 otherwise.
 */
int is_standard_rate(int rate);

#endif // UTILS_H
