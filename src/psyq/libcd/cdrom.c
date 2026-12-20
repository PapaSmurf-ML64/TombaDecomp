#include "common.h"

extern u32 *D_800A326C;
extern u32 D_800A3340;
void StClearRing(void);

/* Configure the stream ring buffer and reset its state. */
void StSetRing(u32 *buffer, u32 sectors) {
    D_800A326C = buffer;
    D_800A3340 = sectors;
    StClearRing();
}
