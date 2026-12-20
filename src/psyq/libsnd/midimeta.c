#include "retail_sound.h"

/* Decode a three-byte tempo, update track timing and read the next event delay. */
void _SsGetMetaEvent(s16 seq, s16 sep, u8 event) {
    SeqTrack *track = &D_800A2798[seq][sep];
    s32 high = *track->cursor++;
    s32 middle = *track->cursor++;
    s32 low = *track->cursor++;
    s32 duration = (high << 16) | (middle << 8) | low;
    u32 rate;
    u32 increment;
    u32 remainder;

    track->tempo = 60000000 / duration;
    rate = track->resolution * track->tempo;
    if (rate * 10 < D_800A15C8 * 60) {
        track->increment = track->unk6E = D_800A15C8 * 600 / rate;
    } else {
        track->unk6E = -1;
        increment = track->resolution * track->tempo * 10 / (D_800A15C8 * 60);
        track->increment = increment;
        remainder = track->resolution * track->tempo * 10 % (D_800A15C8 * 60);
        if (remainder > D_800A15C8 * 30) {
            track->increment = increment + 1;
        }
    }
    track->delay = _SsReadDeltaValue(seq, sep);
}
