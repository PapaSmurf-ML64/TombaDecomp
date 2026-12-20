#include "common.h"

/* Reset a hardware counter to zero. */
s32 func_8006E628(u32 id) {
    s32 index = id & 0xFFFF;

    if (index >= 3)
        return 0;
    D_80097630[index].count = 0;
    return 1;
}
