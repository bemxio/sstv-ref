#ifndef PPM_H
#define PPM_H

/**
 * Reads a P6 binary PPM image.
 * @param filename Path to the PPM file.
 * @param width Output for image width.
 * @param height Output for image height.
 * @param data Output pointer for RGB data (3 bytes per pixel). Must be freed by caller.
 * @return 0 on success, non-zero on error.
 */
int read_ppm(const char *filename, int *width, int *height, unsigned char **data);

/**
 * Writes a P6 binary PPM image.
 * @param filename Path to the PPM file.
 * @param width Image width.
 * @param height Image height.
 * @param data RGB pixel data (3 bytes per pixel).
 * @return 0 on success, non-zero on error.
 */
int write_ppm(const char *filename, int width, int height, unsigned char *data);

#endif // PPM_H
