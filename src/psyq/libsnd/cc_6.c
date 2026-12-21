#include "common.h"
#include "retail_sound.h"

typedef struct {
    u8 tones;
    u8 unk1[15];
} ProgAtr;

extern void (*D_8009B6F4[])();

/* Handle MIDI Data Entry (CC 6) for loop counts, RPNs, and NRPNs. */
void _SsContDataEntry(s16 seq, s16 sep, u8 value) {
    SeqTrack *track;
    s16 ch;
    ProgAtr prog;
    NrpnTone vag;
    s32 i;
    u16 delta;

    track = &D_800A2798[seq][sep];
    ch = track->currentChannel;
    SsUtGetProgAtr(track->bank, track->program[ch], &prog);

    if (track->unk27 == 1 && track->unk10 == 0) {
        track->unk28 = value;
        track->unk27 = 0;
        track->unk10 = 1;
        track->delay = _SsReadDeltaValue(seq, sep);
        return;
    }

    if (track->unk29 == 2) {
        if (track->unk14 == 0) {
            for (i = 0; i < prog.tones; i++) {
                SsUtGetVagAtr(track->bank, track->program[ch], i, &vag);
                switch (track->unk13) {
                case 0:
                    vag.fields[13] = value & 0x7F;
                    vag.fields[12] = value & 0x7F;
                    break;
                case 1:
                    if (value >= 65 && value <= 127) {
                        delta = ((value * 100) / 8192) * 8192;
                    } else {
                        delta = 0;
                    }
                    vag.fields[5] += delta;
                    break;
                case 2:
                    /*
                     * Coarse tuning folds to a byte reload/store because both
                     * terms have a zero low byte; this shape reproduces GCC
                     * 2.7.2's hoisted value * 6400 spill, value * 25 priority,
                     * and four combine-eliminated reload slots (216-byte frame).
                     */
                    {
                        u8 c = vag.fields[4];

                        if (value != 0) {
                            if (value < 64) {
                                delta = value * 6400;
                            } else {
                                delta = 0;
                            }
                            c += delta + (c + value * 25) * 256;
                        }
                        vag.fields[4] = c;
                    }
                    break;
                }
                SsUtSetVagAtr(track->bank, track->program[ch], i, &vag);
            }
        }
        track->delay = _SsReadDeltaValue(seq, sep);
        /*
         * Identical-arm branch collapses in jump2 while adding one reference
         * to value so global_alloc keeps value ahead of value * 25.
         */
        if (value == 64) {
            track->unk29 = 0;
        } else {
            track->unk29 = 0;
        }
    } else if (track->unk2A == 2) {
        if (track->unk16 == 16) {
            for (i = 0; i < prog.tones; i++) {
                D_8009B6F4[track->unk15](track->bank, track->program[ch], i, vag, track->unk15, value);
            }
        } else {
            D_8009B6F4[track->unk15](track->bank, track->program[ch], track->unk16, vag, track->unk15, value);
        }
        track->delay = _SsReadDeltaValue(seq, sep);
        track->unk2A = 0;
    } else {
        track->delay = _SsReadDeltaValue(seq, sep);
    }
}
