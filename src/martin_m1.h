#ifndef MARTIN_M1_H
#define MARTIN_M1_H

// Martin M1 Timing Constants (in milliseconds)
// Reference: SSTV Handbook, Martin Bruchanov OK2MNM

#define MARTIN_M1_SYNC_MS           4.862
#define MARTIN_M1_GAP_MS            0.572
#define MARTIN_M1_COLOR_DURATION_MS 146.432
#define MARTIN_M1_WIDTH             320
#define MARTIN_M1_HEIGHT            256

#define MARTIN_M1_PIXEL_DURATION_MS (MARTIN_M1_COLOR_DURATION_MS / MARTIN_M1_WIDTH)

#endif // MARTIN_M1_H
