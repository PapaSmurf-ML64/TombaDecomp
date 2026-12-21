#include "retail_pad.h"

extern s32 func_80069C98(PadState *pad);
extern s32 func_80069CD0(PadState *pad, u8 *buf);

/* Process responses from the controller capability query stages. */
s32 func_80069B4C(PadState *pad) {
    switch (pad->stage) {
    case 2:
        pad->unkE3 = pad->response[3];
        pad->unkE4 = pad->response[4];
        pad->unkE6 = 0;
        pad->unkE9 = pad->response[5];
        pad->count = pad->response[6];
        pad->size = 0;
        break;
    case 3:
        {
            u8 *r = pad->response;
            s32 hi = r[4];
            s32 lo = r[5];
            pad->index = 0;
            pad->unkE6 = lo + (hi << 8);
        }
        break;
    case 4:
        pad->size += ((pad->response[4] + 3) & ~3) + 8;
        if (++pad->index < pad->count)
            return 0;
        if (func_80069C98(pad) > 128) {
            pad->stage = 0xFE;
            pad->status = 2;
        } else {
            pad->stage = 0xFF;
            func_80069CD0(pad, pad->storage);
            pad->stage = 2;
        }
        return 0;
    }
    return 1;
}
