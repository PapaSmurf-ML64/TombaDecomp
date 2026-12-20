#include "common.h"

/* Release all sectors of a claimed frame and advance the ring index. */
s32 StFreeRing(void *data) {
    s32 first;
    s32 i;
    s16 *header;
    s16 count;

    /* The ring stores all 8-word headers before the 504-word sector payloads. */
    first = ((u32 *)data - (D_800A326C + D_800A3340 * 8)) / 504;
    header = (s16 *)(D_800A326C + first * 8);
    count = header[3];
    if (header[0] != 4) {
        return 1;
    }
    for (i = 0; i < count; i++) {
        s16 *entry = (s16 *)(D_800A326C + (i + first) * 8);
        entry[0] = 0;
    }
    D_800A188C = i + first;
    return 0;
}
