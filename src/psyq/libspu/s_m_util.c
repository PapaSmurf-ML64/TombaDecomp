#include "retail_sound.h"

#define BLOCKS ((SoundBlock *)D_80097CAC)

/* Test whether any allocated sound RAM reaches the requested address or higher. */
s32 _SpuIsInAllocateArea(u32 address) {
    s32 i;
    SoundBlock *entry;
    u32 start;

    if (!BLOCKS) {
        return 0;
    }
    for (i = 0; ; i++) {
        entry = &BLOCKS[i];
        if (entry->address & 0x80000000) {
            continue;
        }
        if (entry->address & 0x40000000) {
            break;
        }
        start = entry->address & 0x0FFFFFFF;
        if (start >= address) {
            return 1;
        }
        if (start + entry->size > address) {
            return 1;
        }
    }
    return 0;
}

/* Apply the same test to an address expressed in SPU units. */
s32 _SpuIsInAllocateArea_(u32 address) {
    s32 i;
    SoundBlock *entry;
    u32 start;

    address <<= D_80097C70;
    if (!BLOCKS) {
        return 0;
    }
    for (i = 0; ; i++) {
        entry = &BLOCKS[i];
        if (entry->address & 0x80000000) {
            continue;
        }
        if (entry->address & 0x40000000) {
            break;
        }
        start = entry->address & 0x0FFFFFFF;
        if (start >= address) {
            return 1;
        }
        if (start + entry->size > address) {
            return 1;
        }
    }
    return 0;
}
