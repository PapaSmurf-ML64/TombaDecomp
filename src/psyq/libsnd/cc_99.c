#include "common.h"
#include "retail_sound.h"

/* Save and restore loop positions or set the high parameter byte. */
void _SsContNrpn2(s16 seq, s16 sep, u8 value) {
    SeqTrack *track = &D_800A2798[seq][sep];

    switch (value) {
    case 20:
        track->unk16 = value;
        track->unk27 = 1;
        track->delay = _SsReadDeltaValue(seq, sep);
        track->unkC = track->cursor;
        break;
    case 30:
        track->unk16 = value;
        if (!track->unk28) {
            track->unk10 = 0;
            track->delay = _SsReadDeltaValue(seq, sep);
        } else if (track->unk28 < 127) {
            track->unk28--;
            track->delay = _SsReadDeltaValue(seq, sep);
            if (track->unk28) {
                track->cursor = track->unkC;
            } else {
                track->unk10 = 0;
            }
        } else {
            _SsReadDeltaValue(seq, sep);
            track->delay = 0;
            track->cursor = track->unkC;
        }
        break;
    default:
        track->unk16 = value;
        track->unk2A++;
        track->delay = _SsReadDeltaValue(seq, sep);
        break;
    }
}
