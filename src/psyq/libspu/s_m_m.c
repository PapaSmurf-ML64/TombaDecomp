#include "retail_sound.h"

extern s32 D_80097C78;

#define BLOCKS ((SoundBlock *)D_80097CAC)
#define FREE 0x80000000
#define TAIL 0x40000000
#define ADDRESS 0x0FFFFFFF

/* Allocate sound RAM from a free block or the unused tail of the table. */
s32 SpuMalloc(s32 size) {
    s32 i = 0;
    s32 index = -1;
    u32 reserved;
    s32 aligned, next, shift;
    u32 savedAddress, savedSize;

    if (!D_800977EC) {
        reserved = 0;
    } else {
        reserved = (0x10000 - D_800977F0) << D_80097C70;
    }
    aligned = size;
    if (size & ~D_80097C78) {
        aligned += D_80097C78;
    }
    shift = D_80097C70;
    size = aligned;
    size >>= shift;
    size <<= shift;

    if (BLOCKS[0].address & TAIL) {
        index = 0;
    } else {
        _spu_gcSPU();
        for (; i < D_80097CA4; i++) {
            if ((BLOCKS[i].address & TAIL) ||
                ((BLOCKS[i].address & FREE) && BLOCKS[i].size >= size)) {
                index = i;
                break;
            }
        }
    }
    if (index == -1) {
        return -1;
    }
    if (BLOCKS[index].address & TAIL) {
        if (index >= D_80097CA4 || BLOCKS[index].size - reserved < size) {
            return -1;
        }
        next = index + 1;
        /* Reload the address after checking the size. */
        BLOCKS[next].address =
            ((((volatile SoundBlock *)BLOCKS)[index].address & ADDRESS) + size) | TAIL;
        BLOCKS[next].size = BLOCKS[index].size - size;
        D_80097CA8 = next;
        BLOCKS[index].address &= ADDRESS;
        BLOCKS[index].size = size;
        _spu_gcSPU();
        return BLOCKS[index].address;
    }
    if (BLOCKS[index].size > size && D_80097CA8 < D_80097CA4) {
        u32 nextAddress = BLOCKS[index].address + size;
        /* Adding the byte offset first preserves the operand order. */
        SoundBlock *end = (SoundBlock *)(D_80097CA8 * sizeof(SoundBlock) + (u32)D_80097CAC);
        u32 remainder = BLOCKS[index].size;

        savedAddress = end->address;
        savedSize = end->size;
        end->address = nextAddress | FREE;
        end->size = remainder - size;
        D_80097CA8++;
        end[1].address = savedAddress;
        end[1].size = savedSize;
    }
    BLOCKS[index].address &= ADDRESS;
    BLOCKS[index].size = size;
    _spu_gcSPU();
    return BLOCKS[index].address;
}
