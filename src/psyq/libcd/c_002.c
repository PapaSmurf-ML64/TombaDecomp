#include "common.h"

extern u32 D_800A15D0, D_800A15CC, D_8009CA08;
extern u32 D_8009C8AC;

void init_ring_status(u32 first, u32 count);

/* Reset the stream indices, header status words and counters. */
void StClearRing(void) {
    D_800A188C = 0;
    D_800A15D0 = 0;
    D_800A15CC = 0;
    D_8009CA08 = 0;
    init_ring_status(0, D_800A3340);
    D_8009C8AC = 0;
    D_8009BC74 = 0;
    D_8009B69C = 0;
}
