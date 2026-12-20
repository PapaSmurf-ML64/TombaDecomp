#include "common.h"

typedef struct {
    u8 count;
    u8 unk1;
    u8 note;
    u8 unk3[4];
    u8 program;
} VoiceSelection;
extern VoiceSelection D_8009E488;

/* Collect the tones and sample numbers whose note ranges include this note. */
u8 _SsVmSelectToneAndVag(u8 *tones, u8 *samples) {
    u8 count = 0;
    u8 i;

    for (i = 0; i < D_8009E488.count; i++) {
        s32 offset = (D_8009E488.program * 16 + i) * 32;
        /* Integer addition keeps the offset before the table base. */
        u8 *tone = (u8 *)(offset + (u32)D_8009C9F4);

        if (tone[6] <= D_8009E488.note && D_8009E488.note <= tone[7]) {
            samples[count] = *(u16 *)&tone[22];
            tones[count++] = i;
        }
    }
    return count;
}
