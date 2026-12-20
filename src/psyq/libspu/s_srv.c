#include "common.h"

/* Select the voices that use reverb. */
u32 SpuSetReverbVoice(s32 on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 204, 205);
}
