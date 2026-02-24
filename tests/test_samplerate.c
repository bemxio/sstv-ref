#include <stdio.h>
#include <assert.h>
#include "../src/utils.h"

int main() {
    printf("Testing sample rate validation...\n");

    // Standard rates
    assert(is_standard_rate(8000) == 1);
    assert(is_standard_rate(11025) == 1);
    assert(is_standard_rate(16000) == 1);
    assert(is_standard_rate(22050) == 1);
    assert(is_standard_rate(32000) == 1);
    assert(is_standard_rate(44100) == 1);
    assert(is_standard_rate(48000) == 1);

    // Non-standard rates
    assert(is_standard_rate(9999) == 0);
    assert(is_standard_rate(44101) == 0);
    assert(is_standard_rate(0) == 0);
    assert(is_standard_rate(-1) == 0);

    printf("Sample rate validation tests PASSED\n");
    return 0;
}
