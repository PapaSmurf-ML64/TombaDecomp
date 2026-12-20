#include "common.h"

void _SsVmGetSeqVol(s16 id, s16 *left, s16 *right);

/* Pack the sequence and track numbers for the voice manager. */
void _SsSndSetVol(s16 id, s16 track, s16 left, s16 right) {
    _SsVmSetSeqVol(id | ((u16)track << 8), left, right, 1);
}

/* Apply both channel volumes to a sequence. */
void SsSeqSetVol(s16 id, s16 left, s16 right) {
    _SsVmSetSeqVol(id, left, right, 1);
}

/* Apply the channel volumes to one track. */
void SsSepSetVol(s16 id, s16 track, s16 left, s16 right) {
    _SsVmSetSeqVol(id | ((u16)track << 8), left, right, 1);
}

/* Read the current channel volumes for a track. */
void SsSeqGetVol(s16 id, s16 track, s16 *left, s16 *right) {
    _SsVmGetSeqVol(id | ((u16)track << 8), left, right);
}
