#include "common.h"

void SetDQA(s32);
void SetDQB(s32);

/* Set the depth cue slope and intercept for the near fog distance. */
void SetFogNear(s32 distance, s32 screen) {
    SetDQA((-320 * distance) / screen);
    SetDQB(0x1400000);
}
