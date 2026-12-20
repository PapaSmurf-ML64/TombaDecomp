#include "common.h"

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/c_011", StCdInterrupt);

/* Copy a stream header or payload a word at a time. */
void mem2mem(u32 *dst, const u32 *src, u32 count, u32 unused) {
    u32 i;

    for (i = 0; i < count; i++)
        *dst++ = *src++;
}

INCLUDE_ASM("asm/nonmatchings/psyq/libcd/c_011", dma_execute);
