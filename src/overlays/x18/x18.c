#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80119808[], D_801198B4[];
extern void func_8001872C(Obj *obj);
extern void func_8001891C(s32 *obj);
void func_80115F2C(Obj *obj);
void func_801162CC(Obj *obj);
void func_801164FC(Obj *obj);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115628);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801158CC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801158DC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801158F8);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115A40);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115BF0);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115C70);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115D0C);

/* Update the starting frame when the requested animation changes. */
void func_80115EA8(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_80119808[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80115F2C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801160A0);

/* Run the secondary handler while the substate is zero. */
void func_8011629C(Obj *obj) {
    if (obj->unk5 == 0) {
        func_80115F2C(obj);
    }
}

extern SBoxAttr D_80119800[];
extern u8 D_8009C155;

/* Load the subtype configuration and close the object if its progress flag is unset. */
void func_801162CC(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80119800[obj->unk3].box[0];
    obj->unk6E = D_80119800[obj->unk3].box[1];
    obj->unk70 = D_80119800[obj->unk3].box[2];
    obj->unk72 = D_80119800[obj->unk3].box[3];
    obj->unk1E = D_80119800[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80119800[obj->unk3].idx];
    obj->unk24 = D_80119800[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    obj->unkF = -4;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    if (D_8009C155 != 0xFF) {
        obj->unk4 = 3;
    }
}

/* Dispatch object initialization, animation, state advance and removal. */
void func_80116444(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801162CC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk5 == 0) {
            func_80115F2C(obj);
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801164FC);

/* Return immediately. */
void func_80116728(void) {
}

/* Set the object's state to 3. */
void func_80116730(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state, or release it. */
void func_8011673C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801164FC(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801167D4);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80116814);

void func_801167D4(Obj *obj);
extern u8 D_8009C17E, D_8009C180;
extern u8 D_8009C341, D_8009C342;

/* Initialize the task and set two progress flags, or advance its closing state. */
void func_801169AC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801167D4(obj);
        if (D_8009C17E == 0xFF) {
            D_8009C341 = 1;
        } else {
            D_8009C341 = 0;
        }
        if (D_8009C180 == 0xFF) {
            D_8009C342 = 1;
        } else {
            D_8009C342 = 0;
        }
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Update the starting frame when the requested animation changes. */
void func_80116A9C(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_801198B4[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80116B20);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80116C78);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80116F88);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80116FFC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_8011700C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801172E8);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801172FC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80117390);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801173FC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_8011764C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_8011767C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80117790);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801178B8);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_801178DC);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80117C4C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80117C60);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80117FD4);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80118264);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_8011852C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80118824);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80118A8C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80119388);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80119404);

extern SBoxAttr D_801198AC[];
extern u8 D_800A53A7;

/* Initialize subtype collision bounds, animation and layer. */
void func_80119504(Obj *obj) {
    u8 flags, state;

    obj->unk6C = D_801198AC[obj->unk3].box[0];
    obj->unk6E = D_801198AC[obj->unk3].box[1];
    obj->unk70 = D_801198AC[obj->unk3].box[2];
    obj->unk72 = D_801198AC[obj->unk3].box[3];
    obj->unk1E = D_801198AC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_801198AC[obj->unk3].idx];
    obj->unk24 = D_801198AC[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    flags = obj->unk1C | 0x80;
    obj->unkD = 1;
    obj->unk8 = 0x780C;
    state = obj->unk4;
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unk68 = 0;
    obj->unk1C = flags;
    obj->unkF = D_800A53A7 + 1;
    obj->unk4 = state + 1;
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_8011967C);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18", func_80119798);
