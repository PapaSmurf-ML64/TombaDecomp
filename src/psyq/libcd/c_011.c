#include "common.h"

typedef struct {
    u8 minute, second, sector, unk3;
} StPosition;

extern volatile u8 *D_800963B0, *D_800963B8, *D_800963BC;
extern volatile u32 *D_800963C0, *D_800963C4, *D_800963C8, *D_800963CC, *D_800963D0, *D_800963E0;
extern char D_800161D0[];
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

/* Wait for a DMA channel to become idle, configure its interrupt and priority bits, and start a transfer. */
void dma_execute(u32 channel, u32 addr, u32 block_count, u32 block_size, u32 chcr, u8 intr,
                 u32 unused) {
    u32 i;
    volatile u32 dummy;
    volatile u32 *dma;

    /* Retail indexes the fixed hardware DMA channel block directly at 0x1F801080/0x1F801088. */
    for (i = 0; (*(volatile u32 *)(0x1F801088 + (channel << 4))) & 0x1000000; i++) {
        if (i == 0x10000) {
            printf(D_800161D0, *(volatile u32 *)(0x1F801088 + (channel << 4)));
            break;
        }
    }
    /* Keep the channel mask in $v0 and DICR pointer in $v1 with a non-volatile byte read so
     * reorg hoists the shared shift into the branch delay slot and jump2 merges the store and
     * dummy DICR read. */
    if (intr == 1) {
        register u32 mask __asm__("v0") = 1 << channel;
        register u8 *p __asm__("v1") = (u8 *)D_800963CC;
        ((volatile u8 *)p)[2] = p[2] | mask;
        dummy = *D_800963CC;
    } else {
        register u32 mask __asm__("v0") = 1 << channel;
        register u8 *p __asm__("v1") = (u8 *)D_800963CC;
        ((volatile u8 *)p)[2] = p[2] & ~mask;
        dummy = *D_800963CC;
    }
    /* Keep the DPCR bit in $v1 and shift/DPCR value in $a2 so sched1 schedules the DPCR bit
     * shift ahead of the DMA base setup and interleaves the block-count/size word into the
     * DPCR load delay slots without folding the +3 add into an ori. */
    {
        register u32 dpcr_bit __asm__("v1");
        register u32 val __asm__("a2");

        val = channel * 4;
        dpcr_bit = 1 << (val + 3);
        dma = (volatile u32 *)(0x1F801080 + (channel << 4));
        val = *D_800963C8;
        val |= dpcr_bit;
        *D_800963C8 = val;
        *dma = addr;
        dma++;
        *dma = (block_count << 16) | block_size;
        dma++;
    }
    while (!(*D_800963B0 & 0x40)) {
    }
    *dma = chcr;
    dummy = *dma;
}
