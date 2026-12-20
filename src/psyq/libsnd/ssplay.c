#include "common.h"

/* Play the first track of a sequence. */
void SsSeqPlay(s16 seq, u8 mode, s16 count) {
    Snd_SetPlayMode(seq, 0, mode, count);
}

/* Play the specified track of a sequence. */
void SsSepPlay(s16 seq, s16 sep, u8 mode, s16 count) {
    Snd_SetPlayMode(seq, sep, mode, count);
}
