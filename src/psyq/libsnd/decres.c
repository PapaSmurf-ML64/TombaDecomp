#include "common.h"
#include "retail_sound.h"

/* Lower the track volume at the selected tick interval or by a fixed step. */
void _SsSndDecrescendo(s16 seq, s16 sep) {
    SeqTrack *t = &D_800A2798[seq][sep];
    u16 left, right;

    t->fadeTicks--;
    if (t->fadeStep > 0) {
        if (t->fadeTicks % t->fadeStep == 0) {
            t->fadeRemaining--;
            if (t->fadeRemaining > 0) {
                _SsVmGetSeqVol(seq | ((u16)sep << 8), &left, &right);
                if (left - t->fadeRemaining > 0 && right - t->fadeRemaining > 0 && left != 1)
                    _SsVmSetSeqVol(seq | ((u16)sep << 8), left - 1, right - 1, 1);
                else
                    _SsVmSetSeqVol(seq | ((u16)sep << 8), 1, 1, 1);
            } else {
                D_800A2798[seq][sep].flags &= ~0x20;
            }
            if (!t->fadeTicks || !t->fadeRemaining)
                D_800A2798[seq][sep].flags &= ~0x20;
        }
    } else {
        t->fadeRemaining += t->fadeStep;
        if (t->fadeRemaining > 0) {
            _SsVmGetSeqVol(seq | ((u16)sep << 8), &left, &right);
            if ((t->fadeDuration - t->fadeTicks) * -t->fadeStep <= t->fadeAmount && left > -t->fadeStep)
                _SsVmSetSeqVol(seq | ((u16)sep << 8), left + t->fadeStep, right + t->fadeStep, 1);
            else
                _SsVmSetSeqVol(seq | ((u16)sep << 8), 1, 1, 1);
        } else {
            D_800A2798[seq][sep].flags &= ~0x20;
        }
        if (!t->fadeTicks || !t->fadeRemaining)
            D_800A2798[seq][sep].flags &= ~0x20;
    }
    _SsVmGetSeqVol(seq | ((u16)sep << 8), &t->currentLeft, &t->currentRight);
}
