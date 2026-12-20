#include "common.h"

typedef void (*DmaHandler)(void);

extern s32 D_800977DC;
extern s32 D_80097C44;
/* Keep the callback clears ordered before DMA callback removal. */
extern volatile DmaHandler D_80097C84;

DmaHandler _SpuDataCallback(DmaHandler handler);
s32 CloseEvent(s32 event);
s32 DisableEvent(s32 event);

/* Unregister callbacks and shut down the transfer event if active. */
void SpuQuit(void) {
    if (D_80097C44 == 1) {
        D_80097C44 = 0;
        EnterCriticalSection();
        D_80097C80 = 0;
        D_80097C84 = 0;
        _SpuDataCallback(0);
        CloseEvent(D_800977DC);
        DisableEvent(D_800977DC);
        ExitCriticalSection();
    }
}
