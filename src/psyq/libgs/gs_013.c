#include "common.h"

extern u16 D_1F8001EA, D_1F8001EC;

/* Store the graphics origin in the scratchpad. */
void GsSetOrign(s32 x, s32 y) {
    D_1F8001EA = x;
    D_1F8001EC = y;
}
