#include "common.h"
#include "retail_sound.h"

/* Apply the same reverb depth to both channels. */
void _SsContExternal(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];

    SsUtSetReverbDepth(value, value);
    track->delay = _SsReadDeltaValue(seq, sep);
}
