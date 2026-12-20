#include "common.h"

extern u8 D_8009E499, D_8009E48A, D_8009E498, D_8009E494;
extern u16 D_80097650[];

/* Look up the current note and fine adjustment, then scale by octave. */
u16 note2pitch(void) {
    s16 fine = D_8009E499;
    s16 key = D_8009E48A + 60 - D_8009E498;
    s16 octave, semitone;
    s32 offset;
    u16 pitch;

    fine /= 8;
    octave = key / 12;
    semitone = key % 12;
    if ((u16)fine > 15) {
        fine = 15;
    }
    offset = semitone * 16;
    pitch = D_80097650[offset + (u16)fine];
    octave -= 5;
    if (octave > 0) {
        pitch <<= octave;
    } else if (octave < 0) {
        pitch >>= -octave;
    }
    return pitch;
}

/* Apply the selected tone's tuning and convert a note to pitch. */
u16 note2pitch2(u16 note, u16 fine) {
    /* Integer addition keeps the tone offset before the table base. */
    u8 *tone = (u8 *)((D_8009E494 + D_8009E48F * 16) * 32 + (u32)D_8009C9F4);
    s16 adjust = (fine + tone[5]) / 8;
    s16 carry = 0;
    s16 key, octave, semitone;
    s32 offset;
    u16 pitch;

    if (adjust >= 16) {
        carry = 1;
        adjust -= 16;
    }
    key = carry + (note + 60 - tone[4]);
    octave = key / 12;
    semitone = key % 12;
    offset = semitone * 16;
    pitch = D_80097650[offset + adjust];
    octave -= 5;
    if (octave > 0) {
        pitch <<= octave;
    } else if (octave < 0) {
        pitch >>= -octave;
    }
    return pitch;
}
