#include "common.h"

extern s32 D_80097504;

/* Set the video mode and return the previous mode. */
s32 SetVideoMode(s32 mode) {
    s32 previous = D_80097504;

    D_80097504 = mode;
    return previous;
}

/* Return the current video mode under the name assigned by the split. */
s32 GsGetWorkBase(void) {
    return D_80097504;
}
