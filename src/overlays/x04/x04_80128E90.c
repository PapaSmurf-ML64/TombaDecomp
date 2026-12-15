#include "common.h"
#include "agentS_obj.h"

extern u8 D_800A53A7[];

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80128E90", func_80128E90);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80128E90", func_801290C4);

void func_80128E90(Obj *obj);
void func_801290C4(Obj *obj);

/* Dispatch the subtype update, waiting for the trigger in subtype zero. */
inline void func_801291C0(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                obj->unk5++;
            }
            break;
        case 1:
            func_80128E90(obj);
            break;
        case 3:
            func_80022A50(obj);
            break;
        }
        break;
    case 1:
        func_801290C4(obj);
        break;
    }
}

extern SBoxAttr D_80130458[];

/* Initialize the object from its subtype and brightness-selected animation. */
void func_80129278(Obj *obj) {
    obj->unk6C = D_80130458[obj->unk3].box[0];
    obj->unk6E = D_80130458[obj->unk3].box[1];
    obj->unk70 = D_80130458[obj->unk3].box[2];
    obj->unk72 = D_80130458[obj->unk3].box[3];
    obj->unk1E = D_80130458[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130458[obj->unk3].idx];
    obj->unk24 = D_80130458[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the object, update its animation and subtype, then release it. */
void func_801293D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80129278(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801291C0(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130478[];

/* Select the animation and starting frame from the third table. */
void func_8012951C(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130478[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C295;
extern s16 D_1F800246;

/* Advance the substate or clear the trigger when the scratch count is too high. */
inline void func_80129570(Obj *obj) {
    if (D_8009C295 == 0 && obj->unk68 != 0) {
        if (D_1F800246 < 2) {
            obj->unk5++;
            obj->unk6 = 0;
        } else {
            obj->unk68 = 0;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80128E90", func_801295CC);

void func_801295CC(Obj *obj);

/* Advance animation and handle the trigger or active substate. */
inline void func_80129920(Obj *obj) {
    func_80022A50(obj);
    switch (obj->unk5) {
    case 0:
        func_80129570(obj);
        break;
    case 1:
        func_801295CC(obj);
        break;
    case 3:
        func_80022A50(obj);
        break;
    }
}

extern SBoxAttr D_80130470[];

/* Initialize the object when the progress flag is clear. */
void func_801299F0(Obj *obj) {
    u8 flags, state, layer;

    if (D_8009C295 != 0) {
        return;
    }
    obj->unk6C = D_80130470[obj->unk3].box[0];
    obj->unk6E = D_80130470[obj->unk3].box[1];
    obj->unk70 = D_80130470[obj->unk3].box[2];
    obj->unk72 = D_80130470[obj->unk3].box[3];
    obj->unk1E = D_80130470[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130470[obj->unk3].idx];
    obj->unk24 = D_80130470[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7[0];
    obj->unk4 = state + 1;
    obj->unkF = layer + 10;
}

/* Run the trigger object's initialization, active update and release. */
void func_80129B68(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801299F0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80129920(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80128E90", func_80129CC0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80128E90", func_8012A4C0);

extern void *D_80133FEC;

/* Spawn the sprite at the player's position with the player's facing. */
void func_8012A638(Obj *parent) {
    Obj *obj = func_80018354();

    if (obj != NULL) {
        u16 direction;
        void *animation;
        s32 model;

        obj->unk0 = 1;
        obj->unk2 = 0x33;
        obj->x.w = D_800A5398.x.w;
        obj->y.w = D_800A5398.y.w;
        obj->z.w = D_800A5398.z.w;
        direction = D_800A5398.unk2E;
        obj->unk1E = 6;
        obj->unk3 = 0;
        obj->unkC = 0;
        obj->unkA = 2;
        animation = D_80133FEC;
        obj->unk8C = 0;
        obj->unk2E = direction & 1;
        model = D_1F8002C8[3];
        obj->unk24 = animation;
        obj->unk3C = model;
        func_800229FC(obj);
    }
}
