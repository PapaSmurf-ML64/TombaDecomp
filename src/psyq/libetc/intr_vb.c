#include "common.h"

typedef void (*VBlankCallback)(void);
typedef VBlankCallback (*VBlankSetter)(s32 index, VBlankCallback callback);

extern VBlankCallback D_800974B4[8];
extern volatile u32 *D_800974D8;

void trapIntrVSync(void);
VBlankCallback setIntrVSync(s32 index, VBlankCallback callback);
void func_80068700(VBlankCallback *slots, s32 count);

/* Initialize the vertical blank handler and return its callback setter. */
VBlankSetter startIntrVSync(void) {
    *D_800974D8 = 0x107;
    D_800974D4 = 0;
    func_80068700(D_800974B4, 8);
    InterruptCallback(0, trapIntrVSync);
    return setIntrVSync;
}

/* Advance the vertical blank count and run each installed callback. */
void trapIntrVSync(void) {
    s32 i;

    D_800974D4++;
    for (i = 0; i < 8; i++) {
        if (D_800974B4[i]) {
            D_800974B4[i]();
        }
    }
}

/* Replace a callback only when it changes and return the old one. */
VBlankCallback setIntrVSync(s32 index, VBlankCallback callback) {
    VBlankCallback old = D_800974B4[index];

    if (callback != old) {
        D_800974B4[index] = callback;
    }
    return old;
}

/* Clear the requested number of callback slots. */
void func_80068700(VBlankCallback *slots, s32 count) {
    u8 unused[8]; /* Preserve the original stack frame. */
    s32 i = count - 1;

    if (count) {
        do {
            *slots++ = 0;
        } while (--i != -1);
    }
}
