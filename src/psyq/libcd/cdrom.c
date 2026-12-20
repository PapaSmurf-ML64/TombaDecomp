#include "common.h"

/* Configure the stream ring buffer and reset its state. */
void StSetRing(void *buffer, s32 sectors) {
    D_800A326C = buffer;
    D_800A3340 = sectors;
    StClearRing();
}
