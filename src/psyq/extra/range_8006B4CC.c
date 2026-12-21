#include "common.h"

/* Timer 2 hardware counter register. */
#define TIMER2_COUNT (*(volatile u16 *)0x1F801120)

extern u32 D_8009FD80, D_8009B6A4;

/* Record the timeout duration and current Timer 2 count. */
void func_8006B4CC(u32 limit) {
    u32 now = TIMER2_COUNT;

    D_8009FD80 = limit;
    D_8009B6A4 = now;
}
