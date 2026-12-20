#include "retail_sound.h"


#define BLOCKS ((SoundBlock *)D_80097CAC)
#define FREE 0x80000000
#define TAIL 0x40000000
#define REMOVED 0x2FFFFFFF
#define ADDRESS 0x0FFFFFFF

/* Coalesce adjacent free blocks and compact the allocation table. */
void _spu_gcSPU(void) {
    s32 i, j;
    u32 address, size;

    for (i = 0; i <= D_80097CA8; ) {
        if (BLOCKS[i].address & FREE) {
            j = i + 1;
            do {
                if (BLOCKS[j].address == REMOVED) {
                    j++;
                    continue;
                }
                break;
            } while (1);
            if ((BLOCKS[j].address & FREE) &&
                (BLOCKS[j].address & ADDRESS) == (BLOCKS[i].address & ADDRESS) + BLOCKS[i].size) {
                BLOCKS[j].address = REMOVED;
                BLOCKS[i].size += BLOCKS[j].size;
                continue;
            }
        }
        i++;
    }
    for (i = 0; i <= D_80097CA8; i++) {
        if (!BLOCKS[i].size) {
            BLOCKS[i].address = REMOVED;
        }
    }
    for (i = 0; i <= D_80097CA8; i++) {
        if (BLOCKS[i].address & TAIL) {
            break;
        }
        for (j = i + 1; j <= D_80097CA8; j++) {
            if (BLOCKS[j].address & TAIL) {
                break;
            }
            if ((BLOCKS[j].address & ADDRESS) < (BLOCKS[i].address & ADDRESS)) {
                address = BLOCKS[i].address;
                size = BLOCKS[i].size;
                BLOCKS[i].address = BLOCKS[j].address;
                BLOCKS[i].size = BLOCKS[j].size;
                BLOCKS[j].address = address;
                BLOCKS[j].size = size;
            }
        }
    }
    for (i = 0; i <= D_80097CA8; i++) {
        if (BLOCKS[i].address & TAIL) {
            break;
        }
        if (BLOCKS[i].address == REMOVED) {
            BLOCKS[i].address = BLOCKS[D_80097CA8].address;
            BLOCKS[i].size = BLOCKS[D_80097CA8].size;
            D_80097CA8 = i;
            break;
        }
    }
    for (i = D_80097CA8 - 1; i >= 0; i--) {
        if (!(BLOCKS[i].address & FREE)) {
            break;
        }
        BLOCKS[i].address = (BLOCKS[i].address & ADDRESS) | TAIL;
        BLOCKS[i].size += BLOCKS[D_80097CA8].size;
        D_80097CA8 = i;
    }
}
