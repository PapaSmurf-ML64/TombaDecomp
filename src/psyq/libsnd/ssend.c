#include "common.h"

typedef void (*SeqCallback)(void);
extern s32 D_80097618;
extern SeqCallback D_80097620;
extern u8 D_80097624, D_80097625, D_80097626;
SeqCallback VSyncCallback(SeqCallback);

/* Detach the sequence tick callback and mark the timer idle. */
void SsEnd(void) {
    if (!D_80097618) {
        D_80097625 = 0;
        if (D_80097626 != 127) {
            EnterCriticalSection();
            if (D_80097624) {
                VSyncCallback(0);
                D_80097624 = 0;
            } else if (!D_80097626) {
                InterruptCallback(0, D_80097620);
                D_80097620 = 0;
            } else {
                InterruptCallback(6, 0);
            }
            ExitCriticalSection();
            D_80097626 = 127;
        }
    }
}
