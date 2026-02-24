#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/martin_m1.h"

int main() {
    printf("Testing Martin M1 timing constants...\n");

    // Check constants exist and have correct values (within small epsilon)
    const double epsilon = 0.00001;

    assert(fabs(MARTIN_M1_SYNC_MS - 4.862) < epsilon);
    assert(fabs(MARTIN_M1_GAP_MS - 0.572) < epsilon);
    assert(fabs(MARTIN_M1_PIXEL_DURATION_MS - (146.432 / 320.0)) < epsilon);
    
    // Total line duration check
    double total_line_ms = MARTIN_M1_SYNC_MS + 
                          MARTIN_M1_GAP_MS + 
                          (MARTIN_M1_PIXEL_DURATION_MS * 320.0) + // Green
                          MARTIN_M1_GAP_MS + 
                          (MARTIN_M1_PIXEL_DURATION_MS * 320.0) + // Blue
                          MARTIN_M1_GAP_MS + 
                          (MARTIN_M1_PIXEL_DURATION_MS * 320.0) + // Red
                          MARTIN_M1_GAP_MS;

    assert(fabs(total_line_ms - 446.446) < epsilon);

    printf("Martin M1 timing constants tests PASSED\n");
    return 0;
}
