#ifndef AGENTW3_INFO_H
#define AGENTW3_INFO_H

#include "common.h"

/* Struct views of fields that the shared Obj and SGameState layouts do not
   name yet. Reading or writing through a struct field (rather than a scalar
   extern or a pointer cast) gives GCC 2.7.2 the aliasing the original code
   was compiled with. Fold these into include/obj.h and include/globals.h
   when those headers gain the fields. */

/* Obj fields past 0xC1 (D_800A545A and D_800A545C on the player). */
typedef struct ObjViewC2 {
    u8 pad0[0xC2];
    u8 unkC2;
    u8 padC3;
    u16 unkC4;
} ObjViewC2;

/* D_8009BCA0 field 0x4A (D_8009BCEA). */
typedef struct GameStateView4A {
    u8 pad0[0x4A];
    u16 unk4A;
} GameStateView4A;

s32 GetGraphType(void);

#endif
