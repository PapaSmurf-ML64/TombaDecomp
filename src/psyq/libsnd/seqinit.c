#include "retail_sound.h"

extern char D_800162D4[], D_800162EC[];

/* Reset a sequence track and derive its timing from the input header. */
s32 _SsInitSoundSeq(s16 seq, s16 bank, u8 *data) {
    SeqTrack *s = D_800A2798[seq];
    s32 i, high, tempo, remainder;
    u32 ticks;

    s->bank = bank;
    s->resolution = 0;
    s->unk13 = 0;
    s->unk14 = 0;
    s->unk29 = 0;
    s->unk15 = 0;
    s->unk16 = 0;
    s->unk2A = 0;
    s->currentChannel = 0;
    s->unk7C = 0;
    s->unk80 = 0;
    s->unk84 = 0;
    s->unk72 = 0;
    s->iteration = 0;
    s->playing = 0;
    s->delay = 0;
    s->unk27 = 0;
    s->unk28 = 0;
    s->unk10 = 0;
    s->unk11 = 0;
    *(s16 *)&s->unkA8 = 0;
    for (i = 0; i < 16; i++) {
        s->program[i] = i;
        s->pan[i] = 64;
        s->volume[i] = 127;
    }
    s->unk6E = 1;
    s->cursor = data;
    if (*s->cursor == 'S' || *s->cursor == 'p') {
        s->cursor += 7;
        if (*s->cursor++ != 1) {
            printf(D_800162D4);
            return -1;
        }
    } else {
        printf(D_800162EC);
        return 0;
    }
    high = *s->cursor++;
    s->resolution = *s->cursor++ | (high << 8);
    {
        s32 a = *s->cursor++;
        s32 b = *s->cursor++;
        s32 c = *s->cursor++;
        s->unk84 = (a << 16) | (b << 8) | c;
    }
    tempo = 60000000 / s->unk84;
    remainder = 60000000 % s->unk84;
    if (remainder > (s32)((u32)s->unk84 >> 1)) {
        s->unk84 = tempo + 1;
    } else {
        s->unk84 = tempo;
    }
    s->tempo = s->unk84;
    s->cursor += 2;
    s->delay = s->unk7C = _SsReadDeltaValue(seq, 0);
    s->start = s->cursor;
    s->unkC = s->cursor;

    ticks = s->resolution * (u32)s->unk84;
    if (ticks * 10 < (D_800A15C8 * 60)) {
        s->increment = s->unk6E = D_800A15C8 * 600 / ticks;
    } else {
        s->unk6E = -1;
        s->increment = s->resolution * (u32)s->unk84 * 10 / (D_800A15C8 * 60);
        if (s->resolution * (u32)s->unk84 * 10 % (D_800A15C8 * 60) > D_800A15C8 * 30) {
            s->increment++;
        }
    }
    s->unk72 = s->increment;
    return 0;
}
