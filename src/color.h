#ifndef COLOR_H
#define COLOR_H

typedef struct {
    unsigned char y;
    unsigned char cr;
    unsigned char cb;
} YCrCb;

YCrCb rgb_to_ycrcb(unsigned char r, unsigned char g, unsigned char b);

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} RGB;

RGB ycrcb_to_rgb(unsigned char y, unsigned char cb, unsigned char cr);

#endif // COLOR_H
