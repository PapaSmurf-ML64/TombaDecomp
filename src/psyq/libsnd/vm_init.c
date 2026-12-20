#include "retail_sound.h"

extern s32 SpuInitMalloc(s32 entries, u32 *table);
extern void _SsVmKeyOffNow(u8);
extern u32 D_8009B588[];

extern s16 D_8009B74A[][26], D_8009B750[];
extern s16 D_8009B756[], D_8009B758[], D_8009B75A[], D_8009B75C[];
extern u8 D_8009B752[];
extern s16 D_8009B766[], D_8009B768[], D_8009B76A[], D_8009B76C[];
extern s16 D_8009B772[], D_8009B774[], D_8009B776[], D_8009B778[];

/* Initialize the sample banks, voice state, SPU registers and mixer defaults. */
void _SsVmInit(s32 voices) {
    u16 i;

    _spu_setInTransfer(0);
    D_8009C8FC = 0;
    SpuInitMalloc(32, D_8009B588);
    for (i = 0; i < 192; i++)
        D_8009E4B8[i] = 0;
    for (i = 0; i < 24; i++)
        D_8009BC80[i] = 0;
    D_800A32B0 = 0;
    for (i = 0; i < 16; i++)
        D_8009E4A8[i] = 0;
    {
        u16 limit = (u8)voices;

        if (limit >= 24)
            D_8009CA00 = 24;
        else
            D_8009CA00 = limit;
    }
    for (i = 0; i < D_8009CA00; i++) {
        u16 reg = i * 8;

        /* Each voice occupies 52 bytes in the software table. */
        D_8009B74A[i][0] = 24;
        D_8009B756[i * 26] = -1;
        D_8009B748[i].unk0 = 255;
        D_8009B763[i][0] = 0;
        D_8009B74C[i * 26] = 0;
        D_8009B74E[i][0] = 0;
        D_8009B758[i * 26] = 0;
        D_8009B75A[i * 26] = 0;
        D_8009B75C[i * 26] = 255;
        D_8009B750[i * 26] = 0;
        D_8009B752[i * 52] = 64;
        D_8009B764[i][0] = 0;
        D_8009B766[i * 26] = 0;
        D_8009B768[i * 26] = 0;
        D_8009B76A[i * 26] = 0;
        D_8009B770[i][0] = 0;
        D_8009B772[i * 26] = 0;
        D_8009B774[i * 26] = 0;
        D_8009B776[i * 26] = 0;
        D_8009B778[i * 26] = 0;
        D_8009B76C[i * 26] = 0;

        D_8009764C[reg + 3] = 0x200;
        /* Group the remaining register writes with key-off to keep the register base live. */
        do {
            D_8009764C[reg + 2] = 0x1000;
            D_8009764C[reg + 4] = 0x80FF;
            D_8009764C[reg + 0] = 0;
            D_8009764C[reg + 1] = 0;
            D_8009764C[reg + 5] = 0x4000;
            D_8009E4A2 = i;
            _SsVmKeyOffNow(1);
        } while (0);
    }
    D_8009BC68 = 0x3FFF;
    D_8009BC6A = 0x3FFF;
    D_8009B690 = 0;
    D_8009B692 = 0;
    D_800A3344 = 0;
    D_8009B694 = 0;
    D_8009B696 = 0;
    D_8009BC60 = 0;
    D_8009BC64 = 0;
    D_8009EB50 = 0;
    D_8009C964 = 0;
    D_8009C990 = 128;
    _SsVmFlush();
}
