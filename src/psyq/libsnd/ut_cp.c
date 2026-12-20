#include "retail_sound.h"

/* Queue a pitch change if the voice still holds the requested note. */
s32 SsUtChangePitch(s32 input, s16 bank, s16 program, s16 note,
                    s16 unused, s16 newNote, s16 fine) {
    s16 voice = input;

    if ((u16)input >= 24)
        goto fail;
    if (D_8009B748[voice].bank != bank || D_8009B748[voice].program != program ||
        D_8009B748[voice].note != note)
        goto fail;
    _SsVmVSetUp(D_8009B748[voice].bank, D_8009B748[voice].program);
    D_8009E488.track = 33;
    D_8009E488.voice = voice;
    D_8009E488.tone = D_8009B748[voice].tone;
    D_8009E4BC[voice * 8] = note2pitch2(newNote, fine);
    D_8009BC80[voice] |= 4;
    return 0;
fail:
    return -1;
}
