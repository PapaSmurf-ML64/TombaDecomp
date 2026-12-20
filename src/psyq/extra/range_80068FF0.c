#include "common.h"

extern void (*D_80097538)(void);
extern volatile u32 *D_80097570;

/* Test the mask and status bits and call the optional interrupt callback. */
s32 func_80068FF0(void) {
    if (!(D_80097570[1] & 1))
        return 0;
    if (!(D_80097570[0] & 1))
        return 0;
    if (D_80097538)
        D_80097538();
    return 1;
}
