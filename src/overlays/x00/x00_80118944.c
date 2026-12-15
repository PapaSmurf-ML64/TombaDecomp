#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80118944);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80118BB4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80118CD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80119498);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80119648);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80119768);

extern void *D_8013A55C[];
void func_80119768(Obj *obj);

/* Set the subtype animation and run the subtype-zero update while active. */
void func_8011998C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk98 = 10;
        obj->unk9A = 0;
        obj->unk1E = 12;
        obj->unkF = -5;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk4++;
        obj->unk24 = D_8013A55C[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj) && obj->unk3 == 0) {
            func_80119768(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80118944", func_80119A94);

/* Attempt three type-0xB spawns along a diagonal with random variants and timers. */
void func_80119D80(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Obj *obj = func_800183E4();

        if (obj != NULL) {
            obj->unk0 = 1;
            obj->unk2 = 0xB;
            obj->unk40->w = (x + i * 24 - 24) << 16;
            obj->y.w = (y + (i - 1) * 16) << 16;
            obj->unk44->w = z << 16;
            obj->unk3 = func_80022570() & 3;
            obj->unkC = func_80022570() & 1;
            obj->unk20 = func_80022570() & 31;
        }
    }
}

extern void *D_8013A460;

/* Restart the sprite animation when the player state matches its variant. */
void func_80119E60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk2E = 0;
        obj->unk1E = 12;
        model = D_1F8002D4[0];
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unkF = -7;
        animation = D_8013A460;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1: {
        u8 substate;

        func_80022E44(obj);
        substate = obj->unk5;
        if (substate == 0) {
            goto restart;
        }
        if (substate == state) {
            goto animate;
        }
        break;
    restart:
        if (D_8009B698[0xA] == obj->unkC) {
            obj->unk24 = D_8013A460;
            func_800229FC(obj);
            obj->unk5++;
        }
        break;
    animate:
        if (func_80022A50(obj) != 0) {
            obj->unk5 = 0;
        }
        break;
    }
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
