#include "retail_pad.h"

extern s32 (*D_8009752C)(PadState *);
extern void func_8006A128(PadState *pad);
extern s32 func_8006A144(PadState *pad);

/* Begin sending a six-byte actuator mapping to the controller. */
s32 func_8006A0C0(PadState *pad, u8 *mapping) {
    if (D_8009752C(pad))
        return 0;
    pad->stage = 1;
    pad->send = func_8006A128;
    pad->mapping = mapping;
    pad->receive = func_8006A144;
    return 1;
}
