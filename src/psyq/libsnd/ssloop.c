#include "common.h"
#include "retail_sound.h"

/* Set the track loop count and reset the number of loops completed. */
void SsSetLoop(s16 seq, s16 sep, s16 count) {
    SeqTrack *track = &D_800A2798[seq][sep];

    track->repeat = count;
    track->iteration = 0;
}

/* Read the track's playback state. */
s16 SsIsEos(s16 seq, s16 sep) {
    SeqTrack *track = &D_800A2798[seq][sep];

    return track->playing;
}
