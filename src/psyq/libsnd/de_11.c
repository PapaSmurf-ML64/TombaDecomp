#include "common.h"
#include "retail_sound.h"

/* Set the release mode flag and the release rate. */
void _SsSetNrpnVabAttr11(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    s16 adsr[9];

    SsUtGetVagAtr(bank, program, tone, &attr);
    /* Retail skips _SsUtResolveADSR here, leaving other envelope fields unset. */
    adsr[7] = 1;
    adsr[4] = value;
    _SsUtBuildADSR(adsr, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(bank, program, tone, &attr);
}
