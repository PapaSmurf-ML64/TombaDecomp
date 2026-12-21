#include "retail_sound.h"

/* Update active voices matching the track, bank and program with new volume and pan. */
s32 _SsVmSetVol(s16 id, s16 bank, s16 program, u16 volume, u16 pan) {
    /* Retail allocates voice to $t1 (ahead of the /63 magic constant in $t2) and pan to $s2. */
    register s16 voice __asm__("t1");
    s16 nextVoice;
    u32 left, right, baseLeft, baseRight;
    s32 count = 0;
    register u32 pan_s2 __asm__("s2");
    SeqTrack *track = &D_800A2798[id & 0xFF][(id & 0xFF00) >> 8];

    _SsVmVSetUp(bank, program);
    D_8009E488.track = id;

    pan_s2 = pan;
    if (pan_s2 == 0) {
        pan_s2 = 1;
    }
    if (volume == 0) {
        volume = 1;
    }

    voice = 0;
    if (count < D_8009CA00) {
        do {
            if (D_8009B748[voice].track == id &&
                D_8009B748[voice].program == program &&
                D_8009B748[voice].bank == bank) {
                u8 *tone;
                s32 vabVol, toneIdx;
                u8 p;

                if (track->volume[track->currentChannel] != volume &&
                    track->volume[track->currentChannel] == 0) {
                    track->volume[track->currentChannel] = 1;
                }

                {
                    s32 v = D_8009B748[voice].velocity * volume / 127;
                    vabVol = ((u8 *)D_8009C9EC)[24] * 0x3FFF;
                    baseLeft = v * vabVol / (127 * 127);
                }
                toneIdx = D_8009B748[voice].group * 16 + D_8009B748[voice].tone;
                tone = (u8 *)(toneIdx * 32 + (u32)D_8009C9F4);
                baseRight = baseLeft * D_8009C9E0[program][1] * tone[2] / (127 * 127);

                baseLeft = baseRight * track->left / 127;
                baseRight = baseRight * track->right / 127;

                p = tone[3];
                if (p < 64) {
                    left = baseLeft;
                    right = baseRight * p / 63;
                } else {
                    left = baseLeft * (127 - p) / 63;
                    right = baseRight;
                }

                p = D_8009C9E0[D_8009B748[voice].program][4];
                if (p < 64) {
                    right = right * p / 63;
                } else {
                    left = left * (127 - p) / 63;
                }

                p = pan_s2;
                if (p < 64) {
                    right = right * p / 63;
                } else {
                    left = left * (127 - p) / 63;
                }

                if (D_8009C964 == 1) {
                    if (left < right) {
                        left = right;
                    } else {
                        right = left;
                    }
                }

                left = left * left / 0x3FFF;
                right = right * right / 0x3FFF;

                D_8009E4B8[voice * 8] = left;
                D_8009E4B8[voice * 8 + 1] = right;
                D_8009BC80[voice] |= 3;
                count++;
            }
            nextVoice = voice + 1;
            voice = nextVoice;
        } while (nextVoice < D_8009CA00);
    }

    return count;
}
