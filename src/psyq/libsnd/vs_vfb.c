#include "common.h"

extern void _spu_setInTransfer(s32 active);

/* Mark a pending bank as loaded without transferring its body. */
s16 SsVabFakeBody(s16 bank) {
    if (bank >= 0 && bank <= 16 && D_8009E4A8[bank] == 2) {
        _spu_setInTransfer(0);
        D_8009E4A8[bank] = 1;
        return bank;
    }
    return -1;
}
