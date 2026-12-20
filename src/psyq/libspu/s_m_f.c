#include "retail_sound.h"

/* Mark a matching allocation free, then run the sound RAM collector. */
void SpuFree(u32 address) {
    SoundBlock *entry;
    s32 i;

    for (i = 0; i < D_80097CA4; i++) {
        entry = &((SoundBlock *)D_80097CAC)[i];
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
