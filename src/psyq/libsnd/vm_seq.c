#include "retail_sound.h"

/* Clamp the track volume and optionally update all its active voice levels. */
s16 _SsVmSetSeqVol(s16 id, u16 left, u16 right, s16 apply) {
    SeqTrack *track;
    s16 i;
    u32 base, volume;
    u8 pan;

    track = &D_800A2798[id & 0xFF][(id & 0xFF00) >> 8];
    D_8009E49E[0] = id;
    if (!left)
        left = 1;
    if (!right)
        right = 1;
    track->left = left;
    track->right = right;
    if (track->left > 127)
        track->left = 127;
    if (track->right > 127)
        track->right = 127;
    if (apply == 1) {
        for (i = 0; i < D_8009CA00; i++) {
            s32 scaled;

            if ((u16)D_8009B748[i].track != (u16)id)
                continue;
            scaled = D_8009B748[i].velocity * track->volume[track->currentChannel] / 127 * 0x3FFF;
            base = ((u8 *)D_8009C9EC)[24] * scaled / (127 * 127);
            volume = base * D_8009C9E0[D_8009B748[i].program][1] *
                     D_8009C9F4[D_8009B748[i].group * 16 + D_8009B748[i].tone][2] / (127 * 127);
            base = volume * track->left / 127;
            volume = volume * track->right / 127;
            pan = D_8009C9F4[D_8009B748[i].group * 16 + D_8009B748[i].tone][3];
            if (pan < 64) {
                left = base;
                right = volume * pan / 63;
            } else {
                left = base * (127 - pan) / 63;
                right = volume;
            }
            pan = D_8009C9E0[D_8009B748[i].program][4];
            if (pan < 64)
                right = right * pan / 63;
            else
                left = left * (127 - pan) / 63;
            pan = D_8009B748[i].pan;
            if (pan < 64)
                right = right * pan / 63;
            else
                left = left * (127 - pan) / 63;
            if (D_8009C964 == 1) {
                if (left < right)
                    left = right;
                else
                    right = left;
            }
            left = left * left / 0x3FFF;
            right = right * right / 0x3FFF;
            D_8009E4B8[i * 8] = left;
            D_8009E4B8[i * 8 + 1] = right;
            D_8009BC80[i] |= 3;
        }
    }
    return D_8009E49E[0];
}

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
