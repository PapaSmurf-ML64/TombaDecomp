#include "common.h"
#include "agentS_obj.h"


INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_801267AC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_80126DC4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_80127004);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_80127174);

extern SAnimSet D_80130424[];

/* Select the animation and starting frame for the object subtype. */
void func_80127370(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130424[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_801273C4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_801275B4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_8012791C);

extern u8 D_8009C18A;

/* Select an event substate from progress and contact. */
inline void func_80128444(Obj *obj) {
    u8 progress;
    u8 contact;

    if (D_8009C18A == 0) {
        return;
    }
    if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
    if (D_800A53AE >= -168 && D_8009BCF8 != 1) {
        progress = D_8009C1A5;
        if (progress != 0 && progress != 0xFF) {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
    }
    contact = obj->unk68;
    if (contact != 0) {
        obj->unk2E = contact & 1;
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

void func_801273C4(Obj *obj);
void func_801275B4(Obj *obj);
void func_8012791C(Obj *obj);

/* Dispatch the selected event substate and advance the animation. */
void func_80128500(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80128444(obj);
        break;
    case 1:
        func_801273C4(obj);
        break;
    case 2:
        func_801275B4(obj);
        break;
    case 3:
        func_8012791C(obj);
        break;
    }
    func_80022A50(obj);
}

extern u8 D_800A53A7[];
extern SBoxAttr D_8013041C[];

/* Initialize the object when the progress flag is set, then advance its state. */
void func_80128650(Obj *obj) {
    if (D_8009C18A) {
        obj->unk6C = D_8013041C[obj->unk3].box[0];
        obj->unk6E = D_8013041C[obj->unk3].box[1];
        obj->unk70 = D_8013041C[obj->unk3].box[2];
        obj->unk72 = D_8013041C[obj->unk3].box[3];
        obj->unk1E = D_8013041C[obj->unk3].unk1E;
        obj->unk3C = D_1F8002C8[D_8013041C[obj->unk3].idx];
        obj->unk24 = D_8013041C[obj->unk3].anims[0];
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unk8 = 0x7809;
        obj->unk8C = 0;
        obj->unkA = 2;
        obj->unk68 = 0;
        obj->unk1C |= 0x80;
        obj->unkF = D_800A53A7[0] + 5;
    }
    obj->unk4++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_801287D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128650(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128500(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130430[];

/* Change animation and reset its frame when the index changes. */
void func_8012887C(Obj *obj, s16 anim, s16 frame) {
    if (anim != obj->unkD2) {
        obj->unk24 = D_80130430[obj->unk3].anims[anim];
        func_80022A24(obj, frame);
        obj->unkD2 = anim;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_80128900);

void func_80128900(Obj *obj);

/* Run the object update in substates 0 and 1. */
inline void func_80128B8C(Obj *obj) {
    u8 state = obj->unk5;

    if (state == 0) {
        goto update;
    }
    if (state == 1) {
    update:
        func_80128900(obj);
    }
}

extern SBoxAttr D_80130428[];

/* Set up the object’s model, animation and palette. */
void func_80128BC4(Obj *obj) {
    obj->unk6C = D_80130428[obj->unk3].box[0];
    obj->unk6E = D_80130428[obj->unk3].box[1];
    obj->unk70 = D_80130428[obj->unk3].box[2];
    obj->unk72 = D_80130428[obj->unk3].box[3];
    obj->unk1E = D_80130428[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130428[obj->unk3].idx];
    obj->unk24 = D_80130428[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 1;
    obj->unk8 = GetClut(0x120, 0x1E0);
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (D_8009C1A9 != 1) {
        obj->unk4 = 3;
    }
}

/* Initialize the actor, update active substates, advance or release it. */
void func_80128D4C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128BC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128B8C(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130460[];

/* Select the animation and starting frame from the second table. */
void func_80128E14(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130460[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Advance substate 5 when triggered. */
void func_80128E68(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
}
