#include "common.h"

extern volatile u8 *D_80096340, *D_8009634C;

/* Remove both stream callbacks and clear the two control bytes. */
void StUnSetRing(void) {
    EnterCriticalSection();
    CdDataCallback(0);
    CdReadyCallback(0);
    *D_80096340 = 0;
    *D_8009634C = 0;
    ExitCriticalSection();
}
