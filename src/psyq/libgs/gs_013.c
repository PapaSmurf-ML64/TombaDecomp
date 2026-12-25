#include "common.h"

/* Store the graphics origin in the scratchpad. */
void GsSetOrign(s32 x, s32 y) {
    sp_VSyncTarget = x;
    sp_DrawSyncEnable = y;
}
