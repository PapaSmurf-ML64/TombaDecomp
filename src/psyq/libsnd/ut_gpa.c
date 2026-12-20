#include "common.h"

extern u8 (*D_8009C9E0)[16];

/* Copy the active program attributes, leaving the reserved fields alone. */
s16 SsUtGetProgAtr(s16 bank, s16 program, void *attributes) {
    u8 *out = attributes;

    if (D_8009E4A8[bank] == 1) {
        _SsVmVSetUp(bank, program);
        out[0] = D_8009C9E0[program][0];
        out[1] = D_8009C9E0[program][1];
        out[2] = D_8009C9E0[program][2];
        out[3] = D_8009C9E0[program][3];
        out[4] = D_8009C9E0[program][4];
        *(u16 *)&out[6] = *(u16 *)&D_8009C9E0[program][6];
        return 0;
    }
    return -1;
}
