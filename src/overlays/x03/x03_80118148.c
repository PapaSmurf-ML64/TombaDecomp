#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118148);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011828C);

extern void *D_8013827C[];

/* Initialize the subtype animation, update the sprite, or release it. */
void func_8011845C(u8 *obj) {
    u8 state = obj[4];
    u8 index;
    u32 model;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        *(s16 *)(obj + 0x1E) = 9;
        index = obj[0xC];
        obj[0xD] = 0;
        model = *(u32 *)0x1F8002D4;
        *(u32 *)(obj + 0x3C) = model;
        *(void **)(obj + 0x24) = D_8013827C[index];
        func_800229FC((Obj *)obj);
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118514);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118720);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118A48);

extern void *D_8013828C[];

/* Set up and update the sprite while its event flag allows it. */
void func_80118B88(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C62B & 4) {
            obj->unk4 = 3;
        } else {
            u32 model;
            void *animation;

            obj->unk4 = state + 1;
            obj->unk1E = 14;
            obj->unkD = 0x81;
            obj->unk8 = 0x7C0E;
            model = D_1F8002D4[0];
            animation = D_8013828C[0];
            obj->unk3C = model;
            obj->unk24 = animation;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118C7C);

/* Reset motion and record the object’s position relative to its parent. */
void func_80118F9C(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original stack frame. */
    Obj *parent = obj->unk90;

    obj->unk0 = 2;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk8C = 0;
    obj->unk7C = 0;
    if (parent != NULL) {
        obj->unk30 = (s32)((u32)obj->x.w - (u32)parent->x.w);
        obj->unk34 = (s32)((u32)obj->y.w - (u32)parent->y.w);
        obj->unk38 = (s32)((u32)obj->z.w - (u32)parent->z.w);
        if (obj->unk94 == NULL) {
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 15;
            obj->unk72 = 30;
            obj->unk0 = 1;
        }
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119038);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119158);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_801192E0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119894);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119A14);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119BC4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011A124);

extern u8 D_80134DBC[][3];
void func_8011A124(Obj *obj);

/* Set bounds from the subtype table and clear the hit flag after each update. */
void func_8011A318(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = D_80134DBC[obj->unk3][0];
        obj->unk6E = D_80134DBC[obj->unk3][1];
        obj->unk72 = obj->unk70 = D_80134DBC[obj->unk3][2];
        break;
    case 1:
        func_80022E44(obj);
        func_8011A124(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Trigger a diminishing rotation on contact and reset after the final swing. */
void func_8011A408(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        /* fall through */
    case 1:
        if (obj->unk68) {
            obj->unk80 = 0x800;
            obj->unk74 = 0x800;
            obj->unk7C = -0x200;
            obj->unk20 = 4;
            obj->unk5++;
        }
        break;
    case 2:
        if (obj->unk68) {
            if (obj->unk20 < 2) {
                obj->unk5 = 0;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C += obj->unk80 >> 4;
        } else {
            obj->unk8C -= obj->unk80 >> 4;
        }
        obj->unk8C &= 0xFFF;
        obj->unk80 += obj->unk7C;
        if (obj->unk80 == obj->unk74) {
            if (--obj->unk20 == 0) {
                obj->unk5++;
            } else {
                obj->unk7C *= -1;
                obj->unk80 -= 0x100;
                obj->unk7C += 0x40;
                obj->unk74 = obj->unk80;
            }
        } else if (obj->unk80 == -obj->unk74) {
            obj->unk7C *= -1;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk8C = 0;
        break;
    }
}

/* Set the bounds and update the swing before clearing the contact flag. */
void func_8011A5C0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 13;
        obj->unk6E = 28;
        obj->unk70 = 0;
        obj->unk72 = 46;
        obj->unk68 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_8011A408(obj);
        obj->unk68 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011A674);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011A7B0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011A8D8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011AA44);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011ABC0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011AD84);
