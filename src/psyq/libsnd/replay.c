#include "common.h"
#include "retail_sound.h"

/* Mark the track as playing and clear its replay request. */
void _SsSndReplay(s16 seq, s16 sep) {
    SeqTrack *track = &D_800A2798[seq][sep];

    track->playing = 1;
    D_800A2798[seq][sep].flags &= ~8;
}
