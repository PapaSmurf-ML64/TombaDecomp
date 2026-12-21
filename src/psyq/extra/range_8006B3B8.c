#include "retail_pad.h"

extern void (*D_80097514)(PadState *);

/* Handle a controller transfer timeout or error and retry or reset state. */
void func_8006B3B8(PadState *pad) {
    (*(s32 *)&pad->unk4A[2])++;
    if (pad->stage != 0) {
        if (pad->stage == 1) {
            if (pad->unk4A[0] < 2) {
                pad->unk4A[0]++;
                return;
            }
            pad->status = 2;
            pad->stage = 0xFF;
            return;
        }
        if (pad->unk4A[0] < 4) {
            pad->unk4A[0]++;
            return;
        }
        if (pad->status != 0) {
            D_80097514(pad);
        }
    }
    if (pad->response[0] != 0xF3) {
        pad->result[0] = 0xFF;
        pad->result[1] = 0;
        pad->type = 0;
    }
}
