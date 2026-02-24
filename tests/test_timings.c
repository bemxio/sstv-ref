#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_modes.h"
#include "../src/scottie_modes.h"
#include "../src/robot_modes.h"
#include "../src/robot_bw_modes.h"

int main() {
    printf("Testing SSTV timing constants...\n");

    const double epsilon = 0.00001;

    // --- Martin ---
    printf("  Testing Martin...\n");
    assert(fabs(MARTIN_SYNC_MS - 4.862) < epsilon);
    assert(fabs(MARTIN_GAP_MS - 0.572) < epsilon);

    // --- Scottie ---
    printf("  Testing Scottie...\n");
    assert(fabs(SCOTTIE_SYNC_MS - 9.0) < epsilon);
    assert(fabs(SCOTTIE_GAP_MS - 1.5) < epsilon);

    // --- Robot Color ---
    printf("  Testing Robot Color...\n");
    assert(ROBOT_12_WIDTH == 160 && ROBOT_12_HEIGHT == 120);
    assert(fabs(ROBOT_12_SYNC_MS - 7.0) < epsilon);
    assert(ROBOT_12_Y_MS - 60.0 < epsilon);

    // --- Robot B&W ---
    printf("  Testing Robot B&W...\n");
    // rb8
    assert(ROBOT_BW8_WIDTH == 160 && ROBOT_BW8_HEIGHT == 120);
    assert(fabs(ROBOT_BW8_SYNC_MS - 10.0) < epsilon);
    assert(fabs(ROBOT_BW8_Y_MS - 56.0) < epsilon);
    assert(ROBOT_BW8_VIS == 2);

    // rb12
    assert(ROBOT_BW12_WIDTH == 160 && ROBOT_BW12_HEIGHT == 120);
    assert(fabs(ROBOT_BW12_SYNC_MS - 7.0) < epsilon);
    assert(fabs(ROBOT_BW12_Y_MS - 93.0) < epsilon);
    assert(ROBOT_BW12_VIS == 6);

    // rb24
    assert(ROBOT_BW24_WIDTH == 320 && ROBOT_BW24_HEIGHT == 240);
    assert(fabs(ROBOT_BW24_SYNC_MS - 12.0) < epsilon);
    assert(fabs(ROBOT_BW24_Y_MS - 93.0) < epsilon);
    assert(ROBOT_BW24_VIS == 10);

    // rb36
    assert(ROBOT_BW36_WIDTH == 320 && ROBOT_BW36_HEIGHT == 240);
    assert(fabs(ROBOT_BW36_SYNC_MS - 12.0) < epsilon);
    assert(fabs(ROBOT_BW36_Y_MS - 138.0) < epsilon);
    assert(ROBOT_BW36_VIS == 14);

    printf("SSTV timing constants tests PASSED\n");
    return 0;
}
