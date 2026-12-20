#include "retail_sound.h"

void SsUtSetReverbFeedback(s16);
void SsUtSetReverbDelay(s16);

/* Pass the controller value to the reverb feedback setting. */
void func_8006D56C(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtSetReverbFeedback(value);
}

/* Pass the controller value to the reverb delay setting. */
void func_8006D590(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtSetReverbDelay(value);
}

/* Pass the controller value to the reverb delay setting. */
void func_8006D5B4(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtSetReverbDelay(value);
}
