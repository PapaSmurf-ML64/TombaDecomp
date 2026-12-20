#include "common.h"

extern u8 D_80097840[];

s32 _spu_t(s32 command, ...);
s32 WaitEvent(s32 event);

/* Clear the reverb area in synchronous transfers of up to 1024 bytes. */
s32 SpuClearReverbWorkArea(s32 mode) {
    u32 remaining, address, size;
    s32 savedMode, restoreMode = 0;
    s32 more;
    /* Keep the callback in a stack slot while the transfer handler runs. */
    volatile DataCallback savedCallback = 0;

    if ((u32)mode >= 10 || _SpuIsInAllocateArea_(D_80097CB0[mode])) {
        return -1;
    }
    if (mode == 0) {
        remaining = 16U << D_80097C70;
        address = 0xFFF0U << D_80097C70;
    } else {
        remaining = (0x10000 - D_80097CB0[mode]) << D_80097C70;
        address = D_80097CB0[mode] << D_80097C70;
    }
    savedMode = D_80097C64;
    if (savedMode == 1) {
        D_80097C64 = 0;
        restoreMode = 1;
    }
    more = 1;
    if (D_80097C80) {
        savedCallback = D_80097C80;
        D_80097C80 = 0;
    }
    do {
        if (remaining > 1024) {
            size = 1024;
        } else {
            size = remaining;
            more = 0;
        }
        _spu_t(2, address);
        _spu_t(1);
        _spu_t(3, D_80097840, size);
        WaitEvent(D_800977DC);
        remaining -= 1024;
        address += 1024;
    } while (more);
    if (restoreMode) {
        D_80097C64 = savedMode;
    }
    if (savedCallback) {
        D_80097C80 = savedCallback;
    }
    return 0;
}
