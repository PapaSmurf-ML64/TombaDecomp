#include "common.h"

extern s32 D_800977F8, D_80097800, D_80097804;
extern u16 D_8009783E;

void _spu_init(s32 mode);
void _spu_FiDMA(void);
void _spu_FsetRXX(s32 reg, u32 value, s32 shift);
void SpuStart(void);

/* Initialize the SPU and reset the reverb, allocation and transfer state. */
void _SpuInit(s32 mode) {
    s32 i;
    u16 *voice;
    u16 initial;

    ResetCallback();
    _spu_init(mode);
    initial = 0xC000;
    if (mode == 0) {
        /* The split names the last element of the voice table. */
        i = 23;
        voice = &D_8009783E;
        do {
            *voice-- = initial;
        } while (--i >= 0);
    }
    SpuStart();
    D_800977E8 = 0;
    D_800977EC = 0;
    D_800977F8 = 0;
    D_800977FC = 0;
    D_800977FE = 0;
    D_80097800 = 0;
    D_80097804 = 0;
    D_800977F0 = D_80097CB0[0];
    _spu_FsetRXX(209, D_800977F0, 0);
    D_80097CA4 = 0;
    D_80097CA8 = 0;
    D_80097CAC = 0;
    D_800977E4 = 0;
    D_80097C64 = 0;
    D_800977E0 = 0;
    D_8009780C = 0;
    D_80097808 = 0;
    D_80097C40 = 0;
}

/* Register the DMA handler and enable the transfer event once. */
void SpuStart(void) {
    if (D_80097C44 == 0) {
        D_80097C44 = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        D_800977DC = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_800977DC);
        ExitCriticalSection();
    }
}
