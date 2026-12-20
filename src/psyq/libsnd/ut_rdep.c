#include "common.h"

extern s16 D_8009BC68, D_8009BC6A;

/* Scale both reverb depths from the 0 to 127 range to signed SPU levels. */
void SsUtSetReverbDepth(s16 left, s16 right) {
    s32 *mask = &D_8009BC60;

    *mask = 6;
    D_8009BC68 = left * 32767 / 127;
    D_8009BC6A = right * 32767 / 127;
    SpuSetReverbModeParam(mask);
}
