#ifndef COLOR_H
#define COLOR_H

typedef struct {
    unsigned char y;
    unsigned char cr;
    unsigned char cb;
} YCrCb;

YCrCb rgb_to_ycrcb(unsigned char r, unsigned char g, unsigned char b);

#endif // COLOR_H
