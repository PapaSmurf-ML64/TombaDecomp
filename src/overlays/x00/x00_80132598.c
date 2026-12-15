#include "common.h"

extern void *D_8013A4C4, *D_8013A4CC, *D_8013A4D0;

/* Launch the sprite, change its animation on contact and wait for landing. */
void func_80132598(Obj *obj) {
    u16 area;
    u16 flags;

    switch (obj->unk6) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk0 = 2;
        /* Scalar stores preserve the order of the area and animation loads. */
        *(s16 *)((u8 *)obj + 0x7C) = obj->unk40->h.i;
        *(s16 *)((u8 *)obj + 0x7E) = -1024;
        obj->unk24 = D_8013A4CC;
        func_800229FC(obj);
        area = D_8009BCCA;
        *(s16 *)((u8 *)obj + 0x78) = 1;
        obj->unk68 = area;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        flags = ((u16 *)obj->unk24)[2];
        obj->unk2E = flags;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) obj->unk6 = 2;
        break;
    case 2:
        func_80022A50(obj);
        flags = ((u16 *)obj->unk24)[2];
        obj->unk2E = flags;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 32)) {
            *(u16 *)((u8 *)obj + 0x2E) = D_800A53C6 ^ 1;
            obj->unk24 = D_8013A4D0;
            func_800229FC(obj);
            obj->unk6 = 3;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk0 = 1;
            obj->unk6 = 4;
        }
        break;
    case 4:
        if (func_80022A50(obj)) {
            obj->unk24 = D_8013A4C4;
            func_800229FC(obj);
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_801327B8);

/* Spawn a type-0x12 sprite facing the same way as the player. */
void func_80133408(s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        u16 facing;

        obj->unk0 = 1;
        obj->unk2 = 0x12;
        facing = D_800A53C6;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk2E = facing & 1;
        /* The scalar store keeps the animation load after the model store. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        obj->unk24 = D_8013A4CC;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
    }
}

extern void *D_8013A5B8, *D_8013A5BC;

static inline void x00_StartTimedAnimation(Obj *obj, void *anim, s16 timer, u8 state) {
    obj->unk24 = anim;
    func_800229FC(obj);
    obj->unk20 = timer;
    obj->unk6 = state;
}

static inline void x00_AdvanceTimedAnimation(Obj *obj) {
    func_80022A50(obj);
    if (--obj->unk20 == 0) obj->unk6 = 0;
}

/* Separate identical cases keep the original switch comparisons. */
/* Choose a random animation and play it for 32 or 64 updates. */
void func_801334D4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch (obj->unk6) {
        case 0:
            if (func_80022570() & 1) {
                x00_StartTimedAnimation(obj, D_8013A5B8, 64, 2);
            } else {
                x00_StartTimedAnimation(obj, D_8013A5BC, 32, 1);
            }
            break;
        case 1:
            x00_AdvanceTimedAnimation(obj);
            break;
        case 2:
            x00_AdvanceTimedAnimation(obj);
            break;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            switch (func_80022570() & 3) {
            case 0:
            case 1:
                x00_StartTimedAnimation(obj, D_8013A5B8, 64, 1);
                break;
            case 2:
                x00_StartTimedAnimation(obj, D_8013A5BC, 32, 1);
                break;
            case 3:
                x00_StartTimedAnimation(obj, D_8013A5BC, 32, 1);
                break;
            }
            break;
        case 1:
            x00_AdvanceTimedAnimation(obj);
            break;
        }
        break;
    }
}

/* Launch the sprite and accelerate it downward until it becomes inactive. */
static inline void x00_LaunchSprite(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unk2E = 0;
        obj->unk7C = 0x200;
        obj->unk7E = -0x400;
        obj->unk8 = GetClut(256, 496);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 0x40;
        if (obj->unk7E > 0x780) {
            obj->unk7E = 0x780;
        }
        if (!obj->unk1) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the launch sequence independently of the event controller. */
void func_8013364C(Obj *obj) {
    x00_LaunchSprite(obj);
}

/* Set up the sprite, cycle its animation and launch it on command. */
void func_80133748(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk1E = 8;
        obj->unk2E = 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unkA = 0;
        obj->unk8 = GetClut(256, 497 - obj->unk3);
        func_800229FC(obj);
        obj->unk8C = 0;
        obj->unk1C |= 0x80;
        obj->unk4++;
        obj->unk5 = obj->unk3;
        if (D_8009C111 == 255) obj->unk4 = 3;
        break;
    case 1:
        func_80022E44(obj);
        if (D_8009C111 == 255) {
            if (!obj->unk1) obj->unk4 = 3;
        } else if (!obj->unk1) {
            break;
        }
        func_801334D4(obj);
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk1) obj->unk5 = 1;
            break;
        case 1:
            break;
        case 2:
            x00_LaunchSprite(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133A04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133CC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133F64);
