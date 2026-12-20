#include "retail_sound.h"

/* Apply volume and pan, then select the noise voice and queue its key-on. */
void vmNoiseOn(u8 voice) {
    SeqTrack *track = &D_800A2798[D_8009E488.track & 255][(u16)D_8009E488.track >> 8];
    u32 left, right, baseRight;
    u32 pan;
    u16 control;
    u16 lo, hi;
    s16 i;

    left = track->left * 129;
    baseRight = track->right * 129;
    left = left * D_8009E488.programVolume / 127;
    baseRight = baseRight * D_8009E488.programVolume / 127;
    left = left * D_8009E488.toneVolume / 127;
    baseRight = baseRight * D_8009E488.toneVolume / 127;

    control = D_8009764C[0x1AA / 2];
    pan = D_8009E488.tonePan;
    if (pan < 64)
        right = baseRight * pan / 63;
    else {
        left = left * (127 - pan) / 63;
        right = baseRight;
    }
    pan = D_8009E488.programPan;
    if (pan < 64)
        right = right * pan / 63;
    else
        left = left * (127 - pan) / 63;
    pan = D_8009E488.pan;
    if (pan < 64)
        right = pan * right / 63;
    else
        left = left * (127 - pan) / 63;
    if (D_8009C964 == 1) {
        if (left < right)
            left = right;
        else
            right = left;
    }

    control &= 0xC0FF;
    control |= ((D_8009E488.note - D_8009E488.unk10[0]) & 63) << 8;
    D_8009764C[0x1AA / 2] = control;
    D_8009E4B8[voice * 8 + 1] = right;
    D_8009E4B8[voice * 8] = left;
    D_8009BC80[voice] |= 3;

    if (voice < 16) {
        lo = 1 << voice;
        hi = 0;
    } else {
        lo = 0;
        hi = 1 << (voice - 16);
    }
    D_8009B748[voice].pitch = 10;
    for (i = 0; i < D_8009CA00; i++)
        D_8009B748[i].state &= 1;
    D_8009B748[voice].state = 2;

    D_8009B690 |= lo;
    D_8009B692 |= hi;
    D_800A3344 &= ~D_8009B690;
    D_800A3346 &= ~D_8009B692;
    if (D_8009E488.mode & 4) {
        D_8009B694 |= lo;
        D_8009B696 |= hi;
    } else {
        D_8009B694 &= ~lo;
        D_8009B696 &= ~hi;
    }
    D_8009764C[0x194 / 2] = lo;
    D_8009764C[0x196 / 2] = hi;
}
