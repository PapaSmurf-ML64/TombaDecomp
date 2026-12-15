#include "common.h"
#include "agentS_obj.h"

/* Run the area callback and select exits from the player coordinates. */
void func_80115310(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->unk5 = state + 1;
        }
        ((Fix32 *)obj->unk38)->h.i = 0;
        func_8002A334(obj);
        break;
    case 1: {
        s32 area;

        D_8007C5D4[obj->unk3](obj);
        area = D_8009BCA0.unk2A;
        if (area == state) {
            goto area1;
        }
        if (area == 2) {
            goto area2;
        }
        break;
    area1:
        /* Read scratchpad X again for the second exit check. */
        if (*(s16 *)0x1F80016A < 20 && D_1F80016E >= -59) {
            goto first_exit;
        }
        if (D_1F80016A >= 291 && D_1F80016E >= -59 && D_1F800172 >= 91) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        break;
    area2:
        if (D_1F80016A < 103 && D_1F80016E >= -59) {
        first_exit:
            func_80029BD8((u8 *)obj, 1, 0);
        }
        break;
    }
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

extern void *D_8011B5DC[], *D_8011B5E8[];

static inline void set_sprite(Obj *obj, u8 flags, s16 depth, s8 priority, void **anims) {
    obj->unkD = flags;
    obj->unk1E = 4;
    obj->z.h.i = depth;
    obj->unkF = priority;
    obj->unk24 = anims[obj->unkC];
}

/* Configure the sprite by subtype and apply camera offsets except for subtype 1. */
void func_801154CC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            set_sprite(obj, 1, 200, 2, D_8011B5DC);
            break;
        case 1:
            set_sprite(obj, 0x81, 100, 10, D_8011B5DC);
            break;
        case 2:
            set_sprite(obj, 1, 100, 50, D_8011B5DC);
            break;
        case 3:
            set_sprite(obj, 1, 100, -10, D_8011B5E8);
            break;
        }
        obj->unk3C = *(s32 *)0x1F8002D4;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 != state) {
            obj->unk1 = 1;
            /* Store X before reading the Y offset. */
            *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
            obj->y.h.i = obj->unk34 - D_1F800186;
            func_80018C40(obj);
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

s32 func_801159D8(Obj *obj);
s32 func_80115C74(Obj *obj);

/* Run the model transitions and move left when the interaction finishes. */
void func_80115724(Obj *obj) {
    u8 state = obj->unk4;
    u8 *event;

    switch (state) {
    case 0:
        if (D_8009C174 == 0xFF) {
            obj->unk4 = 2;
            break;
        }
        obj->unk4 = state + 1;
        D_8009C3EA = 0;
        obj->unk68 = 0;
        if (!obj->unkC) {
            *(u8 **)((u8 *)obj + 0xA0) = NULL;
            obj->unk0 = 2;
        } else if (obj->unkC == 1) {
            obj->unk84 = 0;
            obj->unk88 = -1024;
            obj->unk8C = 0;
            obj->unkA4 = 0;
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 4;
            obj->unk72 = 8;
        } else {
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk0 = 2;
        }
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        if (obj->unkC != 1) {
            if (D_8009C3EA == 4) {
                obj->unk7C = -384;
                obj->x.w -= 0x18000;
                obj->unk8C += 128;
            }
            break;
        }
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                obj->unk68 = 0;
                obj->unk7 = 0;
                obj->unk5++;
            }
            break;
        case 1:
            if (func_801159D8(obj)) {
                obj->unk20 = 30;
                obj->unk5++;
                D_8009C3EA = 1;
            }
            break;
        case 2:
            event = &D_8009C3EA;
            if (*event == 2) {
                obj->unk5++;
            }
            if (*event == 4) {
                obj->unk7C = -384;
                obj->unk20 = 60;
                obj->unk5 = 5;
            }
            break;
        case 3:
            if (func_80115C74(obj)) {
                D_8009C3EA = 3;
                obj->unk5 = 4;
            }
            break;
        case 4:
            break;
        case 5:
            obj->x.w += obj->unk7C << 8;
            if (!--obj->unk20) {
                obj->unk5 = 4;
                D_8009C3EA = 5;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* NONMATCHING: target model pointer loads and workspace registers differ, 25/167 words. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801159D8);

/* NONMATCHING: model file base reloads and workspace stores differ, 109/141 words. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115C74);

/* Launch the item and update its arc for 60 active frames. */
void func_80115EA8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_8003FDD4(obj);
        obj->unk80 = -128;
        obj->unk82 = 213;
        obj->unk30 = 60 * 65536;
        obj->unk34 = -80 * 65536;
        obj->unk38 = 0;
        obj->unk40->w = obj->unk30;
        obj->y.w = obj->unk34;
        obj->unk44->w = obj->unk38;
        obj->unk7E = -1280;
        obj->unk20 = 60;
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk0 = 4;
        obj->unk4++;
        break;
    case 1:
        if (func_80022E44(obj)) {
            obj->unk30 += obj->unk80 * 256;
            obj->unk34 += obj->unk82 * 256;
            obj->unk34 += obj->unk7E * 256;
            obj->unk40->w = obj->unk30;
            obj->y.w = obj->unk34;
            obj->unk44->w = obj->unk38;
            if (obj->unk7E < 2048) {
                obj->unk7E += 40;
            }
            if (obj->unk7E > 0) {
                obj->unk0 = 1;
            }
            if (--obj->unk20 == 0) {
                obj->unk4++;
            }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* NONMATCHING: model base and state reads trade places, 2 of 80 words differ. */
INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116064);

extern void *D_8011B750[];
extern s16 D_800771F0[];

/* Move vertically through two cycles, moving horizontally on the first, then turn. */
void func_801161A4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk28 = D_800771F0;
        obj->unk88 = 0;
        obj->unk82 = 96;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8011B750[0];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        goto move;
    case 2:
        func_80022A50(obj);
    move:
        obj->y.w -= (D_8007DB88[(u8)obj->unk88] * obj->unk82) >> 4;
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        if (obj->unk88 == 0) {
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk2E = 1 - obj->unk2E;
        obj->unk6 = 1;
        break;
    }
}

extern s32 D_1F8002F0[];

/* Set up the object's dimensions and animation, update it, or release it. */
void func_801162F8(Obj *obj) {
    s32 model;
    void *anim;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unkD = 1;
        obj->unk8 = 0x7952;
        obj->unk1E = 9;
        model = D_1F8002F0[0];
        anim = D_8011B750[0];
        obj->unk3C = model;
        obj->unk24 = anim;
        *(s16 *)&obj->unkAC = 0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801161A4(obj);
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}
