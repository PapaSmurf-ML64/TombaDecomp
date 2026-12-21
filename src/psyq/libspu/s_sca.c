#include "common.h"

typedef struct {
    u32 mask;
    s16 mvolLeft, mvolRight;
    s16 mvolmodeLeft, mvolmodeRight;
    s16 mvolxLeft, mvolxRight;
    s16 cdVolLeft, cdVolRight;
    s32 cdReverb;
    s32 cdMix;
    s16 extVolLeft, extVolRight;
    s32 extReverb;
    s32 extMix;
} SpuCommonAttr;

/* Configure SPU master, CD and external audio volumes and control flags. */
void SpuSetCommonAttr(void *settings) {
    SpuCommonAttr *attr = settings;
    /* Keep mask/all in $t1/$t2 and the SPU register base in $v0 to match retail allocation. */
    u16 volL = 0;
    u16 volR = 0;
    register u32 mask __asm__("t1") = attr->mask;
    register s32 all __asm__("t2") = mask == 0;
    u16 mode;
    u16 tmp;
    register volatile u16 *spu __asm__("v0");

    if (all || (mask & 0x1)) {
        if (all || (mask & 0x4)) {
            switch (attr->mvolmodeLeft) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
            default:
                volL = attr->mvolLeft;
                mode = 0;
                break;
            }
        } else {
            volL = attr->mvolLeft;
            mode = 0;
        }
        if (mode != 0) {
            /* Keep the left volume sample in $a3 so volL stays in $a2. */
            register s32 mvol __asm__("a3") = attr->mvolLeft;
            if (mvol > 127) {
                volL = 127;
            } else if (mvol < 0) {
                volL = 0;
            } else {
                volL = attr->mvolLeft;
            }
        }
        tmp = volL & 0x7FFF;
        D_80097C48[0x180 / 2] = tmp | mode;
    }

    if (all || (mask & 0x2)) {
        if (all || (mask & 0x8)) {
            switch (attr->mvolmodeRight) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
            default:
                volR = attr->mvolRight;
                mode = 0;
                break;
            }
        } else {
            volR = attr->mvolRight;
            mode = 0;
        }
        if (mode != 0) {
            if (attr->mvolRight > 127) {
                volR = 127;
            } else if (attr->mvolRight < 0) {
                volR = 0;
            } else {
                volR = attr->mvolRight;
            }
        }
        tmp = volR & 0x7FFF;
        D_80097C48[0x182 / 2] = tmp | mode;
    }

    if (all || (mask & 0x40)) {
        D_80097C48[0x1B0 / 2] = attr->cdVolLeft;
    }
    if (all || (mask & 0x80)) {
        D_80097C48[0x1B2 / 2] = attr->cdVolRight;
    }
    if (all || (mask & 0x400)) {
        D_80097C48[0x1B4 / 2] = attr->extVolLeft;
    }
    if (all || (mask & 0x800)) {
        D_80097C48[0x1B6 / 2] = attr->extVolRight;
    }
    if (all || (mask & 0x100)) {
        if (attr->cdReverb == 0) {
            spu = D_80097C48;
            spu[0x1AA / 2] &= ~0x4;
        } else {
            spu = D_80097C48;
            spu[0x1AA / 2] |= 0x4;
        }
    }
    if (all || (mask & 0x200)) {
        if (attr->cdMix == 0) {
            spu = D_80097C48;
            spu[0x1AA / 2] &= ~0x1;
        } else {
            spu = D_80097C48;
            spu[0x1AA / 2] |= 0x1;
        }
    }
    if (all || (mask & 0x1000)) {
        if (attr->extReverb == 0) {
            spu = D_80097C48;
            spu[0x1AA / 2] &= ~0x8;
        } else {
            spu = D_80097C48;
            spu[0x1AA / 2] |= 0x8;
        }
    }
    {
        /* Keep the final mask test in $v0 so GCC does not clobber $t1 in place. */
        register u32 extBit __asm__("v0");
        if (all || (extBit = mask & 0x2000)) {
            if (attr->extMix == 0) {
                spu = D_80097C48;
                spu[0x1AA / 2] &= ~0x2;
            } else {
                spu = D_80097C48;
                spu[0x1AA / 2] |= 0x2;
            }
        }
    }
}
