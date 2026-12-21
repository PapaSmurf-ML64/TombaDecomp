#include "retail_sound.h"

/* Recompute a matching voice's pitch for the supplied bend value. */
s16 _SsVmPBVoice(s16 voice, s16 id, s16 bank, s16 program, u16 bend) {
    s16 delta = bend - 64;
    u16 toneIdx;
    u16 note;
    u16 baseNote;
    u16 fine;
    s32 prod1;
    s32 prod2;

    if (D_8009B748[voice].track == id &&
        D_8009B748[voice].bank == bank &&
        D_8009B748[voice].program == program) {
        toneIdx = D_8009B748[voice].tone + (D_8009E488.group << 4);
        baseNote = D_8009B748[voice].note;
        if (delta > 0) {
            prod1 = delta * D_8009C9F4[toneIdx][13];
            note = baseNote + prod1 / 63;
            fine = (prod1 % 63) * 2;
        } else if (delta < 0) {
            prod2 = delta * D_8009C9F4[toneIdx][12];
            note = baseNote + prod2 / 64 - 1;
            fine = (prod2 % 64) * 2 + 127;
        } else {
            note = baseNote;
            fine = 0;
        }
        D_8009E488.tone = D_8009B748[voice].tone;
        D_8009E488.voice = voice;
        D_8009E4BC[voice * 8] = note2pitch2(note, fine);
        D_8009BC80[voice] |= 4;
        return 1;
    }
    return 0;
}

/* Count the voices updated for this pitch bend. */
s32 _SsVmPitchBend(s16 id, s16 bank, s16 program, u16 bend) {
    s16 voice;
    s32 count = 0;

    _SsVmVSetUp(bank, program);
    D_8009E49E[0] = id;
    for (voice = 0; voice < D_8009CA00; voice++) {
        count += _SsVmPBVoice(voice, id, bank, program, bend);
    }
    return count;
}
