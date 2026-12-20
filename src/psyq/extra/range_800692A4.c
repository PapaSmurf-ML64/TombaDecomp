#include "common.h"

extern s32 D_8009B2E0[];
void SysDeqIntRP(s32 priority, void *handler);

/* Restore automatic clearing and remove the interrupt handler. */
void func_800692A4(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, D_8009B2E0);
    ExitCriticalSection();
}
