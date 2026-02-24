#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_modes.h"
#include "../src/scottie_modes.h"
#include "../src/robot_modes.h"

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

    // --- Robot ---
    printf("  Testing Robot...\n");
    // Robot 12
    assert(ROBOT_12_WIDTH == 160 && ROBOT_12_HEIGHT == 120);
    assert(fabs(ROBOT_12_SYNC_MS - 7.0) < epsilon);
    assert(fabs(ROBOT_12_Y_MS - 60.0) < epsilon);
    assert(ROBOT_12_VIS == 0);

    // Robot 36
    assert(ROBOT_36_WIDTH == 320 && ROBOT_36_HEIGHT == 240);
    assert(fabs(ROBOT_36_SYNC_MS - 10.5) < epsilon);
    assert(fabs(ROBOT_36_Y_MS - 90.0) < epsilon);
    assert(ROBOT_36_VIS == 8);

    // Robot 72
    assert(ROBOT_72_WIDTH == 320 && ROBOT_72_HEIGHT == 240);
    assert(fabs(ROBOT_72_SYNC_MS - 12.0) < epsilon);
    assert(fabs(ROBOT_72_Y_MS - 138.0) < epsilon);
    assert(ROBOT_72_VIS == 12);

    printf("SSTV timing constants tests PASSED\n");
    return 0;
}
