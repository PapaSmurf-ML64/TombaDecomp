#include "common.h"

typedef struct {
    u8 unk00[3];
    u8 state;
    const u8 *data;
} X13DataState;

typedef struct {
    s32 unk00;
    s32 dataOffset;
} X13DataHeader;

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115304);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115584);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801155A8);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115608);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115620);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801156E8);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801158DC);

/* Set the state to 1 and resolve the data pointer from the header. */
void func_80115A30(X13DataState *state, const X13DataHeader *header) {
    s32 offset = header->dataOffset;

    state->state = 1;
    state->data = (const u8 *)header + offset;
}

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115A48);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115C70);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80115D0C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_8011602C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801160A0);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116330);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116814);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116C78);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116D04);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116E9C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116F60);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80116FFC);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_8011700C);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_80117164);

INCLUDE_ASM("asm/overlays/x13/nonmatchings/x13", func_801172E8);
