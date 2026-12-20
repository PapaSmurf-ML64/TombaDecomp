#include "common.h"

/* Preserve the order of queued writes and repeated reads of opposing masks. */
extern volatile u16 D_8009C948[], D_8009C94A;
extern volatile u16 D_8009C94C, D_8009C94E;

/* Key voices on or off, cancelling opposite queued requests for those voices. */
void SpuSetKey(s32 on, s32 voices) {
    u16 low, high;

    voices &= 0xFFFFFF;
    low = voices;
    high = (u32)voices >> 16;
    switch (on) {
    case 1:
        if (D_80097C40 & 1) {
            D_8009C948[0] = low;
            D_8009C94A = high;
            D_8009780C |= 1;
            D_80097808 |= voices;
            if (D_8009C94C & low) {
                D_8009C94C &= ~low;
            }
            if (D_8009C94E & high) {
                D_8009C94E &= ~high;
            }
        } else {
            D_80097C48[196] = low;
            D_80097C48[197] = high;
            D_800977E0 |= voices;
        }
        break;
    case 0:
        if (D_80097C40 & 1) {
            D_8009C94C = low;
            D_8009C94E = high;
            D_8009780C |= 1;
            D_80097808 &= ~voices;
            if (D_8009C948[0] & low) {
                D_8009C948[0] &= ~low;
            }
            if (D_8009C94A & high) {
                D_8009C94A &= ~high;
            }
        } else {
            D_80097C48[198] = low;
            D_80097C48[199] = high;
            D_800977E0 &= ~voices;
        }
        break;
    }
}
