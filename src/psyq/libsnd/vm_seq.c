#include "retail_sound.h"

INCLUDE_ASM("asm/nonmatchings/psyq/libsnd/vm_seq", _SsVmSetSeqVol);

/* The single-pass loops keep the pointer lookup before the ID store in all three getters. */

/* Return the track ID and copy its left and right volume levels. */
s16 _SsVmGetSeqVol(s16 id, u16 *left, u16 *right) {
    SeqTrack *track;

    do {
        track = D_800A2798[id & 0xFF];
    } while (0);
    do {
        D_8009E49E[0] = id;
    } while (0);
    track += (id & 0xFF00) >> 8;
    *left = track->left;
    *right = track->right;
    return D_8009E49E[0];
}

/* Read the left volume of the selected track. */
s16 _SsVmGetSeqLVol(s16 id) {
    SeqTrack *track;

    do {
        track = D_800A2798[id & 0xFF];
    } while (0);
    do {
        D_8009E49E[0] = id;
    } while (0);
    track += (id & 0xFF00) >> 8;
    return track->left;
}

/* Read the right volume of the selected track. */
s16 _SsVmGetSeqRVol(s16 id) {
    SeqTrack *track;

    do {
        track = D_800A2798[id & 0xFF];
    } while (0);
    do {
        D_8009E49E[0] = id;
    } while (0);
    track += (id & 0xFF00) >> 8;
    return track->right;
}

/* Key off every voice assigned to this track. */
void _SsVmSeqKeyOff(s16 id) {
    u32 i;

    i = 0;
    if (D_8009CA00) {
        /* Widen once before the loop, keeping the voice index byte-sized. */
        s32 track = id;

    next:
        if (D_8009B756[(u8)i * 26] == track) {
            D_8009E4A2 = (u8)i;
            _SsVmKeyOffNow(0);
        }
        i++;
        if ((u8)i < D_8009CA00)
            goto next;
    }
}
