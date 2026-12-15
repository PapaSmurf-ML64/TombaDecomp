#include "common.h"

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_spawn", func_801170E4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_spawn", func_80117398);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_spawn", func_80117664);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_spawn", func_801176E0);

extern s16 D_1F80017E[];

/* Spawn a type-0x61 object near the camera position. */
void func_8011781C(void) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *x = obj->unk40;
        Fix32 *z;
        s16 y;

        obj->unk0 = 1;
        obj->unk2 = 0x61;
        obj->unk3 = 5;
        x->h.i = D_1F800176;
        y = D_1F80017A[0];
        z = obj->unk44;
        obj->y.h.i = y - 0x104;
        z->h.i = D_1F80017E[0];
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_spawn", func_80117894);
