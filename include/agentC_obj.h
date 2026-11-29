#ifndef AGENTC_OBJ_H
#define AGENTC_OBJ_H

#include "common.h"



/* Item graphics descriptor (D_8007E6E4[D_8007E61C[id]]), read by func_8003FDD4. */
typedef struct ItemDesc {
    u8 unk0;    /* -> obj 0x0A */
    u8 pad1;
    u8 unk2;    /* -> obj 0x1E */
    u8 pad3;
    u8 unk4;    /* index into scratchpad D_1F8002C8[] */
    u8 unk5;    /* -> obj 0x0D */
    u8 clutMode; /* 0 fixed, 1 + variant row, 2 table D_8007E86C, 3 by progress flags */
    u8 texMode; /* 0 fixed, 1 indexed by variant */
    s16 clutX;
    s16 clutY;
    u8 unkC[4]; /* -> obj 0x6C..0x72 (doubled for big items) */
    u32 **tex;
} ItemDesc;


#endif
