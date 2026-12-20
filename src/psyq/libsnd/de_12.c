#include "common.h"
#include "retail_sound.h"

/* Set the sustain direction flag for controller values 1 through 127. */
void _SsSetNrpnVabAttr12(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    s16 adsr[9];

    SsUtGetVagAtr(bank, program, tone, &attr);
    /* Retail skips _SsUtResolveADSR here, leaving other envelope fields unset. */
    if (value > 0 && value < 64) {
        adsr[8] = 0;
    } else if (value >= 64 && value < 128) {
        adsr[8] = 1;
    }
    _SsUtBuildADSR(adsr, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(bank, program, tone, &attr);
}
