#include "color.h"

YCrCb rgb_to_ycrcb(unsigned char r, unsigned char g, unsigned char b) {
    YCrCb res;
    // ITU-R BT.601
    float y  =  0.299f * r + 0.587f * g + 0.114f * b;
    float cb = -0.1687f * r - 0.3313f * g + 0.5f * b + 128.0f;
    float cr =  0.5f * r - 0.4187f * g - 0.0813f * b + 128.0f;

    if (y < 0) y = 0;
    if (y > 255) y = 255;
    if (cb < 0) cb = 0;
    if (cb > 255) cb = 255;
    if (cr < 0) cr = 0;
    if (cr > 255) cr = 255;

    res.y = (unsigned char)y;
    res.cb = (unsigned char)cb;
    res.cr = (unsigned char)cr;
    return res;
}

RGB ycrcb_to_rgb(unsigned char y, unsigned char cb, unsigned char cr) {
    RGB res;
    // ITU-R BT.601
    float r = y + 1.402f * (cr - 128.0f);
    float g = y - 0.344136f * (cb - 128.0f) - 0.714136f * (cr - 128.0f);
    float b = y + 1.772f * (cb - 128.0f);

    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (b < 0) b = 0;
    if (b > 255) b = 255;

    res.r = (unsigned char)r;
    res.g = (unsigned char)g;
    res.b = (unsigned char)b;
    return res;
}
