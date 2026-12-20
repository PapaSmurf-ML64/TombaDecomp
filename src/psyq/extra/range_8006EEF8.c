#include "common.h"

void _SsSeqPlay(s16 seq, s16 sep);

/* Advance the selected sequence track by one tick. */
void func_8006EEF8(s16 seq, s16 sep) {
    _SsSeqPlay(seq, sep);
}
