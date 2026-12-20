#include "common.h"

/* Clear the completion flag when a transfer is in progress. */
void _spu_setInTransfer(s32 active) {
    if (active == 1) {
        D_80097C7C = 0;
    } else {
        D_80097C7C = 1;
    }
}

/* Report whether the transfer is still in progress. */
s32 _spu_getInTransfer(void) {
    return D_80097C7C != 1;
}
