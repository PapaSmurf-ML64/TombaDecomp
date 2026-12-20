#include "common.h"
#include "retail_sound.h"

/* Store the tone mode and switch reverb off for 0 or on for 4. */
void _SsSetNrpnVabAttr1(s16 bank, s16 program, s16 tone, NrpnTone attr, s32 unused, u8 value) {
    SsUtGetVagAtr(bank, program, tone, &attr);
    attr.fields[1] = value;
    SsUtSetVagAtr(bank, program, tone, &attr);
    if (value == 0) {
        func_80070864();
    } else if (value == 4) {
        func_80070884();
    }
}
