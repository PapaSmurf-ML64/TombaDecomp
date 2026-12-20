#include "common.h"

/* Clear the status word of each 32-byte stream header in the range. */
void init_ring_status(u32 first, u32 count) {
    u32 i;
    u32 *entry;

    for (i = 0; i < count; i++) {
        entry = D_800A326C + (i + first) * 8;
        *entry = 0;
    }
}
