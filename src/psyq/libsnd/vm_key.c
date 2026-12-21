#include "retail_sound.h"

extern u8 (*D_8009C9F4)[32];

u8 _SsVmSelectToneAndVag(u8 *tones, u8 *samples);
u8 _SsVmAlloc(s32 unused);
void _SsVmDoAllocate(void);
void vmNoiseOn(u8 voice);
void vmNoiseOff(u8 voice);
u16 note2pitch(void);
void _SsVmKeyOnNow(u8 count, u16 pitch);
s32 _SsVmKeyOff(s16 id, s16 bank, s16 program, u16 note);

/* Select matching tones, allocate voices, and trigger sound or noise for a note-on event. */
s32 _SsVmKeyOn(s16 id, s16 bank, s16 program, u16 note, u16 velocity, u16 pan) {
    u8 samples[128];
    u8 tones[128];
    s32 ret = 0;
    SeqTrack *track;
    u8 *programData;
    u8 *toneData;
    u8 count;
    u8 i;

    track = &D_800A2798[id & 0xFF][(id & 0xFF00) >> 8];
    if (_SsVmVSetUp(bank, program)) {
        return -1;
    }
    D_8009E488.track = id;
    D_8009E488.note = note;
    D_8009E488.unk3 = 0;
    if (id == 33) {
        D_8009E488.volume = velocity;
    } else {
        D_8009E488.volume = velocity * track->volume[track->currentChannel] / 127;
    }
    D_8009E488.pan = pan;
    programData = (u8 *)(program * 16 + (u32)D_8009C9E0);
    D_8009E488.programVolume = programData[1];
    D_8009E488.programPan = programData[4];
    D_8009E488.count = programData[0];
    if (D_8009E488.group >= ((u16 *)D_8009C9EC)[9]) {
        return -1;
    }
    if (velocity == 0) {
        ret = _SsVmKeyOff(id, bank, program, note);
    } else {
        count = _SsVmSelectToneAndVag(tones, samples);
        for (i = 0; i < count; i++) {
            D_8009E488.sample = samples[i];
            D_8009E488.tone = tones[i];
            toneData = (u8 *)((D_8009E488.tone + D_8009E488.group * 16) * 32 + (u32)D_8009C9F4);
            D_8009E488.priority = toneData[0];
            D_8009E488.toneVolume = toneData[2];
            D_8009E488.tonePan = toneData[3];
            D_8009E488.unk10[0] = toneData[4];
            D_8009E488.unk10[1] = toneData[5];
            D_8009E488.mode = toneData[1];
            D_8009E488.unk10[2] = toneData[6];
            D_8009E488.unk10[3] = toneData[7];
            D_8009E488.voice = _SsVmAlloc(0);
            if (D_8009E488.voice < D_8009CA00) {
                D_8009B748[D_8009E488.voice].state = 1;
                D_8009B748[D_8009E488.voice].age = 0;
                D_8009B748[D_8009E488.voice].track = id;
                D_8009B748[D_8009E488.voice].bank = D_8009E488.bank;
                D_8009B748[D_8009E488.voice].group = D_8009E488.group;
                D_8009B748[D_8009E488.voice].program = program;
                if (id != 33) {
                    D_8009B748[D_8009E488.voice].velocity = velocity;
                }
                D_8009B748[D_8009E488.voice].pan = pan;
                D_8009B748[D_8009E488.voice].tone = D_8009E488.tone;
                D_8009B748[D_8009E488.voice].note = note;
                D_8009B748[D_8009E488.voice].priority = D_8009E488.priority;
                D_8009B748[D_8009E488.voice].unk0 = D_8009E488.sample;
                _SsVmDoAllocate();
                if (D_8009E488.sample == 255) {
                    vmNoiseOn(D_8009E488.voice);
                } else {
                    _SsVmKeyOnNow(count, note2pitch());
                }
                ret |= 1 << D_8009E488.voice;
            } else {
                ret = -1;
            }
        }
    }
    return ret;
}

/* Release all voices with matching note, program, track and bank. */
s32 _SsVmKeyOff(s16 id, s16 bank, s16 program, u16 note) {
    u8 i;
    s32 count = 0;

    for (i = 0; i < D_8009CA00; i++) {
        if (D_8009B748[i].note == note &&
            D_8009B748[i].program == program &&
            D_8009B748[i].track == id &&
            D_8009B748[i].bank == bank) {
            if (D_8009B748[i].unk0 == 255) {
                vmNoiseOff(i);
                count++;
            } else {
                D_8009E488.voice = i;
                _SsVmKeyOffNow(0);
                count++;
            }
        }
    }
    return count;
}

/* Start a sound effect on track 33 using the louder side for velocity. */
s32 _SsVmSeKeyOn(s16 bank, s16 program, u16 note, u16 unused, u16 left, u16 right) {
    u16 velocity, pan;

    if (left == right) {
        pan = 64;
        velocity = left;
    } else if (left > right) {
        velocity = left;
        pan = (right * 64) / left;
    } else {
        velocity = right;
        pan = 127 - (left * 64) / right;
    }
    return _SsVmKeyOn(33, bank, program, note, velocity, pan);
}

/* Release a sound effect on track 33. */
s32 _SsVmSeKeyOff(s16 bank, s16 program, u16 note) {
    return _SsVmKeyOff(33, bank, program, note);
}

/* No action in this build. */
void KeyOnCheck(void) {
}
