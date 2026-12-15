#include "common.h"
#include "agentS_obj.h"


typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[2];
    u8 state;
    u8 step;
    u8 pad8[0x20 - 8];
    s32 tilt;           /* 0x20 */
    s32 angle;          /* 0x24 */
    u8 pad28[0x3F - 0x28];
    u8 reverse;         /* 0x3F */
    u8 pad40[0x4A - 0x40];
    s16 unk4A;
    u8 pad4C[0x5A - 0x4C];
    s16 done;           /* 0x5A */
    s16 unk5C;
    s16 turn;           /* 0x5E */
    s16 speed;          /* 0x60 */
    s16 pitch;          /* 0x62 */
    u8 pad64[4];
    u8 *area;           /* 0x68 */
    u8 pad6C[0x7C - 0x6C];
    s32 unk7C;
} X04Turn;

/* Turn through 90 degrees and adjust the tilt as the turn progresses. */
s32 func_80115AB4(X04Turn *ctx) {
    s32 complete = 0;

    switch (ctx->step) {
    case 0:
        ctx->pitch = 0;
        ctx->turn = 0;
        ctx->speed = 0;
        ctx->unk4A = 0;
        ctx->done = 0;
        ctx->step++;
        break;
    case 1:
        ctx->speed = 256;
        if (!ctx->reverse) {
            ctx->turn += ctx->speed;
            if (ctx->turn >= 90 * 256) {
                ctx->turn = 90 * 256;
                ctx->done++;
            }
            if (ctx->turn <= 45 * 256) {
                ctx->pitch += 128;
                if (ctx->pitch > 18 * 256) {
                    ctx->pitch = 18 * 256;
                }
            } else if (ctx->turn >= 70 * 256) {
                ctx->pitch -= 128;
                if (ctx->pitch <= 10 * 256) {
                    ctx->pitch = 10 * 256;
                }
            }
        } else {
            ctx->turn -= ctx->speed;
            if (ctx->turn <= -90 * 256) {
                ctx->turn = -90 * 256;
                ctx->done++;
            }
            if (ctx->turn >= -45 * 256) {
                ctx->pitch += 128;
                if (ctx->pitch > 18 * 256) {
                    ctx->pitch = 18 * 256;
                }
            } else if (ctx->turn <= -28 * 256) {
                /* The reverse path uses -28 even though it has already passed -45. */
                ctx->pitch -= 128;
                if (ctx->pitch <= 10 * 256) {
                    ctx->pitch = 10 * 256;
                }
            }
        }
        ctx->angle = ctx->turn;
        ctx->tilt = ctx->pitch;
        if (ctx->done) {
            ctx->step++;
        }
        break;
    case 2:
        complete = 1;
        break;
    }
    return complete;
}

void func_800233B8(void);

/* Wait for both updates, turn, then switch the active axis and restore the area. */
void func_80115C84(X04Turn *ctx) {
    s32 ready;

    if (D_8009BCA0.unk0) {
        func_8002C7D8((u8 *)ctx);
        return;
    }
    switch (ctx->state) {
    case 0:
        ready = func_8002AF44((u8 *)ctx) & func_8002B5A4((u8 *)ctx);
        if (ready) {
            ctx->step = 0;
            ctx->state++;
        }
        break;
    case 1:
        ctx->state++;
        D_8009C10A = 1;
        break;
    case 2:
        if (func_80115AB4(ctx)) {
            ctx->state++;
        }
        break;
    case 3:
        D_8009C10A = 0;
        if (!ctx->reverse) {
            D_1F8001C8 = (D_1F8001C8 + 1) & 1;
        } else {
            D_1F8001C8 = (D_1F8001C8 - 1) & 1;
        }
        func_800233B8();
        ctx->unk7C = (s16)D_1F8001C8 * (90 * 256);
        ctx->angle = 0;
        ctx->unk3 = 0;
        ctx->state = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk2A = ctx->area[6];
        D_8009BCA0.unk4A = ctx->area[7];
        break;
    }
}

extern u8 D_800A5442;

/* Block a manual transition unless the player is free and the input is pressed. */
static inline s32 x04TransitionBlocked(void) {
    if (D_800A5444 > 1 || !D_800A5401 ||
        (D_800A5434 | D_800A5436 | D_800A5442 | D_8009BCA8) || !(D_1F8001FC & 16)) {
        return 1;
    }
    return 0;
}

/* Select entry 7 at the right boundary or entry 8 on input in the second range. */
void func_80115E30(u8 *ctx) {
    if (D_1F80016A >= 1744 && D_1F800172 == 360) {
        if (func_80029BD8(ctx, 1, 7)) {
            D_8009C618 = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
        }
    } else if (!x04TransitionBlocked() && D_1F80016A < 650 && D_1F800172 == 540) {
        if (func_80029BD8(ctx, 1, 8)) {
            D_8009C618 = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
        }
    }
}

/* Select entry 0 at the left boundary or entry 2 on input in the exit range. */
void func_80115F5C(u8 *ctx) {
    if (D_1F80016A < 120 && D_1F800172 == 1350) {
        if (func_80029BD8(ctx, 1, 0)) {
            D_8009C618 = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
        }
    } else if (!x04TransitionBlocked() && D_1F800172 == 1260 && (u16)(D_1F80016A - 1032) < 96) {
        if (func_80029BD8(ctx, 1, 2)) {
            D_8009C618 = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011608C);

void func_8011608C(Obj *obj);

/* Forward the object to the state dispatcher. */
void func_80117A50(Obj *obj) {
    func_8011608C(obj);
}

typedef struct {
    s32 x, y, z, pad;
} X04Point;

extern X04Point D_80132DE8[][4];

/* Store a corner relative to the camera translation. */
static inline void x04SetCorner(X04Point *out, X04Point *corner) {
    out->x = corner->x - D_1F8000C0.mat.t[0];
    out->y = corner->y - D_1F8000C0.mat.t[1];
    out->z = corner->z - D_1F8000C0.mat.t[2];
}

/* Build the four corners of a view plane at the specified depth. */
void func_80117A70(s16 distance, s32 plane) {
    /* Retain the second point slot for the original stack size. */
    X04Point p, unused[1];
    s32 z = distance + 544;
    s32 x = z * 220 / 544;
    /* Keep the height product and both edge values distinct from the corner base. */
    register s32 height asm("a2") = z * 180;
    s32 left = -x;
    register s32 bottom asm("t1") = height / 544;
    register s32 top asm("t2") = -bottom;

    p.x = left;
    p.y = top;
    p.z = z;
    x04SetCorner(&D_80132DE8[plane][0], &p);
    p.x = x;
    p.y = top;
    p.z = z;
    x04SetCorner(&D_80132DE8[plane][1], &p);
    p.x = left;
    p.y = bottom;
    p.z = z;
    x04SetCorner(&D_80132DE8[plane][2], &p);
    p.x = x;
    p.y = bottom;
    p.z = z;
    x04SetCorner(&D_80132DE8[plane][3], &p);
}

/* Interpolate the horizontal edge at the point's depth. */
static inline void x04ProjectEdge(X04Point *edge, X04Point *near, X04Point *far, X04Point *point) {
    edge->x = near->x + (near->x - far->x) * (point->z - near->z) / (near->z - far->z);
}

/* Test the depth and horizontal limits of the view with a 45-unit margin. */
s32 func_80117C40(X04Point *point) {
    X04Point edge;

    if (point->z + 45 < D_80132DE8[0][0].z && point->z + 45 < D_80132DE8[0][1].z &&
        point->z + 45 < D_80132DE8[0][2].z && point->z + 45 < D_80132DE8[0][3].z) {
        return 0;
    }
    if (point->z - 45 > D_80132DE8[1][0].z && point->z - 45 > D_80132DE8[1][1].z &&
        point->z - 45 > D_80132DE8[1][2].z && point->z - 45 > D_80132DE8[1][3].z) {
        return 0;
    }
    x04ProjectEdge(&edge, &D_80132DE8[0][0], &D_80132DE8[1][0], point);
    if (point->x + 45 < edge.x) {
        x04ProjectEdge(&edge, &D_80132DE8[0][2], &D_80132DE8[1][2], point);
        if (point->x + 45 < edge.x) {
            return 0;
        }
    }
    x04ProjectEdge(&edge, &D_80132DE8[0][1], &D_80132DE8[1][1], point);
    if (point->x - 45 > edge.x) {
        x04ProjectEdge(&edge, &D_80132DE8[0][3], &D_80132DE8[1][3], point);
        if (point->x - 45 > edge.x) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80117F4C);

void func_8011877C(Obj *obj);
void func_80118998(Obj *obj);
void func_80118D54(Obj *obj);

/* Draw visible models, update texture coordinates and request a final adjustment on exit. */
void func_80118464(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        if (obj->unk2E == 1) {
            obj->unk84 = 0;
            obj->unk88 = 2048;
            obj->unk8C = 0;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            if (D_8009BCA0.unk0) {
                obj->unk4 = 2;
                obj->unk5 = 0;
                break;
            }
            if (!D_8009BCCA && (u16)(D_1F800176 - 469) <= 400) {
                break;
            }
            if (D_8009BCCA == 1 && (u16)(D_1F800176 - 401) <= 518 && (s16)D_1F800186 < -160) {
                break;
            }
            obj->unk1 = 1;
            func_80018CC8(obj);
            func_8011877C(obj);
            break;
        case 1:
            if (D_8009BCA0.unk0) {
                obj->unk4 = 2;
                obj->unk5 = 0;
                break;
            }
            if (!D_8009BCCA && D_1F800176 < 780) {
                break;
            }
            if (D_8009BCCA == 1 && D_1F800176 > 512) {
                break;
            }
            obj->unk1 = 1;
            func_80018CC8(obj);
            func_80118998(obj);
            break;
        case 2:
            if (D_8009BCA0.unk0) {
                obj->unk4 = 2;
                obj->unk5 = 0;
                break;
            }
            obj->unk1 = 1;
            func_80018CC8(obj);
            func_80118D54(obj);
            break;
        }
        break;
    case 2:
        obj->unk1 = 1;
        func_80018CC8(obj);
        if (obj->unk5) {
            break;
        }
        switch (obj->unk3) {
        case 0:
            if (obj->unk22 & 1) {
                obj->unk20 = 1;
                func_8011877C(obj);
            }
            break;
        case 1:
            if (obj->unk22 & 3) {
                obj->unk6 = 2;
                func_80118998(obj);
            }
            break;
        case 2:
            if (obj->unk22 & 3) {
                obj->unk6 = 2;
                func_80118D54(obj);
            }
            break;
        default:
            return;
        }
        obj->unk5++;
        break;
    case 3:
        func_80018828((PoolObj *)obj);
        break;
    }
}

/* Shift each quad's texture coordinates every ten updates, stopping after the first U shift. */
void func_8011877C(Obj *obj) {
    u8 *data;
    s16 *uv;
    s16 count;
    /* Preserve the low byte separately while testing the packed coordinate. */
    register s16 low asm("a3");

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk20 = 10;
        obj->unk22 = 0;
        break;
    case 1:
        if (--obj->unk20 == 0) {
            obj->unk20 = 10;
            obj->unk22++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            data += 4;
            count = *(u16 *)data;
            uv = (s16 *)(data + 4);
            do {
                low = uv[7] & 255;
                if ((uv[7] & 255) == 208 || (uv[7] & 255) == 255) {
                    s16 a, b, c, d;

                    a = uv[7] >> 8;
                    uv[7] = low;
                    b = uv[11] >> 8;
                    uv[11] &= 255;
                    c = uv[15] >> 8;
                    uv[15] &= 255;
                    d = uv[19] >> 8;
                    uv[19] &= 255;
                    if (obj->unk22 & 1) {
                        a += 96;
                        b += 96;
                        c += 96;
                        d += 96;
                    } else {
                        a -= 96;
                        b -= 96;
                        c -= 96;
                        d -= 96;
                    }
                    uv[7] |= (u32)a << 8;
                    uv[11] |= (u32)b << 8;
                    uv[15] |= (u32)c << 8;
                    uv[19] |= (u32)d << 8;
                } else {
                    s16 a, b, c, d;

                    a = low;
                    uv[7] &= 0xFF00;
                    b = uv[11] & 255;
                    uv[11] &= 0xFF00;
                    c = uv[15] & 255;
                    uv[15] &= 0xFF00;
                    d = uv[19] & 255;
                    uv[19] &= 0xFF00;
                    if (obj->unk22 & 1) {
                        a += 48;
                        b += 48;
                        c += 48;
                        d += 48;
                    } else {
                        a -= 48;
                        b -= 48;
                        c -= 48;
                        d -= 48;
                    }
                    uv[7] |= a;
                    uv[11] |= b;
                    uv[15] |= c;
                    uv[19] |= d;
                    break;
                }
                uv += 20;
            } while (--count);
        }
        break;
    }
}

/* Advance the quad-only list without the temporary registers used by mixed lists. */
static inline void x04CycleU(Obj *obj, s16 *uv) {
    s16 a, b, c, d;

    a = uv[0] & 255;
    uv[0] &= 0xFF00;
    b = uv[4] & 255;
    uv[4] &= 0xFF00;
    c = uv[8] & 255;
    uv[8] &= 0xFF00;
    d = uv[12] & 255;
    uv[12] &= 0xFF00;
    if (obj->unk22 & 3) {
        a -= 48;
        b -= 48;
        c -= 48;
        d -= 48;
    } else {
        a += 144;
        b += 144;
        c += 144;
        d += 144;
    }
    uv[0] |= a;
    uv[4] |= b;
    uv[8] |= c;
    uv[12] |= d;
}

/* Restore the polygon's horizontal texture coordinates. */
static inline void x04RestoreU(Obj *obj, s16 *uv, s32 quad) {
    s16 a, b, c, d;

    a = uv[0] & 255;
    uv[0] &= 0xFF00;
    b = uv[4] & 255;
    uv[4] &= 0xFF00;
    c = uv[8] & 255;
    uv[8] &= 0xFF00;
    if (quad) {
        d = uv[12] & 255;
        uv[12] &= 0xFF00;
    }
    a += (obj->unk22 & 3) * 48;
    b += (obj->unk22 & 3) * 48;
    c += (obj->unk22 & 3) * 48;
    if (quad) {
        d += (obj->unk22 & 3) * 48;
    }
    uv[0] |= a;
    uv[4] |= b;
    uv[8] |= c;
    if (quad) {
        uv[12] |= d;
    }
}

/* Update two groups of textured quads, undoing the first group's offset in state 2. */
void func_80118998(Obj *obj) {
    u8 *data;
    s16 count;

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk20 = 10;
        obj->unk22 = 0;
        break;
    case 1:
        if (--obj->unk20 == 0) {
            obj->unk20 = 10;
            obj->unk22++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            data += 4;
            count = *(u16 *)data;
            data += 4;
            do {
                x04CycleU(obj, (s16 *)(data + 14));
                data += 40;
            } while (--count);
            data += 4;
            count = *(u16 *)data;
            data += 4;
            do {
                x04CycleU(obj, (s16 *)(data + 26));
                data += 52;
            } while (--count);
        }
        break;
    case 2:
        data = *(u8 **)((u8 *)obj + 0xA0);
        data += 4;
        count = *(u16 *)data;
        data += 4;
        do {
            x04RestoreU(obj, (s16 *)(data + 14), 1);
            data += 40;
        } while (--count);
        data += 4;
        count = *(u16 *)data;
        data += 4;
        do {
            x04CycleU(obj, (s16 *)(data + 26));
            data += 52;
        } while (--count);
        break;
    }
}

/* Advance the polygon's horizontal texture coordinates. */
static inline void x04CyclePolygonU(Obj *obj, s16 *uv, s32 quad) {
    s16 a, b, c, d;
    /* Keep the two inner coordinates separate from the packed loads. */
    register s16 u1 asm("t0");
    register s16 u2 asm("t1");

    a = uv[0] & 255;
    uv[0] &= 0xFF00;
    b = uv[4] & 255;
    uv[4] &= 0xFF00;
    c = uv[8] & 255;
    uv[8] &= 0xFF00;
    if (quad) {
        d = uv[12] & 255;
        uv[12] &= 0xFF00;
    }
    if (obj->unk22 & 3) {
        a -= 48;
        b -= 48;
        c -= 48;
        if (quad) {
            d -= 48;
        }
    } else {
        a += 144;
        b += 144;
        c += 144;
        if (quad) {
            d += 144;
        }
    }
    u1 = b;
    u2 = c;
    uv[0] |= a;
    uv[4] |= u1;
    uv[8] |= u2;
    if (quad) {
        uv[12] |= d;
    }
}

/* Scroll the four polygon groups every five updates, then restore their U coordinates. */
void func_80118D54(Obj *obj) {
    u8 *data;
    s16 count;

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk20 = 5;
        obj->unk22 = 0;
        break;
    case 1:
        if (--obj->unk20 == 0) {
            obj->unk20 = 5;
            obj->unk22++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    x04CyclePolygonU(obj, (s16 *)(data + 14), 0);
                    data += 32;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    x04CyclePolygonU(obj, (s16 *)(data + 14), 1);
                    data += 40;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    x04CyclePolygonU(obj, (s16 *)(data + 22), 0);
                    data += 40;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    x04CyclePolygonU(obj, (s16 *)(data + 26), 1);
                    data += 52;
                } while (--count);
            }
        }
        break;
    case 2:
        data = *(u8 **)((u8 *)obj + 0xA0);
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                x04RestoreU(obj, (s16 *)(data + 14), 0);
                data += 32;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                x04RestoreU(obj, (s16 *)(data + 14), 1);
                data += 40;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                x04RestoreU(obj, (s16 *)(data + 22), 0);
                data += 40;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                x04RestoreU(obj, (s16 *)(data + 26), 1);
                data += 52;
            } while (--count);
        }
        break;
    }
}

extern s16 D_8012FDDA[][9];
extern s16 *D_8012FF54[];

/* Animate the six digits and the trailing display element, then release the slot. */
void func_80119404(ScoreDisplay *o) {
    s32 i;
    ScoreDigit *digit;
    s16 *motion;

    switch (o->obj.unk4) {
    case 0:
        if (--o->obj.unk20 == 0) {
            o->obj.unk4++;
        }
        break;
    case 1:
        if (!func_80022E44(o)) {
            o->obj.unk4++;
        }
        for (i = 0; i < 6; i++) {
            s32 offset = o->display.slot * sizeof(Unk3348);
            ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
            digit = (ScoreDigit *)(offset + (u32)column);
            switch (digit->active) {
            case 0:
            case 6:
                break;
            case 2:
            case 3:
                if (digit->speedY <= 0) {
                    digit->accelY = 0;
                }
                if (digit->endSpeedY <= 0) {
                    digit->endAccelY = 0;
                }
                /* fall through */
            case 1:
            case 4:
            case 5:
                digit->y -= digit->speedY;
                digit->endY -= digit->endSpeedY;
                digit->speedY += digit->accelY;
                digit->endSpeedY += digit->endAccelY;
                if (--digit->delay <= 0) {
                    motion = D_8012FDDA[digit->active];
                    digit->delay = *motion++;
                    digit->speedY = *motion++;
                    digit->accelY = *motion++;
                    digit->endSpeedY = *motion++;
                    digit->endAccelY = *motion;
                    digit->active++;
                }
                break;
            }
        }
        digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
        switch (digit->active) {
        case 0:
            break;
        case 1:
            if (--digit->delay <= 0) {
                o->display.motion = D_8012FF54[o->obj.unk3];
                digit->delay = 18;
                digit->active++;
            }
            break;
        case 2:
            motion = o->display.motion;
            digit->x += motion[0];
            digit->y += motion[1];
            digit->endX -= motion[0];
            digit->endY -= motion[1];
            o->display.motion = motion + 2;
            if (--digit->delay <= 0) {
                digit->delay = 30;
                digit->active++;
            }
            break;
        case 3:
            if (--digit->delay <= 0) {
                o->obj.unk4 = 2;
            }
            break;
        }
        break;
    case 2:
        D_800A3348[o->display.slot].unk0 = -1;
        o->obj.unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void func_80119798(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    func_80029548(value);
    for (i = 7; i >= 0; i--) {
        if (D_800A3348[i].unk0 == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = func_800183E4();
    if (!o) {
        return;
    }
    o->obj.unk2 = 0;
    o->obj.unk0 = 1;
    o->obj.unkA = 4;
    o->obj.unk3C = D_1F8002D8;
    o->obj.unk1E = 21;
    o->obj.unkF = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.unk2C = 0;
    *(volatile u16 *)&o->obj.unk20 = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.unk3 = 0;
    } else if (value < 10000) {
        o->obj.unk3 = 1;
    } else if (value < 20000) {
        o->obj.unk3 = 2;
    } else if (value < 50000) {
        o->obj.unk3 = 3;
    } else {
        o->obj.unk3 = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.unk3);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(Unk3348);
        ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
    D_800A37D0[0] = D_80012260;
    D_800AFF10 = D_800123F8;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}
