#include "common.h"

/* Unpack the rates, sustain level and mode flags of a tone envelope. */
void _SsUtResolveADSR(u16 first, u16 second, s16 *adsr) {
    adsr[5] = first & 0x8000;
    adsr[6] = second & 0x8000;
    adsr[8] = second & 0x4000;
    adsr[7] = second & 0x20;
    adsr[0] = (first >> 8) & 0x7F;
    adsr[1] = (first >> 4) & 15;
    adsr[2] = first & 15;
    adsr[3] = (second >> 6) & 0x7F;
    adsr[4] = second & 31;
}

/* Pack the tone envelope, omitting the release mode bit as in retail. */
void _SsUtBuildADSR(s16 *adsr, u16 *first, u16 *second) {
    u16 a = 0, b = 0;

    if (adsr[5]) {
        a |= 0x8000;
    }
    if (adsr[6]) {
        b |= 0x8000;
    }
    if (adsr[8]) {
        b |= 0x4000;
    }
    a |= (adsr[0] << 8) & 0x7F00;
    a |= (adsr[1] << 4) & 0xF0;
    a |= adsr[2] & 15;
    b |= (adsr[3] << 6) & 0x1FC0;
    b |= adsr[4] & 31;
    *first = a;
    *second = b;
}
