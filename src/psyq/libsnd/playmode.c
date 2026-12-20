#include "common.h"
#include "retail_sound.h"

/* Set the loop count and start or pause a track. */
void Snd_SetPlayMode(s16 id, s16 track, u8 mode, s16 repeat) {
    SeqTrack *s = &D_800A2798[id][track];

    D_800A2798[id][track].flags &= ~0x200;
    D_800A2798[id][track].flags &= ~4;
    s->repeat = repeat;
    if (mode == 1) {
        D_800A2798[id][track].flags |= 1;
        s->iteration = 0;
        s->playing = 1;
        _SsVmSetSeqVol(id | ((u16)track << 8), s->left, s->right, 0);
    } else if (mode == 0) {
        D_800A2798[id][track].flags |= 2;
    }
}
