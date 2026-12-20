#include "common.h"
#include "retail_sound.h"
void _SsVmDamperOn(void);

/* Enable the damper for controller values of 64 or more. */
void _SsContDamper(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];

    if (value < 64) {
        func_80070C80();
    } else {
        _SsVmDamperOn();
    }
    track->delay = _SsReadDeltaValue(seq, sep);
}
