#include "common.h"

extern volatile u16 D_8009C7C0[];

/* Update the selected voice bits in the queued or live register pair. */
u32 _SpuSetAnyVoice(s32 on, u32 voices, s32 low, s32 high) {
    u32 mask;

    /* Separate reads keep the index calculations local to each register bank. */
    if (D_80097C40 & 1) {
        u32 upper = (D_8009C7C0[high] & 0xFF) << 16;
        mask = D_8009C7C0[low] | upper;
    } else {
        u32 upper = (D_80097C48[high] & 0xFF) << 16;
        mask = D_80097C48[low] | upper;
    }

    switch (on) {
    case 1:
        if (D_80097C40 & 1) {
            D_8009C7C0[low] |= voices;
            D_8009C7C0[high] |= (voices >> 16) & 0xFF;
            D_8009780C |= 1 << ((low - 198) >> 1);
        } else {
            D_80097C48[low] |= voices;
            D_80097C48[high] |= (voices >> 16) & 0xFF;
        }
        mask |= voices & 0xFFFFFF;
        break;
    case 0:
        if (D_80097C40 & 1) {
            D_8009C7C0[low] &= ~voices;
            D_8009C7C0[high] &= ~((voices >> 16) & 0xFF);
            D_8009780C |= 1 << ((low - 198) >> 1);
        } else {
            D_80097C48[low] &= ~voices;
            D_80097C48[high] &= ~((voices >> 16) & 0xFF);
        }
        mask &= ~(voices & 0xFFFFFF);
        break;
    }
    return mask & 0xFFFFFF;
}
