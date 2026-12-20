#include "retail_pad.h"

/* Reset the active pad and clear its six mappings. */
void func_8006AB4C(PadState *pad) {
    s32 i;

    if (pad->status) {
        u8 *p = pad->alignment;

        pad->status = 0;
        pad->stage = 0;
        pad->unkE6 = 0;
        pad->send = 0;
        pad->receive = 0;
        pad->unkE3 = 0;
        pad->unkE4 = 0;
        pad->unkE6 = 0; /* The original reset clears this field twice. */
        pad->unkE9 = 0;
        pad->count = 0;
        pad->buffer = 0;
        pad->table = 0;
        pad->entries = 0;
        for (i = 0; i < 6; i++) {
            *p++ = 255;
        }
    }
}
