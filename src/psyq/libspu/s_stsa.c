#include "common.h"

extern u16 D_80097C60;

u32 _spu_FsetRXXa(s32 reg, u32 address);

/* Keep a valid transfer address in SPU units and return the byte address. */
u32 SpuSetTransferStartAddr(u32 address) {
    if (address < 0x1010 || address > 0x7FFF8) {
        return 0;
    }
    D_80097C60 = _spu_FsetRXXa(-1, address);
    return (u32)D_80097C60 << D_80097C70;
}
