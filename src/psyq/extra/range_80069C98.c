#include "retail_pad.h"

/* Compute the buffer space needed for the tables and entries. */
s32 func_80069C98(PadState *pad) {
    s32 first = ((pad->unkE3 + 1) >> 1) * 4;
    s32 second = ((pad->unkE9 * 5 + 3) & 0xFFC) + 4;

    return first + second + pad->size;
}
