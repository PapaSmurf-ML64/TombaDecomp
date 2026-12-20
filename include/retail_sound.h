#ifndef RETAIL_SOUND_H
#define RETAIL_SOUND_H

#include "common.h"

/* The controller passes a 32-byte tone record by value. */
typedef struct {
    u8 fields[16];
    u16 adsr1;
    u16 adsr2;
    u8 unk14[12];
} NrpnTone;

/* Sequence track, 172 bytes in the retail table. */
typedef struct SeqTrack {
    u8 unk0, pad1[3];
    u8 *cursor, *start, *unkC;
    u8 unk10, unk11, currentChannel, unk13, unk14, unk15, unk16;
    u8 pan[16];
    u8 unk27, unk28, unk29, unk2A, playing;
    u8 program[16];
    u8 unk3C, unk3D;
    s16 fadeAmount, fadeRemaining, fadeStep, tempoStep;
    s16 repeat, iteration, resolution, bank;
    s16 volume[16];
    s16 unk6E, increment, unk72;
    u16 left, right, currentLeft, currentRight;
    s32 unk7C, unk80, unk84, delay;
    u32 tempo;
    u32 flags;
    u32 fadeDuration, fadeTicks;
    s32 unk9C;
    u32 ticks, target;
    s32 unkA8;
} SeqTrack;

/* Sound RAM allocations use a pair of words per block. */
typedef struct {
    u32 address, size;
} SoundBlock;

/* Tone selection and the 52-byte record for each voice. */
typedef struct {
    u8 count, bank, note, unk3, volume, pan, program, group;
    u8 unk8[2], programVolume, programPan, tone, toneVolume, tonePan, priority;
    u8 unk10[4], mode, unk15;
    s16 track;
    s16 sample, voice, offset, index;
} VoiceSelection;

extern VoiceSelection D_8009E488;

typedef struct {
    s16 unk0, age, pitch;
    u16 level;
    s16 velocity;
    u8 pan, unkB;
    s16 note, track, group, program, tone, bank;
    s16 priority;
    u8 unk1A, state;
    u8 unk1C[24];
} SoundVoice;

extern SoundVoice D_8009B748[];

#endif
