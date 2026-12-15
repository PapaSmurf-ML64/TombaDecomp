#include "common.h"
#include "agentS_obj.h"


INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80124AC8);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80125714);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80125938);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80125F00);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80125FB4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80126104);

extern u8 D_8009C264[];

/* Read the selected progress flag bit (flag IDs are nonnegative). */
s32 func_8012672C(s32 flag) {
    s32 index = flag / 8;
    s32 shift = flag % 8;
    return D_8009C264[index] & (1U << shift);
}

/* Set the selected progress bit in the flag table. */
void func_80126760(s32 flag) {
    s32 index = flag / 8 + 0x58;
    s32 shift = flag % 8;
    D_8009C20C[index] = D_8009C20C[index] | (1U << shift);
}
