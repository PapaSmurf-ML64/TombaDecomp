#include "retail_sound.h"

extern u16 D_8009E4B8[];
extern u16 D_8009B694, D_8009B696;

/* Mix the voice levels, set its pitch and queue the key-on and reverb masks. */
void _SsVmKeyOnNow(u8 unused, u16 pitch) {
    u32 left, right, baseLeft;
    u16 offset = D_8009E488.voice * 8;
    u16 low, high;
    s16 id = D_8009E488.track;
    SeqTrack *track;
    /* Preserve the local frame around the volume calculation. */
    u8 pad[8];
    s32 volume = ((u8 *)D_8009C9EC)[24] * 0x3FFF;

    baseLeft = D_8009E488.volume * volume / (127 * 127);
    right = baseLeft * D_8009E488.programVolume * D_8009E488.toneVolume / (127 * 127);
    baseLeft = right;
    track = &D_800A2798[id & 0xFF][(id >> 8) & 0xFF];
    if (id != 33) {
        baseLeft = baseLeft * track->left / 127;
        right = right * track->right / 127;
    }
    if (D_8009E488.tonePan < 64) {
        left = baseLeft;
        right = right * D_8009E488.tonePan / 63;
    } else {
        left = baseLeft * (127 - D_8009E488.tonePan) / 63;
    }
    if (D_8009E488.programPan < 64)
        right = right * D_8009E488.programPan / 63;
    else
        left = left * (127 - D_8009E488.programPan) / 63;
    if (D_8009E488.pan < 64)
        right = right * D_8009E488.pan / 63;
    else
        left = left * (127 - D_8009E488.pan) / 63;
    if (D_8009C964 == 1) {
        if (left < right)
            left = right;
        else
            right = left;
    }
    left = left * left / 0x3FFF;
    right = right * right / 0x3FFF;

    D_8009E4B8[offset + 2] = pitch;
    D_8009E4B8[offset] = left;
    D_8009E4B8[offset + 1] = right;
    D_8009BC80[D_8009E488.voice] |= 7;
    D_8009B748[D_8009E488.voice].pitch = pitch;
    D_8009B748[D_8009E488.voice].state = 1;

    if (D_8009E488.voice < 16) {
        low = 1 << D_8009E488.voice;
        high = 0;
    } else {
        low = 0;
        high = 1 << (D_8009E488.voice - 16);
    }
    if (D_8009E488.mode & 4) {
        D_8009B694 |= low;
        D_8009B696 |= high;
    } else {
        D_8009B694 &= ~low;
        D_8009B696 &= ~high;
    }
    D_8009B690 |= low;
    D_8009B692 |= high;
    D_800A3344 &= ~D_8009B690;
    D_800A3346 &= ~D_8009B692;
}
