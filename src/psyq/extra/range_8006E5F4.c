#include "common.h"

extern u32 D_80097634[];

/* Disable the interrupt bit for the selected hardware counter. */
s32 func_8006E5F4(u32 id) {
    D_8009762C[1] &= ~D_80097634[id & 0xFFFF];
    return 1;
}
