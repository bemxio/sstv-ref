#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_modes.h"
#include "../src/scottie_modes.h"
#include "../src/robot_modes.h"
#include "../src/robot_bw_modes.h"
#include "../src/pd_modes.h"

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

    // --- Robot B&W ---
    printf("  Testing Robot B&W...\n");
    assert(ROBOT_BW8_WIDTH == 160 && ROBOT_BW8_HEIGHT == 120);
    assert(fabs(ROBOT_BW8_SYNC_MS - 10.0) < epsilon);

    // --- PD ---
    printf("  Testing PD...\n");
    assert(fabs(PD_SYNC_MS - 20.0) < epsilon);
    assert(fabs(PD_GAP_MS - 2.08) < epsilon);
    
    // PD-50
    assert(PD50_WIDTH == 320 && PD50_HEIGHT == 240);
    assert(fabs(PD50_COMPONENT_MS - 91.52) < epsilon);
    assert(PD50_VIS == 93);

    // PD-160
    assert(PD160_WIDTH == 512 && PD160_HEIGHT == 384);
    assert(fabs(PD160_COMPONENT_MS - 195.854) < epsilon);
    assert(PD160_VIS == 98);

    // PD-240
    assert(PD240_WIDTH == 640 && PD240_HEIGHT == 480);
    assert(fabs(PD240_COMPONENT_MS - 244.48) < epsilon);
    assert(PD240_VIS == 97);

    printf("SSTV timing constants tests PASSED\n");
    return 0;
}
