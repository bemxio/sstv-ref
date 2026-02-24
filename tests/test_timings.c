#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_modes.h"
#include "../src/scottie_modes.h"

int main() {
    printf("Testing Martin and Scottie timing constants...\n");

    const double epsilon = 0.00001;

    // --- Martin ---
    printf("  Testing Martin...\n");
    assert(fabs(MARTIN_SYNC_MS - 4.862) < epsilon);
    assert(fabs(MARTIN_GAP_MS - 0.572) < epsilon);
    assert(MARTIN_M1_WIDTH == 320 && MARTIN_M1_HEIGHT == 256 && fabs(MARTIN_M1_COLOR_MS - 146.432) < epsilon);
    assert(MARTIN_M2_WIDTH == 320 && MARTIN_M2_HEIGHT == 256 && fabs(MARTIN_M2_COLOR_MS - 73.216) < epsilon);
    assert(MARTIN_M3_WIDTH == 320 && MARTIN_M3_HEIGHT == 128 && fabs(MARTIN_M3_COLOR_MS - 146.432) < epsilon);
    assert(MARTIN_M4_WIDTH == 320 && MARTIN_M4_HEIGHT == 128 && fabs(MARTIN_M4_COLOR_MS - 73.216) < epsilon);

    // --- Scottie ---
    printf("  Testing Scottie...\n");
    assert(fabs(SCOTTIE_SYNC_MS - 9.0) < epsilon);
    assert(fabs(SCOTTIE_GAP_MS - 1.5) < epsilon);
    
    // S1
    assert(SCOTTIE_S1_WIDTH == 320);
    assert(SCOTTIE_S1_HEIGHT == 256);
    assert(fabs(SCOTTIE_S1_COLOR_MS - 138.240) < epsilon);
    assert(SCOTTIE_S1_VIS == 60);

    // S2
    assert(SCOTTIE_S2_WIDTH == 320);
    assert(SCOTTIE_S2_HEIGHT == 256);
    assert(fabs(SCOTTIE_S2_COLOR_MS - 88.064) < epsilon);
    assert(SCOTTIE_S2_VIS == 56);

    // S3
    assert(SCOTTIE_S3_WIDTH == 320);
    assert(SCOTTIE_S3_HEIGHT == 128);
    assert(fabs(SCOTTIE_S3_COLOR_MS - 138.240) < epsilon);
    assert(SCOTTIE_S3_VIS == 52);

    // S4
    assert(SCOTTIE_S4_WIDTH == 320);
    assert(SCOTTIE_S4_HEIGHT == 128);
    assert(fabs(SCOTTIE_S4_COLOR_MS - 88.064) < epsilon);
    assert(SCOTTIE_S4_VIS == 48);

    printf("Martin and Scottie timing constants tests PASSED\n");
    return 0;
}
