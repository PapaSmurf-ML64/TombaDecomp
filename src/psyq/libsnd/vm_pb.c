#include "common.h"

s16 _SsVmPBVoice(s16 voice, s16 id, s16 bank, s16 program, u16 bend);

INCLUDE_ASM("asm/nonmatchings/psyq/libsnd/vm_pb", _SsVmPBVoice);

/* Count the voices updated for this pitch bend. */
s32 _SsVmPitchBend(s16 id, s16 bank, s16 program, u16 bend) {
    s16 voice;
    s32 count = 0;

    _SsVmVSetUp(bank, program);
    D_8009E49E[0] = id;
    for (voice = 0; voice < D_8009CA00; voice++) {
        count += _SsVmPBVoice(voice, id, bank, program, bend);
    }
    return count;
}
