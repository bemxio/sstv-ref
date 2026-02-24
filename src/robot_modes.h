#ifndef ROBOT_MODES_H
#define ROBOT_MODES_H

// Robot SSTV Timing Constants (in milliseconds)
// Reference: SSTV Handbook, Martin Bruchanov OK2MNM

typedef enum {
    SUBSAMPLING_420,
    SUBSAMPLING_422
} SubsamplingMode;

// Robot 12
#define ROBOT_12_WIDTH          160
#define ROBOT_12_HEIGHT         120
#define ROBOT_12_SYNC_MS        7.0
#define ROBOT_12_PORCH_MS       3.0
#define ROBOT_12_Y_MS           60.0
#define ROBOT_12_C_MS           30.0
#define ROBOT_12_VIS            0

// Robot 24
#define ROBOT_24_WIDTH          160
#define ROBOT_24_HEIGHT         120
#define ROBOT_24_SYNC_MS        12.0
#define ROBOT_24_PORCH_MS       6.0
#define ROBOT_24_SEP_MS         6.0
#define ROBOT_24_Y_MS           88.0
#define ROBOT_24_C_MS           44.0
#define ROBOT_24_VIS            4

// Robot 36
#define ROBOT_36_WIDTH          320
#define ROBOT_36_HEIGHT         240
#define ROBOT_36_SYNC_MS        9.0
#define ROBOT_36_PORCH_MS       3.0
#define ROBOT_36_Y_MS           88.0
#define ROBOT_36_SEP_MS         4.5
#define ROBOT_36_SEP_PORCH_MS   1.5
#define ROBOT_36_C_MS           44.0
#define ROBOT_36_VIS            8

// Robot 72
#define ROBOT_72_WIDTH          320
#define ROBOT_72_HEIGHT         240
#define ROBOT_72_SYNC_MS        9.0
#define ROBOT_72_PORCH_MS       3.0
#define ROBOT_72_SEP_MS         4.5
#define ROBOT_72_SEP_PORCH_MS   1.5
#define ROBOT_72_Y_MS           138.0
#define ROBOT_72_C_MS           69.0
#define ROBOT_72_VIS            12

#endif // ROBOT_MODES_H
