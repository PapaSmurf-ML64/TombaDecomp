#include "common.h"

typedef struct {
    u8 minute, second, sector, unk3;
} StPosition;

extern volatile u8 *D_800963B0, *D_800963B8, *D_800963BC;
extern volatile u32 *D_800963C0, *D_800963C4, *D_800963D0, *D_800963E0;
extern u32 D_800963F8;
extern u16 *D_8009B2D8;
extern u32 D_8009BC78, D_8009C8AC, D_8009C95C, D_8009C960, D_8009C9FC, D_8009EB48;
extern u32 D_800A3028, D_800A3060;
extern u32 *D_800A3268;

void init_ring_status(u32 first, u32 count);
void func_80066D80(void);
void mem2mem(u32 *dst, const u32 *src, u32 count, u32 unused);
void dma_execute(u32 channel, u32 addr, u32 block_count, u32 block_size, u32 chcr, u8 intr,
                 u32 unused);

/* Handle a CD data-ready interrupt for streaming, transferring header and payload into the ring. */
void StCdInterrupt(void) {
    volatile u16 pad20;
    volatile u16 stat0;
    volatile u16 stat1;
    StPosition pos;
    u8 result[8];
    u32 i;
    u32 chcr;

    if (D_8009CA08 == 1) {
        return;
    }
    if (D_8009BC78 && (*D_800963D0 & 0x1000000)) {
        D_8009C8AC = 1;
        if (D_800A3028) {
            D_8009EB48++;
        }
        D_800963F8 = 1;
        return;
    }
    if (CdReady(1, result) == 5) {
        return;
    }
    stat0 = result[0];
    stat1 = result[1];
    if (stat0 & 4) {
        D_800963F8 = 3;
        return;
    }
    D_8009B2D8 = (u16 *)(D_800A326C + D_800A15CC * 8);
    if (D_8009B2D8[0] != 0) {
        if (D_800A3028) {
            D_8009EB48++;
        }
        D_800963F8 = 4;
        return;
    }
    *D_800963B0 = 0;
    *D_800963BC = 0;
    *D_800963B0 = 0;
    *D_800963BC = 0x80;
    *D_800963C0 = 0x20943;
    *D_800963C4 = 0x1323;
    if (!D_8009BC7C) {
        for (i = 0; i < 4; i++) {
            ((u8 *)&pos)[i] = *D_800963B8;
        }
        for (i = 0; i < 8; i++) {
            (void)*D_800963B8;
        }
    }
    chcr = 0x11000000;
    if (D_800A3028) {
        mem2mem((u32 *)D_8009B2D8, (u32 *)(D_800A3028 + (D_8009EB48 << 11)), 8, 0);
    } else {
        dma_execute(3, (u32)D_8009B2D8, 0, 8, chcr, 0, 0);
    }
    while (*D_800963E0 & 0x1000000) {
    }
    *(StPosition *)&D_8009B2D8[14] = pos;
    *D_800963C0 = 0x20843;
    *D_800963C4 = 0x1325;
    if (D_800A3060 == 1 && D_8009C960 != 0) {
        if (D_8009C960 != D_8009B2D8[4]) {
            D_8009B2D8[0] = 0;
            if (D_800A3028) {
                D_8009EB48++;
            }
            return;
        }
        D_800A3060 = 0;
    }
    if (*(volatile u16 *)D_8009B2D8 != 0x160 || ((D_8009B2D8[1] >> 10) & 0x1F) != D_8009C9FC) {
        if (D_800A3028) {
            D_8009EB48 = 0;
        } else {
            (void)*(volatile u16 *)D_8009B2D8;
        }
        D_800963F8 = 5;
        *(volatile u16 *)D_8009B2D8 = 0;
        return;
    }
    if (*(s16 *)&D_8009BC74 != D_8009B2D8[2] ||
        (D_8009B69C != 0 && D_8009B69C != D_8009B2D8[4])) {
        D_8009B69C = 0;
        D_8009BC74 = 0;
        init_ring_status(D_800A15D0, D_800A15CC - D_800A15D0);
        D_800A15CC = D_800A15D0;
        D_8009B2D8[0] = 0;
        if (D_800A3028) {
            D_8009EB48++;
        }
        D_800963F8 = 6;
        return;
    }
    if (D_8009B2D8[2] == 0) {
        D_8009B69C = *(volatile u16 *)&D_8009B2D8[4];
        D_8009BC74 = 0;
        if (D_800A302C != 0 && D_8009B69C >= D_800A302C) {
            D_8009B69C = 0;
            D_8009BC74 = 0;
            init_ring_status(D_800A15D0, D_800A15CC - D_800A15D0);
            D_800A15CC = D_800A15D0;
            D_8009B2D8[0] = 0;
            D_800A3060 = 1;
            if (D_8009C860) {
                D_8009C860();
            }
            if (D_800A3028) {
                D_8009EB48++;
            }
            D_800963F8 = 7;
            return;
        }
        if (D_800A3340 - D_800A15CC - 1 < D_8009B2D8[3]) {
            if (D_800A302C == 0) {
                D_8009B2D8[0] = 1;
                D_800A3060 = 1;
                if (D_8009C860) {
                    D_8009C860();
                }
                if (D_800A3028) {
                    D_8009EB48++;
                }
                D_800963F8 = 8;
                return;
            }
            if (*(s16 *)D_800A326C != 0) {
                D_8009B2D8[0] = 0;
                if (D_800A3028) {
                    D_8009EB48++;
                }
                D_800963F8 = 9;
                return;
            }
            D_8009B2D8[0] = 1;
            D_800A15CC = 0;
            for (i = 0; i < 8; i++) {
                D_800A326C[i] = ((u32 *)D_8009B2D8)[i];
            }
            D_8009B2D8 = (u16 *)D_800A326C;
        }
        D_800A15D0 = D_800A15CC;
    }
    D_800963F8 = 10;
    D_8009BC74++;
    D_800A3268 = D_800A326C + D_800A3340 * 8 + D_800A15CC * 504;
    if (D_8009BC78) {
        chcr = 0x11000000;
        *D_800963C0 = 0x20943;
        *D_800963C4 = 0x1323;
    } else {
        *D_800963C0 = 0x21020843;
        chcr = 0x11400100;
    }
    if (D_8009B2D8[3] - 1 == D_8009B2D8[2]) {
        D_8009CA08 = 1;
        if (D_800A3028) {
            mem2mem(D_800A3268, (u32 *)(D_800A3028 + (D_8009EB48 << 11) + 0x20), 0x1F8, 1);
            D_8009EB48++;
        } else {
            dma_execute(3, (u32)D_800A3268, 0, 0x1F8, chcr, 1, 0);
        }
        D_8009BC74 = 0;
        D_8009B69C = 0;
        D_8009C9FC = D_8009C95C;
    } else {
        if (D_800A3028) {
            mem2mem(D_800A3268, (u32 *)(D_800A3028 + (D_8009EB48 << 11) + 0x20), 0x1F8, 0);
            D_8009EB48++;
        } else {
            dma_execute(3, (u32)D_800A3268, 0, 0x1F8, chcr, 0, 0);
        }
    }
    *D_800963C4 = 0x1325;
    D_8009B2D8[0] = 3;
    D_800A15CC++;
    if (D_800A3028 && D_8009CA08) {
        func_80066D80();
    }
}

/* Copy a stream header or payload a word at a time. */
void mem2mem(u32 *dst, const u32 *src, u32 count, u32 unused) {
    u32 i;

    for (i = 0; i < count; i++)
        *dst++ = *src++;
}

/* NONMATCHING notes: best C variant 33/111 words differ (17 in the DPCR/DMA/BCR setup block). Putting dummy = *D_800963CC in both intr arms lets cross-jumping merge the DICR store and dummy read cleanly, and binding the DMA pointer to a1 matches the post-wait loop and epilogue; in the DPCR/DMA/BCR setup, GCC 2.7.2 sched1 splits the DMA base constant before priority calculation (beating the DPCR bit shift) and schedules the DPCR pointer load ahead of the DPCR bit shift instead of interleaving the block-count/size word. */
INCLUDE_ASM("asm/nonmatchings/psyq/libcd/c_011", dma_execute);
