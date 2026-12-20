#include "common.h"
#include "retail_sound.h"

/* Stop the track's voices and clear its playback state and pause request. */
void _SsSndPause(s16 seq, s16 sep) {
    SeqTrack *track = &D_800A2798[seq][sep];

    _SsVmSeqKeyOff(seq | ((u16)sep << 8));
    track->playing = 0;
    D_800A2798[seq][sep].flags &= ~2;
}
