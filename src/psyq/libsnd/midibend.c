#include "common.h"
#include "retail_sound.h"

extern void _SsVmPitchBend(s16 id, s16 bank, u8 program, u8 bend);

/* Read the pitch bend value for the current channel and advance the track. */
void _SsSetPitchBend(s16 seq, s16 sep) {
    SeqTrack *track = &D_800A2798[seq][sep];
    u8 bend = *track->cursor++;

    /* Add the channel first to keep the original operand order. */
    _SsVmPitchBend(seq | ((u16)sep << 8), track->bank,
                   *(track->currentChannel + track->program), bend);
    track->delay = _SsReadDeltaValue(seq, sep);
}
