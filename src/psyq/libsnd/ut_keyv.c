#include "retail_sound.h"

void _SsVmDoAllocate(void);
void vmNoiseOn(u8 voice);
void _SsVmKeyOnNow(u8 mode, u16 pitch);
u16 note2pitch2(u16 note, u16 fine);

/* Load the program and tone for the requested voice and start noise or a pitched sample. */
s16 SsUtKeyOnV(s32 input, s16 bank, s32 programArg, s32 toneArg,
               s32 noteArg, s32 fineArg, s16 left, s16 right) {
    /* Separate the narrowed values to preserve register allocation. */
    u16 note = noteArg, fine = fineArg;
    s16 voice = input;
    s16 program = programArg;
    s16 tone = toneArg;
    s16 l = left, r = right;
    u8 volL = left, volR = right;
    u8 *programData, *toneData;

    if (D_8009C970 == 1) {
        return -1;
    }
    D_8009C970 = 1;
    if ((u16)input >= 24 || _SsVmVSetUp(bank, program)) {
        goto fail;
    }
    D_8009E488.track = 33;
    D_8009E488.note = note;
    D_8009E488.unk3 = fine;
    D_8009E488.tone = tone;
    if (l == r) {
        D_8009E488.pan = 64;
        D_8009E488.volume = volL;
    } else if (l > r) {
        D_8009E488.volume = volL;
        D_8009E488.pan = r * 64 / l;
    } else {
        D_8009E488.volume = volR;
        D_8009E488.pan = 127 - l * 64 / r;
    }
    /* Keep the offsets before the table addresses in both sums. */
    programData = (u8 *)(program * 16 + (u32)D_8009C9E0);
    D_8009E488.programVolume = programData[1];
    D_8009E488.programPan = programData[4];
    D_8009E488.count = programData[0];
    toneData = (u8 *)((D_8009E488.tone + D_8009E488.group * 16) * 32 + (u32)D_8009C9F4);
    D_8009E488.priority = toneData[0];
    D_8009E488.sample = *(s16 *)&toneData[22];
    D_8009E488.toneVolume = toneData[2];
    D_8009E488.tonePan = toneData[3];
    D_8009E488.unk10[0] = toneData[4];
    D_8009E488.unk10[1] = toneData[5];
    D_8009E488.mode = toneData[1];
    D_8009E488.unk10[2] = toneData[6];
    D_8009E488.unk10[3] = toneData[7];
    if (!D_8009E488.sample) {
    fail:
        D_8009C970 = 0;
        return -1;
    }
    D_8009E488.voice = voice;
    D_8009B748[voice].track = 33;
    D_8009B748[voice].bank = bank;
    D_8009B748[voice].group = D_8009E488.group;
    D_8009B748[voice].program = program;
    D_8009B748[voice].unk0 = D_8009E488.sample;
    D_8009B748[voice].tone = D_8009E488.tone;
    D_8009B748[voice].note = note;
    D_8009B748[voice].state = 1;
    D_8009B748[voice].age = 0;
    _SsVmDoAllocate();
    if (D_8009E488.sample == 255) {
        vmNoiseOn(voice);
    } else {
        _SsVmKeyOnNow(1, note2pitch2(note, fine));
    }
    D_8009C970 = 0;
    return voice;
}

/* Release a valid voice while holding the sound lock. */
s32 SsUtKeyOffV(s16 voice) {
    s16 selected = voice;
    s32 result;

    if (D_8009C970 == 1) {
        return -1;
    }
    D_8009C970 = 1;
    if ((u16)voice >= 24) {
        D_8009C970 = 0;
        result = -1;
    } else {
        D_8009E488.voice = selected;
        _SsVmKeyOffNow(0);
        D_8009C970 = 0;
        result = 0;
    }
    return result;
}
