#ifndef SCOTTIE_MODES_H
#define SCOTTIE_MODES_H

// Scottie SSTV Timing Constants (in milliseconds)
// Reference: SSTV Handbook, Martin Bruchanov OK2MNM

// Shared Constants
#define SCOTTIE_SYNC_MS           9.0
#define SCOTTIE_GAP_MS            1.5

// All Scottie modes in this implementation are 320 pixels wide
#define SCOTTIE_WIDTH             320

// Scottie S1
#define SCOTTIE_S1_COLOR_MS       138.240
#define SCOTTIE_S1_WIDTH          SCOTTIE_WIDTH
#define SCOTTIE_S1_HEIGHT         256
#define SCOTTIE_S1_VIS            60

// Scottie S2
#define SCOTTIE_S2_COLOR_MS       88.064
#define SCOTTIE_S2_WIDTH          SCOTTIE_WIDTH
#define SCOTTIE_S2_HEIGHT         256
#define SCOTTIE_S2_VIS            56

// Scottie S3
#define SCOTTIE_S3_COLOR_MS       138.240
#define SCOTTIE_S3_WIDTH          SCOTTIE_WIDTH
#define SCOTTIE_S3_HEIGHT         128
#define SCOTTIE_S3_VIS            52

// Scottie S4
#define SCOTTIE_S4_COLOR_MS       88.064
#define SCOTTIE_S4_WIDTH          SCOTTIE_WIDTH
#define SCOTTIE_S4_HEIGHT         128
#define SCOTTIE_S4_VIS            48

#endif // SCOTTIE_MODES_H
