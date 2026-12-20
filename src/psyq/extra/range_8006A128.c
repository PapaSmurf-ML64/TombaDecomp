#include "retail_pad.h"

/* Send the six-byte mapping. */
void func_8006A128(PadState *pad) {
    pad->request.fields.command = 0x4D;
    pad->args = pad->mapping;
    pad->request.fields.argCount = 6;
}

/* Mark mappings that have fewer slots than their table entry requests. */
s32 func_8006A144(PadState *pad) {
    s32 i, j, count, needed;
    u8 *slot;

    i = 0;
    if (pad->unkE9) {
        do {
            slot = pad->mapping;
            count = 0;
            for (j = 5; j >= 0; j--) {
                if (*slot++ == i)
                    count++;
            }
            needed = pad->table[i * 5 + 2];
            slot = pad->mapping;
            if (!needed)
                needed = 1;
            for (j = 0; j < 6; j++) {
                if (*slot++ == i) {
                    if (count < needed) {
                        pad->alignment[j] = 0xFF;
                        count--;
                    } else {
                        pad->alignment[j] = i;
                    }
                }
            }
        } while (++i < pad->unkE9);
    }
    pad->stage = 0xFE;
    return 0;
}
