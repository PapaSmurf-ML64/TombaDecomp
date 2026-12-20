#include "common.h"

extern volatile u32 *D_80096408;
extern volatile u32 *D_8009640C;
extern u32 D_80096410;
extern s32 D_80096414;
extern const u8 D_800161E8[];

void v_wait(s32 target, s32 frames);

/* Query the blank count or elapsed ticks, or wait for the requested blank. */
s32 VSync(s32 mode) {
    s32 target, frames;
    u32 status = *D_80096408;
    s32 elapsed = (*D_8009640C - D_80096410) & 0xFFFF;

    if (mode < 0) {
        return D_800974D4;
    }
    if (mode == 1) {
        return elapsed;
    }
    if (mode > 0) {
        s32 base = D_80096414;
        base--;
        target = base + mode;
    } else {
        target = D_80096414;
    }
    frames = 0;
    if (mode > 0) {
        frames = mode - 1;
    }
    v_wait(target, frames);
    status = *D_80096408;
    v_wait(D_800974D4 + 1, 1);
    if (status & 0x400000) {
        while (!((status ^ *D_80096408) & 0x80000000)) {
        }
    }
    D_80096414 = D_800974D4;
    D_80096410 = *D_8009640C;
    return elapsed;
}

/* Poll the vertical blank count and restore pad and counter settings on timeout. */
void v_wait(s32 target, s32 frames) {
    volatile s32 timeout = frames << 15;

    while ((s32)D_800974D4 < target) {
        if (--timeout == -1) {
            puts(D_800161E8);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            break;
        }
    }
}
