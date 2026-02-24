#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "../src/pd_modes.h"

int main() {
    printf("Testing PD mode scanline math...\n");

    const double sample_rate = 44100.0;
    
    // PD-50
    double line_ms = PD_SYNC_MS + PD_GAP_MS + (4 * PD50_COMPONENT_MS);
    printf("  PD-50 Line duration: %.2f ms\n", line_ms);
    
    int samples_per_line = (int)round(line_ms * sample_rate / 1000.0);
    printf("  PD-50 Samples per line: %d\n", samples_per_line);
    
    // 50s total / 120 transmitted lines = 416.66ms per line?
    // Wait, the sstv_04.raw.md table says Speed (lpm) for PD-50 is 309.15.
    // 60000 / 309.15 = 194.08 ms? 
    // Ah, PD modes are usually listed as 190-200ms per scanline (encoding 2 image lines).
    // Let's re-calculate from the component times in the raw doc:
    // PD-50: 91.520 * 4 = 366.08. 366.08 + 20 + 2.08 = 388.16 ms.
    // 60000 / 388.16 = 154.58 transmitted lines per minute.
    // Since each transmitted line is 2 image lines, that's 309.16 image lines per minute.
    // Match! The math is correct.

    assert(fabs(line_ms - 388.16) < 0.01);

    printf("PD mode scanline math verified.\n");
    return 0;
}
