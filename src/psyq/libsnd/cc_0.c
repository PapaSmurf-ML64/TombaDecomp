#include "common.h"
#include "retail_sound.h"

/* Read the bank number from the sequence and advance the cursor. */
void _SsContBankChange(s16 seq, s16 sep, u8 unused) {
    SeqTrack *track = &D_800A2798[seq][sep];
    u8 **cursor = &track->cursor;

    track->bank = *(*cursor)++;
    track->delay = _SsReadDeltaValue(seq, sep);
}
