#include "retail_sound.h"

/* Read a controller value and dispatch it, handling bank selection locally. */
void _SsSetControlChange(s16 seq, s16 sep, u8 control) {
    SeqTrack *track = &D_800A2798[seq][sep];
    u8 value = *track->cursor++;

    switch (control) {
    case 0:
        track->bank = value;
        track->delay = _SsReadDeltaValue(seq, sep);
        break;
    case 6:
        D_8009B6C8(seq, sep, value);
        break;
    case 7:
        D_8009B6CC(seq, sep, value);
        break;
    case 10:
        D_8009B6D0(seq, sep, value);
        break;
    /* Controllers 11 and 64 use the same slot through separate cases. */
    case 11:
        D_8009B6D4(seq, sep, value);
        break;
    case 64:
        D_8009B6D4(seq, sep, value);
        break;
    case 91:
        D_8009B6E8(seq, sep, value);
        break;
    case 98:
        D_8009B6D8(seq, sep, value);
        break;
    case 99:
        D_8009B6DC(seq, sep, value);
        break;
    case 100:
        D_8009B6E0(seq, sep, value);
        break;
    case 101:
        D_8009B6E4(seq, sep, value);
        break;
    case 121:
        D_8009B6EC(seq, sep);
        break;
    default:
        track->delay = _SsReadDeltaValue(seq, sep);
        break;
    }
}
