#include "common.h"

extern u32 D_800A32B8[];
extern s16 D_800A32B0;
extern void SpuFree(u32 address);

/* Free the SPU allocation of a loaded bank and release its slot. */
void SsVabClose(s16 bank) {
    if (bank >= 0 && bank < 16 && D_8009E4A8[bank] == 1) {
        SpuFree(D_800A32B8[bank]);
        D_8009E4A8[bank] = 0;
        D_800A32B0--;
    }
}
