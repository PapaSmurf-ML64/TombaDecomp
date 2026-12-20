#include "common.h"

extern s16 D_80095750[];

/* Look up the smaller coordinate ratio and reflect the angle into its quadrant. */
s32 ratan2(s32 y, s32 x) {
    s32 negativeX = 0;
    s32 negativeY = 0;
    s32 angle;

    if (x < 0) {
        negativeX = 1;
        x = -x;
    }
    if (y < 0) {
        negativeY = 1;
        y = -y;
    }
    if (x == 0 && y == 0)
        return 0;

    /* Shift the divisor instead when the numerator would overflow. */
    if (y < x) {
        if (y & 0x7FE00000)
            y = y / (x >> 10);
        else
            y = (y << 10) / x;
        angle = D_80095750[y];
    } else {
        if (x & 0x7FE00000)
            y = x / (y >> 10);
        else
            y = (x << 10) / y;
        angle = 0x400 - D_80095750[y];
    }
    if (negativeX)
        angle = 0x800 - angle;
    if (negativeY)
        angle = -angle;
    return angle;
}
