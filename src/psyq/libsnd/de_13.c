#include "common.h"
#include "retail_sound.h"

/* Update tone byte 9 and rebuild the envelope. */
void _SsSetNrpnVabAttr13(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    s16 adsr[9];

    SsUtGetVagAtr(bank, program, tone, &attr);
    /* Retail skips _SsUtResolveADSR here, leaving all envelope fields unset. */
    attr.fields[9] = value;
    _SsUtBuildADSR(adsr, &attr.adsr1, &attr.adsr2);
    SsUtSetVagAtr(bank, program, tone, &attr);
}
