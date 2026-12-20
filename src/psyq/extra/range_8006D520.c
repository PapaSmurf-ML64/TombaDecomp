#include "retail_sound.h"

s16 SsUtSetReverbType(s16);

/* Pass the controller value to the reverb type setting. */
void func_8006D520(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtSetReverbType(value);
}
