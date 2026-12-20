#include "common.h"
#include "retail_sound.h"

/* Silence the sequence, release its slot and clear the track controls. */
void _SsClose(s16 id) {
    s32 i;

    _SsVmSetSeqVol(id, 0, 0, 1);
    _SsVmSeqKeyOff(id);
    D_8009E46C &= ~(1u << id);
    for (i = 0; i < D_800A3024; i++) {
        D_800A2798[id][i].flags = 0;
        D_800A2798[id][i].unk3C = 255;
        D_800A2798[id][i].unk0 = 0;
        D_800A2798[id][i].fadeAmount = 0;
        D_800A2798[id][i].fadeRemaining = 0;
        D_800A2798[id][i].fadeDuration = 0;
        D_800A2798[id][i].fadeTicks = 0;
        D_800A2798[id][i].fadeStep = 0;
        D_800A2798[id][i].target = 0;
        D_800A2798[id][i].ticks = 0;
        D_800A2798[id][i].unk9C = 0;
        D_800A2798[id][i].tempoStep = 0;
        D_800A2798[id][i].left = 127;
        D_800A2798[id][i].right = 127;
    }
}

/* Close a single-track sequence. */
void SsSeqClose(s16 id) {
    _SsClose(id);
}

/* Close a multi-track sequence. */
void SsSepClose(s16 id) {
    _SsClose(id);
}
