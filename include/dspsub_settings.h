#ifndef DSPSUB_SETTINGS_H
#define DSPSUB_SETTINGS_H

#include "common.h"

/* Apply the requested player preset, using entry 4 as the fallback. */
static inline void apply_player_preset(void) {
    s32 padding[4]; /* Preserve the original stack frame. */

    if (D_8009C36E == 1) {
        D_8009C61B = D_8009C3F1[7];
        if (!D_8009C26E) {
            D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
            /* A separate view of the second column keeps both lookup paths. */
            D_800A545C = D_8007D5BE[D_8009C61B][0];
            D_800A539B = 0;
        } else if (D_8009BCF8 == 1 || D_8009BCF8 == 2 || D_8009BCF8 == 3) {
            D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
            D_800A545C = D_8007D5BC[D_8009C61B][1];
            D_800A539B = 0;
        } else {
            D_800A5398.unk8 = D_8007D5BC[4][0];
            D_800A545C = D_8007D5BC[4][1];
            D_800A539B = 1;
        }
        D_8009C36E = 0;
    }
}

/* Restore menu settings and update the player preset when a request is pending. */
static inline void restore_menu_settings(void) {
    s32 padding[2]; /* Preserve the original stack frame. */

    if (D_8009C363 == 1) {
        D_8009C104[0] = D_8009C3F1[0];
        D_8009C100[0] = D_8009C3F1[1];
        D_8009C104[1] = D_8009C3F1[2];
        D_8009C100[1] = D_8009C3F1[3];
        D_8009C104[2] = D_8009C3F1[4];
        D_8009C100[2] = D_8009C3F1[5];
        D_8009BCEC = D_8009C3F1[6];
        D_8009C61B = D_8009C3F1[7];
        if (D_8009C3FE || D_8009C1B2 == 255) {
            D_8009BCEC |= 0x40;
        }
        D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
        D_800A545C = D_8007D5BC[D_8009C61B][1];
        D_800A539B = 0;
        D_8009C363 = 0;
    }
}

#endif
