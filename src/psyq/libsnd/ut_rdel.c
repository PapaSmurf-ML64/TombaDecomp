#include "common.h"

extern s32 D_8009BC6C;

/* Apply only the reverb delay parameter. */
void SsUtSetReverbDelay(s16 delay) {
    s32 *mask = &D_8009BC60;

    *mask = 8;
    D_8009BC6C = delay;
    SpuSetReverbModeParam(mask);
}
