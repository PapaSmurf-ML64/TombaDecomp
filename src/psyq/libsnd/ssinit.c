#include "common.h"

extern u16 D_800975E4[8], D_800975F4[16];
void _SsVmInit(s32 voices);

/* Initialize the SPU voices, common registers and sequence state. */
void _SsInit(void) {
    volatile u16 *reg;
    s32 i, j;

    /* Fixed SPU voice register banks, then the common register block. */
    reg = (volatile u16 *)0x1F801C00;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 8; j++)
            *reg++ = D_800975E4[j];
    }
    reg = (volatile u16 *)0x1F801D80;
    for (i = 0; i < 16; i++)
        *reg++ = D_800975F4[i];
    _SsVmInit(24);
    for (j = 0; j < 32; j++) {
        for (i = 15; i >= 0; i--)
            D_800A2820[j][i] = 0;
    }
    D_800A15C8 = 60;
    D_8009E46C = 0;
    D_8009C970 = 0;
}
