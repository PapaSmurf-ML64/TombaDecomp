#include "common.h"

/* Update the selected tone's attributes, skipping reserved fields. */
s16 SsUtSetVagAtr(s16 bank, s16 program, s16 tone, void *attributes) {
    u8 *attr = attributes;

    if (D_8009E4A8[bank] == 1) {
        _SsVmVSetUp(bank, program);
        tone += D_8009E48F * 16;
        D_8009C9F4[tone][0] = attr[0];
        D_8009C9F4[tone][1] = attr[1];
        D_8009C9F4[tone][2] = attr[2];
        D_8009C9F4[tone][3] = attr[3];
        D_8009C9F4[tone][4] = attr[4];
        D_8009C9F4[tone][5] = attr[5];
        D_8009C9F4[tone][7] = attr[7];
        D_8009C9F4[tone][6] = attr[6];
        D_8009C9F4[tone][8] = attr[8];
        D_8009C9F4[tone][9] = attr[9];
        D_8009C9F4[tone][10] = attr[10];
        D_8009C9F4[tone][11] = attr[11];
        D_8009C9F4[tone][12] = attr[12];
        D_8009C9F4[tone][13] = attr[13];
        *(u16 *)&D_8009C9F4[tone][16] = *(u16 *)&attr[16];
        *(u16 *)&D_8009C9F4[tone][18] = *(u16 *)&attr[18];
        *(u16 *)&D_8009C9F4[tone][20] = *(u16 *)&attr[20];
        *(u16 *)&D_8009C9F4[tone][22] = *(u16 *)&attr[22];
        return 0;
    }
    return -1;
}
