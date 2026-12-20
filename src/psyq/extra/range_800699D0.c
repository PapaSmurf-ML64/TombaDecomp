#include "common.h"

extern volatile u16 *D_80097574;
extern s32 func_8006B4EC(void);

/* Clear the controller interrupt and wait for acknowledgement to end. */
s32 func_800699D0(void) {
    volatile u32 *irq = D_80097570;
    volatile u16 *joy = D_80097574;

    *irq = ~0x80;
    if (joy[2] & 0x80) {
        do {
            if (func_8006B4EC()) {
                return 0;
            }
        } while (D_80097574[2] & 0x80);
    }
    D_80097574[5] |= 0x10;
    return 1;
}
