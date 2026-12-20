#include "common.h"

extern DataCallback D_8009761C;
extern s32 D_80097628;
void _SsStart(s32 useTimer);

INCLUDE_ASM("asm/nonmatchings/psyq/libsnd/ssstart", _SsStart);

/* Start ticking with a timer. */
void SsStart(void) {
    _SsStart(1);
}

/* Allow vertical blank to supply sequence ticks. */
void SsStart2(void) {
    _SsStart(0);
}

/* Chain the saved interrupt handler before the sequence callback. */
void _SsTrapIntrVSync(void) {
    if (D_80097620)
        D_80097620();
    D_8009761C();
}

/* Deliver one tick for every two interrupts. */
void _SsSeqCalledTbyT_1per2(void) {
    if (!D_80097628) {
        D_80097628 = 1;
    } else {
        D_80097628 = 0;
        D_8009761C();
    }
}
