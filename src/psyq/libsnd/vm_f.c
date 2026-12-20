#include "common.h"

extern u16 D_8009E4BC[];
extern s32 D_8009EB9C;
extern void (*D_8009E740)(s32), (*D_8009E470)(s32);

/* Track silent voices and submit pending voice register and key changes. */
void _SsVmFlush(void) {
    s32 i;
    u32 silent;
    u16 *spu;

    D_8009EB9C = (D_8009EB9C + 1) & 15;
    D_800A3300[D_8009EB9C] = 0;
    for (i = 0; i < D_8009CA00; i++) {
        D_8009B74E[i][0] = D_8009764C[i * 8 + 6];
        if (!D_8009B74E[i][0])
            D_800A3300[D_8009EB9C] |= 1 << i;
    }
    /* Silence history has 16 slots, but only the first 15 are tested. */
    if (!D_8009EB50) {
        silent = ~0;
        for (i = 0; i < 15; i++)
            silent &= D_800A3300[i];
        for (i = 0; i < D_8009CA00; i++) {
            if (silent & (1 << i)) {
                if (D_8009B763[i][0] == 2)
                    SpuSetNoiseVoice(0, 0xFFFFFF);
                D_8009B763[i][0] = 0;
            }
        }
    }
    D_8009B690 &= ~D_800A3344;
    D_8009B692 &= ~D_800A3346;
    for (i = 0; i < 24; i++) {
        if (D_8009B764[i][0])
            D_8009E740(i);
        if (D_8009B770[i][0])
            D_8009E470(i);
    }
    for (i = 0; i < 24; i++) {
        if (D_8009BC80[i] & 1) {
            D_8009764C[i * 8] = D_8009E4B8[i * 8];
            D_8009764C[i * 8 + 1] = D_8009E4B8[i * 8 + 1];
        }
        if (D_8009BC80[i] & 4)
            D_8009764C[i * 8 + 2] = D_8009E4BC[i * 8];
        if (D_8009BC80[i] & 8)
            D_8009764C[i * 8 + 3] = D_8009E4BE[i * 8];
        if (D_8009BC80[i] & 16) {
            D_8009764C[i * 8 + 4] = D_8009E4B8[i * 8 + 4];
            D_8009764C[i * 8 + 5] = D_8009E4B8[i * 8 + 5];
        }
        D_8009BC80[i] = 0;
    }
    spu = D_8009764C;
    spu[0x18C / 2] = D_800A3344;
    spu[0x18E / 2] = D_800A3346;
    spu[0x188 / 2] = D_8009B690;
    spu[0x18A / 2] = D_8009B692;
    spu[0x198 / 2] = D_8009B694;
    spu[0x19A / 2] = D_8009B696;
    D_800A3344 = 0;
    D_800A3346 = 0;
    D_8009B690 = 0;
    D_8009B692 = 0;
}
