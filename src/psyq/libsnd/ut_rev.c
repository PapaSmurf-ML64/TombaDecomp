#include "common.h"

extern s32 D_8009BC64;

/* Select a reverb type, setting the extra mode flag for negative inputs. */
s16 SsUtSetReverbType(s16 type) {
    s32 flag = 0;
    s16 mode = type;

    if (type < 0) {
        flag = 1;
        mode = -type;
    }
    if ((u16)mode < 10) {
        D_8009BC60 = 1;
        D_8009BC64 = flag ? (s16)(mode | 0x100) : mode;
        if (!mode)
            SpuSetReverb(0);
        SpuSetReverbModeParam(&D_8009BC60);
        return mode;
    }
    return -1;
}

/* Return the selected reverb mode including its flag. */
s16 SsUtGetReverbType(void) {
    return D_8009BC64;
}
