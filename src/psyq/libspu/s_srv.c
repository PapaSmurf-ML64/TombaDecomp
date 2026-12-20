#include "common.h"

u32 _SpuSetAnyVoice(s32 on, u32 voices, s32 low, s32 high);

/* Select the voices that use reverb. */
u32 SpuSetReverbVoice(s32 on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 204, 205);
}
