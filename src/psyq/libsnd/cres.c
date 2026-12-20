#include "common.h"
#include "retail_sound.h"

/* Raise the track volume at the selected tick interval or by a fixed step. */
void _SsSndCrescendo(s16 seq, s16 sep) {
    SeqTrack *t = &D_800A2798[seq][sep];
    u16 left, right;

    t->fadeTicks--;
    if (t->fadeStep > 0) {
        if (t->fadeTicks % t->fadeStep == 0) {
            t->fadeRemaining--;
            if (t->fadeRemaining >= 0) {
                _SsVmGetSeqVol(seq | ((u16)sep << 8), &left, &right);
                if (left + 1 <= left + t->fadeRemaining)
                    _SsVmSetSeqVol(seq | ((u16)sep << 8), left + 1, right + 1, 1);
            } else {
                _SsVmSetSeqVol(seq | ((u16)sep << 8), 127, 127, 1);
                D_800A2798[seq][sep].flags &= ~0x10;
            }
            if (!t->fadeTicks || !t->fadeRemaining)
                D_800A2798[seq][sep].flags &= ~0x10;
        }
    } else if (t->fadeStep < 0) {
        t->fadeRemaining += t->fadeStep;
        if (t->fadeRemaining >= 0) {
            _SsVmGetSeqVol(seq | ((u16)sep << 8), &left, &right);
            if (left - t->fadeStep >= 127 && right - t->fadeStep >= 127)
                _SsVmSetSeqVol(seq | ((u16)sep << 8), 127, 127, 1);
            if ((t->fadeDuration - t->fadeTicks) * -t->fadeStep < t->fadeAmount)
                _SsVmSetSeqVol(seq | ((u16)sep << 8), left - t->fadeStep, right - t->fadeStep, 1);
        } else {
            _SsVmSetSeqVol(seq | ((u16)sep << 8), 127, 127, 1);
            D_800A2798[seq][sep].flags &= ~0x10;
        }
        if (!t->fadeTicks || !t->fadeRemaining)
            D_800A2798[seq][sep].flags &= ~0x10;
    }
    _SsVmGetSeqVol(seq | ((u16)sep << 8), &t->currentLeft, &t->currentRight);
}
