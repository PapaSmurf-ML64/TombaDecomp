#include "common.h"

void _spu_gcSPU(void);

/* Mark a matching allocation free, then run the sound RAM collector. */
void SpuFree(u32 address) {
    typedef struct { u32 address, size; } Block;
    Block *entry;
    s32 i;

    for (i = 0; i < D_80097CA4; i++) {
        entry = &((Block *)D_80097CAC)[i];
        if (entry->address & 0x40000000) {
            break;
        }
        if (entry->address == address) {
            entry->address = address | 0x80000000;
            break;
        }
    }
    _spu_gcSPU();
}
