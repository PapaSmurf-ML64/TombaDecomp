#include "common.h"
#include "retail_sound.h"

/* Restart the next track for one pass and clear its playback flags. */
void _SsSndNextSep(s16 id, s16 track) {
    SeqTrack *s = &D_800A2798[id][track];

    s->repeat = 1;
    s->iteration = 0;
    D_800A2798[id][track].flags &= ~0x100;
    D_800A2798[id][track].flags &= ~8;
    D_800A2798[id][track].flags &= ~2;
    D_800A2798[id][track].flags &= ~4;
    D_800A2798[id][track].flags &= ~0x200;
    s->playing = 1;
    s->cursor = s->start;
    D_800A2798[id][track].flags |= 1;
}
