#include "common.h"

/* Timer 2 hardware registers. */
#define TIMER2_COUNT (*(volatile u16 *)0x1F801120)
#define TIMER2_MODE (*(volatile u16 *)0x1F801124)
#define TIMER2_TARGET (*(volatile u16 *)0x1F801128)

extern u32 D_8009FD80, D_8009B6A4;

/* Check the interval, allowing one wrap and accounting for the clock divider. */
s32 func_8006B4EC(void) {
    u32 now = TIMER2_COUNT;

    if (now < D_8009B6A4) {
        if (TIMER2_TARGET)
            now += TIMER2_TARGET;
        else
            now += 0x10000;
    }
    if (TIMER2_MODE & 0x200)
        return now - D_8009B6A4 >= D_8009FD80;
    return ((now - D_8009B6A4) >> 3) >= D_8009FD80;
}
