#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012B35C", func_8012B35C);

extern SBoxAttr D_80135138[];
extern u8 D_8009C12D, D_800A53A7;

/* Initialize the object bounds and choose its animation from the progress flag. */
void func_8012B9DC(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135138[obj->unk3].box[0];
    obj->unk6E = D_80135138[obj->unk3].box[1];
    obj->unk70 = D_80135138[obj->unk3].box[2];
    obj->unk72 = D_80135138[obj->unk3].box[3];
    obj->unk1E = D_80135138[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135138[obj->unk3].idx];
    if (D_8009C12D != 0xFF) {
        obj->unk24 = D_80135138[obj->unk3].anims[5];
        func_80022A24(obj, 0);
    } else {
        obj->unk24 = D_80135138[obj->unk3].anims[4];
        func_80022A24(obj, 0);
        obj->unk40->h.i = 3149;
    }
    flags = obj->unk1C;
    obj->unk2E = 1;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7;
    obj->unk4 = state + 1;
    obj->unkF = layer + 1;
}

void func_8012B35C(Obj *obj);

/* Update the trigger at index 41 and advance active animations. */
void func_8012BBA8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B9DC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 41) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_8012B35C(obj);
                break;
            }
        }
        if (obj->unk24 && obj->unk0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012B35C", func_8012BCCC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012B35C", func_8012BF60);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012B35C", func_8012C110);
