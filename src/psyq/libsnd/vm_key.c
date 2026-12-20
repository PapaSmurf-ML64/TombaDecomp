#include "retail_sound.h"

void vmNoiseOff(u8 voice);

INCLUDE_ASM("asm/nonmatchings/psyq/libsnd/vm_key", _SsVmKeyOn);

/* Release all voices with matching note, program, track and bank. */
s32 _SsVmKeyOff(s16 id, s16 bank, s16 program, u16 note) {
    u8 i;
    s32 count = 0;

    for (i = 0; i < D_8009CA00; i++) {
        if (D_8009B748[i].note == note &&
            D_8009B748[i].program == program &&
            D_8009B748[i].track == id &&
            D_8009B748[i].bank == bank) {
            if (D_8009B748[i].unk0 == 255) {
                vmNoiseOff(i);
                count++;
            } else {
                D_8009E488.voice = i;
                _SsVmKeyOffNow(0);
                count++;
            }
        }
    }
    return count;
}

/* Start a sound effect on track 33 using the louder side for velocity. */
s32 _SsVmSeKeyOn(s16 bank, s16 program, u16 note, u16 unused, u16 left, u16 right) {
    u16 velocity, pan;

    if (left == right) {
        pan = 64;
        velocity = left;
    } else if (left > right) {
        velocity = left;
        pan = (right * 64) / left;
    } else {
        velocity = right;
        pan = 127 - (left * 64) / right;
    }
    return _SsVmKeyOn(33, bank, program, note, velocity, pan);
}

/* Release a sound effect on track 33. */
s32 _SsVmSeKeyOff(s16 bank, s16 program, u16 note) {
    return _SsVmKeyOff(33, bank, program, note);
}

/* No action in this build. */
void KeyOnCheck(void) {
}
