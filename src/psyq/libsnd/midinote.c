#include "retail_sound.h"

/* Play an unmuted note or release it for zero velocity while left volume is active. */
void _SsNoteOn(s16 seq, s16 sep, u8 note, u8 velocity) {
    SeqTrack *track = &D_800A2798[seq][sep];
    s32 channel = track->currentChannel;
    u8 pan = track->pan[channel];
    s16 volume = velocity; /* Keep the widened argument separate from the byte test. */

    if (track->left) {
        if (velocity) {
            if (!((*(s16 *)&track->unkA8 >> channel) & 1)) {
                _SsVmKeyOn(seq | ((u16)sep << 8), track->bank, track->program[channel],
                           note, volume, pan);
            }
        } else {
            _SsVmKeyOff(seq | ((u16)sep << 8), track->bank, track->program[channel], note);
        }
    }
}
