#include "retail_pad.h"

extern s32 (*D_8009752C)(PadState *);
extern void func_80069DA4(PadState *pad);
extern s32 func_80069E4C(PadState *pad);

/* Assign aligned table buffers and start reading controller descriptors. */
s32 func_80069CD0(PadState *pad, u8 *buf) {
    s32 p;
    s32 ret;
    s32 status;

    if (!buf || pad->table || D_8009752C(pad))
        return 0;
    ret = 1;
    status = 4;
    /* Identical-arm branch collapses in jump2 while keeping ret and status setup
     * ahead of the buffer alignment shift in sched2. */
    if (pad == (PadState *)1)
        p = (s32)buf + 3;
    else
        p = (s32)buf + 3;
    p >>= 2;
    pad->status = status;
    pad->stage = 1;
    pad->send = func_80069DA4;
    p *= 4;
    pad->buffer = (u8 *)p;
    pad->receive = func_80069E4C;
    pad->index = 0;
    p += ((pad->unkE3 + 1) >> 1) * 4;
    pad->table = (u8 *)p;
    p += (pad->unkE9 * 5 + 3) & 0xFFC;
    pad->entries = (u8 *)p;
    return ret;
}
