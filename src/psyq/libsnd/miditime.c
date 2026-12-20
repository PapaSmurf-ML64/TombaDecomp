#include "retail_sound.h"

/* Decode a variable-length event delta and add its scaled duration to the track. */
s32 _SsReadDeltaValue(s16 seq, s16 sep) {
    SeqTrack *track = &D_800A2798[seq][sep];
    s32 delta = *track->cursor++;
    u8 byte;
    s32 scaled;

    if (!delta) {
        return 0;
    }
    if (delta & 0x80) {
        delta &= 0x7F;
        do {
            byte = *track->cursor++;
            delta = (delta << 7) + (byte & 0x7F);
        } while (byte & 0x80);
    }
    scaled = delta * 10;
    track->unk80 += scaled;
    return scaled;
}
