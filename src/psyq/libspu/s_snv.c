#include "common.h"

u32 _SpuSetAnyVoice(s32 on, u32 voices, s32 low, s32 high);

/* Select the voices that use noise. */
u32 SpuSetNoiseVoice(s32 on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 202, 203);
}
