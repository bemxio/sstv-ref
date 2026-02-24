#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../src/ppm.h"

int main() {
    printf("Testing PPM parsing...\n");

    int width, height;
    unsigned char *data = NULL;
    int result = read_ppm("inputs/test_320x256.ppm", &width, &height, &data);

    assert(result == 0);
    assert(width == 320);
    assert(height == 256);
    assert(data != NULL);

    // Check some pixel data if possible (optional but good)
    // For now, just check if we can free it
    free(data);

    printf("PPM parsing tests PASSED\n");
    return 0;
}
