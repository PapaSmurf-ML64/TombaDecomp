#include "common.h"

/* Select a sequence tick frequency and record bit 12 separately. */
void SsSetTickMode(s32 mode) {
    s32 video = GsGetWorkBase();

    if (mode & 0x1000) {
        D_80097618 = 1;
        D_80097614.rate = mode & 0xFFF;
    } else {
        D_80097618 = 0;
        D_80097614.rate = mode;
    }
    if (D_80097614.rate < 6) {
        switch (D_80097614.rate) {
        case 4:
            D_800A15C8 = 50;
            if (video == 1) {
                D_80097614.rate = 5;
            } else {
                D_80097614.rate = 50;
            }
            break;
        case 1:
            D_800A15C8 = 60;
            if (video == 0) {
                D_80097614.rate = 5;
            } else {
                D_80097614.rate = 60;
            }
            break;
        case 3:
            D_800A15C8 = 120;
            break;
        case 2:
            D_800A15C8 = 240;
            break;
        case 5:
            if (video == 0) {
                D_800A15C8 = 60;
            } else if (video == 1) {
                D_800A15C8 = 50;
            } else {
                D_800A15C8 = 60;
            }
            break;
        case 0:
            if (video == 0) {
                D_800A15C8 = 60;
            } else if (video == 1) {
                D_800A15C8 = 50;
            } else {
                D_800A15C8 = 60;
            }
            break;
        default:
            D_800A15C8 = 60;
            break;
        }
    } else {
        D_800A15C8 = D_80097614.rate;
    }
}
