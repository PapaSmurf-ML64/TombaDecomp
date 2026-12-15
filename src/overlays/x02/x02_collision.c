#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_collision", func_801175FC);

extern SBoxAttr D_8011BA98[];

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void func_801176BC(Obj *obj) {
    u8 flags, state;

    obj->unk6C = D_8011BA98[obj->unk3].box[0];
    obj->unk6E = D_8011BA98[obj->unk3].box[1];
    obj->unk70 = D_8011BA98[obj->unk3].box[2];
    obj->unk72 = D_8011BA98[obj->unk3].box[3];
    obj->unk1E = D_8011BA98[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8011BA98[obj->unk3].idx];
    obj->unk24 = D_8011BA98[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 0;
    if (obj->unk3 == 9) {
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 496);
    }
    if (obj->unk3 == 1) {
        obj->unkD = 0x81;
        obj->unk8 = GetClut(128, 505);
        obj->unk3C = D_1F8002C8[15];
    }
    if (obj->unk3 != 0) {
        obj->unk0 = 2;
    }
    flags = obj->unk1C;
    state = obj->unk4 + 1;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C = flags | 0x80;
    obj->unk4 = state;
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_collision", func_80117884);
