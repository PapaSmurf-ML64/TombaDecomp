#include "common.h"
#include "agentS_obj.h"

extern u8 D_80077220[];
extern void *D_8012E22C, *D_8012E230;

/* Dive along a wave, and wait while the player is near before diving again. */
void func_801244B0(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;
    s16 landed;

    switch (obj->unk6) {
    case 0:
        /* Keep the first three stores in order and on the saved register. */
        *(void *volatile *)&obj->unk28 = D_80077220;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s16 *)&obj->unk82 = 0x100;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012E22C;
        func_800229FC(obj);
        func_8001FFE8(0x97);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= (D_8007DB88[*(u8 *)&obj->unk88] * obj->unk82) >> 4;
        landed = func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        if (hit && landed) {
            obj->unk20 = 12;
            obj->unk6 = 4;
            break;
        }
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        if (obj->unk88 >= 0xC0) {
            func_8001FFE8(0x97);
            obj->unk88 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk1 == 0) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        if ((((u16)obj->unk40->h.i - (u16)D_800A53D8[1] + 0x60) & 0xFFFF) >= 0xC1) {
            obj->unk6--;
        } else {
            obj->unk6++;
        }
        break;
    case 3:
        if (D_800A5398.unk0 != 1 || D_800A5444 >= 2) {
            obj->unk6 = 1;
        } else {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 1;
            obj->unk20 = 16;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    }
}

extern void *D_8012E240;

/* Swim beside the carrier object at 0xA8; while it signals, follow its moves, else switch to mode 4 or back to mode 0. */
void func_8012477C(Obj *obj) {
    s32 mode;
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing, offset;
    Obj *carrier;
    s16 dyc;
    s16 dyo;
    s16 dxc;
    s16 dxo;

    switch (obj->unk6) {
    case 0:
        /* Volatile keeps these three stores first and in order. */
        *(void *volatile *)&obj->unk28 = D_8007722C;
        *(volatile s16 *)&obj->unk82 = 0x180;
        *(volatile s16 *)&obj->unk7E = -24;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012E230;
        func_800229FC(obj);
        obj->unk30 = (*(Obj **)obj->padA8)->unk40->h.i;
        obj->unk34 = (*(Obj **)obj->padA8)->y.h.i;
        break;
    case 1:
        obj->unk6++;
        obj->unk20 = 0;
        if ((s16)(D_1F80016A - obj->unk40->h.i) >= 0) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
    case 2:
        func_80022A50(obj);
        if (((u16)(obj->unk40->h.i - D_1F800176 - 0x30)) < 0x110) {
            func_80022618(obj, obj->unk2E);
            flags = obj->unk9D;
            dir = obj->unk2E;
            if ((flags & 2) && dir == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->unk2E = 1 - obj->unk2E;
            }
            obj->y.w += obj->unk82 << 8;
            if (obj->unk82 > -0x180) {
                obj->unk82 += obj->unk7E;
            }
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        } else {
            *(s16 *)&obj->unkAC = 4;
            obj->unk6++;
            obj->unk24 = D_8012E240;
            func_800229FC(obj);
            obj->unk28 = D_80077220;
        }
        break;
    case 3:
        func_80022618(obj, obj->unk2E);
#ifndef VERSION_EU
        obj->y.w += obj->unk82 << 8;
#endif
        {
            u8 flags = obj->unk9D;
            u16 dir = obj->unk2E;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
#ifdef VERSION_EU
        obj->y.w += obj->unk82 << 8;
#endif
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 4:
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012E22C;
        func_800229FC(obj);
        obj->unk82 = 0x100;
        obj->unk88 = 0;
        obj->unk2E = 1 - obj->unk2E;
        func_8001FFE8(0x97);
        break;
    case 5:
        func_80022A50(obj);
        obj->y.w += (D_8007DB88[obj->unk88] * obj->unk82) >> 4;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        obj->unk88 = (obj->unk88 + 2) & 0xFF;
        break;
    }

    {
        Obj *signal = *(Obj **)obj->padA8;

        if (*(u16 *)((u8 *)signal + 4) == 0x102) {
            mode = -1;
            goto checkMode;
        }
        if (*(u16 *)((u8 *)signal + 4) == 0x202) {
            if ((s16)(signal->unk40->h.i - obj->unk40->h.i) < 0) {
                if (signal->unk2E & 1) {
away:
                    mode = -2;
                    goto checkMode;
                }
                mode = 1;
                goto checkMode;
            }
            if (!(signal->unk2E & 1)) {
                goto away;
            }
            mode = 1;
            goto checkMode;
        }
        mode = 0;
    }
checkMode:
    switch (mode) {
    case -2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case -1:
        carrier = *(Obj **)obj->padA8;
        dyc = carrier->y.h.i - obj->unk34;
        dyo = obj->y.h.i - carrier->y.h.i;
        dxc = carrier->unk40->h.i - obj->unk30;
        dxo = obj->unk40->h.i - carrier->unk40->h.i;
        if (dxo > 0 && dxc > 0) {
            obj->unk40->h.i += dxc >> 1;
        } else if (dxo < 0 && dxc < 0) {
            obj->unk40->h.i += dxc >> 1;
        }
        if (dyo >= -0x4F) {
            obj->y.h.i -= dyc >> 1;
        } else {
            obj->y.h.i += dyc >> 1;
        }
        {
            u8 flags = obj->unk9D;
            u16 dir = obj->unk2E;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        obj->unk30 = (*(Obj **)obj->padA8)->unk40->h.i;
        obj->unk34 = (*(Obj **)obj->padA8)->y.h.i;
        break;
    case 0:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        obj->unk5 = 4;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_8012E25C, *D_8012E260, *D_8012E264, *D_8012E268;
extern void *D_8012E26C[];

/* Approach the camera point and grab, lift and release the player on contact. */
void func_80124D7C(Obj *obj) {
    u8 flags;
    u16 dir;
    s16 facing, offset;
    SVec2 start, target;
    /* Keep the player step address in v0 for both release paths. */
    register u8 *step asm("v0");
    s16 *py;
    Obj *carrier;
    Obj *child;
    s32 hit;
    s16 landed;

    switch (obj->unk6) {
    case 0:
        carrier = *(Obj **)obj->padA8;
        if (*(u16 *)&carrier->unk4 == 0x301 || carrier->unk4 == 2) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        obj->unk6++;
        start.x = obj->unk40->h.i;
        start.y = obj->y.h.i;
        target.x = D_1F80016A;
        target.y = D_1F80016E - 64;
        obj->unk88 = func_8002331C(start, target);
        if ((u32)(obj->unk88 - 65) < 128) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        /* Commit speed, timer and animation index before loading the animation. */
        *(volatile s16 *)&obj->unk80 = 0x180;
        *(volatile s16 *)&obj->unk20 = 180;
        *(volatile s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E230;
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        obj->unk40->w += (D_8007DB88[*(u8 *)&obj->unk88] * obj->unk80) >> 4;
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += (D_8007D988[*(u8 *)&obj->unk88] * obj->unk80) >> 4;
        landed = func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 32);
        if (hit || landed) {
            obj->unk6 = 10;
            obj->unk2E = 1 - obj->unk2E;
            break;
        }
        if (--obj->unk20 == -1) {
            obj->unk6 = 10;
            break;
        }
        if ((((u16)obj->unk40->h.i - (u16)D_800A53D8[1] + 8) & 0xFFFF) <= 16) {
            *(s16 *)&obj->unkAC = 0;
            obj->unk6++;
            obj->unk24 = D_8012E25C;
            func_800229FC(obj);
            child = func_80018354();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 0x21;
                child->unk3 = obj->unk3;
                child->unkC = 1;
                child->unkA = 0;
                child->unkF = obj->unkF;
                child->unk4 = obj->unk4;
                child->unk5 = obj->unk5;
                child->unk6 = obj->unk6;
                child->unk1E = obj->unk1E;
                child->unkD = 1;
                child->unk8 = obj->unk8;
                child->unk3C = obj->unk3C;
                *(s16 *)&child->unkAC = 0;
                child->unk24 = D_8012E26C[*(s16 *)&obj->unkAC];
                func_800229FC(child);
                child->unk2E = obj->unk2E;
                child->unk40->w = obj->unk40->w;
                child->y.w = obj->y.w;
                child->unk44->w = obj->unk44->w;
                child->unk6C = 16;
                child->unk6E = 32;
                child->unk70 = 0;
                child->unk72 = 32;
                child->unk90 = obj;
            }
            obj->unk6C = 16;
            obj->unk6E = 32;
            obj->unk70 = 16;
            obj->unk72 = 48;
            obj->unk6A = 1;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk6A == 2) {
            obj->unk6++;
            break;
        }
        obj->y.h.i += 2;
        if ((s16)func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 32) || obj->unk69) {
            obj->unk6 = 10;
            obj->unk6A = 0;
            obj->unk69 = 0;
        }
        break;
    case 3:
        *(s16 *)&obj->unkAC = 1;
        obj->unk6++;
        obj->unk24 = D_8012E260;
        func_800229FC(obj);
        func_8001FFE8(0x9B);
        break;
    case 4:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 5:
        *(s16 *)&obj->unkAC = 2;
        obj->unk6++;
        obj->unk24 = D_8012E264;
        func_800229FC(obj);
        break;
    case 6:
        if (func_80022A50(obj)) {
            obj->unk20 = 32;
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(obj);
        obj->y.h.i -= 2;
        py = &D_800A53AE;
        *py -= 2;
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 8: {
        s32 radius;
        s32 width;

        /* A single pass loads the radius before the width. */
        do {
            radius = 16;
        } while (0);
        width = 32;

        /* Keep the width and height stores ahead of the offsets and animation index. */
        *(volatile s16 *)&obj->unk6E = width;
        *(volatile s16 *)&obj->unk72 = width;
        *(volatile s16 *)&obj->unk6C = radius;
        *(volatile s16 *)&obj->unk70 = radius;
        *(volatile s16 *)&obj->unkAC = 3;
        obj->unk6++;
        obj->unk24 = D_8012E268;
        func_800229FC(obj);
        obj->unk20 = radius;
        break;
    }
    case 9:
        if (--obj->unk20 == -1) {
            step = &D_800A539E;
            (*step)++;
            D_800A53C6 = obj->unk2E;
            obj->unk6A = 0;
        }
        if (func_80022A50(obj)) {
            *(s16 *)&obj->unkAC = 0;
            obj->unk6++;
            obj->unk24 = D_8012E22C;
            func_800229FC(obj);
        }
        break;
    case 10:
        obj->unk0 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        break;
    }
    if (!D_8009BCD8 && obj->unk6A == 2) {
        step = &D_800A539E;
        (*step)++;
        D_800A53C6 = obj->unk2E;
        obj->unk6A = 0;
    }
}

extern void *D_8012E270, *D_8012E274;

/* Follow the parent and select or advance the current animation. */
void func_80125410(Obj *obj) {
    obj->unk40->w = obj->unk90->unk40->w;
    obj->y.w = obj->unk90->y.w;
    obj->unk44->w = obj->unk90->unk44->w;
    switch (obj->unk6) {
    case 3:
        *(s16 *)&obj->unkAC = 1;
        obj->unk6++;
        obj->unkF++;
        obj->unk24 = D_8012E270;
        func_800229FC(obj);
        break;
    case 5:
        *(s16 *)&obj->unkAC = 2;
        obj->unk24 = D_8012E274;
        func_800229FC(obj);
        break;
    case 2:
    case 4:
    case 6:
    case 7:
        func_80022A50(obj);
        break;
    default:
        obj->unk4 = 3;
        break;
    }
}

/* Hop up or down toward the parent's height, then walk along the floor for a while. */
void func_80125504(Obj *obj) {
    s16 facing;
    s16 offset;
    u8 flags;
    u16 dir;

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E230;
        func_800229FC(obj);
        if ((*(Obj **)((u8 *)obj + 0xA8))->y.h.i > obj->y.h.i) {
            obj->unk74 = 0;
        } else {
            obj->unk74 = 1;
        }
        obj->unk82 = 0x200;
        obj->unk7E = -8;
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk74 == 0) {
            obj->y.w -= obj->unk82 << 8;
        } else {
            obj->y.w += obj->unk82 << 8;
        }
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        obj->unk82 += obj->unk7E;
        if (obj->unk82 <= 0) {
            /* Keep the timer store first. */
            *(volatile s16 *)&obj->unk20 = 24;
            *(s16 *)&obj->unkAC = 0;
            obj->unk24 = D_8012E22C;
            func_800229FC(obj);
            obj->unk28 = D_80077220;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
#ifdef VERSION_EU
        flags = obj->unk9D;
        dir = obj->unk2E;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
#endif
        if (obj->unk74 == 0) {
            obj->y.w -= obj->unk82 << 8;
        } else {
            obj->y.w += obj->unk82 << 8;
        }
        if (obj->unk82 >= -0x200) {
            obj->unk82 += obj->unk7E;
        }
#ifndef VERSION_EU
        flags = obj->unk9D;
        dir = obj->unk2E;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
#endif
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern u8 D_800A5444;

/* Dive along a wave, turn toward the parent when close, and pace back and forth otherwise. */
void func_801257A8(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;
    Obj *parent;
    u16 x;
    u32 behind;
    s16 landed;
    s32 edge;

    switch (obj->unk6) {
    case 0:
        /* Keep the first three stores in order and on the saved register. */
        *(void *volatile *)&obj->unk28 = D_80077220;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s16 *)&obj->unk82 = 0x100;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012E22C;
        func_800229FC(obj);
        func_8001FFE8(0x97);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= (D_8007DB88[*(u8 *)&obj->unk88] * obj->unk82) >> 4;
        landed = func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        if (hit && landed) {
            obj->unk20 = 12;
            obj->unk6 = 6;
            break;
        }
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        if (obj->unk88 >= 0xC0) {
            obj->unk88 = 0;
            obj->unk6++;
            func_8001FFE8(0x97);
        }
        break;
    case 2:
        if (obj->unk1 == 0) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        parent = *(Obj **)((u8 *)obj + 0xA8);
        x = obj->unk40->h.i;
        if (((x - (u16)parent->unk40->h.i + 0x80) & 0xFFFF) < 0x101) {
            edge = (s16)x - 0xA0;
            behind = D_1F800176 - edge < 0;
            if (obj->unk2E == parent->unk2E) {
                if (obj->unk2E != behind) {
                    obj->unk2E = 1 - obj->unk2E;
                }
                obj->unk6++;
            } else if (obj->unk2E == behind) {
                obj->unk6++;
            } else {
                obj->unk6--;
            }
        } else if (parent->unk6 == 3) {
            obj->unk6 = 1;
        } else {
            obj->unk6 = 5;
        }
        break;
    case 3:
        obj->unk28 = D_80077220;
        obj->unk82 = -0x100;
        obj->unk7E = 2;
        obj->unk6++;
        /* Fall through. */
    case 4:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        flags = obj->unk9D;
        dir = obj->unk2E;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += obj->unk82 << 8;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        obj->unk82 += obj->unk7E;
        if (obj->unk82 >= 0x100) {
            obj->unk6 = 0;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    case 5:
        if (D_800A5398.unk0 != 1 || D_800A5444 >= 2) {
            obj->unk6 = 1;
        } else {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
        break;
    case 6:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 1;
            obj->unk20 = 16;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    }
}

/* Lunge forward, recoil on contact, then pause and turn around. */
void func_80125BD8(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing, offset;
    void *animation;
    /* The bounce and pause paths share a store through a0. Keep the timer in v1 to leave v0 for the substate. */
    register Obj *target __asm__("a0");
    register s16 wait __asm__("v1");

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 3;
        obj->unk6++;
        if (obj->unk2E) {
            obj->unk80 = -0x280;
            obj->unk7C = 0x200;
        } else {
            obj->unk80 = 0x280;
            obj->unk7C = -0x200;
        }
        /* Keep the timer and speed stores before their animation loads. */
        *(volatile s16 *)&obj->unk20 = 32;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E230;
        func_800229FC(obj);
        obj->unkA = 0;
        obj->unk8C = 0;
        obj->unk9A = 0;
        func_8001FFE8(156);
        break;
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->unk6 = 3;
            obj->unk82 = 0x200;
            obj->unk7E = -16;
            obj->unk20 = 0;
            *(s16 *)&obj->unkAC = 4;
            *(volatile s16 *)&obj->unk80 = obj->unk80 + obj->unk7C;
            animation = D_8012E240;
            goto animate;
        } else {
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 48);
            if (--obj->unk20 == -1) {
                obj->unk6++;
                *(s16 *)&obj->unkAC = 4;
                obj->unk24 = D_8012E240;
                func_800229FC(obj);
                obj->unk80 += obj->unk7C;
            }
        }
        break;
    case 2:
        obj->unk40->w += obj->unk80 << 8;
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (!hit) {
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 48);
        }
        if (func_80022A50(obj)) obj->unk6 = 4;
        break;
    case 3:
        if (func_80022A50(obj)) {
            *(s16 *)&obj->unkAC = 0;
            obj->unk24 = D_8012E22C;
            func_800229FC(obj);
        }
        obj->unk40->w -= obj->unk80 << 8;
        {
            u8 flags = obj->unk9D;
            u16 dir = obj->unk2E;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
        obj->y.w -= obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 <= -0x200) obj->unk6 = 4;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 48);
        break;
    case 4:
        wait = 32;
        *(volatile s16 *)&obj->unk20 = wait;
        obj->unk6++;
        *(s16 *)&obj->unkAC = 0;
        animation = D_8012E22C;
animate:
        target = obj;
        target->unk24 = animation;
        func_800229FC(target);
        break;
    case 5:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    }
}

extern void *D_8012E24C, *D_8012E250;

/* Roll along the ground while spinning, turn at walls, then hop up and land back in the idle state. */
void func_80126028(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk6B = 1;
        obj->unk0 = 4;
        obj->unk9A = 1;
        obj->unk6++;
        if (obj->unk2E) {
            obj->unk80 = -0x300;
            obj->unk7C = 16;
        } else {
            obj->unk80 = 0x300;
            obj->unk7C = -16;
        }
        /* Volatile keeps these stores ahead of the animation load. */
        *(volatile s16 *)&obj->unk20 = 28;
        obj->unkA = 2;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E24C;
        func_800229FC(obj);
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        obj->unk40->w += obj->unk80 << 8;
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 20) & 0xFF;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 0xFF;
        }
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->unk6 = 3;
            obj->unk2E = 1 - obj->unk2E;
            break;
        }
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        break;
    case 2:
        obj->unk40->w += obj->unk80 << 8;
        if (obj->unk80 != 0) {
            obj->unk80 += obj->unk7C;
        } else {
            obj->unk9A = 0;
        }
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 10) & 0xFF;
        } else {
            obj->unk8C = (obj->unk8C - 10) & 0xFF;
        }
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->unk6 = 3;
            obj->unk2E = 1 - obj->unk2E;
        } else {
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        }
        if (obj->unk8C == 0) {
            obj->unk6 = 5;
            obj->unkA = 0;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8012E250;
            func_800229FC(obj);
        }
        break;
    case 3:
        obj->unk82 = 0x200;
        obj->unk7E = -16;
        obj->unk20 = 0;
        obj->unk8C = 0;
        obj->unk6++;
        if (obj->unk2E) {
            obj->unk80 = -0x100;
        } else {
            obj->unk80 = 0x100;
        }
        obj->unk6B = 0;
        obj->unk9A = 0;
    case 4:
        obj->unk40->w += obj->unk80 << 8;
        flags = obj->unk9D;
        dir = obj->unk2E;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 8) & 0xFF;
        } else {
            obj->unk8C = (obj->unk8C - 8) & 0xFF;
        }
        if (obj->unk82 < -0x1FF) {
            obj->unk6 = 5;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8012E250;
            func_800229FC(obj);
        }
        break;
    case 5:
        if (func_80022A50(obj)) {
            *(volatile s32 *)&obj->unk8C = 0;
            obj->unkA = 0;
            *(volatile s16 *)&obj->unk20 = 32;
            *(s16 *)&obj->unkAC = 0;
            obj->unk6++;
            obj->unk24 = D_8012E22C;
            func_800229FC(obj);
            obj->unk9A = 0;
        }
        break;
    case 6:
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        flags = obj->unk9D;
        dir = obj->unk2E;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (!hit) {
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk0 = 1;
            obj->unk6B = 0;
            obj->unkF -= 2;
        }
        break;
    }
}

extern void *D_8012E244;

/* Drift in the current until released, then return to the idle state. */
void func_801265D8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unkF = D_800A5398.unkF + 1;
        if (obj->unk2E) {
            obj->unk80 = -0x100;
        } else {
            obj->unk80 = 0x100;
        }
        /* Keep these stores in order ahead of the animation load. */
        *(volatile s16 *)&obj->unk82 = 0x100;
        *(volatile s32 *)&obj->unk84 = 0;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E244;
        func_800229FC(obj);
        obj->unk9A = 0;
        break;
    case 1:
        {
            u8 flags;

            obj->unk30 = (D_8007DB88[*(u8 *)&obj->unk84] * obj->unk80) >> 4;
            obj->unk40->w += obj->unk30;
            obj->unk84 = (obj->unk84 + 1) & 0xFF;
            if (((Fix32 *)&obj->unk30)->h.i > 0) {
                flags = obj->unk9D;
                if (!(flags & 2) || obj->unk2E != (flags & 1)) {
                    func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 0x30, 1);
                }
            } else {
                flags = obj->unk9D;
                if (!(flags & 2) || obj->unk2E != (flags & 1)) {
                    func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 0x30, 0);
                }
            }
            obj->y.w = obj->y.w + ((D_8007D988[*(u8 *)&obj->unk88] * obj->unk82) >> 4) + 0x8000;
            obj->unk88 = (obj->unk88 + 3) & 0xFF;
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
            func_80022A50(obj);
        }
        if (obj->unkA7 == 0) {
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 2:
        {
            u8 flags;

            obj->unk30 = (D_8007DB88[*(u8 *)&obj->unk84] * obj->unk80) >> 4;
            obj->unk40->w += obj->unk30;
            obj->unk84 = (obj->unk84 + 1) & 0xFF;
            if (((Fix32 *)&obj->unk30)->h.i > 0) {
                flags = obj->unk9D;
                if (!(flags & 2) || obj->unk2E != (flags & 1)) {
                    func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 0x30, 1);
                }
            } else {
                flags = obj->unk9D;
                if (!(flags & 2) || obj->unk2E != (flags & 1)) {
                    func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 0x30, 0);
                }
            }
            obj->y.w = obj->y.w + ((D_8007D988[*(u8 *)&obj->unk88] * obj->unk82) >> 4) + 0x8000;
            obj->unk88 = (obj->unk88 + 3) & 0xFF;
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
            func_80022A50(obj);
        }
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        if (obj->unkA7) {
            obj->unk6 = 1;
        }
        break;
    case 3:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk0 = 1;
        obj->unkF -= 2;
        break;
    }
}

#ifndef VERSION_JP
extern u8 D_8009C131;

/* Wait for the timed event or mirror the linked object's progress. */
s32 func_80126A14(Obj *obj) {
    if (obj->unk3 == 0) {
        switch (obj->unk7) {
        case 0:
            if (D_8009C131 == 0xFF) {
                obj->unk7 = 3;
            } else {
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA0.unk6 = 1;
                obj->unk20 = 300;
                obj->unk7++;
                func_8001E31C(37, 0);
            }
            return 0;
        case 1:
            if (--obj->unk20 == -1) obj->unk7++;
            return 0;
        case 2:
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            obj->unk7++;
            return 0;
        case 3:
            return 1;
        }
        /* The original defines a result only for substates 0 through 3. */
    } else {
        obj->unk7 = (*(Obj **)((u8 *)obj + 0xA8))->unk7;
        return obj->unk7 == 3;
    }
}
#else
extern u8 D_8009C131;
#endif

extern u8 D_8009C496, D_8009C3E6, D_8009C3EB;
extern void *D_8012E254, *D_8012E258;

/* Knocked away: bounce off walls and the floor a few times, then rise while spinning; on the last hit, wait and spawn object 0x8A or 12 (Probably: the reward). */
void func_80126B64(Obj *obj) {
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 4;
        obj->unk6++;
        if (--obj->unk98 == 0) {
            obj->unk0 = 2;
        }
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012E254;
        func_800229FC(obj);
        if (obj->unk6B) {
            (*(Obj **)obj->padA8)->unk2E = 1 - obj->unk2E;
            obj->unk6B = 0;
            obj->unk9A = 0;
            func_8001FFE8(0x9D);
        }
        if (obj->unk2E) {
            obj->unk80 = 0x180;
            obj->unk7C = 0x80;
            obj->unk74 = 0;
        } else {
            obj->unk80 = -0x180;
            obj->unk7C = 0x80;
            obj->unk74 = 1;
        }
        obj->unk82 = -0x400;
        obj->unk7E = 32;
        obj->unkA = 0;
        break;
    case 1:
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->unk40->w += obj->unk80 << 8;
            flags = obj->unk9D;
            dir = obj->unk74;
            if ((flags & 2) && obj->unk2E == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->unk74 = 1 - obj->unk74;
                speed = -obj->unk80;
                obj->unk80 = speed;
                if ((s16)speed < 0) {
                    obj->unk80 += obj->unk7C;
                } else {
                    obj->unk80 -= obj->unk7C;
                }
            }
        }
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 < 0x400) {
            obj->unk82 += obj->unk7E;
        }
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x30);
        if (func_80022A50(obj)) {
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8012E258;
            func_800229FC(obj);
            if (obj->unk98 == 0) {
#ifdef VERSION_JP
                func_8001E31C(37, 0);
                if (!(D_8009C62B & 1)) {
                    if (obj->unk3 == 0) {
                        func_80041820(0x8A, 0, (s32)&obj->x, 0, 0);
                        D_8009C3EB = 1;
                    }
                } else {
                    if (obj->unk3 == 0) {
                        func_80041820(12, 0, (s32)&obj->x, 0, 0);
                        D_8009C3EB = 2;
                    }
                }
#endif
                obj->unk6 = 10;
                obj->unkB = 1;
                obj->unkF = 100;
                break;
            }
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->unk40->w += obj->unk80 << 8;
            flags = obj->unk9D;
            dir = obj->unk74;
            if ((flags & 2) && obj->unk2E == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->unk74 = 1 - obj->unk74;
                speed = -obj->unk80;
                obj->unk80 = speed;
                if ((s16)speed < 0) {
                    obj->unk80 += obj->unk7C;
                } else {
                    obj->unk80 -= obj->unk7C;
                }
            }
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        if (obj->unk82 > 0 && func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x10)) {
            obj->unk82 = -0x400;
            obj->unk7E = 32;
            if (obj->unk80 < 0) {
                obj->unk80 += obj->unk7C;
            } else {
                obj->unk80 -= obj->unk7C;
            }
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->unk40->w += obj->unk80 << 8;
            flags = obj->unk9D;
            dir = obj->unk74;
            if ((flags & 2) && obj->unk2E == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->unk74 = 1 - obj->unk74;
                speed = -obj->unk80;
                obj->unk80 = speed;
                if ((s16)speed < 0) {
                    obj->unk80 += obj->unk7C;
                } else {
                    obj->unk80 -= obj->unk7C;
                }
            }
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        if (obj->unk82 > 0 && func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x10)) {
            obj->unk82 = -0x300;
            obj->unk7E = 32;
            if (obj->unk80 < 0) {
                obj->unk80 += obj->unk7C;
            } else {
                obj->unk80 -= obj->unk7C;
            }
            obj->unk6++;
        }
        break;
    case 4:
        func_80022A50(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->unk40->w += obj->unk80 << 8;
            flags = obj->unk9D;
            dir = obj->unk74;
            if ((flags & 2) && obj->unk2E == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->unk74 = 1 - obj->unk74;
                speed = -obj->unk80;
                obj->unk80 = speed;
                if ((s16)speed < 0) {
                    obj->unk80 += obj->unk7C;
                } else {
                    obj->unk80 -= obj->unk7C;
                }
            }
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        if (obj->unk82 > 0 && func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 0x10)) {
            obj->unk6++;
        }
        break;
    case 5:
        *(volatile s16 *)&obj->unk20 = 32;
        obj->unkA = 2;
        *(volatile s32 *)&obj->unk8C = 0x80;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012E254;
        func_800229FC(obj);
    case 6:
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        flags = obj->unk9D;
        dir = obj->unk74;
        if (!(flags & 2) || obj->unk2E != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += -0x18000;
        obj->unk8C -= 4;
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 7:
        *(volatile s32 *)&obj->unk8C = 0;
        obj->unkA = 0;
        *(s16 *)&obj->unkAC = 1;
        obj->unk6++;
        obj->unk24 = D_8012E250;
        func_800229FC(obj);
        break;
    case 8:
        obj->y.w += -0x8000;
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 9:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk0 = 1;
        obj->unkB = 0;
        obj->unkF = 0;
        break;
#ifdef VERSION_JP
    case 10:
#else
    case 10:
        if (func_80126A14(obj)) {
            if (obj->unk3 == 0) {
                if (!(D_8009C62B & 1)) {
                    func_80041820(0x8A, 0, (s32)&obj->x, 0, 0);
                    D_8009C3EB = 1;
                } else {
                    func_80041820(12, 0, (s32)&obj->x, 0, 0);
                    D_8009C3EB = 2;
                }
            }
            obj->unk6++;
        }
        break;
    case 11:
#endif
        if (obj->unk1 == 0) {
            obj->unk4 = 3;
            break;
        }
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        break;
    }
}

extern u16 D_8009C418;

/* Spawn available pickups or initialize the linked sprite for this event. */
void func_801274C8(Obj *obj) {
    Fix32 pos[3];
    Obj *linked;

    if (!(D_8009C62B & 1)) {
        if (D_8009C131 == 0xFF) {
            if (!D_8009C496 && !D_8009C3E6 && !obj->unk3) {
                pos[0].h.i = 0xD90;
                pos[1].h.i = -0x244;
                pos[2].h.i = 0xB9A;
                func_80041820(0x8A, 0, (s32)pos, 0, 0);
            }
            obj->unk4 = 3;
            return;
        }
        obj->unk8 = 0x78D2;
    } else {
        if (!D_8009C496 && !D_8009C3E6 && !obj->unk3) {
            pos[0].h.i = 0xD90;
            pos[1].h.i = -0x244;
            pos[2].h.i = 0xB9A;
            func_80041820(0x8A, 0, (s32)pos, 0, 0);
        }
        if (D_8009C3EB == 2) {
            if (!D_8009C418 && !D_8009C3E9 && !obj->unk3) {
                pos[0].h.i = 0xBB8;
                pos[1].h.i = -0x276;
                pos[2].h.i = 0xB9A;
                func_80041820(12, 0, (s32)pos, 0, 0);
            }
            obj->unk4 = 3;
            return;
        }
        obj->unk8 = 0x7912;
    }
    obj->unkF = -9;
    obj->unkD = 1;
    obj->unk1E = 4;
    obj->unk4++;
    obj->unk7A = obj->unk6B;
    obj->unk3C = D_1F8002C8[10];
    obj->unk24 = D_8012E22C;
    *(s16 *)&obj->unkAC = 0;
    func_800229FC(obj);
    obj->unk6C = 16;
    obj->unk6E = 32;
    obj->unk70 = 16;
    obj->unk72 = 32;
    obj->unkA7 = 0;
    obj->unk69 = 0;
    obj->unk9A = 0;
    obj->unk98 = 3;
    obj->unk6B = 0;
    obj->unk6A = 0;
    linked = obj->unk90;
    if (!linked) linked = obj->unk94;
    *(Obj **)((u8 *)obj + 0xA8) = linked;
}

extern u8 D_8009BCCC;
extern void *D_8012E248;
void func_80124148(Obj *obj);
void func_8012477C(Obj *obj);
void func_80126028(Obj *obj);
void func_80126B64(Obj *obj);

/* Main state machine: spawn, run the ground states, take hits and knockback, then free the object. */
void func_801276EC(Obj *obj) {
    s32 rnd;

    switch (obj->unk4) {
    case 0:
        func_801274C8(obj);
        break;
    case 1:
        if (D_8009BCAA != 0 && obj->unk6A != 2) {
            func_80022E44(obj);
            break;
        }
        if (D_8009BCCC == 0x20) {
            break;
        }
        if (obj->unk9E == 0) {
            switch (obj->unk5) {
            case 0:
                if (obj->unkC) goto stop;
                func_80022E44(obj);
                func_80124148(obj);
                break;
            case 1:
                if (obj->unkC) goto stop;
                func_80022E44(obj);
                func_801244B0(obj);
                break;
            case 2:
                if (obj->unkC) goto stop;
                func_80022E44(obj);
                func_8012477C(obj);
                break;
            case 3:
                if (obj->unkC == 0) {
                    func_80022E44(obj);
                    func_80124D7C(obj);
                } else {
                    func_80022E44(obj);
                    func_80125410(obj);
                }
                break;
            case 4:
                if (obj->unkC) goto stop;
                func_80022E44(obj);
                func_80125504(obj);
                break;
            case 5:
                if (obj->unkC) goto stop;
                func_80022E44(obj);
                func_801257A8(obj);
                break;
            stop:
                obj->unk4 = 3;
                break;
            }
        } else if (obj->unkC == 0) {
            /* Shake: byte 0x9F counts down the frames, unkD2 keeps the resting x. */
            func_80022E44(obj);
            if (((u8 *)obj)[0x9F] == 0) {
                obj->unkD2 = obj->unk40->h.i;
                ((u8 *)obj)[0x9F] = 15;
            } else {
                rnd = func_80022570() & 3;
                obj->unk40->h.i = (s16)(obj->unkD2 - 2) + rnd;
                if (--((u8 *)obj)[0x9F] == 0) {
                    obj->unk9E = 0;
                    obj->unk40->h.i = obj->unkD2;
                }
            }
        } else {
            goto copy;
        }
        if (obj->unkC == 0) {
            /* The word at 0xA8 points to a record whose halfword at +4 is a hit kind. */
            if (*(u16 *)(*(u8 **)&obj->padA8 + 4) == 0x102 && obj->unk5 != 2) {
                obj->unk4 = 1;
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            if (obj->unkA7 == 1) {
                obj->unk4 = 2;
                obj->unk5 = 4;
                obj->unk6 = 0;
                obj->unk0 = 3;
            }
        } else {
        copy:
            if (obj->unk4 != 3) {
                obj->unk4 = obj->unk90->unk4;
            }
            obj->unk5 = obj->unk90->unk5;
            obj->unk6 = obj->unk90->unk6;
        }
        obj->unk9D = 0;
        break;
    case 2:
        obj->unk6A = 0;
        if (D_8009BCCC == 0x20) {
            break;
        }
        if (obj->unkA7 == 1 && (u8)(obj->unk5 - 4) >= 2) {
            obj->unk5 = 4;
            obj->unk6 = 0;
        }
        switch (obj->unk5) {
        case 0:
            if (obj->unkC) goto stop2;
            func_80022E44(obj);
            func_80125BD8(obj);
            break;
        case 1:
            if (obj->unkC) goto stop2;
            func_80022E44(obj);
            switch (obj->unk6) {
            case 0:
                obj->unk6++;
                *(s16 *)&obj->unkAC = 0;
                obj->unk24 = D_8012E248;
                obj->unkF = D_800A5398.unkF + 1;
                obj->unkA = 0;
                obj->unk8C = 0;
                func_800229FC(obj);
                obj->unk0 = 2;
                func_8001FFE8(0x9C);
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 2:
            if (obj->unkC) goto stop2;
            func_80022E44(obj);
            func_80126028(obj);
            break;
        case 4:
            if (obj->unkC) goto stop2;
            func_80022E44(obj);
            func_801265D8(obj);
            break;
        case 5:
            if (obj->unkC) goto stop2;
            func_80022E44(obj);
            func_80126B64(obj);
            break;
        stop2:
            obj->unk4 = 3;
            break;
        }
        obj->unk9D = 0;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_8012DD9C[];

/* Move a sprite upward while its sideways speed falls to zero, then expire it. */
void func_80127C00(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk1E = 11;
        obj->unkD = 0x81;
        obj->unk8 = GetClut(288, 495);
        obj->unk3C = D_1F8002C8[8];
        obj->unk24 = D_8012DD9C[0];
        obj->unkA = 2;
        obj->unk6C = 2;
        obj->unk6E = 4;
        obj->unk70 = 8;
        obj->unk72 = 12;
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            obj->unk82 = 128;
            obj->unk80 = 256;
            obj->unk7C = 8;
            obj->unk20 = 60;
            break;
        case 1:
            obj->y.w += obj->unk82 << 8;
            if (obj->unk3 == 0) {
                obj->unk40->w += obj->unk80 << 8;
                obj->unk8C -= 2;
            } else {
                obj->unk40->w -= obj->unk80 << 8;
                obj->unk8C += 2;
            }
            obj->unk80 -= obj->unk7C;
            if (obj->unk80 == 0) {
                obj->unk82 = 384;
                obj->unk5++;
            }
            obj->unk20--;
            break;
        case 2:
            obj->y.w += obj->unk82 << 8;
            if (--obj->unk20 == -1) obj->unk4 = 3;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_8012A62C[];

/* Select the animation and its starting frame. */
void func_80127E40(Obj *obj, s16 animation, s16 frame) {
    obj->unk24 = D_8012A62C[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

/* Start the animation and move left until the object becomes inactive. */
void func_80127E94(Obj *obj) {
    Fix32 *x;
    u8 subtype;
    u8 phase;
    s32 dx;
    s32 dy;

    switch (obj->unk6) {
    case 0:
        subtype = obj->unk3;
        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        phase = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = phase + 1;
        /* Fall through. */
    case 1:
        func_80022A50(obj);
        x = obj->unk40;
        dx = obj->unk7C * 256;
        x->w += dx;
        dy = obj->unk7E * 256;
        obj->y.w += dy;
        if (obj->unk1 == 0) {
            obj->unk6 = 2;
        }
        break;
    case 2:
        obj->unk4 = 2;
        break;
    }
}

extern u8 D_8009C134;

/* Run the dialogue interaction and restore the object's saved facing. */
void func_80127F8C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            u8 facing;

            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk24 = D_8012A62C[obj->unk3].anims[32];
            func_80022A24(obj, 0);
            facing = obj->unk68;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = facing & 1;
            if (!D_8009C134) {
                obj->unk90 = func_800307AC(2, 6, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 7, &pos);
            }
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012A62C[obj->unk3].anims[24];
            func_800229FC(obj);
            /* Set the default delay before the progress flag is read. */
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C134) {
                func_8001E220(0x28, 0, 0);
                obj->unk20 = 200;
            }
            D_800A544A = 0;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;

        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C134;

/* Move the sprite between its patrol bounds and advance on contact. */
void func_80128214(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1: {
        Fix32 *position;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        position = obj->unk40;
        obj->unk69 = 0;
        if (position->h.i < 1800) {
            obj->unk6 = 2;
        }
        break;
    }
    case 2: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 0;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = 256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        break;
    }
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        if (obj->unk40->h.i > 1920) {
            obj->unk6 = 0;
        }
        break;
    }
    if (obj->unk68 != 0) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
    if (D_8009C134 == 0xFF && obj->unk1 == 0) {
        obj->unk4 = 3;
    }
}

/* Push the player back from the sprite's side while near it, and run the walk-in or the patrol and dialogue states. */
void func_8012843C(Obj *obj) {
    if (obj->unkC == 0) {
        if ((obj->unk0 & 8) && D_8009BCA2 && (u16)(obj->y.h.i - D_800A53AE + 0x80) < 0x100) {
            if (obj->unk2E & 1) {
                if (obj->unk40->h.i - obj->unk6C < D_800A53D8[1]) {
                    D_800A53D8[1] = obj->unk40->h.i - obj->unk6C;
                }
            } else {
                if (D_800A53D8[1] < obj->unk40->h.i + (obj->unk6E - obj->unk6C)) {
                    D_800A53D8[1] = obj->unk40->h.i + (obj->unk6E - obj->unk6C);
                }
            }
        }
        switch (obj->unk5) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            switch (obj->unk6) {
            case 0: {
                u8 subtype = obj->unk3;
                u8 state;

                obj->unk2E = 1;
                obj->unk24 = D_8012A62C[subtype].anims[24];
                func_800229FC(obj);
                state = obj->unk6;
                obj->unk7C = -256;
                obj->unk7E = 0;
                obj->unk6 = state + 1;
                /* Fall through. */
            }
            case 1: {
                Fix32 *position;
                s32 dx;
                s32 dy;

                func_80022A50(obj);
                position = obj->unk40;
                dx = obj->unk7C * 256;
                position->w += dx;
                dy = obj->unk7E * 256;
                obj->y.w += dy;
                if (obj->unk1 == 0) {
                    obj->unk6 = 2;
                }
                break;
            }
            case 2:
                obj->unk4 = 2;
                break;
            }
            break;
        }
    } else {
        switch (obj->unk5) {
        case 0:
            func_80128214(obj);
            break;
        case 1:
            func_80127F8C(obj);
            break;
        }
    }
}

extern SBoxAttr D_8012A624[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012868C(Obj *obj) {
    obj->unk6C = D_8012A624[obj->unk3].box[0];
    obj->unk6E = D_8012A624[obj->unk3].box[1];
    obj->unk70 = D_8012A624[obj->unk3].box[2];
    obj->unk72 = D_8012A624[obj->unk3].box[3];
    obj->unk1E = D_8012A624[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012A624[obj->unk3].idx];
    obj->unk24 = D_8012A624[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk0 = 10;
    obj->unkD = 1;
    obj->unk8 = 0x7C12;
    obj->unk8C = 0;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}
void func_8012843C(Obj *);

/* Initialize, update, advance, or release the object. */
void func_801287FC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_8012868C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012843C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_8012D424, *D_8012D428;

/* Wait for the player in range, then run the grab cutscene that carries the player away. */
void func_801288A4(Obj *obj) {
    Obj *player = &D_800A5398;
    u32 model;
    void *anim;

    switch (obj->unk4) {
    case 0:
        if (D_8009C114 == 0 || D_800A53AA < 0x280) {
            obj->unk4 = 3;
            break;
        }
#ifdef VERSION_JP
        {
            register u32 model_jp asm("a1") = D_1F8002E8;
            register void *anim_jp asm("v1") = D_8012D424;

            obj->unk1E = 13;
            obj->unkD = 1;
            obj->unk8 = 0x7809;
            obj->unkA = 2;
            obj->unkF = 5;
            obj->unk2E = 1;
            obj->unk6C = 16;
            obj->unk6E = 32;
            obj->unk70 = 24;
            obj->unk72 = 48;
            obj->unk68 = 0;
            obj->unk0 = 3;
            obj->unk3C = model_jp;
            obj->unk24 = anim_jp;
        }
#else
        model = D_1F8002E8;
        anim = D_8012D424;
        obj->unk1E = 13;
        obj->unkA = 2;
        obj->unkF = 5;
        obj->unk2E = 1;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 24;
        obj->unk72 = 48;
        obj->unkD = 0;
        obj->unk68 = 0;
        obj->unk0 = 3;
        obj->unk3C = model;
        obj->unk24 = anim;
#endif
        func_800229FC(obj);
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        obj->unk1 = 1;
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (player->x.h.i < obj->x.h.i + 16) {
                player->x.h.i = obj->x.h.i + 16;
            }
            if (obj->unk68) {
                obj->unk68 = 0;
                player->unk4 = 5;
                player->unk5 = 0;
                player->unk6 = 0;
                D_8009BCA7 = 1;
                obj->unk24 = D_8012D428;
                func_800229FC(obj);
                obj->unk90 = func_80030734(3, 1, 100, 156);
                obj->unk5++;
            }
            break;
        case 1:
            if (obj->unk90->unk4 >= 2) {
                obj->unk90->unk4++;
                player->unk2E = 1;
                D_8009B698[9] = 5;
                player->unk9C = 1;
                player->unk7C = -0x400;
                player->unk4 = 6;
                player->unk69 = 0;
                player->unkB2 = 0;
                player->unk80 = 0;
                player->unk82 = 0;
                player->unk7E = 0;
                player->unk5 = 4;
                player->unk6 = 0;
                obj->unk22 = 30;
                obj->unk5++;
            }
            break;
        case 2:
            if (--obj->unk22 == 0) {
                obj->unk7C = -0x200;
                obj->unk7E = -0x180;
                obj->unk2E = 0;
                obj->unk22 = 50;
                obj->unk5++;
            }
            break;
        case 3:
            obj->x.w += obj->unk7C << 8;
            obj->y.w += obj->unk7E << 8;
            if (obj->unk7E < 0x100) {
                obj->unk7E += 16;
            }
            if (--obj->unk22 == 0) {
                obj->unk5++;
            }
            break;
        case 4:
            obj->x.h.i = player->x.h.i + 32;
            obj->y.h.i = player->y.h.i - 8;
            if (player->unk4 == 6) {
                obj->unk5++;
            }
            break;
        case 5:
            if (player->x.h.i < 0xEE) {
                obj->unk4++;
            }
            break;
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Enter state 1 and clear both substates. */
void func_80128C48(Obj *obj) {
    obj->unk4 = 1;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

extern u8 D_800A5401;

/* Start the area event, then move the player along X and Z. */
void func_80128C5C(Obj *obj) {
    u16 *flags;
    u8 *active;

    switch (obj->unk5) {
    case 0:
        flags = &D_800A53C6;
        D_8009BCAA = 1;
        D_8009BCA7 = 1;
        *flags = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        D_800A5399 = 1;
        func_800EDE44((u8 *)flags - 0x2E, 2, 0);
        D_800A5401 = 0;
        D_800A5398.unkF = -8;
        obj->unk5++;
        /* fall through */
    case 1:
        active = &D_800A5401;
        if (*active) {
            D_800A539C = 5;
            D_800A539D = 100;
            D_800A539E = 0;
            D_800A53AE = -464;
            func_800EDE44(active - 0x69, 2, 0);
            obj->unk5++;
        }
        break;
    case 2:
        *(s32 *)D_800A53D8 -= 65536;
        if (D_800A53D8[1] < 4200) {
            D_800A53D8[1] = 4200;
            func_800EDE44(&D_800A5398, 44, 0);
            obj->unk5++;
        }
        break;
    case 3:
        *(s32 *)D_800A53DC -= 65536;
        break;
    }
}

/* Check player mode and position before starting the area event. */
s32 func_80128E14(void) {
    if (D_8009BCA2 == 0 || D_8009BCA0.unk0 != 0) {
        goto fail;
    }
    if (D_800A5401 == 0 && D_800A5460 == 0) {
        goto fail;
    }
    if ((u32)((u16)D_800A53D8[1] - 0x1034) >= 200) {
        goto fail;
    }
    if (D_800A53AE < -464) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

/* Set the object state to 3. */
void func_80128EAC(Obj *obj) {
    obj->unk4 = 3;
}

/* Start the area event when the player meets its conditions, or finish the task. */
void func_80128EB8(Obj *obj) {
    s32 valid;

    switch (obj->unk4) {
    case 0:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        if (D_8009BCA2 == 0 || D_8009BCA0.unk0 != 0) {
            goto fail;
        }
        if (D_800A5401 == 0 && D_800A5460 == 0) {
            goto fail;
        }
        if ((u32)((u16)D_800A53D8[1] - 0x1034) >= 200) {
            goto fail;
        }
        if (D_800A53AE < -464) {
            goto fail;
        }
        valid = 1;
        goto check;
fail:
        valid = 0;
check:
        if (valid) {
            func_80128C5C(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

typedef struct {
    s16 flags;
    u16 unk2;
    u16 animation;
    s16 unk6, unk8, unkA, unkC;
    u16 unkE;
    s16 unk10;
    s16 x, y, z;
    s16 subtype, variant;
} X09Spawn;

extern X09Spawn D_8012A630[];
extern u8 D_8009C1BC;

/* Spawn the area list and set each registered actor's state from progress flags. */
void func_80128FE0(Obj *parent) {
    X09Spawn *entry;
    Obj *obj;
    s16 i;
    u8 *flags;
    s32 active;
    s32 end;

    i = 0;
    entry = D_8012A630;
    if (entry->flags == 0xFF) return;
    active = 3;
    end = 0xFF;
    flags = &D_8009C134;
    for (; entry->flags != end; entry = &D_8012A630[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            Obj *child = func_80018474();
            if (child != NULL) {
                child->unk0 = 1;
                child->unk2 = 0x1A;
                child->unkA = 0x10;
                child->unk2E = entry->unk2;
                child->unk3 = entry->subtype;
                child->unkC = entry->variant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj != NULL) {
                /* Keep this comparison constant inside the loop. Otherwise GCC hoists it into s5. */
                register s32 one __asm__("v0");

                obj->unk0 = active;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->unk2;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->animation;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unkE;
                obj->unk74 = entry->unk6;
                obj->unk76 = entry->unk8;
                obj->unk78 = entry->unkA;
                obj->unk7A = entry->unkC;
                obj->unk90 = parent;
                D_8009E640[i] = obj;
                if (!obj->unkBA && D_8009C1BC == end) obj->unk4 = 2;
                one = 1;
                if (obj->unkBA == one) {
                    if (flags[0] == end) obj->unk4 = active;
                    if (flags[-2] != end) obj->unk4 = active;
                }
            }
        }
    }
}

extern u8 D_8009C1BB;

/* Cutscene: freeze the player, spawn effects (func_800307AC) and play the first slot's animations by story flags, then release the player. */
void func_80129240(Obj *obj) {
    Obj *first = D_8009E640[0];
    SPos pos;
    u8 state;

    switch (obj->unk6) {
    case 0:
        if (D_8009C1BC == 0xFF) {
            obj->unk4 = 3;
        }
        obj->unk6++;
        break;
    case 1:
        if (first->unk68 == 0) {
            break;
        }
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 100;
        D_800A5398.unk6 = 0;
#ifndef VERSION_JP
        func_800EDDDC(&D_800A5398, 0, 0);
#endif
        obj->unk6++;
        if (D_8009C1BB == 1 && D_8009C619 == 1) {
            func_8001FFE8(0x20);
            func_800EDDDC(&D_800A5398, 0x28, 0);
            obj->unk8 = 120;
            obj->unk6 = 4;
        }
        if (D_8009C1BB == 0xFF) {
            obj->unk6 = 6;
            if (D_8009C1BC == 1 && D_8009C619 == 2) {
                func_80020058(0x25, 0x28);
                func_800EDDDC(&D_800A5398, 0x29, 0);
                obj->unk8 = 120;
                obj->unk6 = 8;
            }
        }
        break;
    case 2:
        pos = *(SPos *)&first->x;
        first->unk90 = func_800307AC(2, 0, &pos);
        func_80127E40(first, 0x20, 0);
        func_800EDDDC(&D_800A5398, 0, 0);
        obj->unk6++;
        break;
    case 3:
        if (first->unk90->unk4 != 2) {
            break;
        }
        first->unk90->unk4 = 3;
        /* Volatile keeps this store ahead of the flag test. */
        *(volatile s16 *)&obj->unk8 = 1;
        if (D_8009C1BB == 0) {
#ifdef VERSION_JP
            obj->unk8 = 200;
#else
            obj->unk8 = 250;
#endif
            func_8001E220(0xAF, 0, 0);
        }
        obj->unk6 = 20;
        if (D_8009C619 == 1) {
            func_8001FFE8(0x20);
            func_800EDDDC(&D_800A5398, 0x28, 0);
            obj->unk8 = 200;
            obj->unk6 = 18;
        }
        func_80127E40(first, 0x14, 0);
        break;
    case 4:
        if (--obj->unk8 > 0) {
            break;
        }
        func_800EDDDC(&D_800A5398, 0, 0);
        pos = *(SPos *)&first->x;
        first->unk90 = func_800307AC(2, 1, &pos);
        func_80127E40(first, 0x20, 0);
        obj->unk6++;
        break;
    case 5:
        if (first->unk90->unk4 != 2) {
            break;
        }
        first->unk90->unk4 = 3;
        func_8001E31C(0xAF, 0);
#ifdef VERSION_JP
        obj->unk8 = 200;
#else
        obj->unk8 = 300;
#endif
        obj->unk6 = 20;
        func_80127E40(first, 0x14, 0);
        break;
    case 6:
        pos = *(SPos *)&first->x;
        first->unk90 = func_800307AC(2, 2, &pos);
        func_80127E40(first, 0x20, 0);
        obj->unk6++;
        break;
    case 7:
        state = first->unk90->unk4;
        if (state != 2) {
            break;
        }
        first->unk90->unk4 = 3;
        *(volatile s16 *)&obj->unk8 = 1;
        if (D_8009C1BC == 0) {
#ifdef VERSION_JP
            obj->unk8 = 200;
#else
            obj->unk8 = 250;
#endif
            func_8001E220(0xB0, 0, 0);
        }
        obj->unk6 = 20;
        if (D_8009C619 == state) {
            func_80020058(0x25, 0x28);
            func_800EDDDC(&D_800A5398, 0x29, 0);
            obj->unk8 = 200;
            obj->unk6 = 19;
        }
        func_80127E40(first, 0x14, 0);
        break;
    case 8:
        if (--obj->unk8 > 0) {
            break;
        }
        func_800EDDDC(&D_800A5398, 0, 0);
        pos = *(SPos *)&first->x;
        first->unk90 = func_800307AC(2, 3, &pos);
        obj->unk6++;
        func_80127E40(first, 0x20, 0);
        break;
    case 9:
        if (first->unk90->unk4 != 2) {
            break;
        }
        first->unk90->unk4 = 3;
        func_8001E31C(0xB0, 0);
        obj->unk8 = 120;
        obj->unk6++;
        func_80127E40(first, 0x14, 0);
        break;
    case 10:
        if (--obj->unk8 > 0) {
            break;
        }
        first->unk0 = 2;
        first->unk5 = 1;
        first->unk6 = 0;
        obj->unk8 = 80;
        obj->unk6++;
        break;
    case 11:
        if (--obj->unk8 > 0) {
            break;
        }
        pos = *(SPos *)&first->x;
        first->unk90 = func_800307AC(2, 4, &pos);
        first->unk2E = 0;
        first->unk5 = 0;
        first->unk6 = 0;
        func_80127E40(first, 0x20, 0);
        obj->unk6++;
        break;
    case 12:
        if (first->unk90->unk4 != 2) {
            break;
        }
        first->unk90->unk4 = 3;
        obj->unk8 = 200;
        first->unk5 = 1;
        first->unk6 = 0;
        obj->unk6++;
        break;
    case 13:
        if (--obj->unk8 > 0) {
            break;
        }
        obj->unk8 = 1;
        obj->unk6 = 20;
        break;
    case 18:
        if (--obj->unk8 > 0) {
            break;
        }
#ifndef VERSION_JP
        func_800EDDDC(&D_800A5398, 0, 0);
        obj->unk8 = 100;
#endif
        obj->unk6 = 4;
        break;
    case 19:
        if (--obj->unk8 > 0) {
            break;
        }
#ifndef VERSION_JP
        func_800EDDDC(&D_800A5398, 0, 0);
        obj->unk8 = 100;
#endif
        obj->unk6 = 8;
        break;
    case 20:
        if (--obj->unk8 > 0) {
            break;
        }
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        D_800A544A = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        first->unk68 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 21:
        D_800A53C6 = first->unk40->h.i < D_800A53D8[1];
        if (first->unk1 == 0) {
            D_800A5398.unk4 = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            D_800A544A = 0;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            first->unk4 = 3;
            obj->unk4 = 3;
        }
        break;
    }
}

void func_80129240(Obj *obj);

/* Run the object update. */
void func_80129A28(Obj *obj) {
    func_80129240(obj);
}

/* Set the object state to 3. */
void func_80129A48(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, update, close, or release the object according to its state. */
void func_80129A54(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128FE0(obj);
        obj->unk4++;
        break;
    case 1:
        func_80129240(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
