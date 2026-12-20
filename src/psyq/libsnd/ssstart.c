#include "common.h"

extern DataCallback D_8009761C;
extern s32 D_80097628;

s32 func_8006E628(u32 id);
s32 func_8006E4F0(u32 id, u16 target, s32 options);
void _SsTrapIntrVSync(void);
void _SsSeqCalledTbyT_1per2(void);

/* Set the sequence tick rate and install the requested interrupt handler. */
void _SsStart(s32 useTimer) {
    s32 i;
    u32 counter;
    u16 target;

    /* Preserve the delay before reconfiguring the timer. */
    for (i = 1000; --i >= 0;)
        ;
    counter = 0xF2000002;
    D_80097614.vblank = 0;
    D_80097626 = 6;
    D_80097625 = 0;
    D_80097620 = 0;
    target = 17640;
    switch (D_80097614.rate) {
    case 0:
        D_80097626 = 127;
        return;
    case 5:
        D_80097626 = 0;
        if (!useTimer) {
            D_80097614.vblank = 1;
        } else {
            counter = 0xF2000003;
            target = 1;
        }
        break;
    case 3:
        target = 35280;
        break;
    case 2:
        break;
    default:
        if (D_80097614.manual)
            return;
        if (D_80097614.rate < 70) {
            target = 2116800 / D_80097614.rate;
            D_80097614.half++;
        } else {
            target = 4233600 / D_80097614.rate;
        }
        break;
    }
    if (D_80097614.vblank) {
        EnterCriticalSection();
        VSyncCallback(D_8009761C);
    } else {
        EnterCriticalSection();
        func_8006E628(counter);
        func_8006E4F0(counter, target, 0x1000);
        if (!D_80097626) {
            D_80097620 = InterruptCallback(0, 0);
            InterruptCallback(D_80097626, _SsTrapIntrVSync);
        } else {
            InterruptCallback(D_80097626, D_80097625 ? _SsSeqCalledTbyT_1per2 : D_8009761C);
        }
    }
    ExitCriticalSection();
}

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
