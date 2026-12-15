#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_80115E58);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_801166B4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_8011687C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_80116C78);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_8011700C);

extern void *D_80130FE4[];

/* Initialize the sprite and its layer, then update or release it. */
void func_80117404(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk1E = 12;
        obj->unkD = 0x80;
        model = D_1F8002D4[0];
        animation = D_80130FE4[0];
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unkF = 4;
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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_801174D8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_80117768);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80115E58", func_801178A8);
