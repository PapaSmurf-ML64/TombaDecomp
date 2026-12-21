#include "common.h"

typedef struct {
    u32 mask;
    u16 values[32];
} ReverbRegs;

typedef struct {
    u32 mask;
    s32 mode;
    s16 depthLeft, depthRight;
    s32 delay;
    s32 feedback;
} ReverbAttr;

extern ReverbRegs D_80097D00[];

s32 _SpuIsInAllocateArea_(u32 address);
void _spu_setReverbAttr(ReverbRegs *attr);
s32 SpuClearReverbWorkArea(s32 mode);
void _spu_FsetRXX(s32 reg, u32 value, s32 shift);

/* Configure reverb mode, preset registers, delay, feedback and depth. */
s32 SpuSetReverbModeParam(void *settings) {
    ReverbAttr *attr = settings;
    ReverbRegs param;
    u32 mask;
    s32 all;
    s32 mode;
    s32 clearWorkArea;
    s32 modeSet;
    s32 delaySet;
    s32 feedbackSet;
    s32 reverbWasOn;

    reverbWasOn = 0;
    modeSet = 0;
    delaySet = 0;
    clearWorkArea = 0;
    mask = attr->mask;
    feedbackSet = 0;
    all = mask == 0;
    param.mask = 0;

    if (all || (mask & 0x1)) {
        mode = attr->mode;
        if (mode & 0x100) {
            mode &= ~0x100;
            clearWorkArea = 1;
        }
        if ((u32)mode >= 10 || _SpuIsInAllocateArea_(D_80097CB0[mode])) {
            return -1;
        }
        modeSet = 1;
        D_800977F8 = mode;
        {
            s32 cur = D_800977F8;
            D_800977F0 = D_80097CB0[cur];
            {
                u8 *src = (u8 *)&D_80097D00[cur];
                u8 *dst = (u8 *)&param;
                s32 n = sizeof(param) - 1;
                do {
                    *dst++ = *src++;
                } while (--n != -1);
            }
        }
        switch (D_800977F8) {
        case 7:
            D_80097804 = 127;
            D_80097800 = 127;
            break;
        case 8:
            D_80097804 = 0;
            D_80097800 = 127;
            break;
        default:
            D_80097804 = 0;
            D_80097800 = 0;
            break;
        }
    }

    if (all || (mask & 0x8)) {
        s32 cur = D_800977F8;
        if (cur < 9) {
            if (cur >= 7) {
                s32 delay, d1, d2;
                delaySet = 1;
                if (!modeSet) {
                    u8 *src = (u8 *)&D_80097D00[D_800977F8];
                    u8 *dst = (u8 *)&param;
                    s32 n = sizeof(param) - 1;
                    do {
                        *dst++ = *src++;
                    } while (--n != -1);
                    param.mask = 0x0C011C00;
                }
                delay = attr->delay;
                d1 = (delay << 13) / 127;
                d2 = (delay << 12) / 127;
                D_80097800 = delay;
                param.values[10] = d1 - param.values[0];
                param.values[11] = d2 - param.values[1];
                param.values[12] = param.values[13] + d2;
                param.values[16] = param.values[17] + d2;
                param.values[26] = param.values[28] + d2;
                param.values[27] = param.values[29] + d2;
            }
        }
    }

    if (all || (mask & 0x10)) {
        s32 cur = D_800977F8;
        if (cur < 9) {
            if (cur >= 7) {
                s32 feedback;
                feedbackSet = 1;
                if (!modeSet) {
                    if (!delaySet) {
                        u8 *src = (u8 *)&D_80097D00[D_800977F8];
                        u8 *dst = (u8 *)&param;
                        s32 n = sizeof(param) - 1;
                        do {
                            *dst++ = *src++;
                        } while (--n != -1);
                        param.mask = 0x80;
                    } else {
                        param.mask |= 0x80;
                    }
                }
                feedback = attr->feedback;
                D_80097804 = feedback;
                param.values[7] = (feedback * 0x8100) / 127;
            }
        }
    }

    if (modeSet) {
        /* Keep the SPU register base in $a0 and control value in $v1 to match retail allocation. */
        register volatile u16 *spu __asm__("a0") = D_80097C48;
        reverbWasOn = (spu[0x1AA / 2] >> 7) & 1;
        if (reverbWasOn) {
            register u32 ctrl __asm__("v1") = spu[0x1AA / 2];
            spu[0x1AA / 2] = ctrl & ~0x80;
        }
    }
    if (!modeSet) {
        if (all || (mask & 0x2)) {
            D_80097C48[0x184 / 2] = attr->depthLeft;
            D_800977FC = attr->depthLeft;
        }
        if (all || (mask & 0x4)) {
            D_80097C48[0x186 / 2] = attr->depthRight;
            D_800977FE = attr->depthRight;
        }
    } else {
        D_80097C48[0x184 / 2] = 0;
        D_80097C48[0x186 / 2] = 0;
        D_800977FC = 0;
        D_800977FE = 0;
    }

    if (modeSet || delaySet || feedbackSet) {
        _spu_setReverbAttr(&param);
    }
    if (clearWorkArea) {
        SpuClearReverbWorkArea(D_800977F8);
    }
    if (modeSet) {
        _spu_FsetRXX(209, D_800977F0, 0);
        if (reverbWasOn) {
            /* Keep the SPU register base in $v0 to match retail control-register write. */
            register volatile u16 *spu __asm__("v0") = D_80097C48;
            spu[0x1AA / 2] |= 0x80;
        }
    }
    return 0;
}
