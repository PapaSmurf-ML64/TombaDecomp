#include "common.h"

extern s32 D_800A53AC; /* D_800A5398.y.w, accessed directly when carrying the player */
extern s16 D_8013BD24[][3];
extern void *D_8013DA88[];

/* Probably: update the falling and turning platform and carry the player on contact. */
void func_80137888(Obj *obj) {
    u8 state = obj->unk4;
    s32 angle, dx, dy;
    s32 z, resetZ;
    /* Keep the first animation load ahead of the rotation stores. */
    register void *animation asm("v0");
    void *resetAnimation;

    switch (state) {
    case 0:
        obj->unk0 = 2;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk6B = 1;
        obj->x.w = D_8013BD24[obj->unkC][2] * 65536;
        obj->y.w = D_8013BD24[obj->unkC][1] * 65536;
        z = D_8013BD24[obj->unkC][0];
        obj->unk1E = 7;
        obj->unkF = -9;
        obj->unkD = 128;
        animation = D_8013DA88[0];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->z.w = z * 65536;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unk20 = (func_80022570() & 0xFF) + 1;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (--obj->unk20 == 0) {
                obj->unk24 = D_8013DA88[1];
                func_800229FC(obj);
                obj->unk6A = 0;
                obj->unk0 = 1;
                obj->unk5++;
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk24 = D_8013DA88[5];
                obj->y.h.i += 24;
                func_800229FC(obj);
                obj->unk7E = 0;
                obj->unk8C = 0;
                obj->unk5++;
            }
            break;
        case 2:
            if (obj->unk7E < 0x600) {
                obj->unk7E += 32;
            }
            func_80022924(obj);
            if (obj->unk6A && !D_800A5398.unk69 && D_800A5444 < 2 &&
                D_800A5398.unk9C && (u32)(D_800A5436 - 5) >= 2) {
                D_800A53AC += obj->unk7E * 256;
            }
            if (obj->unk69) {
                obj->unk24 = D_8013DA88[2];
                func_800229FC(obj);
                obj->unk69 = 0;
                obj->unk5++;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                obj->unk8C = 0;
                obj->unk0 = 2;
                obj->unk24 = D_8013DA88[6];
                func_800229FC(obj);
                obj->unk7E = 0;
                obj->unk5 = 6;
            }
            break;
        case 3:
            if (obj->unk69) {
                obj->unk69 = 0;
                if (((obj->unk8C + 64) & 0xFF) > 128U) {
                    obj->unk24 = D_8013DA88[4];
                    func_800229FC(obj);
                    obj->unk22 = 4;
                    obj->unk5++;
                }
                angle = (obj->unk8C + 4) & 0x7F;
                if ((u32)angle < 8) {
                    if (obj->unk6A) {
                        if (func_80022A50(obj)) {
                            obj->unk24 = D_8013DA88[9];
                            func_800229FC(obj);
                        }
                    } else {
                        obj->unk24 = D_8013DA88[2];
                    }
                } else {
                    angle = obj->unk8C;
                    if (angle < 128) {
                        angle += 128;
                        obj->unk2E = 1;
                    } else {
                        obj->unk2E = 0;
                    }
                    angle &= 255;
                    dx = -func_8002293C((obj->unk8C * 2) & 0x7E, 0x300);
                    dy = -func_8002293C(obj->unk8C & 0x7F, 0x400);
                    obj->unk40->w += (D_8007DB88[angle] * dx) >> 4;
                    obj->y.w += (D_8007D788[angle] * dy) >> 4;
                    if (obj->unk6A) {
                        if ((u32)(D_800A5436 - 5) >= 2) {
                            D_800A5398.unk40->w += (D_8007DB88[angle] * dx) >> 4;
                            D_800A53AC += (D_8007D788[angle] * dy) >> 4;
                        }
                        if (func_80022A50(obj)) {
                            obj->unk24 = D_8013DA88[10];
                            func_800229FC(obj);
                        }
                    } else {
                        obj->unk24 = D_8013DA88[3];
                    }
                    obj->y.h.i += 2;
                }
                func_800229FC(obj);
            } else {
                obj->unk24 = D_8013DA88[4];
                func_800229FC(obj);
                obj->unk22 = 4;
                obj->unk5++;
            }
            break;
        case 4:
            if (--obj->unk22 == 0) {
                obj->unk24 = D_8013DA88[5];
                func_800229FC(obj);
                obj->unk6A = 0;
                obj->unk7E = 0;
                obj->unk8C = 0;
                obj->unk5 = 2;
            }
            break;
        case 5:
            obj->unk8C = 0;
            obj->unk0 = 2;
            obj->unk24 = D_8013DA88[6];
            func_800229FC(obj);
            obj->unk7E = 0;
            obj->unk5++;
        case 6:
            if (func_80022A50(obj)) {
                obj->x.w = D_8013BD24[obj->unkC][2] * 65536;
                obj->y.w = D_8013BD24[obj->unkC][1] * 65536;
                resetZ = D_8013BD24[obj->unkC][0];
                resetAnimation = D_8013DA88[0];
                obj->unk8C = 0;
                obj->unk24 = resetAnimation;
                obj->z.w = resetZ * 65536;
                func_800229FC(obj);
                obj->unk20 = (func_80022570() & 0xFF) + 1;
                obj->unk5 = 0;
            }
            break;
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

/* Initialize the sprite and advance its state when the animation ends. */
void func_80137F84(u8 *obj) {
    u8 state = obj[4];

    switch (state) {
    case 0:
        obj[0] = 2;
        *(s16 *)(obj + 0x1E) = 7;
        ((s8 *)obj)[0xF] = -9;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        obj[0xD] = 128;
        *(s32 *)(obj + 0x3C) = D_1F8002D4[0];
        *(void **)(obj + 0x24) = D_8013DA88[7];
        func_800229FC((Obj *)obj);
        goto advance;
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
        advance:
            obj[4]++;
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_8001872C((Obj *)obj);
        break;
    }
}

/* Probably: update the platform or its animation-only variant. */
void func_80138084(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        func_80137888(obj);
        break;
    case 1: {
        u8 state = obj->unk4;

        switch (state) {
        case 0:
            obj->unk0 = 2;
            obj->unk1E = 7;
            obj->unkF = -9;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unkD = 128;
            obj->unk3C = D_1F8002D4[0];
            obj->unk24 = D_8013DA88[7];
            func_800229FC(obj);
            goto advance;
        case 1:
            func_80022E44(obj);
            if (func_80022A50(obj)) {
            advance:
                obj->unk4++;
            }
            break;
        case 2:
            obj->unk4 = state + 1;
            break;
        case 3:
            func_8001872C(obj);
            break;
        }
        break;
    }
    }
}
