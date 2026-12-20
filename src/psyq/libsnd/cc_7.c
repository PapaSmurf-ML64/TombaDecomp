#include "common.h"
#include "retail_sound.h"

/* Apply and save the new channel volume. */
void _SsContMainVol(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];
    u8 channel = track->currentChannel;

    _SsVmSetVol(seq | ((u16)sep << 8), track->bank, track->program[channel],
                value, track->pan[channel]);
    track->volume[channel] = value;
    track->delay = _SsReadDeltaValue(seq, sep);
}
