#include "retail_pad.h"

extern s32 (*D_8009752C)(PadState *);
extern void func_8006A2A4(PadState *pad);
extern s32 func_8006A2F8(PadState *pad);

/* Begin changing the controller mode and lock state. */
s32 func_8006A20C(PadState *pad, u8 mode, u8 lock) {
    u8 m;
    /* Keep a separate copy of mode across the callback in $s3; cse1 clears
     * the contradictory checks and post-cse2 jump_optimize removes the branch. */
    s32 b = 0;

    if (mode == 1) {
        if (mode != 1)
            b = 1;
    } else {
        if (mode == 1)
            b = 1;
    }
    m = mode;
    if (b)
        m = 0;
    if (D_8009752C(pad))
        return 0;
    pad->stage = 1;
    pad->send = func_8006A2A4;
    pad->receive = func_8006A2F8;
    pad->mode = mode;
    pad->lock = lock;
    pad->sameMode = (m == pad->unkE4);
    return 1;
}
