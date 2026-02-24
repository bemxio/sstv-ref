#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_modes.h"

int main() {
    printf("Testing Martin timing constants...\n");

    const double epsilon = 0.00001;

    // Common
    assert(fabs(MARTIN_SYNC_MS - 4.862) < epsilon);
    assert(fabs(MARTIN_GAP_MS - 0.572) < epsilon);

    // M1
    assert(MARTIN_M1_WIDTH == 320);
    assert(MARTIN_M1_HEIGHT == 256);
    assert(fabs(MARTIN_M1_COLOR_MS - 146.432) < epsilon);
    assert(MARTIN_M1_VIS == 44);

    // M2
    assert(MARTIN_M2_WIDTH == 320);
    assert(MARTIN_M2_HEIGHT == 256);
    assert(fabs(MARTIN_M2_COLOR_MS - 73.216) < epsilon);
    assert(MARTIN_M2_VIS == 40);

    // M3
    assert(MARTIN_M3_WIDTH == 320);
    assert(MARTIN_M3_HEIGHT == 128);
    assert(fabs(MARTIN_M3_COLOR_MS - 146.432) < epsilon);
    assert(MARTIN_M3_VIS == 36);

    // M4
    assert(MARTIN_M4_WIDTH == 320);
    assert(MARTIN_M4_HEIGHT == 128);
    assert(fabs(MARTIN_M4_COLOR_MS - 73.216) < epsilon);
    assert(MARTIN_M4_VIS == 32);

    printf("Martin timing constants tests PASSED\n");
    return 0;
}
