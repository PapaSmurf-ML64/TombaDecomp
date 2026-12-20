#include "common.h"
#include "retail_sound.h"

/* Advance a tempo ramp, enforcing a minimum increment of one tick. */
void _SsSndTempo(s16 id, s16 track) {
    SeqTrack *s = &D_800A2798[id][track];
    u32 next;

    s->ticks--;
    if (s->tempoStep > 0) {
        if (s->ticks % s->tempoStep)
            return;
        if (s->tempo > s->target)
            next = s->tempo - 1;
        else if (s->tempo < s->target)
            next = s->tempo + 1;
        else
            goto update;
        s->tempo = next;
    } else if (s->tempo > s->target) {
        s->tempo += s->tempoStep;
        if (s->tempo < s->target)
            s->tempo = s->target;
    } else if (s->tempo < s->target) {
        s->tempo -= s->tempoStep;
        if (s->tempo > s->target)
            s->tempo = s->target;
    }
update:
    s->increment = s->resolution * s->tempo * 10 / (D_800A15C8 * 60);
    if (s->increment <= 0)
        s->increment = 1;
    if (!s->ticks || s->tempo == s->target) {
        D_800A2798[id][track].flags &= ~64;
        D_800A2798[id][track].flags &= ~128;
    }
}
