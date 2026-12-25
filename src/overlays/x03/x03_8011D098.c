#include "common.h"
#include "agentS_obj.h"

s32 func_80052558(u8 *, u8 *);

extern u8 D_8009C3E4[];
extern u8 D_8009C36A[];
extern u8 D_8009C365[];

/* Move the object in depth, trigger its event, then restore the saved state. */
void func_8011D098(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_8009B698[8] = obj->unk0;
        obj->unk0 = 2;
        obj->unk8C = 0;
        obj->unk7C = 180;
        obj->unk7E = 0;
        obj->unk9C = 0;
        obj->unk9D = 0;
        obj->unk9E = 0;
        obj->pad9F[0] = 0;
        obj->unkAD = 0;
        obj->unk69 = 0;
        obj->unkA2 = 2;
        obj->unk2E &= 1;
        func_800EDEBC(obj, 0x2B);
        OBJ_UNK_F6(obj) = obj->unk44->h.i;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk44->h.i++;
        if ((obj->unk7C -= 2) == 0) {
            func_800EDEBC(obj, 0x2C);
            obj->unk1 = 0;
            obj->unkF = 0;
            obj->unk9C = 0;
            obj->unk9D = 0;
            obj->unk9E = 0;
            obj->pad9F[0] = 0;
            obj->unk7C = 180;
            obj->unkB2 = 0;
            obj->unk7E = 0;
            *(s16 *)(D_8009B698 + 0x20) = 0;
            obj->unkA3 = 2;
            obj->unk20 = 60;
            obj->unkA2 = 0;
            obj->unk6++;
            switch (obj->unk7A) {
            case 37:
                if (D_8009C129 != 0xFF) {
                    func_80029788(37, 1, 1);
                    obj->unk20 = 60;
                    obj->unk6 = 4;
                }
                break;
            case 7:
                if (!D_8009C3E4[0]) {
                    func_80029788(7, 1, 1);
                    D_8009C3E4[0] = 1;
                }
                break;
            case 8:
                if (!D_8009C3E4[1]) {
                    func_80029788(31, 1, 1);
                    D_8009C3E4[1] = 1;
                }
                break;
            case 9:
                if (!D_8009C36A[0]) {
                    func_80029788(103, 1, 1);
                    D_8009C36A[0] = 1;
                }
                break;
            case 55:
                if (!D_8009C365[0]) {
                    func_80029788(55, 1, 1);
                    D_8009C365[0] = 1;
                }
                break;
            default:
                func_80029788(7, 1, 1);
                break;
            }
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            obj->unk1 = 1;
            obj->unkF = -20;
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk44->h.i--;
        if ((obj->unk7C -= 2) <= 0) {
            obj->unk6 = 9;
        }
        break;
    case 4:
        if (--obj->unk20 <= 0) {
            func_8001E31C(0x1D, 0);
            obj->unk20 = 200;
            obj->unk6++;
        }
        break;
    case 5:
        if (--obj->unk20 <= 0) {
            func_8001E220(0x1E, 0, 0);
            obj->unk20 = 200;
            obj->unk6 = 2;
        }
        break;
    case 6:
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        func_800EDEBC(obj, 0x42);
        func_8001FFE8(0x20);
        obj->unkAB = 1;
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 7:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6 = 0;
        }
        break;
    case 9:
        func_80022A50(obj);
        obj->unk44->h.i = OBJ_UNK_F6(obj);
        obj->unkF = -8;
        obj->unk0 = D_8009B698[8];
        obj->unk9C = 0;
        obj->unkA2 = 0;
        obj->unkA3 = 0;
        obj->unkB2 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        break;
    }
}

/* Run animation 0x42 for two timed phases, then restore the initial rotation. */
void func_8011D4F4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        func_800EDEBC(obj, 0x42);
        func_8001FFE8(0x20);
        obj->unkAB = 1;
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

s32 func_80042F20(Obj *obj);
void func_800ED788(Obj *obj);

#ifdef VERSION_JP
#define JP_AIR_FALL_RESET(o) \
    do { \
        (o)->unk9C = 2; \
        (o)->unkAC = 1; \
        (o)->unk84 = 0; \
        (o)->unk88 = ((o)->unk2E & 1) ? 240 : 16; \
        (o)->unk8C = 0; \
        (o)->unk20 = 10; \
        (o)->unk5 = 2; \
        (o)->unk6 = 3; \
    } while (0)
#endif

/* Check the airborne reaction triggers. */
void func_8011D620(Obj *obj) {
    if (func_80042F20(obj) != 0) {
#ifdef VERSION_JP
        JP_AIR_FALL_RESET(obj);
#else
        obj->unk9C = 2;
        obj->unkAC = 1;
        func_800ED788(obj);
        obj->unk5 = 2;
        obj->unk6 = 3;
#endif
    }
    if (obj->unk7E > 0) {
#ifdef VERSION_JP
        JP_AIR_FALL_RESET(obj);
#else
        obj->unk9C = 2;
        obj->unkAC = 1;
        func_800ED788(obj);
        obj->unk5 = 2;
        obj->unk6 = 3;
#endif
    }
}

extern void func_800FB38C(Obj *);
void func_800EEFEC(Obj *, s32);

/* Launch the object, rotate it in flight and check for contact after a delay. */
void func_8011D6A8(Obj *obj) {
    s32 angle, next;

    switch (obj->unk6) {
    case 0:
        obj->unk7C = (obj->unk2E & 1) ? 512 : -512;
        obj->unk7E = -1536;
        obj->unk20 = 20;
        obj->unk6++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (!obj->unkE0) {
            obj->unk0 = 1;
        } else {
            obj->unk0 = 3;
        }
#endif
        func_800EDEBC(obj, 0x39);
        func_80020058(0x23, 0x24);
        func_800FB38C(obj);
        break;
    case 2:
        obj->unk40->w += D_8009BCA0.unkC * 256;
        obj->y.w += D_8009BCA0.unkE * 256;
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        if (func_80042F20(obj) != 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->unk9C = 2;
            obj->unkAC = 1;
            func_800ED788(obj);
            obj->unk5 = 2;
            obj->unk6 = 3;
#endif
        }
        if (obj->unk7E > 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->unk9C = 2;
            obj->unkAC = 1;
            func_800ED788(obj);
            obj->unk5 = 2;
            obj->unk6 = 3;
#endif
        }
        if (func_80022A50(obj)) {
            func_800EDEBC(obj, 0x10);
            obj->unk6 = 3;
        }
        break;
    case 3:
        obj->unk40->w += D_8009BCA0.unkC * 256;
        obj->y.w += D_8009BCA0.unkE * 256;
        angle = obj->unk8C;
        if (obj->unk2E & 1) {
            next = angle - 16;
        } else {
            next = angle + 16;
        }
        next &= 255;
        obj->unk8C = next;
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += (obj->unk7E += 64) * 256;
        if (func_80042F20(obj) != 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->unk9C = 2;
            obj->unkAC = 1;
            func_800ED788(obj);
            obj->unk5 = 2;
            obj->unk6 = 3;
#endif
        }
        if (obj->unk7E > 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->unk9C = 2;
            obj->unkAC = 1;
            func_800ED788(obj);
            obj->unk5 = 2;
            obj->unk6 = 3;
#endif
        }
        break;
    }
    if (--obj->unk20 <= 0) {
        obj->unk20 = 0;
        /* Reuse the held-object slot for the hit result. */
        D_8009E454 = (Obj *)func_80059B58(obj, 0);
        if (obj->unk9E) {
            D_8009B698[8] = 0;
            *(s16 *)(D_8009B698 + 0x20) = 0;
            obj->unkAC = 0;
            obj->unk9C = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unkB2 = 0;
            func_800EEFEC(obj, (s32)D_8009E454 == 1);
        }
    }
}

void func_800FB774(Obj *);

/* Launch sideways, rotate for twenty ticks, then fall and reverse on contact. */
void func_8011DA00(Obj *obj) {
    s32 angle, next;

    switch (obj->unk6) {
    case 0:
        obj->unk7C = (obj->unk2E & 1) ? -512 : 512;
        obj->unk9C = 1;
        obj->unk7E = 0;
        obj->unk20 = 20;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk1 = 1;
        func_800EDEBC(obj, 0x39);
        func_80020058(0x23, 0x24);
        func_8001FFE8(0x1F);
        func_800FB38C(obj);
        obj->unk2E ^= 1;
        D_8009B698[8] = D_8009BCA0.unk0;
        func_800224FC(3, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        break;
    case 2:
        obj->unk40->w += D_8009BCA0.unkC * 256;
        obj->y.w += D_8009BCA0.unkE * 256;
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_80022A50(obj)) {
            func_800EDEBC(obj, 0x10);
            obj->unk6 = 3;
        }
        break;
    case 3:
        obj->unk40->w += D_8009BCA0.unkC * 256;
        obj->y.w += D_8009BCA0.unkE * 256;
        angle = obj->unk8C;
        if (obj->unk2E & 1) {
            next = angle - 16;
        } else {
            next = angle + 16;
        }
        next &= 255;
        obj->unk8C = next;
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (--obj->unk20 <= 0) {
            obj->unk6++;
        }
        if (!D_8009B698[8]) {
            if (obj->unk7E > 0) {
                D_8009B698[8] = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                obj->unk4 = 1;
#ifdef VERSION_JP
                obj->unk84 = 0;
                obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
                obj->unk8C = 0;
                obj->unk20 = 10;
#else
                func_800ED788(obj);
#endif
                obj->unk5 = 2;
                obj->unk6 = 3;
                obj->unk7 = 0;
            }
            if (func_80042F20(obj)) {
                D_8009B698[8] = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                obj->unk4 = 1;
#ifdef VERSION_JP
                obj->unk84 = 0;
                obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
                obj->unk8C = 0;
                obj->unk20 = 10;
#else
                func_800ED788(obj);
#endif
                obj->unk5 = 2;
                obj->unk6 = 3;
                obj->unk7 = 0;
            }
        }
        break;
    case 4:
        obj->unk40->w += D_8009BCA0.unkC * 256;
        obj->y.w += D_8009BCA0.unkE * 256;
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if ((obj->unk7E += 64) > 1664) {
            obj->unk7E = 1664;
        }
        func_80042C20(obj);
        if (obj->unk69 || func_800431CC(obj, 0, 0)) {
            obj->unk9C = 0;
            obj->unk7 = 0;
            obj->unk2E ^= 1;
            obj->unk6++;
        }
        if (!D_8009B698[8]) {
            if (func_80042F20(obj)) {
                D_8009B698[8] = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                obj->unk4 = 1;
#ifdef VERSION_JP
                obj->unk84 = 0;
                obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
                obj->unk8C = 0;
                obj->unk20 = 10;
#else
                func_800ED788(obj);
#endif
                obj->unk5 = 2;
                obj->unk6 = 3;
                obj->unk7 = 0;
            }
            if (obj->unk7E > 0) {
                D_8009B698[8] = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                obj->unk4 = 1;
#ifdef VERSION_JP
                obj->unk84 = 0;
                obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
                obj->unk8C = 0;
                obj->unk20 = 10;
#else
                func_800ED788(obj);
#endif
                obj->unk5 = 2;
                obj->unk6 = 3;
                obj->unk7 = 0;
            }
        }
        break;
    case 5:
        func_800FB774(obj);
        break;
    }
}

/* Start the action, advance after a countdown, and rotate according to facing. */
void func_8011DE38(Obj *obj) {
    s32 angle;

    switch (obj->unk6) {
    case 0:
        func_800EDEBC(obj, 0x37);
        obj->unk20 = 8;
        func_800FB38C(obj);
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            func_800EDEBC(obj, 0x10);
            obj->unk6++;
        }
        break;
    case 3:
        angle = obj->unk8C;
        {
            s32 next;

            if (!(obj->unk2E & 1)) {
                next = angle - 16;
            } else {
                next = angle + 16;
            }
            angle = next;
        }
        obj->unk8C = angle & 255;
        break;
    }
}

typedef struct {
    u32 tag, color;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X03Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X03Part;

/* Round each projection separately and add the origin first. */
#define X03_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the scaled, rotated parts of the current frame, mirrored by facing. */
void func_8011DF10(Obj *obj) {
    X03Quad *quad;
    X03Part *part;
    /* Keep the frame in a1 while reloading the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    u32 scale;

    func_800459E0(obj, &D_1F800070, &D_1F800074);
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    frame = (s16 *)obj->unk3C;
    frame += *(u16 *)obj->unk24 * 2;
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    part = (X03Part *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    D_1F800078 = frame[0];
    do {
        quad = (X03Quad *)D_1F800164;
        /* Signed scale tests followed by unsigned reads preserve the part
           pointer's stack slot. Unscaled offsets use unsigned loads. */
        if (*(s8 *)&obj->unkA5) {
            scale = obj->unkA5;
            dx = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            dx = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->unkA6) {
            scale = obj->unkA6;
            dy = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            dy = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->unk2E & 1) {
            quad->x0 = X03_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y0 = X03_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            quad->x1 = X03_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y1 = X03_PROJECT(y, D_8007D988, (dx + width), -dy, angle, 64);
            quad->x2 = X03_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y2 = X03_PROJECT(y, D_8007D988, -dx, (dy + height), back, 64);
            quad->x3 = X03_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y3 = X03_PROJECT(y, D_8007D988, (dx + width), (dy + height), angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X03_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y1 = X03_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            quad->x0 = X03_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y0 = X03_PROJECT(y, D_8007D988, (dx + width), -dy, angle, 64);
            quad->x3 = X03_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y3 = X03_PROJECT(y, D_8007D988, -dx, (dy + height), back, 64);
            quad->x2 = X03_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y2 = X03_PROJECT(y, D_8007D988, (dx + width), (dy + height), angle, 192);
        }
        if (func_80045AF8((u8 *)quad)) {
            ((u8 *)quad)[7] = 0x2D;
            if (obj->unkD >> 7) {
                ((u8 *)quad)[7] |= 2;
            } else {
                ((u8 *)quad)[7] &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&quad->uv0)[1] = obj->unk8;
            }
            if (obj->unkB) {
                func_80045C00(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
            } else {
                func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
            }
            D_1F800164 += sizeof(X03Quad);
        }
        part++;
    } while (--D_1F800078);
}

#undef X03_PROJECT


/* Run the object-pair handler. */
void func_8011E660(Obj *obj, Obj *other) {
    func_80051A18(obj, other);
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void func_8011E680(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        func_800508E4((u8 *)obj, (u8 *)other);
        facing = obj->unk2E;
        D_1F80019E = 0;
        other->unk2E = facing & 1;
    }
}


/* Record the collision offset and the second object on contact. */
void func_8011E6DC(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if ((s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        obj->unkB8 = offset;
    }
}

/* Run the object-pair handler. */
void func_8011E748(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void func_8011E768(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        func_800508E4((u8 *)obj, (u8 *)other);
        facing = obj->unk2E;
        D_1F80019E = 0;
        other->unk2E = facing & 1;
    }
}


/* Record the contact offset and mark the linked object. */
void func_8011E7C4(Obj *obj, Obj *other) {
    if ((s16)func_80059638((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        s16 height;
        u16 facing;

        obj->unk9E = 1;
        obj->unkB8 = D_1F8003BC;
        height = other->unk70;
        obj->unk7E = 0;
        obj->unkBA = -(height >> 1);
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->unk69 = 1;
        facing = obj->unk2E;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        linked->unk2E = facing & 1;
    }
}


/* Start the contact reaction when the objects overlap and contact is enabled. */
void func_8011E858(Obj *obj, Obj *other) {
    s32 dx;
    s32 dy;
    s32 left;
    s32 top;
    s32 x;
    s32 otherX;

    if (obj->unk0 & 2) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;
    left = (u16)other->unk6C + (u16)obj->unk6C;
    if ((u16)(dx + left) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    top = (u16)other->unk70 + (u16)obj->unk70;
    if ((u16)(dy + top) > obj->unk72 + other->unk72) {
        return;
    }
#ifndef VERSION_JP
    if (*(u8 *)0x1F8001A4 == 0)
#endif
    {
        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
#ifndef VERSION_JP
        obj->unkD1 = 1;
#endif
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        *(s16 *)0x1F80019E = 0;
    }
}

/* Link the other object on contact and preserve its facing for nonzero subtypes. */
void func_8011E984(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            u8 subtype = other->unk3;

            other->unk0 = 4;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            if (subtype) {
                other->unk7A = other->unk2E;
            }
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                s32 otherX, x;
                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x = obj->unk40->h.i;
            s32 otherX = other->unk40->h.i;

            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

/* Select the hit state and facing for the second object on contact. */
void func_8011EB3C(Obj *obj, Obj *other) {
    s32 result;
    u16 facing;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        other->unk7A = obj->unk2E & 1;
        result = func_80050BBC((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (other->unk3 == 0) {
                    other->unk0 = 2;
                } else {
                    other->unk0 = 3;
                }
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            } else {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                other->unk2E = 1 - (facing & 1);
            }
        }
        D_1F80019E = 0;
    }
}

/* Skip subtype 4 and mark the other object before a contact reaction. */
void func_8011EC1C(Obj *obj, Obj *other) {
    s32 hit;

    if (other->unk3 == 4) {
        return;
    }
    hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                s32 otherX, x;
                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x = obj->unk40->h.i;
            s32 otherX = other->unk40->h.i;

            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

extern u8 D_8009C12B;

/* Activate the second object on overlap and choose its next state from the progress flag. */
void func_8011EDBC(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) != -1) {
        if (D_8009C12B != 0) {
            b[4] = 3;
        } else {
            b[6] = 2;
        }
        b[0] = 2;
    }
}

/* Mark the second object and spawn an effect when their collision boxes overlap. */
void func_8011EE24(Obj *obj, Obj *other) {
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    if ((u16)((obj->unk40->h.i - other->unk40->h.i) + (other->unk6C + obj->unk6C)) > other->unk6E + obj->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk0 = 2;
    other->unk6A = 1;
    func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Select the contact code from the other object's subtype within reach. */
void func_8011EF08(Obj *obj, Obj *other) {
    u16 delta = obj->z.h.i - other->unk44->h.i + 60;

    if (delta > 120) {
        return;
    }
    delta = obj->x.h.i - other->unk40->h.i;
    if (delta > 90) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i + 64) > 128) {
        return;
    }
    switch (other->unk3) {
    case 0:
        obj->padA8[0] = 1;
        break;
    case 4:
        obj->padA8[0] = 7;
        break;
    case 8:
        obj->padA8[0] = 11;
        break;
    case 10:
        obj->padA8[0] = 2;
        break;
    }
}

/* Start the hit reaction when neither the object nor scratch state blocks it. */
void func_8011EFD4(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (!(obj->unk0 & 2) && !D_1F8001A4 && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#endif
        s32 other_x;
        s32 x;

        obj->unk0 = 2;
        other_x = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < other_x;
        func_800505B0((u8 *)obj, 1);
    }
}

/* Set the timed reaction and its motion after a qualifying contact. */
void func_8011F070(Obj *obj, Obj *other) {
    other->unk69 = 0;
#ifdef VERSION_JP
    if (obj->unk0 != 2 && obj->unk9E == 0 &&
        (s16)func_80051488(obj, other) == 3) {
        s16 velocity;
#else
    if (obj->unk0 != 2 && obj->unk9E == 0 &&
        (s16)func_80051488(obj, other) == 3 && D_1F8001A4 == 0) {
        s16 velocity;

        func_80028A74(0, 0, 255, 4);
#endif
        other->unk69 = 1;
        obj->unk5 = 0x33;
        obj->unk4 = 1;
        obj->unk6 = 1;
        obj->unk20 = 20;
        if (other->unk3 == 0) {
            obj->unk7C = 0x200;
            velocity = -0x600;
        } else {
            obj->unk7C = 0x180;
            velocity = -0x980;
        }
        obj->unk7E = velocity;
        D_1F80019E = 0;
    }
}


/* Run the object-pair handler when the second object has no child. */
void func_8011F158(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        func_80051804(obj, other);
    }
}

/* Record a contact and set up the linked object's facing and trigger. */
void func_8011F188(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->unkBA = -3;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 2;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = facing & 1;
    }
}

/* Run the hit reaction and set the second object's facing on contact. */
void func_8011F218(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;

        func_800508E4((u8 *)obj, (u8 *)other);
        if (obj->unk2 != 1) {
            u16 flags = obj->unk2E;

            if (flags < 4) {
                facing = flags & 1;
            } else {
                facing = 3;
            }
        } else {
            facing = obj->unk2E & 1;
        }
        other->unk2E = facing;
        D_1F80019E = 0;
    }
}

/* Choose the hit reaction by variant and reverse facing on a launch. */
void func_8011F2B4(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) == -1) {
        return;
    }
    other->unk7A = obj->unk2E & 1;
    if (other->unkB4) {
        if (other->unkB6) {
            hit = func_80050BBC((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 2) {
                    other->unk68 = 5;
                } else if (obj->unk2 == 0 || obj->unk2 == 5) {
                    if (obj->unk98 == 1) {
                        other->unk68 = 1;
                    } else {
                        other->unk68 = 2;
                    }
                } else {
                    other->unk68 = 2;
                }
                other->unk0 = 3;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            }
        } else {
            hit = func_80050BBC((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 1) {
                    other->unk0 = 3;
                    other->unk4 = 2;
                    other->unk5 = 0;
                    other->unk6 = 0;
                } else {
                    u16 facing;

                    func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                    other->unk0 = 2;
                    facing = obj->unk2E;
                    other->unk4 = 2;
                    other->unk5 = 2;
                    other->unk6 = 0;
                    other->unk2E = 1 - (facing & 1);
                }
            }
        }
    } else if (func_80050D80((u8 *)obj, (u8 *)other) && !other->unk98 && other->unk0 != 5) {
#ifndef VERSION_JP
        if (other->unk3 == 3) {
            u16 facing;

            func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
            other->unk0 = 2;
            facing = obj->unk2E;
            other->unk4 = 2;
            other->unk5 = 2;
            other->unk6 = 0;
            other->unk2E = 1 - (facing & 1);
        } else
#endif
        {
            other->unk0 = 3;
            other->unk68 = 0;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
    }
    D_1F80019E = 0;
}

/* Link the second object only for contact result 2 and a nonzero variant. */
void func_8011F490(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    if (!other->unkB4) {
        goto contact;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit == 2) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
contact:
        if (!(other->unk0 & 2)) {
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                s32 otherX, x;
                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x, otherX;

            other->unk0 = 3;
            x = obj->unk40->h.i;
            otherX = other->unk40->h.i;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void func_8011F634(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

void func_80056804(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void func_8011F67C(Obj *obj, Obj *other) {
    if (other->unk94 == 0) {
        u8 type = obj->unk1C;
        if (type == 2 && obj->unk2 == type) {
            func_80056804(obj, other);
        } else {
            func_80056284(obj, other);
        }
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void func_8011F6DC(Obj *obj, Obj *other) {
    if (other->unk94 == 0 && (s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8011F720(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8011F754(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

extern u8 D_80134E80[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 func_8011F788(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Step the frame and apply its offset, mirroring the horizontal component. */
s32 func_8011F8F4(Obj *obj) {
    Frame8 *frame;
    u16 flags;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        flags = frame->unk6;
        switch (flags & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                /* Keep the signed step in a1 and the unsigned magnitude in a2. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->unk24)->unk4;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->unk2E & 1) {
                    dx = -amount;
                }
                obj->unk40->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                /* Keep the signed step in a1 and the unsigned magnitude in a2. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->unk24)->unk4;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->unk2E & 1) {
                    dx = -amount;
                }
                obj->unk40->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x8000:
        case 0xC000:
            obj->unk2C = flags & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Limit ground tilt to eight units and save the contact index. */
s32 func_8011FA40(Obj *obj) {
    struct { u8 pad[0xAE]; u16 contact; } *state = (void *)obj;
    s16 angle;
    s32 surface;

    if (obj->unk69 == 1) {
        obj->unk8C = 0;
        obj->unkB2 = 0;
        obj->unk69 = 0;
        *(s16 *)obj->padAE = -1;
        obj->unk9C = 0;
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        angle = D_1F80027E;
        if (angle < 0) {
            angle = -angle;
        }
        if (angle > 8) {
            angle = 8;
        }
        if (D_1F80027E < 0) {
            angle = -angle;
        }
        obj->unk8C = -angle & 255;
        obj->unkB2 = angle;
        obj->unkB6 = (u8)((u16)-angle << 2);
        state->contact = D_1F800284;
        obj->unk9C = 0;
        surface = (D_1F800282 >> 5) & 15;
        if (surface >= 14) {
            obj->unk98 = 0;
        }
        return 1;
    }
    return 0;
}

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 func_8011FB5C(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * D_8007D788[(u8)work->angle]) >> 12;
        dx = (work->offset * D_8007DB88[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + dx, obj->y.h.i + dy, (s16)obj->unk2E) != 0;
}

extern u8 *D_80134FA0[];

/* Pick a random entry based on distance from the camera. */
s32 func_8011FC48(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->unk44->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->unk40->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = D_80134FA0[row];
    return choices[func_80022570() & 15];
}

extern Frame8 *D_80137AAC[];
extern u8 D_800771FC[];

/* Rotate during a fall, bounce twice and resume the saved action. */
void func_8011FD48(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        s16 angle, count;
    } Motion;
    Motion *work = (Motion *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9C = 2;
        work->angle = obj->unk8C;
        work->count = 0;
        obj->unk69 = 0;
        obj->unk82 = 0;
        obj->unk7++;
        if (!obj->unk28) {
            obj->unk28 = D_80077214;
        }
        break;
    case 1:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011FB5C(obj);
#endif
        if ((obj->unk82 += 32) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if ((work->angle += 8) > 50) {
            obj->unk69 = 0;
            obj->unk7++;
            work->angle = 192;
            *(s16 *)&obj->unkAC = 23;
            obj->unk24 = D_80137AAC[23];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 2:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011FB5C(obj);
#endif
        if ((obj->unk82 += 32) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if ((work->angle += 5) >= 256) {
            work->angle = 256;
        }
        if (func_8011FA40(obj)) {
            {
                Obj *effect;

                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 16;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
            }
            obj->unk69 = 0;
            work->angle = 256;
            obj->unk28 = D_800771FC;
            obj->unk20 = 2;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 22;
            obj->unk24 = D_80137AAC[22];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            obj->unk69 = 0;
            work->angle = 0;
            obj->unk82 = -768;
            obj->unk9C = 1;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 23;
            obj->unk24 = D_80137AAC[23];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011FB5C(obj);
#endif
        if ((obj->unk82 += 64) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                {
                    Obj *effect;

                    if (!(obj->unk69 & 8)) {
                        effect = func_800183E4();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 16;
                            effect->unk3 = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->unk20 = 2;
                obj->unk7++;
                *(s16 *)&obj->unkAC = 22;
                obj->unk24 = D_80137AAC[22];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            work->angle = 0;
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk69 = 0;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 23;
            obj->unk24 = D_80137AAC[23];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011FB5C(obj);
#endif
        if ((obj->unk82 += 64) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (!obj->unk20) {
            if ((work->angle += 2) >= 22) {
                work->angle = 224;
                obj->unk20 = 1;
                *(s16 *)&obj->unkAC = 24;
                obj->unk24 = D_80137AAC[24];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else if ((work->angle += 4) >= 256) {
            work->angle = 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                {
                    Obj *effect;

                    if (!(obj->unk69 & 8)) {
                        effect = func_800183E4();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 16;
                            effect->unk3 = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->unk69 = 0;
                work->angle = 0;
                obj->unk20 = 20;
                obj->unk7++;
                *(s16 *)&obj->unkAC = 16;
                obj->unk24 = D_80137AAC[16];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = work->phase;
            obj->unk7 = work->step;
            obj->unk68 = 0;
        }
        break;
    }
    if (obj->unk2E) {
        obj->unk8C = (u8)work->angle;
    } else {
        obj->unk8C = -work->angle & 255;
    }
}

/* Jump, create a landing effect and resume the saved state after a pause. */
void func_801203F8(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        u16 angle, unkE;
    } Jump;
    Jump *work = (Jump *)&obj->unkB4;
    Obj *effect;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        work->angle = obj->unk8C;
        work->unkE = 0;
        obj->unk28 = D_800771FC;
        obj->unk82 = -640;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk7++;
        *(s16 *)((u8 *)obj + 0xAC) = 15;
        obj->unk24 = D_80137AAC[15];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011FB5C(obj);
#endif
        func_8011F788(obj);
        obj->y.w += (obj->unk82 += 32) * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
        }
        obj->unk69 = 0;
        obj->unk20 = 0;
        obj->unk7++;
        break;
    case 3:
        if (obj->unk82 < 1024) {
            func_80022684(obj);
#ifndef VERSION_JP
            func_8011FB5C(obj);
#endif
        }
        func_8011F788(obj);
        if ((obj->unk82 += 32) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_8011FA40(obj)) {
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 16;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk7++;
        } else if (obj->unk20++ >= 53) {
            obj->unk6 = 7;
            obj->unk7 = 1;
        }
        break;
    case 4:
        obj->unk20 = 30;
        obj->unk7++;
        *(s16 *)((u8 *)obj + 0xAC) = 16;
        obj->unk24 = D_80137AAC[16];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 5:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = work->phase;
            obj->unk7 = work->step;
            obj->unk68 = 0;
        }
        break;
    }
}

typedef struct {
    u8 variant, count;
    u16 angle;
    s16 offset;
} Rebound;

/* Jump backward, spin on the rebound and pause before resuming movement. */
void func_801206E8(Obj *obj) {
    Rebound *work = (Rebound *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        func_8001FFE8(7);
        obj->unk20 = 4;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk7++;
        *(s16 *)&obj->unkAC = 25;
        obj->unk24 = D_80137AAC[25];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk9C = 1;
        /* fall through */
    case 1:
        func_8011F788(obj);
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 64) * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk7++;
        }
        break;
    case 2:
        func_8011F788(obj);
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 64) * 256;
        if (func_8011FA40(obj)) {
            if (!obj->unk28) {
                obj->unk8C = work->angle;
                obj->unk7 = 4;
#ifdef VERSION_JP
                obj->unk20 = 60;
#else
                obj->unk20 = 30;
#endif
                *(s16 *)&obj->unkAC = 27;
                obj->unk24 = D_80137AAC[27];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk9C = 1;
                obj->unk82 = -640;
                obj->unk8C = 0;
                obj->unk28 = D_80077214;
                obj->unk7++;
                work->count = 1;
                *(s16 *)&obj->unkAC = 26;
                obj->unk24 = D_80137AAC[26];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C - 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C + 20) & 255;
        }
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 48) * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = work->angle;
                    obj->unk7 = 4;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    *(s16 *)&obj->unkAC = 27;
                    obj->unk24 = D_80137AAC[27];
                    {
                        u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                } else if (work->count--) {
                    obj->unk82 = ~(obj->unk82 - 128) + 1;
                    if (obj->unk82 < 0) {
                        obj->unk9C = 1;
                    }
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = work->angle;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    obj->unk7++;
                    *(s16 *)&obj->unkAC = 27;
                    obj->unk24 = D_80137AAC[27];
                    {
                        u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk7++;
            *(s16 *)&obj->unkAC = 34;
            obj->unk24 = D_80137AAC[34];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 5:
        if (func_8011F788(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 60;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 35;
            obj->unk24 = D_80137AAC[35];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 6:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 36;
            obj->unk24 = D_80137AAC[36];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 7:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk69 = 0;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    }
}

/* Accelerate past the camera, slow down and reverse after two timed animations. */
void func_80120DD8(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        u16 angle;
        s16 count;
    } Motion;
    Motion *work = (Motion *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        work->count = 0;
        obj->unk7++;
        func_80022474(obj);
        obj->unk20 = 40;
        *(s16 *)&obj->unkAC = 8;
        obj->unk24 = D_80137AAC[8];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_8011FA40(obj);
        break;
    case 1:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk68 = 1;
            obj->unk80 = 640;
            obj->unk28 = D_8007725C;
            obj->unk69 = 0;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 12;
            obj->unk24 = D_80137AAC[12];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 2:
        func_8011F788(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (!func_8011FA40(obj) && work->count++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_8011FB5C(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
            break;
        }
        {
            s32 past;

            if (obj->unk2E) {
                if (obj->unk40->h.i < D_1F80016A - 48) {
                    past = 1;
                    goto cameraChecked;
                }
            } else if (obj->unk40->h.i > D_1F80016A + 48) {
                past = 1;
                goto cameraChecked;
            }
            past = 0;
        cameraChecked:
            if (past) {
                obj->unk7 = 3;
                work->count = 0;
            }
        }
        if ((obj->unk80 += 16) > 768) {
            obj->unk80 = 768;
        }
        break;
    case 3:
        obj->unk80 = 512;
        obj->unk68 = 0;
        obj->unk7++;
        *(s16 *)&obj->unkAC = 13;
        obj->unk24 = D_80137AAC[13];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 4:
        func_8011F788(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        func_8011FB5C(obj);
        if (!func_8011FA40(obj) && work->count++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if ((obj->unk80 -= 16) < 0) {
            obj->unk20 = 40;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 14;
            obj->unk24 = D_80137AAC[14];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 90;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 32;
            obj->unk24 = D_80137AAC[32];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 6:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk7 = 6;
            obj->unk6 = 0;
            obj->unk2E = 1 - obj->unk2E;
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    }
}

extern u8 D_80134E50[];

/* Alternate timed steps forward and back while within range, then charge. */
void func_80121320(Obj *obj) {
    typedef struct {
        u8 variant, count;
        u16 angle;
        s16 offset;
        u8 pad[4];
        u8 phase, step;
        u16 rotation;
        s16 missed;
    } Motion;
    Motion *work = (Motion *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        work->missed = 0;
        work->count = 0;
        obj->unk20 = 60;
        obj->unk7++;
        func_80022474(obj);
        obj->unk28 = D_80077214;
        *(s16 *)&obj->unkAC = 10;
        obj->unk24 = D_80137AAC[10];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            s32 inRange;

            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90 ||
                (u16)(obj->y.h.i - D_1F80016E + 70) > 140 ||
                (u16)(obj->unk40->h.i - D_1F80016A + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                obj->unk20 = 8;
                obj->unk7++;
                *(s16 *)&obj->unkAC = 11;
                obj->unk24 = D_80137AAC[11];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 2:
        func_8011F788(obj);
        func_80022644(obj);
        if (!func_8011FA40(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (--obj->unk20 == -1 || func_8011FB5C(obj)) {
            obj->unk20 = 60;
            obj->unk7++;
            *(s16 *)&obj->unkAC = 10;
            obj->unk24 = D_80137AAC[10];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            s32 inRange;

            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90 ||
                (u16)(obj->y.h.i - D_1F80016E + 70) > 140 ||
                (u16)(obj->unk40->h.i - D_1F80016A + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                obj->unk7++;
                work->missed = 0;
                obj->unk20 = 8;
                *(s16 *)&obj->unkAC = 11;
                obj->unk24 = D_80137AAC[11];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 4:
        func_8011F788(obj);
        func_800225B0(obj, 1 - obj->unk2E);
        if (!func_8011FA40(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
            obj->unk20 = 0;
        }
        if (obj->unk2E == 1) {
            work->offset = 16;
        } else {
            work->offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                           obj->y.h.i, (1 - obj->unk2E) & 1)) {
            obj->unk20 = 0;
        }
        if (--obj->unk20 == -1) {
            obj->unk7++;
            func_80022474(obj);
            obj->unk20 = 60;
            *(s16 *)&obj->unkAC = 10;
            obj->unk24 = D_80137AAC[10];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_8011F788(obj);
        {
            s32 inRange;

            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90 ||
                (u16)(obj->y.h.i - D_1F80016E + 70) > 140 ||
                (u16)(obj->unk40->h.i - D_1F80016A + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                if (--obj->unk20 == -1) {
                    obj->unk7++;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        func_8011FA40(obj);
        if (work->count == 2 || !D_80134E50[func_80022570() & 15]) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        } else {
            obj->unk7 = 2;
            work->count++;
            obj->unk20 = 8;
            *(s16 *)&obj->unkAC = 11;
            obj->unk24 = D_80137AAC[11];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    }
}

extern u8 D_80134E60[], D_80134E70[];

/* Walk, choose an animation or action and turn after meeting an obstacle. */
void func_801219F0(Obj *obj) {
    typedef struct {
        u8 variant, count;
        u8 pad[8];
        u8 phase, step;
        u16 angle;
        s16 missed;
    } Motion;
    /* Keep the work pointer in s2 so the animation result can survive the sound call in s1. */
    register Motion *work __asm__("s2") = (Motion *)&obj->unkB4;
    u8 action;
    u8 anim;

    switch (obj->unk7) {
    case 12:
        obj->unk2E = 1 - obj->unk2E;
        obj->unk7 = 0;
        /* fall through */
    case 0:
        obj->unk28 = D_80077214;
        work->count = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        work->missed = 0;
        obj->unk69 = 0;
        obj->unk9D = 0;
        obj->unk20 = 56;
        obj->unk7++;
        if (D_80134E60[func_80022570() & 15]) {
            obj->unk20 = 96;
        }
        *(s16 *)&obj->unkAC = 7;
        obj->unk24 = D_80137AAC[7];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk7++;
        }
        func_8011F8F4(obj);
        obj->y.h.i += 4;
        if (!func_8011FA40(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_8011FB5C(obj)) {
            obj->unk7 = 8;
            break;
        }
        action = func_8011FC48(obj);
        if (action != 255) {
            obj->unk6 = action;
            obj->unk7 = 0;
        }
        break;
    case 3:
        if (work->count == 3) {
            obj->unk7 = 6;
            break;
        }
        work->count++;
        obj->unk7++;
        work->variant = 0;
        anim = D_80134E70[func_80022570() & 15];
        *(s16 *)&obj->unkAC = anim;
        obj->unk24 = D_80137AAC[anim];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_800226B0(obj);
        func_8011FA40(obj);
        {
            s32 result;
            s16 sound;

            if (obj->unk2C == 1) {
                result = func_8011F788(obj);
                sound = ((Frame8 *)obj->unk24)->unk4;
                if (sound) {
                    func_80020058(sound >> 8, sound & 255);
                }
            } else {
                result = func_8011F788(obj);
            }
            if (result) {
                if (!work->variant) {
                    u8 action = func_8011FC48(obj);

                    if (action != 255) {
                        obj->unk6 = action;
                        obj->unk7 = 0;
                    } else {
                        obj->unk7 = 1;
                    }
                } else {
                    *(s16 *)&obj->unkAC = 3;
                    obj->unk7++;
                    if (work->variant == 1) {
                        *(s16 *)&obj->unkAC = 5;
                    }
                    obj->unk24 = D_80137AAC[*(s16 *)&obj->unkAC];
                    {
                        u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 5:
        func_800226B0(obj);
        func_8011FA40(obj);
        {
            s32 result;
            s16 sound;

            if (obj->unk2C == 1) {
                result = func_8011F788(obj);
                sound = ((Frame8 *)obj->unk24)->unk4;
                if (sound) {
                    func_80020058(sound >> 8, sound & 255);
                }
            } else {
                result = func_8011F788(obj);
            }
            if (result) {
                u8 action = func_8011FC48(obj);

                if (action != 255) {
                    obj->unk6 = action;
                    obj->unk7 = 0;
                } else {
                    obj->unk7 = 1;
                }
            }
        }
        break;
    case 6:
        obj->unk20 = 90;
#ifndef VERSION_JP
        obj->unk28 = D_80077214;
#endif
        obj->unk9D = 0;
        obj->unk9C = 0;
        obj->unk7++;
        *(s16 *)&obj->unkAC = 9;
        obj->unk24 = D_80137AAC[9];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->unk20 == -1) {
            func_80022474(obj);
            obj->unk6 = 0;
            obj->unk7 = 0;
            action = func_8011FC48(obj);
            if (action == 255) {
                break;
            }
            obj->unk6 = action;
        }
        func_8011F788(obj);
        func_800226B0(obj);
        func_8011FA40(obj);
        break;
    case 8:
        obj->unk7++;
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_80137AAC[6];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 9:
        {
            s32 result;
            s16 sound;

            if (obj->unk2C == 1) {
                result = func_8011F788(obj);
                sound = ((Frame8 *)obj->unk24)->unk4;
                if (sound) {
                    func_80020058(sound >> 8, sound & 255);
                }
            } else {
                result = func_8011F788(obj);
            }
            if (result) {
                obj->unk7++;
            }
        }
        func_800226B0(obj);
        func_8011FA40(obj);
        break;
    case 10:
        obj->unk20 = 60;
        obj->unk9D = 0;
        obj->unk7++;
        *(s16 *)&obj->unkAC = 9;
        obj->unk24 = D_80137AAC[9];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->unk20 == -1) {
            obj->unk7 = 12;
            action = func_8011FC48(obj);
            if (action == 255) {
                break;
            }
            obj->unk6 = action;
            obj->unk7 = 0;
        }
        func_8011F788(obj);
        func_800226B0(obj);
        func_8011FA40(obj);
        break;
    }
}

/* Spin in the facing direction and accelerate downward to a speed limit. */
void func_80121F94(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk0 = 2;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        *(s16 *)((u8 *)obj + 0xAC) = 31;
        obj->unk6++;
        obj->unk24 = D_80137AAC[31];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        if ((obj->unk82 += 64) > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 255;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 255;
    }
}

/* Drop to the ground and run the timed impact sequence with the player. */
void func_80122104(Obj *obj) {
    typedef struct { u8 pad[0xAE]; u16 contact; } State;
    s16 angle, offset;
    s32 surface;
    Obj *effect;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        func_80029734(0, 6);
        obj->unk28 = D_80077214;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        if ((obj->unk82 += 64) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        if (func_8011FA40(obj)) {
            obj->unk82 = 0;
        }
        break;
    case 2:
        D_800A539E = 2;
        obj->unk20 = 4;
        obj->unk6++;
        *(s16 *)&obj->unkAC = 28;
        obj->unk24 = D_80137AAC[28];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011FA40(obj);
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 8;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 29;
            obj->unk24 = D_80137AAC[29];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            effect = func_800183E4();
            if (effect) {
                effect->unk0 = 1;
                effect->unk2 = 16;
                effect->unk3 = 0;
                offset = -16;
                if (obj->unk2E & 1) {
                    offset = 16;
                }
                effect->x.h.i = obj->x.h.i + offset;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->unk2E = obj->unk2E & 1;
            }
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011FA40(obj);
        break;
    case 4:
        if (--obj->unk20 == -1) {
            *(s16 *)&obj->unkAC = 30;
            obj->unk24 = D_80137AAC[30];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
            obj->unk20 = 14;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011FA40(obj);
        break;
    case 5:
        func_80022684(obj);
        obj->y.h.i += 3;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        if (func_8011FA40(obj)) {
            angle = D_1F80027E;
            if (angle < 0) {
                angle = -angle;
            }
            if (angle > 8) {
                angle = 8;
            }
            if (D_1F80027E < 0) {
                angle = -angle;
            }
            obj->unk8C = -angle & 255;
            obj->unkB2 = angle;
            obj->unkB6 = (u8)((u16)-angle << 2);
            ((State *)obj)->contact = D_1F800284;
            obj->unk9C = 0;
            surface = (D_1F800282 >> 5) & 15;
            if (surface >= 14) {
                obj->unk98 = 0;
            }
        }
        if (--obj->unk20 == -1) {
            D_800A5444 = 3;
            *(s16 *)&obj->unkAC = 28;
            obj->unk24 = D_80137AAC[28];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
        }
        break;
    case 6:
        *(s16 *)&obj->unkAC = 28;
        obj->unk24 = D_80137AAC[28];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011FA40(obj);
        break;
    case 7:
        *(s16 *)&obj->unkAC = 31;
        obj->unk24 = D_80137AAC[31];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk6++;
        break;
    case 8:
        break;
    }
}

/* Recoil from the hit, bounce and restore the active state after a delay. */
void func_801226DC(Obj *obj) {
    Rebound *work = (Rebound *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        func_8001FFE8(15);
        obj->unk2E = 1 - obj->unk7A;
        obj->unk69 = 0;
        obj->unk8C = 0;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk9C = 1;
        obj->unk6++;
        *(s16 *)&obj->unkAC = 33;
        obj->unk24 = D_80137AAC[33];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 64) * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 64) * 256;
        if (func_8011FA40(obj)) {
            if (!obj->unk28) {
                obj->unk8C = work->angle;
                obj->unk6 = 4;
                obj->unk20 = 360;
                *(s16 *)&obj->unkAC = 27;
                obj->unk24 = D_80137AAC[27];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            } else {
                obj->unk9C = 1;
                obj->unk0 = 3;
                obj->unk82 = -640;
                obj->unk8C = 0;
                obj->unk28 = D_80077214;
                obj->unk6++;
                work->count = 1;
                obj->unk69 = 0;
                *(s16 *)&obj->unkAC = 26;
                obj->unk24 = D_80137AAC[26];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C - 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C + 20) & 255;
        }
        {
            Rebound *work = (Rebound *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->y.w += (obj->unk82 += 48) * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = work->angle;
                    obj->unk6 = 4;
                    obj->unk20 = 360;
                    *(s16 *)&obj->unkAC = 27;
                    obj->unk24 = D_80137AAC[27];
                    {
                        u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                } else if (work->count--) {
                    obj->unk82 = ~(obj->unk82 - 128) + 1;
                    if (obj->unk82 < 0) {
                        obj->unk9C = 1;
                    }
                    if (obj->unk82 < -768) {
                        obj->unk82 = -768;
                    }
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = work->angle;
                    obj->unk20 = 360;
                    obj->unk6++;
                    *(s16 *)&obj->unkAC = 27;
                    obj->unk24 = D_80137AAC[27];
                    {
                        u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(s16 *)&obj->unkAC = 34;
            obj->unk24 = D_80137AAC[34];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 5:
        if (func_8011F788(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 120;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 35;
            obj->unk24 = D_80137AAC[35];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 6:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 36;
            obj->unk24 = D_80137AAC[36];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    case 7:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unkF = -9;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_8011FA40(obj);
        break;
    }
}

extern u8 D_80134FAC[];
s32 func_8011FA40(Obj *);

/* Load the animation bounds and apply vertical motion until ground contact. */
void func_80122E70(Obj *obj) {
    u8 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        anim = D_80134FAC[obj->unkC];
        *(s16 *)&obj->unkAC = anim;
        obj->unk24 = D_80137AAC[anim];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011F788(obj);
        func_800226B0(obj);
        if (func_8011FA40(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011F788(obj);
        break;
    }
}

/* Track ground contact and camera proximity through three timed animations. */
void func_80122FB0(Obj *obj) {
    u16 dx;
    u16 dz;
    typedef struct { u16 unk0, angle; } Motion;
    Motion *work = (Motion *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 37;
        obj->unk24 = D_80137AAC[37];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011F788(obj);
        func_800226B0(obj);
        if (func_8011FA40(obj)) {
            obj->unk8C = work->angle;
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011F788(obj);
        dx = obj->unk40->h.i - D_1F80016A + 160;
        dz = obj->unk44->h.i - D_1F800172 + 45;
        if (dx > 320) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 60 && dz < 90) {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk20 = 180;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 38;
        obj->unk24 = D_80137AAC[38];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(s16 *)((u8 *)obj + 0xAC) = 43;
            obj->unk24 = D_80137AAC[43];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        if (func_8011F788(obj)) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    }
}

/* Animate a jump with optional depth adjustment, then switch modes after a delay. */
void func_801231F8(Obj *obj) {
    u8 anim;

    switch (obj->unk6) {
    case 0:
        obj->unkF = 0;
        obj->unk6++;
        anim = D_80134FAC[obj->unkC];
        *(s16 *)((u8 *)obj + 0xAC) = anim;
        obj->unk24 = D_80137AAC[anim];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        if (func_8011F788(obj)) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk9C = 1;
        obj->unk28 = D_80077214;
        obj->unk82 = -512;
        obj->unk69 = 0;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 17;
        obj->unk24 = D_80137AAC[17];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 3:
        if (obj->unk44->h.i && (obj->unk44->h.i -= 8) < 0) {
            obj->unk0 = 1;
            obj->unk44->h.i = 0;
        }
        /* fall through */
    case 6:
        func_8011F788(obj);
        obj->y.w += (obj->unk82 += 32) * 256;
        if (obj->unk82 > 0) {
            obj->unkF = -9;
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 4:
        if (obj->unk44->h.i && (obj->unk44->h.i -= 8) < 0) {
            obj->unk0 = 1;
            obj->unk44->h.i = 0;
        }
        /* fall through */
    case 7:
        func_8011F788(obj);
        if ((obj->unk82 += 48) > 2048) {
            obj->unk82 = 2048;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_8011FA40(obj)) {
            obj->unk9C = 0;
            obj->unk6++;
        }
        break;
    case 5:
        obj->unk9C = 1;
        obj->unk82 = -512;
        obj->unk20 = 60;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 19;
        obj->unk24 = D_80137AAC[19];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 8:
        obj->unk9C = 1;
        obj->unk20 = 60;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 21;
        obj->unk24 = D_80137AAC[21];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 9:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Wait for ground contact and sustained camera proximity before switching modes. */
void func_80123510(Obj *obj) {
    u16 dx;
    s16 dz;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(s16 *)((u8 *)obj + 0xAC) = 39;
        obj->unk24 = D_80137AAC[39];
        {
            u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011F788(obj);
        func_800226B0(obj);
        if (func_8011FA40(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011F788(obj);
        dx = obj->unk40->h.i - D_1F80016A + 96;
        dz = obj->unk44->h.i - D_1F800172;
        if (dz < -45 || dz > 45 || dx > 192) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 70) {
            obj->unk20 = 10;
            obj->unk6++;
        }
        break;
    case 3:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Track the bouncing object, trigger event 31 and switch to normal movement. */
void func_80123708(Obj *obj) {
    typedef struct {
        u8 pad[12];
        s16 angle;
    } Motion;
    Fix32 *x;
    s32 y;
    Motion *work = (Motion *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        if (D_8009C12B) {
            obj->unk4 = 3;
            break;
        }
        obj->unk8C = 256;
        obj->unk24 = 0;
        obj->unk6++;
        break;
    case 1:
        break;
    case 2:
        obj->unk6++;
        work->angle = 256;
        obj->unk9C = 2;
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk82 = 0;
        *(s16 *)&obj->unkAC = 23;
        obj->unk24 = D_80137AAC[23];
        /* Keep frame setup, player state stores and coordinate loads in order under GCC 2.7. */
        do {
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        } while (0);
        do {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            D_800A38BB = 3;
            D_800A38D0 = 0;
        } while (0);
        do {
            x = obj->unk40;
            y = obj->y.w;
        } while (0);
        D_1F80018C = x->w;
        D_1F800190 = y;
        break;
    case 3:
        if ((obj->unk82 += 32) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_8011FA40(obj)) {
            {
                Obj *effect;

                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 16;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
            }
            obj->unk69 = 0;
            work->angle = 256;
            obj->unk28 = D_800771FC;
            obj->unk20 = 2;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 22;
            obj->unk24 = D_80137AAC[22];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            obj->unk69 = 0;
            work->angle = 0;
            obj->unk82 = -768;
            obj->unk9C = 1;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 23;
            obj->unk24 = D_80137AAC[23];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 5:
        if ((obj->unk82 += 64) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                {
                    Obj *effect;

                    if (!(obj->unk69 & 8)) {
                        effect = func_800183E4();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 16;
                            effect->unk3 = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->unk20 = 2;
                obj->unk6++;
                *(s16 *)&obj->unkAC = 22;
                obj->unk24 = D_80137AAC[22];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 6:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            work->angle = 0;
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk69 = 0;
            obj->unk6++;
            *(s16 *)&obj->unkAC = 23;
            obj->unk24 = D_80137AAC[23];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 7:
        if ((obj->unk82 += 64) > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (!obj->unk20) {
            if ((work->angle += 2) >= 22) {
                work->angle = 224;
                obj->unk20 = 1;
                *(s16 *)&obj->unkAC = 24;
                obj->unk24 = D_80137AAC[24];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else if ((work->angle += 4) >= 256) {
            work->angle = 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011FA40(obj)) {
                {
                    Obj *effect;

                    if (!(obj->unk69 & 8)) {
                        effect = func_800183E4();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 16;
                            effect->unk3 = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                func_8001E220(31, 0, 1);
                obj->unk69 = 0;
                work->angle = 0;
                obj->unk20 = 100;
                obj->unk6++;
                *(s16 *)&obj->unkAC = 16;
                obj->unk24 = D_80137AAC[16];
                {
                    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 8:
        func_8011F788(obj);
        if (!D_8009BCA7) {
            obj->unk6++;
            D_800A38BB = 6;
            *(s16 *)&obj->unkAC = 9;
            obj->unk24 = D_80137AAC[9];
            {
                u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 9:
        func_8011F788(obj);
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 10:
        obj->unk0 = 1;
        obj->unk5 = 1;
        obj->unk3 = 0;
        obj->unk6 = 0;
        obj->unk7 = 6;
        obj->unk69 = 0;
        obj->unk68 = 0;
        break;
    }
    if (obj->unk2E) {
        obj->unk8C = (u8)work->angle;
    } else {
        obj->unk8C = -work->angle & 255;
    }
}

extern void (*D_80134FB4[])(Obj *);

/* Initialize the object, dispatch movement or hit reactions and release it. */
void func_80123EC8(Obj *obj) {
    u8 *work = (u8 *)&obj->unkB4;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 16;
            obj->unk72 = 32;
            obj->unk2E &= 1;
            if (obj->unk2E) {
                obj->unkB8 = -16;
            } else {
                obj->unkB8 = 16;
            }
            obj->unk3C = D_1F8002D0;
            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = -9;
            work[1] = 0;
            obj->unk24 = 0;
            obj->unk8C = 0;
            obj->unk98 = 3;
            obj->unk5++;
            break;
        case 1:
            if (func_80022F6C(obj)) {
                obj->unk5 = 0;
                obj->unk4++;
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA && obj->unk3 != 4) {
            func_80022E44(obj);
            break;
        }
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                if (func_80022E44(obj)) {
                    D_80134FB4[obj->unk3](obj);
                    if (!obj->unk98) {
                        obj->unk0 = 2;
                        obj->unk4 = 2;
                        obj->unk5 = 2;
                        obj->unk6 = 0;
                    }
                }
                break;
            case 1:
                if (func_80022E44(obj)) {
                    switch (obj->unk6) {
                    case 0:
                        func_801219F0(obj);
                        break;
                    case 1:
                    case 2:
                        func_80121320(obj);
                        break;
                    case 3:
                        func_80120DD8(obj);
                        break;
                    case 4:
                        func_801206E8(obj);
                        break;
                    case 5:
                    case 6:
                        func_801203F8(obj);
                        break;
                    case 7:
                        func_8011FD48(obj);
                        break;
                    case 8:
                    case 9:
                        break;
                    }
                    if (!obj->unk98) {
                        obj->unk0 = 2;
                        obj->unk4 = 2;
                        obj->unk5 = 2;
                        obj->unk6 = 0;
                    }
                }
                break;
            }
#ifdef VERSION_EU
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 160 < obj->y.h.i) {
#else
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 152 < obj->y.h.i) {
#endif
                obj->unk4 = 3;
            }
        } else {
            func_80022E44(obj);
            if (!obj->pad9F[0]) {
                obj->unkD2 = obj->unk40->h.i;
                obj->pad9F[0] = 15;
            } else {
                s16 offset = func_80022570() & 3;
                s16 left = obj->unkD2 - 2;

                obj->unk40->h.i = left + offset;
                if (!--obj->pad9F[0]) {
                    obj->unk9E = 0;
                    obj->unk40->h.i = obj->unkD2;
                }
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCAA) {
                func_80022E44(obj);
                break;
            }
            func_801226DC(obj);
            func_80022E44(obj);
            if (!obj->unk98) {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
#ifdef VERSION_EU
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 160 < obj->y.h.i) {
#else
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 152 < obj->y.h.i) {
#endif
                obj->unk4 = 3;
            }
            break;
        case 1:
            func_80122104(obj);
            func_80022E44(obj);
            break;
        case 2:
            func_80121F94(obj);
            if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        if (obj->unk3 >= 2) {
            (*(u16 *)obj->unk90)--;
            func_8001872C(obj);
            break;
        }
        func_8001872C(obj);
        break;
    }
}

extern Frame8 *D_80138274[];
extern u16 D_80134FC8[][4];

/* Play the triggered animation and use the subtype's first frame for idle bounds. */
void func_8012434C(Obj *obj) {
    Frame8 *frame;
    /* Form the byte offset separately and reuse v0 for the first bound.
       GCC otherwise puts the frame index in v1 instead of the box pointer. */
    register s32 offset __asm__("v0");
    register u16 *box __asm__("v1");
    u8 *table;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
#ifndef VERSION_JP
        obj->unkF = -6;
#endif
        obj->unk1E = 8;
        obj->unkD = 0;
        obj->unk69 = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = 0;
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk69) {
                    func_8001FFE8(115);
                    obj->unk0 = 2;
                    obj->unk5++;
                    obj->unk24 = D_80138274[obj->unk3];
                    func_800229FC(obj);
                }
                break;
            case 1:
                if (func_80022A50(obj)) {
                    obj->unk0 = 1;
                    obj->unk69 = 0;
                    obj->unk24 = 0;
                    obj->unk5--;
                }
                break;
            }
            frame = obj->unk24;
            if (!frame) {
                frame = D_80138274[obj->unk3];
            }
            do {
                offset = frame->unk2 * sizeof(D_80134FC8[0]);
                table = (u8 *)D_80134FC8;
            } while (0);
            box = (u16 *)(offset + table);
            offset = *box++;
            obj->unk6C = offset;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}


/* Set the sprite's bounds and texture before updating its animation. */
void func_80124514(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        /* Keep the setup stores before the texture load. */
        volatile Obj *sprite = obj;

        sprite->unkD = 0;
        sprite->unk1E = 8;
        sprite->unk6C = 8;
        sprite->unk6E = 16;
        sprite->unk70 = 8;
        sprite->unk72 = 16;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Rock the sprite by slowing and reversing the rotation on each cycle. */
void func_801245BC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk80 = 256;
        obj->unk7C = 8;
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) {
            obj->unk7E -= obj->unk80;
        } else {
            obj->unk7E += obj->unk80;
        }
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) {
            obj->unk7E += obj->unk80;
        } else {
            obj->unk7E -= obj->unk80;
        }
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 >= 256) {
            obj->unk80 = 256;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
        }
        break;
    }
}

extern void *D_80138248, *D_8013824C, *D_80138250;

/* Change animation as the sprite rises and falls, then restore its starting height. */
void func_80124700(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk82 = 512;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk7E = 32;
        obj->unk6++;
        break;
    case 1:
        obj->y.w -= obj->unk82 * 256;
        if ((obj->unk82 -= obj->unk7E) < 256) {
            obj->unk6++;
            obj->unk24 = D_8013824C;
        }
        break;
    case 2:
        obj->y.w -= obj->unk82 * 256;
        if ((obj->unk82 -= obj->unk7E) < -256) {
            obj->unk6++;
            obj->unk24 = D_80138250;
        }
        break;
    case 3:
        obj->y.w -= obj->unk82 * 256;
        if ((obj->unk82 -= obj->unk7E) <= -512) {
            obj->unk6++;
        }
        break;
    case 4: {
        s32 y = obj->unk34;
        void *script = D_80138248;

        obj->unk82 = 512;
        obj->unk7E = 32;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->y.w = y * 65536;
        obj->unk24 = script;
        break;
    }
    }
}

/* Rock in place until the player enters range, then jump. */
void func_8012487C(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        /* Keep the early bounds stores ordered and the size in v1 until both writes. */
        volatile Obj *init = obj;
        u32 texture;
        register s32 size __asm__("v1") = 8;

        init->unk70 = size;
        init->unk1E = size;
        init->unkD = 0;
        obj->unk6C = 2;
        obj->unk6E = 4;
        obj->unk72 = 16;
        obj->unk2E = 1;
        init->unk24 = D_80138248;
        texture = D_1F8002D4[0];
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk68 = 0;
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk34 = obj->y.h.i;
        obj->unk3C = texture;
        break;
    }
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0: {
                s32 inRange;

                if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90 ||
                    (s16)(D_1F80016E - obj->y.h.i) < -176) {
                    inRange = 0;
                } else {
                    inRange = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
                }
                if (inRange) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                } else {
                    func_801245BC(obj);
                }
                break;
            }
            case 1:
                func_80124700(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Probe 24 units ahead for a wall or missing ground. */
s32 func_80124A44(Obj *obj, s16 facing) {
    s16 offset;
    s16 dx, dy;

    if ((obj->unk9D & 2) && facing == (obj->unk9D & 1)) {
        return 1;
    }
    offset = (facing & 1) ? -24 : 24;
    if (obj->unk8C) {
        dy = offset * D_8007D788[(u8)obj->unk8C] >> 12;
        dx = offset * D_8007DB88[(u8)obj->unk8C] >> 12;
    } else {
        dy = 0;
        dx = offset;
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i + dx, obj->y.h.i + dy, facing)) {
        return !func_80044620((u8 *)obj, obj->unk40->h.i + dx, dy + obj->y.h.i + 34);
    }
    return 1;
}

extern u8 D_80135000[][4];
extern void *D_8013892C[];

/* Initialize the sprite and adjust its tilt while it drops into view. */
void func_80124B84(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk98 = 3;
        *(s16 *)((u8 *)obj + 0xAC) = 30;
        obj->unkB4 = 0;
        obj->unkB6 = 0;
        obj->unk7++;
        obj->unk24 = D_8013892C[0];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = D_80135000[variant];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            func_800229FC(obj);
        }
        break;
    case 1:
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->unk8C = 0;
                } else {
                    angle = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (angle) {
                        obj->unk8C += angle < 128 ? -1 : 1;
                        obj->unk8C = (u8)obj->unk8C;
                    }
                }
            }
        }
        if (obj->unk1) {
            obj->unk6 = 2;
            obj->unk7 = 0;
        }
        break;
    }
}

extern u8 D_801350A4[];
extern void *D_801388B4[], *D_80138924[];

/* Start a delayed entry or a short animation and keep the sprite aligned to the ground. */
void func_80124CFC(Obj *obj) {
    s16 *variant = (s16 *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk7++;
        obj->unk20 = D_801350A4[func_80022570() & 7];
        if (*variant) {
            *(s16 *)((u8 *)obj + 0xAC) = 7;
        } else {
            *(s16 *)((u8 *)obj + 0xAC) = 30;
        }
        obj->unk24 = D_801388B4[*(s16 *)((u8 *)obj + 0xAC)];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = D_80135000[variant];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            func_800229FC(obj);
        }
        break;
    case 1:
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->unk8C = 0;
                } else {
                    angle = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (angle) {
                        obj->unk8C += angle < 128 ? -1 : 1;
                        obj->unk8C = (u8)obj->unk8C;
                    }
                }
            }
        }
        if (obj->unk1) {
            if (--obj->unk20 == -1) {
                obj->unk6 = 2;
                obj->unk7 = 0;
            }
        } else if (!*variant || (u16)(obj->unk40->h.i - D_1F800176 + 112) >= 544 ||
                   (u16)(D_1F800186 - obj->y.h.i + 112) >= 448) {
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    case 2:
        obj->unk7++;
        *(s16 *)((u8 *)obj + 0xAC) = 28;
        obj->unk24 = D_80138924[0];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = D_80135000[variant];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            func_800229FC(obj);
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk7 = 0;
        }
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->unk8C = 0;
                } else {
                    angle = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (angle) {
                        obj->unk8C += angle < 128 ? -1 : 1;
                        obj->unk8C = (u8)obj->unk8C;
                    }
                }
            }
        }
        break;
    }
}
