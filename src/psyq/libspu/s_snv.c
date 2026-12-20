#include "common.h"

/* Select the voices that use noise. */
u32 SpuSetNoiseVoice(s32 on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 202, 203);
}
