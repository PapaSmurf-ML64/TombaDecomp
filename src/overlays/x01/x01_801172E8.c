#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_801172E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_8011767C);

extern void *D_8013D944[];
void func_80117BBC(Obj *obj);

/* Start the delayed sprite, set up subtype 2 vertices and update by subtype. */
void func_80117A74(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (obj->unk22) {
            obj->unk22--;
            break;
        }
        obj->unk4++;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D944[obj->unk3];
        if (obj->unk3 == 2) {
            GteSVec *vertices = (GteSVec *)&obj->unkB4;

            vertices[0].z = -2;
            vertices[0].y = 0;
            vertices[0].x = 0;
            vertices[1].z = 2;
            vertices[1].y = 0;
            vertices[1].x = 0;
            vertices[2].z = -2;
            vertices[2].y = 32;
            vertices[2].x = 0;
            vertices[3].z = 2;
            vertices[3].y = 32;
            vertices[3].x = 0;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 1:
            func_80117BBC(obj);
            break;
        case 2:
            func_80022E44(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* NONMATCHING notes: GCC folds sign extension into the speed shift, adding a word (67/76 words differ). */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117BBC);

/* Spawn up to 32 objects in pairs around the supplied point. */
void func_80117CE8(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 32; i++) {
        Obj *obj = func_800183E4();

        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 14;
            obj->unk40->w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->unk44->w = (u32)z << 16;
            obj->unk20 = 64;
            obj->unk3 = 1;
            obj->unkC = 0;
            obj->unk22 = (i & 1) * 8;
            if ((i >> 1) & 1) {
                obj->unk22 += 8;
            }
            obj->unk84 = (i >> 1) * 16;
            obj->unk2E = 1;
            obj->unk88 = 0;
            obj->unk40->w += D_8007DB88[obj->unk84] * 32;
            obj->y.w += D_8007D988[obj->unk84] * 32;
        }
    }
}

extern void *D_8013DA0C[];

/* Set the sprite scale and rotation from the packed parameter byte. */
void func_80117E10(Obj *obj) {
    u32 scale, rotation;

    switch (obj->unk4) {
    case 0:
        if (obj->unk3 < 2) {
            obj->unk1E = 8;
        } else {
            obj->unk1E = 10;
        }
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013DA0C[obj->unk3];
        obj->unk4++;
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117F6C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_801180F8);

/* Spawn a type 0x1F object and start its lifetime timer. */
void func_80118534(s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk0 = 1;
        obj->unk2 = 0x1F;
        obj->unk3 = 0;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
        obj->unk20 = 0xC;
    }
}

extern void *D_8013D9FC[];

/* Initialize the scaled sprite and advance when its animation finishes. */
void func_801185B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unkF = -20;
        obj->unkD = 0x80;
        subtype = obj->unk3;
        model = D_1F8002D4[0];
        obj->unk3C = model;
        obj->unk24 = D_8013D9FC[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 0x2D object with the supplied subtype and position. */
void func_801186AC(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk3 = subtype;
        obj->unk0 = 1;
        obj->unk2 = 0x2D;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80118734);

extern void *D_8013DACC[];

/* Initialize the type 0x3D object and start its selected animation. */
void func_80118A30(Obj *obj) {
    s32 index;

    obj->unk0 = 1;
    obj->unk2 = 0x3D;
    obj->unkA = 2;
    obj->unkF = -0x1E;
    obj->unk1E = 0xB;
    index = *(s16 *)&obj->unkAC;
    obj->unkB = 0;
    obj->unkD = 0;
    obj->unk3C = D_1F8002D4[0];
    obj->unk24 = D_8013DACC[index];
    func_800229FC(obj);
}
