#include "common.h"

extern s32 D_8009BC70;

/* Apply only the reverb feedback parameter. */
void SsUtSetReverbFeedback(s16 feedback) {
    s32 *mask = &D_8009BC60;

    *mask = 16;
    D_8009BC70 = feedback;
    SpuSetReverbModeParam(mask);
}
