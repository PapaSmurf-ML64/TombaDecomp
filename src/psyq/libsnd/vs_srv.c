#include "common.h"

extern u8 D_8009CA00;

/* Reserve between one and 24 voices. */
u8 SsSetReservedVoice(u8 voices) {
    if (voices > 24 || !voices)
        return 255;
    D_8009CA00 = voices;
    return voices;
}
