#include "common.h"

s32 Lzc(s32);

/* Iterate the fixed-point square root, repeating the fourth shift. */
s32 csqrt_1(s32 value) {
    s32 x[8], y[8];
    s32 i;
    s32 temp;

    x[1] = value + 0x5D50AD;
    y[1] = value - 0x5D50AD;
    for (i = 1; i <= 6; i++) {
        if (i != 4) {
            if (y[i] >= 0) {
                x[i + 1] = x[i] - (y[i] >> i);
                y[i + 1] = y[i] - (x[i] >> i);
            } else {
                x[i + 1] = x[i] + (y[i] >> i);
                y[i + 1] = y[i] + (x[i] >> i);
            }
        } else {
            /* Keep the second sign test in each arm to preserve the two update paths. */
            if (y[4] >= 0) {
                temp = x[4];
                x[4] -= y[4] >> 4;
                y[4] -= temp >> 4;
                if (y[4] >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            } else {
                temp = x[4];
                x[4] += y[4] >> 4;
                y[4] += temp >> 4;
                if (y[4] >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            }
        }
    }
    return x[7];
}

/* Normalize by powers of four and rescale the fixed-point square root. */
s32 csqrt(s32 value) {
    s32 shift, bits, normalized;

    if (!value)
        return 0;
    bits = 8 - Lzc(value);
    if (bits >= 0) {
        shift = bits >> 1;
        normalized = value >> (shift * 2);
    } else {
        shift = (bits >> 1) + 1;
        normalized = value << -(shift * 2);
    }
    shift -= 6;
    if (shift >= 0)
        return csqrt_1(normalized) << shift;
    return csqrt_1(normalized) >> -shift;
}
