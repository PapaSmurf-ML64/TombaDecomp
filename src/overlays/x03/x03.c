#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801162C4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801167E4);

void func_801167E4(Obj *obj);

/* Run the object update. */
void func_80117114(Obj *obj) {
    func_801167E4(obj);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80117134);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801175D4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801178B8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80117C4C);

extern void *D_80138254[];

/* Select the sprite animation by subtype and progress, then update or release it. */
void func_80118044(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 state;
        s32 subtype;

        if (D_8009C62B & 2) {
            obj->unk3 += 2;
        }
        state = ((volatile Obj *)obj)->unk4;
        ((volatile Obj *)obj)->unk1E = 8;
        subtype = obj->unk3;
        obj->unkD = 0;
        ((volatile Obj *)obj)->unk4 = state + 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138254[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
