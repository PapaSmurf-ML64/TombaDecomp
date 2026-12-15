#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129010", func_80129010);

extern SBoxAttr D_80135108[];
extern u8 D_8009C12F, D_800A53A7;

/* Initialize the object bounds and choose its animation from the progress flag. */
void func_80129A28(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135108[obj->unk3].box[0];
    obj->unk6E = D_80135108[obj->unk3].box[1];
    obj->unk70 = D_80135108[obj->unk3].box[2];
    obj->unk72 = D_80135108[obj->unk3].box[3];
    obj->unk1E = D_80135108[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135108[obj->unk3].idx];
    if (D_8009C12F != 0xFF) {
        obj->unk24 = D_80135108[obj->unk3].anims[1];
    } else {
        obj->unk24 = D_80135108[obj->unk3].anims[2];
    }
    func_800229FC(obj);
    flags = obj->unk1C;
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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129010", func_80129BE0);
