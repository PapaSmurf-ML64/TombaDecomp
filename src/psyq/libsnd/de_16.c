#include "common.h"
#include "retail_sound.h"

/* Set both reverb depths to the controller value. */
void _SsSetNrpnVabAttr16(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtSetReverbDepth(value, value);
}
