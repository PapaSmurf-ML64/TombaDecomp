#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012D124);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012D6C8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012DA00);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012DE7C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E28C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E584);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E700);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012E874);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012D124", func_8012ECF0);

extern u32 D_1F8002DC[];
extern void *D_80139AB8[];

/* Initialize the sprite, advance its animation, or release it. */
void func_8012EF14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 1;
        model = D_1F8002DC[0];
        obj->unkF = -11;
        obj->unkD = 0x80;
        *(u16 *)&obj->unkAC = 27;
        obj->unk3C = model;
        obj->unk24 = D_80139AB8[0];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}
