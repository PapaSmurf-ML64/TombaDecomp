#include "common.h"
#include "retail_sound.h"

/* Key off one track, rewind the event stream and reset its channel controls. */
void _SsSndStop(s16 id, s16 track) {
    SeqTrack *s = &D_800A2798[id][track];
    s32 i;

    D_800A2798[id][track].flags &= ~1;
    D_800A2798[id][track].flags &= ~2;
    D_800A2798[id][track].flags &= ~8;
    D_800A2798[id][track].flags |= 4;
    _SsVmSeqKeyOff(id | ((u16)track << 8));
    s->playing = 0;
    s->unk80 = 0;
    s->unk27 = 0;
    s->unk13 = 0;
    s->unk14 = 0;
    s->unk29 = 0;
    s->unk15 = 0;
    s->unk16 = 0;
    s->unk2A = 0;
    s->currentChannel = 0;
    s->iteration = 0;
    s->unk27 = 0;
    s->unk28 = 0;
    s->unk10 = 0;
    s->unk11 = 0;
    s->delay = s->unk7C;
    s->tempo = s->unk84;
    s->increment = s->unk72;
    s->cursor = s->start;
    s->unkC = s->start;
    for (i = 0; i < 16; i++) {
        s->program[i] = i;
        s->pan[i] = 64;
        s->volume[i] = 127;
    }
    s->currentLeft = 127;
    s->currentRight = 127;
}

/* Stop a single-track sequence. */
void SsSeqStop(s16 id) {
    _SsSndStop(id, 0);
}

/* Stop the selected track. */
void SsSepStop(s16 id, s16 track) {
    _SsSndStop(id, track);
}
