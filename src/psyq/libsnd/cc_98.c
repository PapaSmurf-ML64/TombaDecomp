#include "common.h"
#include "retail_sound.h"

/* Set the loop count or low parameter byte and dispatch controller 40. */
void _SsContNrpn1(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];

    if (track->unk27 == 1 && !track->unk10) {
        track->unk28 = value;
        track->unk27 = 0;
        track->unk10 = 1;
    } else if (track->unk16 != 30 && track->unk16 != 20) {
        track->unk15 = value;
        track->unk27 = 0;
        track->unk2A++;
    }
    if (track->unk16 == 40 && D_800A2820[seq][sep]) {
        D_800A2820[seq][sep](seq, sep, value);
    }
    track->delay = _SsReadDeltaValue(seq, sep);
}
