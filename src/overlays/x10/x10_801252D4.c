#include "common.h"
#include "agentS_obj.h"

extern u8 D_800A53A7;

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801252D4", func_801252D4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801252D4", func_801257D4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801252D4", func_80125BF4);

void func_80125120(Obj *obj);
void func_80125BF4(Obj *obj);
void func_801252D4(Obj *obj);
void func_801257D4(Obj *obj);

/* Dispatch the current substate, then advance the animation. */
inline void func_801261C0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80125120(obj);
        break;
    case 1:
        func_80125BF4(obj);
        break;
    case 2:
        func_801252D4(obj);
        break;
    case 3:
        func_801257D4(obj);
        break;
    }
    func_80022A50(obj);
}

extern SBoxAttr D_8012E6DC[];

/* Initialize bounds and animation and offset the layer from the player. */
void func_80126268(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6DC[obj->unk3].box[0];
    obj->unk6E = D_8012E6DC[obj->unk3].box[1];
    obj->unk70 = D_8012E6DC[obj->unk3].box[2];
    obj->unk72 = D_8012E6DC[obj->unk3].box[3];
    obj->unk1E = D_8012E6DC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6DC[obj->unk3].idx];
    obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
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
    obj->unkF = layer + 10;
}

/* Initialize, update the animation and substate, or release the object. */
void func_801263CC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80126268(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801261C0(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801252D4", func_801264F8);
