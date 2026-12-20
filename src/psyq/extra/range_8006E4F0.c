#include "common.h"

extern u32 D_80097634[];

/* Keep the mode and target accesses in device order. */
#define COUNTERS ((volatile RootCounter *)D_80097630)

/* Configure a root counter's target, clock source and interrupt mode. */
s32 func_8006E4F0(u32 id, u16 target, s32 options) {
    s32 index = id & 0xFFFF;
    s32 mode = 0x48;

    if (index >= 3)
        return 0;
    COUNTERS[index].mode = 0;
    COUNTERS[index].target = target;
    if ((u32)index < 2) {
        if (options & 0x10)
            mode |= 1;
        if (!(options & 1))
            mode |= 0x100;
    } else if (index == 2) {
        if (!(options & 1))
            mode |= 0x200;
    }
    if (options & 0x1000)
        mode |= 0x10;
    COUNTERS[index].mode = mode;
    return 1;
}

/* Read the selected hardware counter. */
s32 func_8006E58C(u32 id) {
    s32 index = id & 0xFFFF;

    if (index >= 3)
        return 0;
    return COUNTERS[index].count;
}

/* Enable the counter interrupt and report whether it is a hardware timer. */
s32 func_8006E5C4(u32 id) {
    s32 index = id & 0xFFFF;

    D_8009762C[1] |= D_80097634[index];
    return index < 3;
}
