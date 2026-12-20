#include "common.h"

typedef void (*DMACallbackFn)(void);
typedef DMACallbackFn (*DMASetter)(s32 channel, DMACallbackFn callback);

extern volatile u32 *D_800974DC;
extern DMACallbackFn D_800974E0[8];
extern volatile u32 *D_80097500;
extern const char D_80016264[], D_80016280[];

void trapIntrDMA(void);
DMACallbackFn setIntrDMA(s32 channel, DMACallbackFn callback);
void func_800689A8(DMACallbackFn *slots, s32 count);

/* Clear the DMA callback table and install the interrupt handler. */
DMASetter startIntrDMA(void) {
    func_800689A8(D_800974E0, 8);
    *D_800974DC = 0;
    InterruptCallback(3, trapIntrDMA);
    return setIntrDMA;
}

/* Acknowledge each pending DMA channel, dispatch its callback and report errors. */
void trapIntrDMA(void) {
    u32 pending;
    s32 i;

    while ((pending = (*D_800974DC >> 24) & 0x7F)) {
        for (i = 0; pending && i < 7; i++, pending >>= 1) {
            if (pending & 1) {
                *D_800974DC &= 0xFFFFFF | (1U << (i + 24));
                if (D_800974E0[i]) {
                    D_800974E0[i]();
                }
            }
        }
    }
    if ((*D_800974DC & 0xFF000000) == 0x80000000 || (*D_800974DC & 0x8000)) {
        printf(D_80016264, *D_800974DC);
        for (i = 0; i < 7; i++) {
            printf(D_80016280, i, D_80097500[i * 4]);
        }
    }
}

/* Replace the channel callback and update the corresponding DMA interrupt mask. */
DMACallbackFn setIntrDMA(s32 index, DMACallbackFn fn) {
    s32 channel = index;
    DMACallbackFn callback = fn;
    DMACallbackFn old = D_800974E0[channel];

    if (callback != old) {
        if (callback) {
            u32 status, mask;

            D_800974E0[channel] = callback;
            status = *D_800974DC & 0xFFFFFF;
            mask = (1U << (channel + 16)) | 0x800000;
            *D_800974DC = status | mask;
        } else {
            D_800974E0[channel] = 0;
            *D_800974DC = ((*D_800974DC & 0xFFFFFF) | 0x800000) & ~(1U << (channel + 16));
        }
    }
    return old;
}

/* Clear the requested number of DMA callback slots. */
void func_800689A8(DMACallbackFn *slots, s32 count) {
    u8 unused[8]; /* Preserve the original stack frame. */
    s32 i = count - 1;

    if (count) {
        do {
            *slots++ = 0;
        } while (--i != -1);
    }
}
