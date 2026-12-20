#include "common.h"
#include "retail_sound.h"

/* Reset the channel program, volume, pan and registered parameter bytes. */
void _SsContResetAll(s16 seq, s16 sep, u8 unused) {
    SeqTrack *track = &D_800A2798[seq][sep];

    func_80070864();
    func_80070C80();
    track->program[track->currentChannel] = track->currentChannel;
    track->unk13 = 0;
    track->unk14 = 0;
    track->volume[track->currentChannel] = 127;
    track->pan[track->currentChannel] = 64;
    track->delay = _SsReadDeltaValue(seq, sep);
}
