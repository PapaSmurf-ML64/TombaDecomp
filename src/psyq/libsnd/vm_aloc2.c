#include "retail_sound.h"

extern u32 D_800A3300[];
extern u16 D_8009E4BE[], D_8009E4C0[], D_8009E4C2[];

/* Initialize the selected voice's sample address and envelope registers. */
void _SsVmDoAllocate(void) {
    s32 i;
    /* Preserve the original eight-byte local frame. */
    u8 unused[8];

    D_8009E488.offset = D_8009E488.voice * 8;
    D_8009E488.index = D_8009E488.tone + D_8009E488.group * 16;
    D_8009B748[D_8009E488.voice].level = 0x7FFF;
    for (i = 0; i < 16; i++)
        D_800A3300[i] &= ~(1 << D_8009E488.voice);

    /* Keep the dirty flag in each arm so the envelope loads follow the address update. */
    if ((D_8009E488.sample & 1) > 0) {
        D_8009E4BE[D_8009E488.offset] =
            *(u16 *)&D_8009C9E0[(D_8009E488.sample - 1) / 2][12];
        D_8009BC80[D_8009E488.voice] |= 8;
    } else {
        D_8009E4BE[D_8009E488.offset] =
            *(u16 *)&D_8009C9E0[(D_8009E488.sample - 1) / 2][14];
        D_8009BC80[D_8009E488.voice] |= 8;
    }
    D_8009E4C0[D_8009E488.offset] =
        *(u16 *)&D_8009C9F4[D_8009E488.group * 16 + D_8009E488.tone][16];
    D_8009E4C2[D_8009E488.offset] =
        *(u16 *)&D_8009C9F4[D_8009E488.group * 16 + D_8009E488.tone][18] + D_8009C8FC;
    D_8009BC80[D_8009E488.voice] |= 0x30;
}
