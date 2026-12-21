#include "common.h"

s32 _SpuIsInAllocateArea_(u32 address);

/* Enable or disable SPU reverb unless the reverb work area is allocated. */
s32 SpuSetReverb(s32 on) {
    /* Keep the SPU register base in $v0 and control halfword in $v1 to match retail allocation. */
    register volatile u16 *spu __asm__("v0");

    switch (on) {
    case 0:
        spu = D_80097C48;
        spu[0x1AA / 2] &= ~0x80;
        D_800977E8 = 0;
        break;
    case 1:
        if (D_800977EC != 1 && _SpuIsInAllocateArea_(D_800977F0)) {
            spu = D_80097C48;
            spu[0x1AA / 2] &= ~0x80;
            D_800977E8 = 0;
        } else {
            spu = D_80097C48;
            spu[0x1AA / 2] |= 0x80;
            D_800977E8 = on;
        }
        break;
    }
    return D_800977E8;
}
