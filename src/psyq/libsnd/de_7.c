#include "common.h"
#include "retail_sound.h"

/* Update the sustain level in the tone envelope. */
void _SsSetNrpnVabAttr7(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    s16 adsr[9];

    SsUtGetVagAtr(bank, program, tone, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, adsr);
    adsr[2] = value;
    _SsUtBuildADSR(adsr, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(bank, program, tone, &attr);
}
