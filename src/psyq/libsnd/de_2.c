#include "common.h"
#include "retail_sound.h"

/* Update tone attribute byte 6 from the controller value. */
void _SsSetNrpnVabAttr2(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtGetVagAtr(bank, program, tone, &attr);
    attr.fields[6] = value;
    SsUtSetVagAtr(bank, program, tone, &attr);
}
