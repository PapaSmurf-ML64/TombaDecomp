#ifndef AGENTC_OBJ_H
#define AGENTC_OBJ_H

#include "common.h"

/* Item/pickup object as seen by the collect handlers in main_8003FC18. */
typedef struct ItemObj {
    u8 pad0[3];
    u8 unk3;    /* 0x03: id passed to func_80029788 (probably event/flag id) */
    u8 unk4;    /* 0x04: state counter, advanced after collection */
    u8 pad5[0xC - 5];
    u8 unkC;    /* 0x0C: bit7 = no linked object; low 7 bits = model index */
    u8 padD[0x12 - 0xD];
    s16 unk12;  /* x */
    u8 pad14[2];
    s16 unk16;  /* y */
    u8 pad18[2];
    s16 unk1A;  /* z */
    u8 pad1C[0x6B - 0x1C];
    u8 unk6B;   /* 0x6B: linked object slot freed by func_8002367C */
} ItemObj;

#endif
