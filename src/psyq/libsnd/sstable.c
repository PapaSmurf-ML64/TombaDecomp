#include "common.h"
#include "retail_sound.h"

/* Divide caller storage into sequences and initialize every track. */
void SsSetTableSize(void *table, s16 sequences, s16 tracks) {
    s32 i, j;

    D_800A3022 = sequences;
    D_800A3024 = tracks;
    for (i = 0; i < sequences; i++)
        D_800A2798[i] = (SeqTrack *)table + i * tracks;
    for (i = 0; i < D_800A3022; i++) {
        for (j = 0; j < D_800A3024; j++) {
            D_800A2798[i][j].flags = 0;
            D_800A2798[i][j].unk3C = 255;
            D_800A2798[i][j].unk0 = 0;
            D_800A2798[i][j].fadeAmount = 0;
            D_800A2798[i][j].fadeRemaining = 0;
            D_800A2798[i][j].fadeDuration = 0;
            D_800A2798[i][j].fadeTicks = 0;
            D_800A2798[i][j].fadeStep = 0;
            D_800A2798[i][j].target = 0;
            D_800A2798[i][j].ticks = 0;
            D_800A2798[i][j].unk9C = 0;
            D_800A2798[i][j].tempoStep = 0;
            D_800A2798[i][j].left = 127;
            D_800A2798[i][j].right = 127;
            D_800A2798[i][j].currentLeft = 127;
            D_800A2798[i][j].currentRight = 127;
        }
    }
}
