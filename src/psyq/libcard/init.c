#include "common.h"

void InitCARD2(s32 mode);
void StartCARD2(void);
void StopCARD2(void);
void _patch_card(void);
void _patch_card2(void);
void _ExitCard(void);

/* Initialize the card driver and apply both patches in a critical section. */
void InitCARD(s32 mode) {
    ChangeClearPAD(0);
    EnterCriticalSection();
    InitCARD2(mode);
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

/* Start card handling and reset the pad clear mode. */
void StartCARD(void) {
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

/* Stop the card driver, run its second patch and finish shutdown. */
void StopCARD(void) {
    StopCARD2();
    _patch_card2();
    _ExitCard();
}
