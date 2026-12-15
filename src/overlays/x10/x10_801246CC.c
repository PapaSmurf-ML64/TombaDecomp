#include "common.h"
#include "agentS_obj.h"

void func_80125120(Obj *obj);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801246CC", func_801246CC);

extern SBoxAttr D_8012E6D0[];
extern u8 D_800A53A7;

/* Initialize bounds and select the first animation frame. */
void func_80124E00(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6D0[obj->unk3].box[0];
    obj->unk6E = D_8012E6D0[obj->unk3].box[1];
    obj->unk70 = D_8012E6D0[obj->unk3].box[2];
    obj->unk72 = D_8012E6D0[obj->unk3].box[3];
    obj->unk1E = D_8012E6D0[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6D0[obj->unk3].idx];
    func_800229FC(obj);
    obj->unk24 = D_8012E6D0[obj->unk3].anims[0];
    func_80022A24(obj, 0);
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

void func_801246CC(Obj *obj);

/* Check for the alternate event trigger. */
static inline s32 hasEventTrigger(void) {
    return D_8009BCA8 == 1 && D_8009BCA9 == 0x9F;
}

/* Run the variant 0x28 interaction and animate active objects. */
void func_80124F70(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80124E00(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 0x28) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68 || hasEventTrigger()) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_801246CC(obj);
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

extern SAnimSet D_8012E6E4[];

/* Select the animation and its starting frame for the object subtype. */
void func_801250CC(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_8012E6E4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801246CC", func_80125120);
