#include "common.h"
#include "retail_sound.h"

/* Set the current channel's program and read the next event delay. */
void _SsSetProgramChange(s16 seq, s16 sep, u8 program) {
    SeqTrack *track = &D_800A2798[seq][sep];

    track->program[track->currentChannel] = program;
    track->delay = _SsReadDeltaValue(seq, sep);
}
