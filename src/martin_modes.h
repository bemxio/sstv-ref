#ifndef MARTIN_MODES_H
#define MARTIN_MODES_H

// Martin SSTV Timing Constants (in milliseconds)
// Reference: SSTV Handbook, Martin Bruchanov OK2MNM

// Shared Constants
#define MARTIN_SYNC_MS           4.862
#define MARTIN_GAP_MS            0.572

// All Martin M modes are 320 pixels wide
#define MARTIN_WIDTH             320

// Martin M1
#define MARTIN_M1_COLOR_MS       146.432
#define MARTIN_M1_WIDTH          MARTIN_WIDTH
#define MARTIN_M1_HEIGHT         256
#define MARTIN_M1_VIS            44

// Martin M2
#define MARTIN_M2_COLOR_MS       73.216
#define MARTIN_M2_WIDTH          MARTIN_WIDTH
#define MARTIN_M2_HEIGHT         256
#define MARTIN_M2_VIS            40

// Martin M3
#define MARTIN_M3_COLOR_MS       146.432
#define MARTIN_M3_WIDTH          MARTIN_WIDTH
#define MARTIN_M3_HEIGHT         128
#define MARTIN_M3_VIS            36

// Martin M4
#define MARTIN_M4_COLOR_MS       73.216
#define MARTIN_M4_WIDTH          MARTIN_WIDTH
#define MARTIN_M4_HEIGHT         128
#define MARTIN_M4_VIS            32

#endif // MARTIN_MODES_H
