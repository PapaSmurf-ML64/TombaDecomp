#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80127D64);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801288C0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80128E64);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801290E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801295C8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129904);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129ACC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129E9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012A4BC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012A60C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012AE50);

/* Check the facing flag, then probe at the rotated 16-unit offset. */
s32 func_8012AFBC(Obj *obj) {
    s16 *work = (s16 *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work[2] = -16;
    } else {
        work[2] = 16;
    }
    work[1] = (u8)work[1];
    if (work[1]) {
        dy = (work[2] * D_8007D788[work[1]]) >> 12;
        dx = (work[2] * D_8007DB88[work[1]]) >> 12;
    } else {
        dy = 0;
        dx = work[2];
    }
    return func_80044694(obj, obj->unk40->h.i + dx, obj->y.h.i + dy) != 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012B0A4);
