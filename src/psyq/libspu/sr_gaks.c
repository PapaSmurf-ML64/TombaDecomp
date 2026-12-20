#include "common.h"

/* Classify voices by key state and envelope level over an inclusive range. */
s32 SpuRGetAllKeysStatus(s32 first, s32 last, u8 *status) {
    s32 i;

    if (first < 0) {
        first = 0;
    }
    if (first >= 24) {
        return -3;
    }
    if (last >= 24) {
        last = 23;
    }
    if (last < 0 || last < first) {
        return -3;
    }
    for (i = first; i < last + 1; i++) {
        u16 level = D_80097C48[i * 8 + 6];

        if (D_800977E0 & (1 << i)) {
            if (level) {
                status[i] = 1;
            } else {
                status[i] = 3;
            }
        } else {
            if (level) {
                status[i] = 2;
            } else {
                status[i] = 0;
            }
        }
    }
    return 0;
}

/* Classify all 24 voices. */
void SpuGetAllKeysStatus(u8 *status) {
    s32 i;
    s32 count = 24;

    for (i = 0; i < count; i++) {
        u16 level = D_80097C48[i * 8 + 6];

        if (D_800977E0 & (1 << i)) {
            if (level) {
                status[i] = 1;
            } else {
                status[i] = 3;
            }
        } else {
            if (level) {
                status[i] = 2;
            } else {
                status[i] = 0;
            }
        }
    }
}
