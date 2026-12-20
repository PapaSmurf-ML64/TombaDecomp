#include "common.h"
#include "retail_sound.h"

/* Clear the release mode flag and set the release rate. */
void _SsSetNrpnVabAttr10(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    s16 adsr[9];

    SsUtGetVagAtr(bank, program, tone, &attr);
    _SsUtResolveADSR(attr.adsr1, attr.adsr2, adsr);
    adsr[7] = 0;
    adsr[4] = value;
    _SsUtBuildADSR(adsr, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(bank, program, tone, &attr);
}
