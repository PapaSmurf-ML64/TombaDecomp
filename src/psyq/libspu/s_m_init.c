#include "common.h"

extern s32 D_80097CA8;

/* Initialize the allocation table with one entry for unused sound RAM. */
s32 SpuInitMalloc(s32 entries, u32 *table) {
    if (entries > 0) {
        s32 shift = D_80097C70;

        table[0] = 0x40000000 | 0x1010;
        D_80097CAC = table;
        D_80097CA8 = 0;
        D_80097CA4 = entries;
        table[1] = (0x10000U << shift) - 0x1010;
        return entries;
    }
    return 0;
}
