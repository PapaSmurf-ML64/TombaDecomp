#include "retail_pad.h"

extern PadState D_8009B3A0[2];

/* Return the one-based port number in the high nibble, or 255 for an unknown pad. */
s32 func_8006AFF0(PadState *pad) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (pad == &D_8009B3A0[i]) {
            return (i + 1) * 16;
        }
    }
    return 255;
}

/* Select the second pad when any bit in the port nibble is set. */
PadState *func_8006B028(s32 port) {
    return (port & 0xF0) ? &D_8009B3A0[1] : &D_8009B3A0[0];
}
