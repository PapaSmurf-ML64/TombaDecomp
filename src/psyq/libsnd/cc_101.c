#include "common.h"
#include "retail_sound.h"

/* Save the high registered parameter byte and count the update. */
void _SsContRpn2(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];

    track->unk14 = value;
    track->unk29++;
    track->delay = _SsReadDeltaValue(seq, sep);
}
