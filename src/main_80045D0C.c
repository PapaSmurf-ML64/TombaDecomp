#include "common.h"
#include "gte_macros.h"
#include "agentM4_list.h"

extern s32 D_1F80008C;
void SetShadeTex(void *, s32);

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} ScreenQuad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    u8 x, y;
} ScreenPart;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} WinPolyFT4;

s32 func_80051C98(u8 *, u8 *);
void func_80046428(void *);
void func_800E9484(void *);
void func_800EAA5C(void *);
void func_800EA094(void *);
extern s16 D_800B0778;
void func_8004E468(u8 *);
extern s16 D_1F800256, D_1F800248;
extern void **D_1F800228, **D_1F80026C, **D_1F800224, **D_1F800230, **D_1F800274;
extern s16 D_1F80024C, D_1F800258, D_1F800242;
extern s16 D_1F800246;
extern void **D_1F80021C;
void func_801262AC(void *, void *);
typedef struct {
    u8 unk0[3];
    u8 count;
    u8 *models[1];
} ModelList;
void SetTransMatrix(void *);
void func_80026694(void *, void *, void *, s32);
void func_8011F5C4(void *, void *);
void func_80026E48(void *, void *, void *, void *, s32);
typedef struct {
    s16 x, y;
} Pos16;
void func_8004E590(void *, s32, s32);
void func_8004E714(void *, s32, s32);
void func_8004E900(void *, s32, s32, s32);
void func_8004ED80(void *, s32, s32);
void func_8004EB10(void *, s32, s32, s32, s32);
extern s16 D_8007EC68[];
extern u8 D_800B07C8[];
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} SprtPrim; /* PsyQ SPRT */
typedef struct {
    s16 unk0;
    s16 off;
} SprFrameRef;
typedef struct {
    s32 x, y, z;
} Vec3W;
void func_80027600(void *, void *);
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} TilePrim;
typedef struct {
    s32 pad[2];
    s16 r[4];
    s16 m;
} LocalC258;
void func_8004EFA8(s32);

extern s32 D_1F8002B4;

/* Adjust the render mode and scale for eligible stages and camera axes. */
s32 func_80045D0C(Obj *obj) {
    s16 delta;

    switch (D_8009BCC8) {
    case 0:
        if (D_8009BCCA == 3) {
            return obj->unkA;
        }
        break;
    case 2:
        if (D_8009BCCA != 0 && D_8009BCCA != 3) {
            return obj->unkA;
        }
        break;
    case 6:
        if (D_8009BCCA == 1 || D_8009BCCA == 2) {
            return obj->unkA;
        }
        break;
    case 5:
    case 8:
        if (D_8009BCCA == 1 || D_8009BCCA == 3) {
            return obj->unkA;
        }
        break;
    case 9:
        if (D_8009BCCA != 0 && D_8009BCCA != 6) {
            return obj->unkA;
        }
        break;
    case 10:
        if (D_8009BCCA == 8) {
            return obj->unkA;
        }
        break;
    case 11:
    case 16:
    case 17:
        return obj->unkA;
    case 13:
    case 19:
        if (D_8009BCCA == 1) {
            return obj->unkA;
        }
        break;
    case 18:
        if (D_8009BCCA == 2) {
            return obj->unkA;
        }
        break;
    }
    if (obj->unkA < 4) {
        switch (D_1F8001C8 & 1) {
        case 0:
            delta = D_1F8000F6 - obj->z.h.i;
            break;
        case 1:
            delta = obj->x.h.i - D_1F8000EE;
            break;
        }
        if (delta && !(obj->unkA & 1)) {
            if (D_8009BCC8 == 4) {
                D_1F8002B4 = 0x1000 + delta * 5;
            } else {
                D_1F8002B4 = 0x1000 + delta * 7;
            }
            return obj->unkA | 1;
        }
    }
    return obj->unkA;
}

void func_8011C234(Obj *);
void func_8011C500(Obj *);
void func_8011C824(Obj *);
void func_8011CF38(Obj *);
void func_8004D1A0(u8 *);
void func_8004D2A8(u8 *);
void func_8004D448(u8 *);
void func_8004D5F0(u8 *);
void func_8004D7E0(u8 *);
void func_8004D91C(u8 *);
void func_8004DA28(u8 *);
void func_800487A4(Obj *);
void func_80048BF0(Obj *);
void func_80049134(Obj *);
void func_80049994(Obj *);
void func_8004AA70(Obj *);
void func_800E9EB8(Obj *);
void func_800EB490(Obj *);
void func_800EAAC8(Obj *);
void func_80123314(Obj *);
void func_8011DF10(Obj *);
void func_8011E584(Obj *);
void func_8011AB74(Obj *);
void func_8011B350(Obj *);
void func_8004A6A0(Obj *);

/* Filter hidden objects and select the renderer for their draw mode. */
void func_80045EFC(void *p) {
    Obj *obj = p;

    if (!obj->unk1) {
        return;
    }
    if ((obj->unkA & 0x10) && !PTR(obj, 0xA0)) {
        return;
    }
    if (*(s32 *)&D_8009BCC8 == 9 && D_8009BCA0.unk2C != 32 &&
        D_8009BCA2 == 1 && obj->z.h.i < 2925 && (obj->unk1C & 0x7F) != 8) {
        return;
    }
    if (D_8009BCC8 == 10 && (!D_8009BCCA || D_8009BCCA == 4) &&
        D_8009BCA0.unk2C && (u16)(obj->z.h.i + 9) < 19 && (obj->unk1C & 0x7F) != 8) {
        return;
    }
    if (*(s32 *)&D_8009BCC8 == 6) {
        switch (obj->unkA) {
        case 0:
            func_8011C234(obj);
            break;
        case 1:
            func_8011C500(obj);
            break;
        case 2:
            func_8011C824(obj);
            break;
        case 3:
            func_8011CF38(obj);
            break;
        case 16:
            func_8004D1A0((u8 *)obj);
            break;
        case 17:
            func_8004D2A8((u8 *)obj);
            break;
        case 18:
            func_8004D448((u8 *)obj);
            break;
        case 19:
            func_8004D5F0((u8 *)obj);
            break;
        case 20:
            func_8004D7E0((u8 *)obj);
            break;
        case 21:
            func_8004D91C((u8 *)obj);
            break;
        case 22:
            func_8004DA28((u8 *)obj);
            break;
        }
    } else {
        switch (func_80045D0C(obj)) {
        case 0:
            func_800487A4(obj);
            break;
        case 1:
            func_80048BF0(obj);
            break;
        case 2:
            func_80049134(obj);
            break;
        case 3:
            func_80049994(obj);
            break;
        case 4:
            func_8004AA70(obj);
            break;
        case 5:
            switch (D_800A539A) {
            case 1:
                func_800E9EB8(obj);
                break;
            case 2:
                func_800EB490(obj);
                break;
            case 3:
                func_800EAAC8(obj);
                break;
            }
            break;
        case 6:
            func_80123314(obj);
            break;
        case 7:
            func_8011DF10(obj);
            break;
        case 8:
            func_8011E584(obj);
            break;
        case 9:
            func_8011AB74(obj);
            break;
        case 10:
            func_8011B350(obj);
            break;
        case 13:
            func_8004A6A0(obj);
            break;
        case 16:
            func_8004D1A0((u8 *)obj);
            break;
        case 17:
            func_8004D2A8((u8 *)obj);
            break;
        case 18:
            func_8004D448((u8 *)obj);
            break;
        case 19:
            func_8004D5F0((u8 *)obj);
            break;
        case 20:
            func_8004D7E0((u8 *)obj);
            break;
        case 21:
            func_8004D91C((u8 *)obj);
            break;
        case 22:
            func_8004DA28((u8 *)obj);
            break;
        }
    }
}

void SetLightMatrix(void *);
void func_8004637C(void);
void func_80046CDC(void);
void func_8004AD8C(void);
void func_8004AFAC(void);
void func_8004D0C0(void);
void func_8004CFE0(void);
void func_8004DB3C(void);
void func_8004DC34(void);
void func_8004DD14(void);
void func_8004F5A4(void);
void func_8011AF78(void);
void func_8004E3EC(void);

/* Run the frame's drawing passes and select the fade and stage effects. */
void func_80046264(void) {
    SetLightMatrix(&D_1F800118);
    func_8004637C();
    func_80046CDC();
    func_8004AD8C();
    func_8004AFAC();
    func_8004D0C0();
    func_8004CFE0();
    func_8004DB3C();
    func_8004DC34();
    func_8004DD14();
    if (D_1F8001C6 == 1) {
        func_8004F5A4();
    }
    switch (D_8009BCA0.unk3D) {
    case 1:
    case 4:
        func_8004FB54(255);
        break;
    case 2:
        func_8004FB54(255 - D_8009BCDE);
        break;
    case 3:
    case 16:
        func_8004FB54(D_8009BCDE);
        break;
    }
    if (*(s32 *)&D_8009BCC8 == 6) {
        func_8011AF78();
    } else {
        func_8004E3EC();
    }
}

/* Per-frame update of the D_800A5398 controller object, dispatching on its state byte (+2) when active (+1). */
void func_8004637C(void) {
    u8 *p = (u8 *)&D_800A5398;
    if (D_800A5399 != 0) {
        switch (D_800A539A) {
        case 0:
            func_80046428(p);
            break;
        case 1:
            func_800E9484(p);
            break;
        case 2:
            func_800EAA5C(p);
            break;
        case 3:
            func_800EA094(p);
            break;
        }
    }
}

void func_8003B0D4(void *);

#define ROT_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Project player origin with GTE, refresh VRAM tiles if frame changed, and draw rotated quads. */
void func_80046428(void *obj_arg) {
    /* Keep obj in s2 so part pointer takes s1 and stack slots match retail. */
    register Obj *obj asm("s2") = obj_arg;
    s32 clipped;
    s32 screen;
    s16 frame_idx;
    s16 *frame;
    u16 x, y;
    s16 count;
    u16 back, angle;
    ScreenPart *part;
    WinPolyFT4 *q;
    s32 failed;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    frame = (s16 *)obj->unk3C;
    frame_idx = *(s16 *)obj->unk24;
    frame += frame_idx * 2;
    screen = D_1F800070;
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    count = frame[0];
    x = screen;
    y = (u32)screen >> 16;
    if (*(u16 *)(D_8009B698 + D_1F8001F4 * 2 + 0x28) != frame_idx) {
        if (D_8009BCC8 == 6) {
            switch (D_8009BCCA) {
            case 0:
            case 1:
                break;
            default:
                func_8003B0D4(obj);
                break;
            }
        }
        func_8003B0D4(obj);
    }
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    *(s16 *)(D_8009B698 + 0x18) = x;
    *(s16 *)(D_8009B698 + 0x1A) = y;
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 facing;

        q = (WinPolyFT4 *)D_1F800164;
        q->code = 0x2D;
        SetSemiTrans(q, 0);
        q->tpage = obj->unk1E;
        if (count & 2) {
            q->clut = obj->unk8;
        } else {
            q->clut = obj->unkC4;
        }
        q->u0 = ((u8 *)part)[0] + ((u8)D_1F8001F4 << 6) + 4;
        q->v0 = ((u8 *)part)[1] + 4;
        q->u1 = q->u0 + part->width;
        q->v1 = q->v0;
        q->u2 = q->u0;
        q->v2 = q->v0 + part->height;
        q->u3 = q->u0 + part->width;
        q->v3 = q->v0 + part->height;
        if (obj->unk9D) {
            facing = (s8)D_8009B698[7];
        } else {
            facing = obj->unk2E;
        }
        if (facing & 1) {
            dx = -(dx + part->width);
            q->x1 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, D_8007DB88, (dx + part->width), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, D_8007D988, (dx + part->width), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, -dx, (dy + part->height), back, 64);
            q->y3 = ROT_PROJECT(y, D_8007D988, -dx, (dy + part->height), back, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, (dx + part->width), (dy + part->height), angle, 192);
            q->y2 = ROT_PROJECT(y, D_8007D988, (dx + part->width), (dy + part->height), angle, 192);
        } else {
            q->x0 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, D_8007DB88, (dx + part->width), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, D_8007D988, (dx + part->width), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, -dx, (dy + part->height), back, 64);
            q->y2 = ROT_PROJECT(y, D_8007D988, -dx, (dy + part->height), back, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, (dx + part->width), (dy + part->height), angle, 192);
            q->y3 = ROT_PROJECT(y, D_8007D988, (dx + part->width), (dy + part->height), angle, 192);
        }
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            if (obj) {
                z = D_1F800074;
            } else {
                z = D_1F800074;
            }
            offset = (obj->unkF + z) * 4;
            start = (u32)(D_1F8001E0 + 16);
            flag = 0x09000000;
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            D_1F800164 += sizeof(*q);
        }
        part++;
    } while (--count);
}

void func_80046EC0(Obj *);

/* Save and drain the active queue or draw the saved entries again. */
void func_80046CDC(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (D_1F8001C6) {
        count = D_1F80024E;
        queue = D_1F80025C;
        while (count) {
            obj = *queue++;
            count--;
            switch (obj->unkA) {
            case 0:
                func_80046EC0(obj);
                break;
            case 2:
                func_80049134(obj);
                break;
            case 13:
                func_8004A6A0(obj);
                break;
            case 17:
                func_8004D2A8((u8 *)obj);
                break;
            }
        }
    } else {
        D_1F80024E = D_1F800244;
        D_1F80025C = D_1F800218;
        while (D_1F800244) {
            obj = *D_1F800218++;
            D_1F800244--;
            if (obj->unk1) {
                switch (obj->unkA) {
                case 0:
                    func_80046EC0(obj);
                    break;
                case 2:
                    func_80049134(obj);
                    break;
                case 13:
                    func_8004A6A0(obj);
                    break;
                case 17:
                    func_8004D2A8((u8 *)obj);
                    break;
                }
            }
        }
    }
}

typedef struct {
    s16 x, y;
    u16 tpage0;
    u16 clut0;
    u16 tpage1;
    u16 clut1;
    s8 mode;
    u8 anim;
    u8 padE[2];
    s16 points[2][8];
    s16 length[2];
    Pos16 origin[2];
    s16 angle[2];
} TrailQuads;

extern u8 D_800A5435;
extern s16 D_800A5448;
extern s16 D_8007EB7C;
extern s16 D_8007EB80;
extern s16 D_8007EB82;
void func_8004FE24();

/* Project equipped weapon/chain origin with GTE, draw trail/chain quads if active, and draw weapon quad. */
void func_80046EC0(Obj *obj) {
    SVec2 p0;
    SVec2 p1;
    s8 tbl[36] = {
        0, 0, 6, 22, 84, 24,
        0, 0, 31, 24, 96, 24,
        0, 0, 64, 29, 111, 23,
        0, 0, 8, 22, 88, 24,
        0, 0, 36, 26, 104, 26,
        0, 0, 60, 26, 112, 22,
    };
    s32 clipped;
    s16 idx;
    s16 sx, sy;
    s16 angle;
    s16 back;
    /* Keep q in s3 to match retail callee-saved allocation across trail/chain calls. */
    register WinPolyFT4 *q asm("s3");

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    idx = 0;
    {
        register s32 screen asm("v0") = D_1F800070;
        TrailQuads *trail = (TrailQuads *)D_8009B6A0;
        sx = screen;
        sy = (u32)screen >> 16;
        trail->x = sx;
        trail->y = sy;
    }
    angle = obj->unk8C & 0xFF;
    back = (obj->unk8C + 0x80) & 0xFF;
    {
        /* Keep sel in a0 and tmp/shift in v0 to match retail switch-input allocation. */
        register s16 sel asm("a0");
        s32 sw;

        if (D_800A5435) {
            register u8 tmp asm("v0") = D_8009B698[7];
            sel = (s8)tmp;
        } else {
            sel = D_800A53C6;
        }
        {
            register s32 sh asm("v0") = (s32)sel << 16;
            sw = sh >> 16;
        }
        switch (sw) {
    case 0:
    case 1:
    case 2:
    case 3:
        switch (*(u16 *)D_800A53BC) {
        case 0x8B:
        case 0x8C:
        case 0x8D:
            idx += 0;
            break;
        case 0x94:
            idx += 2;
            break;
        case 0x97:
            idx += 4;
            break;
        case 0x9A:
        case 0x9B:
        case 0x9C:
            idx += 18;
            break;
        case 0xA3:
            idx += 20;
            break;
        case 0xA6:
            idx += 22;
            break;
        }
        break;
    case 4:
    case 5:
        switch (*(u16 *)D_800A53BC) {
        case 0x8E:
        case 0x8F:
        case 0x90:
            idx += 6;
            break;
        case 0x95:
            idx += 8;
            break;
        case 0x98:
            idx += 10;
            break;
        case 0x9D:
        case 0x9E:
        case 0x9F:
            idx += 24;
            break;
        case 0xA4:
            idx += 26;
            break;
        case 0xA7:
            idx += 28;
            break;
        }
        break;
    case 6:
    case 7:
        switch (*(u16 *)D_800A53BC) {
        case 0x91:
        case 0x92:
        case 0x93:
            idx += 12;
            break;
        case 0x96:
            idx += 14;
            break;
        case 0x99:
            idx += 16;
            break;
        case 0xA0:
        case 0xA1:
        case 0xA2:
            idx += 30;
            break;
        case 0xA5:
            idx += 32;
            break;
        case 0xA8:
            idx += 34;
            break;
        }
        break;
        }
    }
    if (((TrailQuads *)D_8009B6A0)->mode != 0) {
        if (((TrailQuads *)D_8009B6A0)->length[0] > 0) {
            TrailQuads *trail;
            s32 failed;

            q = (WinPolyFT4 *)D_1F800164;
            trail = (TrailQuads *)D_8009B6A0;
            func_8004FE24(obj, trail->x, trail->y);
            q->code = 0x2C;
            SetSemiTrans(q, 1);
            trail = (TrailQuads *)D_8009B6A0;
            q->tpage = trail->tpage1;
            q->clut = trail->clut1;
            q->u0 = 0xC0;
            q->v0 = 0;
            q->u1 = 0xCF;
            q->v1 = 0;
            q->u2 = 0xC0;
            q->v2 = 0xF;
            q->u3 = 0xCF;
            q->v3 = 0xF;
            trail = (TrailQuads *)D_8009B6A0;
            q->x0 = trail->points[0][0];
            q->x1 = trail->points[0][2];
            q->x2 = trail->points[0][4];
            q->x3 = trail->points[0][6];
            q->y0 = trail->points[0][1];
            q->y1 = trail->points[0][3];
            q->y2 = trail->points[0][5];
            q->y3 = trail->points[0][7];
            q->r = 0x40;
            q->g = 0x40;
            q->b = 0x40;
            {
                u8 *ot = D_1F8001E0;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                } else {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        if (((TrailQuads *)D_8009B6A0)->length[1] > 0) {
            TrailQuads *trail;
            s32 failed;

            q = (WinPolyFT4 *)D_1F800164;
            trail = (TrailQuads *)D_8009B6A0;
            func_8004FE24(obj, trail->x, trail->y);
            q->code = 0x2C;
            SetSemiTrans(q, 1);
            trail = (TrailQuads *)D_8009B6A0;
            q->tpage = trail->tpage1;
            q->clut = trail->clut1;
            q->u0 = 0xC0;
            q->v0 = 0;
            q->u1 = 0xCF;
            q->v1 = 0;
            q->u2 = 0xC0;
            q->v2 = 0xF;
            q->u3 = 0xCF;
            q->v3 = 0xF;
            trail = (TrailQuads *)D_8009B6A0;
            q->x0 = trail->points[1][0];
            q->x1 = trail->points[1][2];
            q->x2 = trail->points[1][4];
            q->x3 = trail->points[1][6];
            q->y0 = trail->points[1][1];
            q->y1 = trail->points[1][3];
            q->y2 = trail->points[1][5];
            q->y3 = trail->points[1][7];
            q->r = 0x40;
            q->g = 0x40;
            q->b = 0x40;
            {
                u8 *ot = D_1F8001E0;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                } else {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        {
            s16 dx, dy;
            s32 dir;
            s32 a1, a2;
            s32 failed;

            q = (WinPolyFT4 *)D_1F800164;
            q->code = 0x2D;
            SetSemiTrans(q, 0);
            q->tpage = ((TrailQuads *)D_8009B6A0)->tpage0;
            q->clut = ((TrailQuads *)D_8009B6A0)->clut1;
            q->u0 = (((TrailQuads *)D_8009B6A0)->anim << 5) + 0x80;
            q->v0 = 0x10;
            q->u1 = (((TrailQuads *)D_8009B6A0)->anim << 5) + 0x9F;
            q->v1 = 0x10;
            q->u2 = (((TrailQuads *)D_8009B6A0)->anim << 5) + 0x80;
            q->v2 = 0x1F;
            q->u3 = (((TrailQuads *)D_8009B6A0)->anim << 5) + 0x9F;
            q->v3 = 0x1F;
            p0.x = ((TrailQuads *)D_8009B6A0)->x;
            p0.y = ((TrailQuads *)D_8009B6A0)->y;
            if (D_800A5460 && *(u16 *)D_800A53BC >= 0xA9) {
                dx = func_800229CC((D_800A5424 + 0x40) & 0xFF, 0x18);
                dy = func_8002299C((D_800A5424 + 0x40) & 0xFF, 0x18);
            } else {
                s16 ta = tbl[idx];
                s16 tr = tbl[idx + 1];
                /* Keep ang in s0 across all 3 arms so jump2 cross-jumps at & 0xFF. */
                register s32 ang asm("s0");

                if (obj->unk2E & 1) {
                    if (D_800A5448 <= 0) {
                        ang = (s16)((D_800A5424 + 0x180) - ta) & 0xFF;
                        dx = func_800229CC(ang, tr);
                        dy = func_8002299C(ang, tr);
                    } else {
                        ang = (s16)((D_800A5424 + 0x180) - ta) & 0xFF;
                        dx = func_800229CC(ang, tr);
                        dy = func_8002299C(ang, tr);
                    }
                } else {
                    ang = (s16)(ta + D_800A5424) & 0xFF;
                    dx = func_800229CC(ang, tr);
                    dy = func_8002299C(ang, tr);
                }
            }
            p1.x = *(s16 *)(D_8009B698 + 0x18) + dx;
            p1.y = *(s16 *)(D_8009B698 + 0x1A) + dy;
            dir = func_8002331C(p1, p0);
            a1 = (dir + 0x140) & 0xFF;
            q->x0 = p1.x + func_8002296C(a1, 8);
            q->y0 = p1.y + func_8002293C(a1, 8);
            a2 = (dir + 0xC0) & 0xFF;
            q->x2 = p1.x + func_8002296C(a2, 8);
            q->y2 = p1.y + func_8002293C(a2, 8);
            q->x1 = p0.x + func_8002296C(a1, 8);
            q->y1 = p0.y + func_8002293C(a1, 8);
            q->x3 = p0.x + func_8002296C(a2, 8);
            q->y3 = p0.y + func_8002293C(a2, 8);
            {
                u8 *ot = D_1F8001E0;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 3) << 2;
                } else {
                    offset = D_1F800074 << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 3) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
    }
    q = (WinPolyFT4 *)D_1F800164;
    q->code = 0x2D;
    SetSemiTrans(q, obj->unkD >> 7);
    {
        /* Pin u0/u1/u/u_val to v0/v1/a0/v0 to match retail mult/mflo register allocation. */
        register s32 u0 asm("v0") = D_1F8001F8 & 3;
        register s32 u1 asm("v1") = D_8007EB7C;
        register s32 u asm("a0") = u0 * u1;
        TrailQuads *trail;
        u16 clut;

        trail = (TrailQuads *)D_8009B6A0;
        q->tpage = trail->tpage0;
        clut = trail->clut0;
        {
            register s32 u_val asm("v0") = u - 0x80;
            q->u0 = u_val;
        }
        q->v0 = 0;
        q->u1 = q->u0 + D_8007EB7C - 1;
        q->v1 = q->v0;
        q->u2 = q->u0;
        q->v2 = q->v0 + (&D_8007EB7C)[1] - 1;
        q->clut = clut;
        q->u3 = q->u1;
        q->v3 = q->v2;
    }
    if (((struct { u8 f; } *)&D_800A5460)->f && *(u16 *)D_800A53BC >= 0xA9) {
        s32 base = D_800A5424;

        angle = ((obj->unk2E & 1) ? base + 0xC0 : base + 0x40) & 0xFF;
        back = (angle + 0x80) & 0xFF;
    }
    if (obj->unk2E & 1) {
        s16 dx = -(D_8007EB80 + D_8007EB7C);
        s16 dy = D_8007EB82;
        s32 x1, y1;

        q->x1 = ROT_PROJECT(sx, D_8007DB88, -dx, -dy, back, 192);
        q->y1 = ROT_PROJECT(sy, D_8007D988, -dx, -dy, back, 192);
        x1 = dx + D_8007EB7C;
        q->x0 = ROT_PROJECT(sx, D_8007DB88, x1, -dy, angle, 64);
        q->y0 = ROT_PROJECT(sy, D_8007D988, x1, -dy, angle, 64);
        {
            /* Match retail mflo/table-load register allocation after u1 v1 binding. */
            register s32 b0 asm("v0") = D_8007DB88[back];
            register s32 p0 asm("a0") = (-dx) * b0;
            register s32 h asm("v1") = (&D_8007EB7C)[1];
            register s32 t asm("v0") = D_8007DB88[(back + 64) & 255];
            y1 = dy + h;
            {
                register s32 p1 asm("v1") = y1 * t;
                register s32 s0 asm("v0") = p0 >> 12;
                q->x3 = sx + s0 + (p1 >> 12);
            }
        }
        q->y3 = ROT_PROJECT(sy, D_8007D988, -dx, y1, back, 64);
        q->x2 = ROT_PROJECT(sx, D_8007DB88, x1, y1, angle, 192);
        D_8007EB80 = dx;
        q->y2 = ROT_PROJECT(sy, D_8007D988, x1, y1, angle, 192);
    } else {
        s16 dx = D_8007EB80;
        s16 dy = D_8007EB82;
        s32 x1, y1;

        q->x0 = ROT_PROJECT(sx, D_8007DB88, -dx, -dy, back, 192);
        q->y0 = ROT_PROJECT(sy, D_8007D988, -dx, -dy, back, 192);
        x1 = dx + D_8007EB7C;
        q->x1 = ROT_PROJECT(sx, D_8007DB88, x1, -dy, angle, 64);
        q->y1 = ROT_PROJECT(sy, D_8007D988, x1, -dy, angle, 64);
        {
            /* Match retail mflo/table-load register allocation after u1 v1 binding. */
            register s32 b0 asm("v0") = D_8007DB88[back];
            register s32 p0 asm("a0") = (-dx) * b0;
            register s32 h asm("v1") = (&D_8007EB7C)[1];
            register s32 t asm("v0") = D_8007DB88[(back + 64) & 255];
            y1 = dy + h;
            {
                register s32 p1 asm("v1") = y1 * t;
                register s32 s0 asm("v0") = p0 >> 12;
                q->x2 = sx + s0 + (p1 >> 12);
            }
        }
        q->y2 = ROT_PROJECT(sy, D_8007D988, -dx, y1, back, 64);
        q->x3 = ROT_PROJECT(sx, D_8007DB88, x1, y1, angle, 192);
        q->y3 = ROT_PROJECT(sy, D_8007D988, x1, y1, angle, 192);
    }
    {
        u32 flag = 0x09000000;
        u8 z_off = ((u8 *)obj)[0xF];
        s32 z_base = D_1F800074;
        u8 *ot = D_1F8001E0;
        s32 offset;
        register u32 start asm("v0");
        u32 *entry;
        u32 previous;
        s32 failed;

        if (q) {
            offset = (z_base << 2) + ((s16)((s8)z_off - 4) << 2);
        } else {
            offset = (z_base << 2) + ((s16)((s8)z_off - 4) << 2);
        }
        start = (u32)(ot + 16);
        if (offset < 0) {
            offset = 0;
        }
        entry = (u32 *)(offset + start);
        if ((u32)((u8 *)entry - ot) >= 0xCA0) {
            failed = 1;
        } else {
            previous = *entry;
            *entry = (u32)q;
            q->tag = previous | flag;
            failed = 0;
        }
        if (!failed) {
            D_1F800164 += sizeof(*q);
        }
    }
}

/* Project object origin with GTE and draw rotated tinted quads for each animation part. */
void func_80047FC8(Obj *obj_arg) {
    /* Keep obj in s2 so part pointer takes s1 and stack slots match retail. */
    register Obj *obj asm("s2") = obj_arg;
    s32 clipped;
    s32 screen;
    u16 x, y;
    u16 back, angle;
    s16 *frame;
    s32 count;
    ScreenPart *part;
    ScreenQuad *q;
    s32 failed;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    screen = D_1F800070;
    frame = (s16 *)obj->unk3C;
    x = screen;
    y = (u32)screen >> 16;
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    frame += *(u16 *)obj->unk24 * 2;
    count = frame[0];
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 width, height;

        q = (ScreenQuad *)D_1F800164;
        width = part->width;
        height = part->height;
        if (!(obj->unk2E & 1)) {
            q->x0 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, D_8007DB88, (width + dx), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, D_8007D988, (width + dx), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, -dx, (height + dy), back, 64);
            q->y2 = ROT_PROJECT(y, D_8007D988, -dx, (height + dy), back, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, (width + dx), (height + dy), angle, 192);
            q->y3 = ROT_PROJECT(y, D_8007D988, (width + dx), (height + dy), angle, 192);
        } else {
            dx = -(dx + width);
            q->x1 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, D_8007DB88, (width + dx), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, D_8007D988, (width + dx), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, -dx, (height + dy), back, 64);
            q->y3 = ROT_PROJECT(y, D_8007D988, -dx, (height + dy), back, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, (width + dx), (height + dy), angle, 192);
            q->y2 = ROT_PROJECT(y, D_8007D988, (width + dx), (height + dy), angle, 192);
        }
        q->code = 0x2C;
        if (obj->unk3 == 0) {
            SetSemiTrans(q, 1);
        } else {
            SetSemiTrans(q, 0);
        }
        ((u16 *)&q->uv1)[1] = obj->unk1E;
        ((u16 *)&q->uv0)[1] = obj->unk8;
        if (obj->unk3 == 0) {
            if (obj->unkD & 0x40) {
                q->r = 0x20;
                q->g = 0x20;
                q->b = 0x20;
            } else {
                q->r = 0x40;
                q->g = 0x40;
                q->b = 0x40;
            }
        } else {
            q->r = 0x80;
            q->g = 0x80;
            q->b = 0x80;
        }
        ((u16 *)&q->uv0)[0] = ((u16 *)&part->uv0)[0] + 0x80;
        ((u16 *)&q->uv1)[0] = ((u16 *)&part->uv1)[0] + 0x80;
        *(volatile u16 *)&q->uv2 = part->uv2 + 0x80;
        /* Raw pointer store prevents D_1F800074 load from hoisting above uv3 store. */
        *(u16 *)((u8 *)q + 0x24) = part->uv3 + 0x80;
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            flag = 0x09000000;
            z = D_1F800074;
            offset = (obj->unkF + z) * 4;
            start = (u32)(D_1F8001E0 + 16);
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            D_1F800164 += sizeof(*q);
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw visible billboard quads mirrored by facing. */
void func_800487A4(Obj *obj) {
    s32 clipped;
    s16 *frame;
    ScreenPart *part;
    s32 count;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->unk24) {
        return;
    }
    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    frame = (s16 *)obj->unk3C + *(s16 *)obj->unk24 * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    count = frame[0];
    do {
        q = (ScreenQuad *)D_1F800164;
        if (obj->unk2E & 1) {
            s32 xy = D_1F800070;
            q->x0 = (s8)part->x + xy;
            q->y0 = (s8)part->y + (xy >> 16);
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x + width;
            }
        } else {
            s32 xy = D_1F800070;
            q->x0 = xy - (s8)part->x;
            q->y0 = (s8)part->y + (xy >> 16);
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x - width;
            }
        }
        do {
            u32 height = part->height;
            q->y2 = q->y0 + height;
        } while (0);
        do {
            q->x3 = q->x1;
            q->y3 = q->y2;
        } while (0);
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->unkD >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&q->uv0)[1] = obj->unk8;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->unkB) {
                    offset = obj->unkF * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = D_1F800074;
                    offset = (obj->unkF + z) * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw scaled billboard quads mirrored by facing. */
void func_80048BF0(Obj *obj) {
    s32 clipped;
    s16 *frame;
    ScreenPart *part;
    s32 count;
    s32 scale;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->unk24) {
        return;
    }
    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    frame = (s16 *)obj->unk3C + *(s16 *)obj->unk24 * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    count = frame[0];
    if (obj->unkA == 1) {
        switch (D_1F8001C8 & 1) {
        case 0:
            scale = (obj->unk64 * ((D_1F8000F6 - obj->z.h.i) * 7 + 0x1000)) >> 12;
            break;
        case 1:
            scale = (obj->unk64 * ((obj->x.h.i - D_1F8000EE) * 7 + 0x1000)) >> 12;
            break;
        }
    } else {
        scale = D_1F8002B4;
    }
    do {
        q = (ScreenQuad *)D_1F800164;
        if (obj->unk2E & 1) {
            s32 xy;
            s32 px = *(s8 *)&part->x * scale;
            xy = D_1F800070;
            q->x0 = xy + ((u32)(px - 0x1000) >> 12);
            q->y0 = (xy >> 16) + ((u32)(*(s8 *)&part->y * scale - 0x1000) >> 12);
            {
                u32 w = (u32)(part->width * scale + 0x1000) >> 12;
                /* Reload y0 into v1 and x0 into v0 around the multiply. */
                register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
                register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

                q->y1 = y0;
                q->x2 = x0;
                q->x1 = *(volatile u16 *)&q->x0 + w;
            }
        } else {
            s32 xy;
            s32 px = *(s8 *)&part->x * scale;
            xy = D_1F800070;
            q->x0 = xy - ((u32)(px - 0x1000) >> 12);
            q->y0 = (xy >> 16) + ((u32)(*(s8 *)&part->y * scale - 0x1000) >> 12);
            {
                u32 w = (u32)(part->width * scale + 0x1000) >> 12;
                /* Reload y0 into v1 and x0 into v0 around the multiply. */
                register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
                register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

                q->y1 = y0;
                q->x2 = x0;
                q->x1 = *(volatile u16 *)&q->x0 - w;
            }
        }
        {
            u32 h = (u32)(part->height * scale + 0x1000) >> 12;
            u16 y2 = (u16)q->y0 + h;
            /* Identical-arm branch collapses in jump2 after keeping the x1 load before the y2 store. */
            if (scale) {
                register u16 x1 asm("v0") = *(volatile u16 *)&q->x1;
                q->y2 = y2;
                q->x3 = x1;
                q->y3 = q->y2;
            } else {
                register u16 x1 asm("v0") = *(volatile u16 *)&q->x1;
                q->y2 = y2;
                q->x3 = x1;
                q->y3 = q->y2;
            }
        }
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->unkD >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&q->uv0)[1] = obj->unk8;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->unkB) {
                    offset = obj->unkF * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = D_1F800074;
                    offset = (obj->unkF + z) * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw rotated billboard quads mirrored by facing. */
void func_80049134(Obj *obj) {
    s32 clipped;
    s32 screen;
    u16 x, y;
    u16 back, angle;
    s16 *frame;
    ScreenPart *part;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->unk24) {
        return;
    }
    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    screen = D_1F800070;
    frame = (s16 *)obj->unk3C;
    x = screen;
    y = (u32)screen >> 16;
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    frame += *(u16 *)obj->unk24 * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    D_1F800078 = frame[0];
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 width, height;

        q = (ScreenQuad *)D_1F800164;
        width = part->width;
        height = part->height;
        if (obj->unk2E & 1) {
            q->x0 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, D_8007DB88, (width + dx), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, D_8007D988, (width + dx), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, -dx, (height + dy), back, 64);
            q->y2 = ROT_PROJECT(y, D_8007D988, -dx, (height + dy), back, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, (width + dx), (height + dy), angle, 192);
            q->y3 = ROT_PROJECT(y, D_8007D988, (width + dx), (height + dy), angle, 192);
        } else {
            dx = -(dx + width);
            q->x1 = ROT_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, D_8007DB88, (width + dx), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, D_8007D988, (width + dx), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, -dx, (height + dy), back, 64);
            q->y3 = ROT_PROJECT(y, D_8007D988, -dx, (height + dy), back, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, (width + dx), (height + dy), angle, 192);
            q->y2 = ROT_PROJECT(y, D_8007D988, (width + dx), (height + dy), angle, 192);
        }
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->unkD >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&q->uv0)[1] = obj->unk8;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->unkB) {
                    offset = obj->unkF * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = D_1F800074;
                    offset = (obj->unkF + z) * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        part++;
    } while (--D_1F800078);
}

/* Project object origin with GTE and draw rotated scaled billboard quads mirrored by facing. */
void func_80049994(Obj *obj) {
    s32 clipped;
    s32 screen;
    u16 x, y;
    s16 *frame;
    ScreenPart *part;
    s32 scale;
    u16 back, angle;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->unk24) {
        return;
    }
    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    {
        s16 *base = *(s16 * volatile *)&obj->unk3C;
        u16 *anim = *(u16 * volatile *)&obj->unk24;
        screen = D_1F800070;
        frame = base + *anim * 2;
    }
    y = (u32)screen >> 16;
    part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    D_1F800078 = frame[0];
    x = screen;
    if (obj->unkA & 1) {
        switch (D_1F8001C8 & 1) {
        case 0:
            scale = (obj->unk64 * ((D_1F8000F6 - obj->z.h.i) * 7 + 0x1000)) >> 12;
            break;
        case 1:
            scale = (obj->unk64 * ((obj->x.h.i - D_1F8000EE) * 7 + 0x1000)) >> 12;
            break;
        }
    } else {
        scale = D_1F8002B4;
    }
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    do {
        s32 dx = (u32)((s8)part->x * scale - 0x1800) >> 12;
        s32 dy = (u32)((s8)part->y * scale - 0x1800) >> 12;
        s32 width = (u32)(part->width * scale + 0x1800) >> 12;
        s32 height = (u32)(part->height * scale + 0x1800) >> 12;

        q = (ScreenQuad *)D_1F800164;
        if (obj->unk2E & 1) {
            s16 x0 = dx;
            s16 y0 = dy;
            q->x0 = ROT_PROJECT(x, D_8007DB88, -x0, -y0, back, 192);
            q->y0 = ROT_PROJECT(y, D_8007D988, -x0, -y0, back, 192);
            q->x1 = ROT_PROJECT(x, D_8007DB88, (x0 + (s16)width), -y0, angle, 64);
            q->y1 = ROT_PROJECT(y, D_8007D988, (x0 + (s16)width), -y0, angle, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, -x0, (y0 + (s16)height), back, 64);
            q->y2 = ROT_PROJECT(y, D_8007D988, -x0, (y0 + (s16)height), back, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
            q->y3 = ROT_PROJECT(y, D_8007D988, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
        } else {
            s16 x0 = -(dx + width);
            s16 y0 = dy;
            q->x1 = ROT_PROJECT(x, D_8007DB88, -x0, -y0, back, 192);
            q->y1 = ROT_PROJECT(y, D_8007D988, -x0, -y0, back, 192);
            q->x0 = ROT_PROJECT(x, D_8007DB88, (x0 + (s16)width), -y0, angle, 64);
            q->y0 = ROT_PROJECT(y, D_8007D988, (x0 + (s16)width), -y0, angle, 64);
            q->x3 = ROT_PROJECT(x, D_8007DB88, -x0, (y0 + (s16)height), back, 64);
            q->y3 = ROT_PROJECT(y, D_8007D988, -x0, (y0 + (s16)height), back, 64);
            q->x2 = ROT_PROJECT(x, D_8007DB88, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
            q->y2 = ROT_PROJECT(y, D_8007D988, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
        }
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->unkD >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&q->uv0)[1] = obj->unk8;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->unkB) {
                    offset = obj->unkF * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = D_1F800074;
                    offset = (obj->unkF + z) * 4;
                    start = (u32)(D_1F8001E0 + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        part++;
    } while (--D_1F800078);
}

/* Project object origin with GTE and draw visible multipart sprites with draw modes. */
void func_8004A300(Obj *obj) {
    s32 clipped;
    u8 *mode;
    SprFrameRef *t;
    u8 *f;
    s32 n;
    s16 tpage;
    SprtPrim *p;
    s32 xy;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    t = (SprFrameRef *)obj->unk3C;
    t += *(u16 *)obj->unk24;
    mode = D_1F800164;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), mode);
    D_1F800164 += 12;
    do {
        p = (SprtPrim *)D_1F800164;
        p->w = f[0xA];
        p->h = f[0xB];
        xy = D_1F800070;
        p->x = (s8)f[0xE] + xy;
        p->y = (s8)f[0xF] + (xy >> 16);
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->unkD >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->unkD & 1) {
                p->clut = obj->unk8;
            }
            AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), p);
            D_1F800164 += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, obj->unk1E + tpage, 0);
    AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), mode);
    D_1F800164 += 12;
}

/* Project object origin with GTE and draw shaded multipart sprites using unk6B brightness. */
void func_8004A6A0(Obj *obj) {
    s32 clipped;
    u8 *mode;
    SprFrameRef *t;
    u8 *f;
    s32 n;
    s16 tpage;
    SprtPrim *p;
    s32 xy;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    t = (SprFrameRef *)obj->unk3C;
    t += *(u16 *)obj->unk24;
    mode = D_1F800164;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), mode);
    D_1F800164 += 12;
    do {
        p = (SprtPrim *)D_1F800164;
        p->w = f[0xA];
        p->h = f[0xB];
        xy = D_1F800070;
        p->x = (s8)f[0xE] + xy;
        p->y = (s8)f[0xF] + (xy >> 16);
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->unkD >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->unkD & 1) {
                p->clut = obj->unk8;
            }
            SetShadeTex(p, 0);
            p->r = obj->unk6B;
            p->g = obj->unk6B;
            p->b = obj->unk6B;
            AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), p);
            D_1F800164 += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, obj->unk1E + tpage, 0);
    AddPrim(D_1F8001E0 + D_1F800074 * 4 + (obj->unkF * 4 + 0x10), mode);
    D_1F800164 += 12;
}

/* Project an object's 4 local vertices via GTE and submit a textured quad if visible. */
void func_8004AA70(Obj *obj) {
    GteMatrix *m = &D_1F800000;
    GteSVec *v;
    ScreenQuad *q;
    s32 visible, failed;

    func_80024AEC(m);
    v = &D_1F800060;
    v->x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    D_1F800060.z = obj->z.h.i;
    SetRotMatrix(&D_1F8000C0.mat);
    ApplyRotMatrix(v, m->t);
    m->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetTransMatrix(m);
    {
        u8 *p0 = (u8 *)obj + 0xB4;
        u8 *p1 = (u8 *)obj + 0xBC;
        u8 *p2 = (u8 *)obj + 0xC4;
        u8 *p3 = (u8 *)obj + 0xCC;

        q = (ScreenQuad *)D_1F800164;
        gte_ldv3(p0, p1, p2);
        gte_rtpt();
        gte_stsxy3_m(q->x0, q->x1, q->x2);
        gte_ldv0(p3);
    }
    gte_rtps();
    gte_avsz4();
    gte_stotz(&D_1F800070);
    gte_stsxy(&q->x3);
    if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
        *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
        if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
            *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
            visible = 1;
        } else {
            visible = 0;
        }
    } else {
        visible = 0;
    }
    if (visible) {
        s16 *frame = (s16 *)obj->unk3C + *(u16 *)obj->unk24 * 2;
        ScreenPart *part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);

        q->code = 0x2D;
        SetSemiTrans(q, obj->unkD >> 7);
        q->uv0 = part->uv0;
        q->uv1 = part->uv1;
        q->uv2 = part->uv2;
        q->uv3 = part->uv3;
        ((u16 *)&q->uv1)[1] += obj->unk1E;
        if (obj->unkD & 1) {
            ((u16 *)&q->uv0)[1] = obj->unk8;
        }
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            do {
                z = D_1F800070;
            } while (0);
            flag = 0x09000000;
            offset = (obj->unkF + z) * 4;
            start = (u32)(D_1F8001E0 + 16);
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            D_1F800164 += sizeof(*q);
        }
    }
}

/* Save and drain the queue at D_1F80021C or replay its saved entries. */
void func_8004AD8C(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (D_1F8001C6) {
        count = D_1F800250;
        queue = D_1F800260;
        while (count) {
            obj = *queue++;
            count--;
            if (obj->unkA == 13) {
                switch (D_800A539A) {
                case 0:
                    func_8004A6A0(obj);
                    break;
                case 1:
                    func_800E9EB8(obj);
                    break;
                case 2:
                    func_800EB490(obj);
                    break;
                case 3:
                    func_800EAAC8(obj);
                    break;
                }
            } else {
                func_80045EFC(obj);
            }
        }
    } else {
        D_1F800250 = D_1F800246;
        D_1F800260 = D_1F80021C;
        while (D_1F800246) {
            obj = *D_1F80021C++;
            D_1F800246--;
            if (obj->unk1) {
                if (obj->unkA == 13) {
                    switch (D_800A539A) {
                    case 0:
                        func_8004A6A0(obj);
                        break;
                    case 1:
                        func_800E9EB8(obj);
                        break;
                    case 2:
                        func_800EB490(obj);
                        break;
                    case 3:
                        func_800EAAC8(obj);
                        break;
                    }
                } else {
                    func_80045EFC(obj);
                }
            }
        }
    }
}

void func_8004B450(Obj *);
void func_80123148(Obj *);
void func_8004BAF0(Obj *);
void func_80047FC8(Obj *);
void func_8004C1E4(u8 *);
void func_8004CC84(Obj *);
void func_8004A300(Obj *);
void func_80123AC4(Obj *);
void func_800EC0E8(Obj *);
void func_80117D3C(Obj *);
void func_8011812C(Obj *);

/* Save and drain the sprite queue or replay its saved entries. */
void func_8004AFAC(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (D_1F8001C6) {
        count = D_1F800252;
        queue = D_1F800264;
        while (count) {
            obj = *queue++;
            count--;
            switch (func_80045D0C(obj)) {
            case 0:
                func_800487A4(obj);
                break;
            case 2:
                func_80049134(obj);
                break;
            case 4:
                func_8004B450(obj);
                break;
            case 5:
                func_80123148(obj);
                break;
            case 6:
                func_8004AA70(obj);
                break;
            case 7:
                func_8004BAF0(obj);
                break;
            case 8:
                func_80047FC8(obj);
                break;
            case 1:
            case 9:
                func_80048BF0(obj);
                break;
            case 10:
                func_8004BDE4(obj);
                break;
            case 3:
            case 11:
                func_80049994(obj);
                break;
            case 12:
                func_8004C1E4((u8 *)obj);
                break;
            case 13:
                switch (D_800A539A) {
                case 0:
                    func_8004A6A0(obj);
                    break;
                case 1:
                    func_800E9EB8(obj);
                    break;
                case 2:
                    func_800EB490(obj);
                    break;
                case 3:
                    func_800EAAC8(obj);
                    break;
                }
                /* fall through */
            case 14:
                func_8004CC84(obj);
                break;
            case 16:
                func_8004A300(obj);
                break;
            case 17:
                func_80123AC4(obj);
                break;
            case 18:
                func_8011B350(obj);
                break;
            case 19:
                func_800EC0E8(obj);
                break;
            case 20:
                func_80117D3C(obj);
                break;
            case 21:
                func_8011812C(obj);
                break;
            case 22:
                func_8004D2A8((u8 *)obj);
                break;
            }
        }
    } else {
        D_1F800252 = D_1F80024A;
        D_1F800264 = D_1F800220;
        while (D_1F80024A) {
            obj = *D_1F800220++;
            D_1F80024A--;
            if (obj->unk1) {
                switch (func_80045D0C(obj)) {
                case 0:
                    func_800487A4(obj);
                    break;
                case 2:
                    func_80049134(obj);
                    break;
                case 4:
                    func_8004B450(obj);
                    break;
                case 5:
                    func_80123148(obj);
                    break;
                case 6:
                    func_8004AA70(obj);
                    break;
                case 7:
                    func_8004BAF0(obj);
                    break;
                case 8:
                    func_80047FC8(obj);
                    break;
                case 1:
                case 9:
                    func_80048BF0(obj);
                    break;
                case 10:
                    func_8004BDE4(obj);
                    break;
                case 3:
                case 11:
                    func_80049994(obj);
                    break;
                case 12:
                    func_8004C1E4((u8 *)obj);
                    break;
                case 13:
                    switch (D_800A539A) {
                    case 0:
                        func_8004A6A0(obj);
                        break;
                    case 1:
                        func_800E9EB8(obj);
                        break;
                    case 2:
                        func_800EB490(obj);
                        break;
                    case 3:
                        func_800EAAC8(obj);
                        break;
                    }
                    break;
                case 14:
                    func_8004CC84(obj);
                    break;
                case 16:
                    func_8004A300(obj);
                    break;
                case 17:
                    func_80123AC4(obj);
                    break;
                case 18:
                    func_8011B350(obj);
                    break;
                case 19:
                    func_800EC0E8(obj);
                    break;
                case 20:
                    func_80117D3C(obj);
                    break;
                case 21:
                    func_8011812C(obj);
                    break;
                case 22:
                    func_8004D2A8((u8 *)obj);
                    break;
                }
            }
        }
    }
}

typedef struct {
    s16 active;
    s16 unk2;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 pad[8];
} ScoreSlotEntry;

typedef struct {
    ScoreSlotEntry digits[6];
    ScoreSlotEntry tail;
} ScoreSlotBlock;

typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 pad[0x84];
} ScoreSlotTail;

extern ScoreSlotTail D_800A33C4[];

/* Project object origin with GTE and draw the 6 active score digits plus trailing label. */
void func_8004B450(Obj *obj) {
    s32 clipped;
    s16 sx;
    s32 sy;
    s32 i;
    ScoreSlotBlock *slots;
    WinPolyFT4 *q;
    u8 *part;
    s32 failed;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    slots = (ScoreSlotBlock *)D_800A3348;
    sx = D_1F800070;
    sy = (u32)D_1F800070 >> 16;
    for (i = 0; i < 6; i++) {
        if (((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->unkC6]))->active > 0) {
            s16 *frame = (s16 *)obj->unk3C;
            s16 *anim = (*(s16 ***)D_800A37D0)[((u16 *)&obj->unkB4)[i]];

            q = (WinPolyFT4 *)D_1F800164;
            frame += anim[0] * 2;
            part = (u8 *)(*(volatile s32 *)&obj->unk3C + frame[1]);
            q->code = 0x2D;
            SetSemiTrans(q, 0);
            {
                /* Keep UV loads in v0/a0/v1/a1 and results in v1/v0 to match retail order. */
                register u32 u asm("v0") = *(volatile u8 *)(part + 0);
                register u32 v asm("a0") = *(volatile u8 *)(part + 1);
                register u32 w asm("v1") = *(volatile u8 *)(part + 0xA);
                register u32 h asm("a1") = *(volatile u8 *)(part + 0xB);
                register u32 u1 asm("v1");
                register u32 v2 asm("v0");

                *(volatile u8 *)&q->u0 = u;
                /* Identical-arm branch collapses in jump2 after keeping u0 store before w + u. */
                if (obj) {
                    u1 = w + u;
                    *(volatile u8 *)&q->u2 = u;
                    v2 = v + h;
                    *(volatile u8 *)&q->v0 = v;
                    *(volatile u8 *)&q->u1 = u1;
                    *(volatile u8 *)&q->v1 = v;
                    *(volatile u8 *)&q->v2 = v2;
                    *(volatile u8 *)&q->u3 = u1;
                    *(volatile u8 *)&q->v3 = v2;
                } else {
                    u1 = w + u;
                    *(volatile u8 *)&q->u2 = u;
                    v2 = v + h;
                    *(volatile u8 *)&q->v0 = v;
                    *(volatile u8 *)&q->u1 = u1;
                    *(volatile u8 *)&q->v1 = v;
                    *(volatile u8 *)&q->v2 = v2;
                    *(volatile u8 *)&q->u3 = u1;
                    *(volatile u8 *)&q->v3 = v2;
                }
            }
            q->x0 = sx + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->unkC6]))->x0 / 100;
            q->y0 = sy + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->unkC6]))->y0 / 100;
            q->x1 = sx + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->unkC6]))->x1 / 100;
            {
                register u16 x0 asm("a0") = *(volatile u16 *)&q->x0;
                *(volatile u16 *)&q->x2 = x0;
                q->y1 = *(volatile u16 *)&q->y0;
            }
            q->y2 = sy + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->unkC6]))->y1 / 100;
            q->x3 = q->x1;
            q->y3 = q->y2;
            q->tpage = obj->unk1E;
            q->clut = *(u16 *)(part + 2);
            {
                s32 z = obj->unkF * 4;
                u8 *ot = D_1F8001E0;
                u32 flag = 0x09000000;

                if (z < 0) {
                    z = 0;
                }
                z += (s32)ot;
                if ((u32)((u8 *)z - D_1F8001E0) >= 0xCA0) {
                    failed = 1;
                } else {
                    u32 previous = *(u32 *)z;
                    *(u32 *)z = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
    }
    {
        /* Keep frame pointer in a2 and part base in v1 to match retail registers. */
        register s16 *frame asm("a2") = (s16 *)obj->unk3C;
        register s16 *anim asm("v0") = (s16 *)D_800AFF10;
        register u8 *part_base asm("v1");

        q = (WinPolyFT4 *)D_1F800164;
        part_base = (u8 *)(*(volatile s32 *)&obj->unk3C);
        frame += anim[0] * 2;
        part = part_base + frame[1];
        q->code = 0x2D;
        SetSemiTrans(q, 0);
        {
            register u32 u asm("v0") = *(volatile u8 *)(part + 0);
            register u32 v asm("a0") = *(volatile u8 *)(part + 1);
            register u32 w asm("v1") = *(volatile u8 *)(part + 0xA);
            register u32 h asm("a1") = *(volatile u8 *)(part + 0xB);
            register u32 u1 asm("v1");
            register u32 v2 asm("v0");

            *(volatile u8 *)&q->u0 = u;
            /* Identical-arm branch collapses in jump2 after keeping u0 store before w + u. */
            if (obj) {
                u1 = w + u;
                *(volatile u8 *)&q->u2 = u;
                v2 = v + h;
                *(volatile u8 *)&q->v0 = v;
                *(volatile u8 *)&q->u1 = u1;
                *(volatile u8 *)&q->v1 = v;
                *(volatile u8 *)&q->v2 = v2;
                *(volatile u8 *)&q->u3 = u1;
                *(volatile u8 *)&q->v3 = v2;
            } else {
                u1 = w + u;
                *(volatile u8 *)&q->u2 = u;
                v2 = v + h;
                *(volatile u8 *)&q->v0 = v;
                *(volatile u8 *)&q->u1 = u1;
                *(volatile u8 *)&q->v1 = v;
                *(volatile u8 *)&q->v2 = v2;
                *(volatile u8 *)&q->u3 = u1;
                *(volatile u8 *)&q->v3 = v2;
            }
        }
        q->x0 = sx + (s16)D_800A33C4[*(u16 *)&obj->unkC6].x0 / 100;
        q->y0 = sy + (s16)D_800A33C4[*(u16 *)&obj->unkC6].y0 / 100;
        q->x1 = sx + (s16)D_800A33C4[*(u16 *)&obj->unkC6].x1 / 100;
        {
            register u16 x0 asm("a0") = *(volatile u16 *)&q->x0;
            *(volatile u16 *)&q->x2 = x0;
            q->y1 = *(volatile u16 *)&q->y0;
        }
        q->y2 = sy + (s16)D_800A33C4[*(u16 *)&obj->unkC6].y1 / 100;
        q->x3 = q->x1;
        q->y3 = q->y2;
        q->tpage = obj->unk1E;
        q->clut = *(u16 *)(part + 2);
        {
            s32 z = obj->unkF * 4;
            u8 *ot = D_1F8001E0;
            u32 flag = 0x09000000;

            if (z < 0) {
                z = 0;
            }
            z += (s32)ot;
            if ((u32)((u8 *)z - D_1F8001E0) >= 0xCA0) {
                failed = 1;
            } else {
                u32 previous = *(u32 *)z;
                *(u32 *)z = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            D_1F800164 += sizeof(*q);
        }
    }
}

/* Draw visible animation parts as screen-space quads, mirroring by facing. */
void func_8004BAF0(Obj *obj) {
    s16 *frame = (s16 *)obj->unk3C + *(u16 *)obj->unk24 * 2;
    /* Reload the frame base before adding the part offset. */
    ScreenPart *part = (ScreenPart *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    s32 count = frame[0];
    ScreenQuad *q;
    s32 visible, failed;

    do {
        q = (ScreenQuad *)D_1F800164;
        /* Both orientations reload the first vertex around the width read.
           Reusing v0 for X keeps the second read after the X2 store. */
        if (obj->unk2E & 1) {
            q->x0 = obj->x.h.i + (s8)part->x;
            q->y0 = obj->y.h.i + (s8)part->y;
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x + width;
            }
        } else {
            q->x0 = obj->x.h.i - (s8)part->x;
            q->y0 = obj->y.h.i + (s8)part->y;
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x - width;
            }
        }
        /* Finish the bottom edge in order before reloading the clip coordinates. */
        do {
            u32 height = part->height;
            q->y2 = q->y0 + height;
        } while (0);
        do {
            q->x3 = q->x1;
            q->y3 = q->y2;
        } while (0);
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->unkD >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) {
                ((u16 *)&q->uv0)[1] = obj->unk8;
            }
            {
                s32 z;
                u32 flag;
                s32 offset;
                /* Keep the table base in v0 so the offset is added first. */
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                /* Read depth before loading the packet length. Otherwise GCC
                   moves the length into the palette branch delay slot. */
                do {
                    z = obj->z.h.i;
                } while (0);
                flag = 0x09000000;
                offset = (obj->unkF + z) * 4;
                start = (u32)(D_1F8001E0 + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                D_1F800164 += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Draw the object's text list with per-entry palettes, then pass on its rectangle. */
void func_8004BDE4(void *p) {
    Obj *obj = p;
    DrawEnvBuf env;
    LocalC258 s;
    SprtPrim *spr;
    /* The packet copy uses aligned words. */
    typedef union { SprtPrim sprite; u32 words[5]; } TextPacket;
    typedef struct { u16 unkC8, list; } TextSelector;
    TextPacket *packet;
    u8 *mode;
    s32 i;
    s16 id;

#define TEXT_LIST (((TextSelector *)&obj->padC8)->list)
    GetDrawEnv(&env);
    i = 0;
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, (u16)env.tpage, 0);
    AddPrim(D_1F8001E0 + 8, mode);
    D_1F800164 += 12;
    /* Fixed sprite buffer without a sprite symbol. The matrix alias adds an address instruction. */
    spr = (SprtPrim *)0x1F800000;
    for (; i < D_800A39B0[TEXT_LIST].count; i++) {
        id = D_800A4140[TEXT_LIST][i].id;
        if (id & 0x8000) {
            D_800A4140[TEXT_LIST][i].id = id & 0x7FFF;
            continue;
        }
        if ((id & 0x4000) && obj->unk22 >= 31) {
            continue;
        }
        SetSprt(spr);
        spr->b = spr->g = spr->r = 128;
        id &= 0xFFF;
        if (!D_800A5140[id].unk9) {
            spr->x = D_800A39B0[TEXT_LIST].x + D_800A4140[TEXT_LIST][i].x;
            spr->y = D_800A39B0[TEXT_LIST].y + D_800A4140[TEXT_LIST][i].y;
        } else {
            spr->x = D_800A39B0[TEXT_LIST].x + D_800A4140[TEXT_LIST][i].x - 7;
            spr->y = D_800A39B0[TEXT_LIST].y + D_800A4140[TEXT_LIST][i].y - 9;
        }
        spr->u = D_800A5140[id].x * 4;
        spr->v = D_800A5140[id].y;
        spr->w = D_800A5140[id].advance;
        spr->h = D_800A5140[id].height;
        spr->clut = D_800A4140[TEXT_LIST][i].clut;
        packet = (TextPacket *)D_1F800164;
        *packet = *(TextPacket *)spr;
        AddPrim(D_1F8001E0 + 8, packet);
        D_1F800164 += sizeof(SprtPrim);
    }
#undef TEXT_LIST
    if (GetGraphType() != 1) {
        GetGraphType();
    }
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + 8, mode);
    s.m = obj->unkB6;
    s.r[0] = *(s16 *)&obj->unkBE;
    s.r[1] = *(s16 *)&obj->padBF[1];
    s.r[2] = *(s16 *)&obj->unkC2;
    s.r[3] = obj->unkC4;
    D_1F800164 += 12;
    func_8004C258(&s, 0, obj->unk1E);
}

/* Build a small parameter block from obj fields 0xBE..0xC4 and call func_8004C258 (probably draws a rectangle/window). */
void func_8004C1E4(u8 *a0) {
    u8 unused[0x60];
    LocalC258 s;
    func_8004EFA8(*(u16 *)(a0 + 0xCA));
    s.m = -1;
    s.r[0] = *(u16 *)(a0 + 0xBE);
    s.r[1] = *(u16 *)(a0 + 0xC0);
    s.r[2] = *(u16 *)(a0 + 0xC2);
    s.r[3] = *(u16 *)(a0 + 0xC4);
    func_8004C258(&s, 0, *(s16 *)(a0 + 0x1E));
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} WinSprt;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} WinTile;

typedef struct {
    u8 u, v;
} WinCornerUV;

typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
} WinEdgeUV;

typedef struct {
    u16 u, v, w, h;
} WinPtrUV;

extern WinCornerUV D_8007EB84[4];
extern WinEdgeUV D_8007EB8C[4];
extern WinPtrUV D_8007EBAC[8];

/* Draw a window with an optional pointer, textured borders and a solid interior. */
void func_8004C258(arg0, palette, tpage)
void *arg0;
s16 palette;
s16 tpage;
{
    /* Keep the window descriptor in s1 and selector shifts in a1/a0 to match the prologue. */
    register LocalC258 *p asm("s1") = (LocalC258 *)arg0;
    u8 unused[0x60];
    s16 pts[4][8];
    WinSprt *spr;
    WinPolyFT4 *ft4;
    WinTile *tile;
    s32 i;
    register u32 sel asm("a1");
    register s32 ssel asm("a0");

    sel = *(u16 *)&p->m;
    ssel = sel << 16;
    ft4 = (WinPolyFT4 *)0x1F800014;
    spr = (WinSprt *)0x1F800000;
    tile = (WinTile *)0x1F80003C;

    if ((ssel >> 16) != -1) {
        s32 dir = ssel >> 28;
        if ((u32)dir < 8) {
            /* Keep pointer width in a2 so pointer height stays in a3 across the UV block. */
            s16 px, py;
            register s16 pw asm("a2");
            s16 ph;
            ((u8 *)0x1F800014)[3] = 9;
            ((WinPolyFT4 *)0x1F800014)->code = 0x2C;
            ((WinPolyFT4 *)0x1F800014)->r = 0x80;
            ((WinPolyFT4 *)0x1F800014)->g = 0x80;
            ((WinPolyFT4 *)0x1F800014)->b = 0x80;
            switch (dir) {
            case 0:
                pw = 8;
                ph = 16;
                px = p->r[0] + (s16)p->r[2] / 2 - 4;
                py = p->r[1] + p->r[3] - 6;
                break;
            case 1:
                pw = 16;
                ph = 16;
                px = p->r[0] + 8;
                py = p->r[1] + p->r[3] - 8;
                break;
            case 2:
                pw = 16;
                ph = 8;
                px = p->r[0] - 9;
                py = p->r[1] + (s16)p->r[3] / 2 - 6;
                break;
            case 3:
                pw = 16;
                ph = 16;
                px = p->r[0] + 8;
                py = p->r[1] - 9;
                break;
            case 4:
                pw = 8;
                ph = 16;
                px = p->r[0] + (s16)p->r[2] / 2 - 4;
                py = p->r[1] - 10;
                break;
            case 5:
                pw = 16;
                ph = 16;
                px = p->r[0] + p->r[2] - 24;
                py = p->r[1] - 9;
                break;
            case 6:
                pw = 16;
                ph = 8;
                px = p->r[0] + p->r[2] - 4;
                py = p->r[1] + (s16)p->r[3] / 2 - 6;
                break;
            case 7:
                pw = 16;
                ph = 16;
                px = p->r[0] + p->r[2] - 24;
                py = p->r[1] + p->r[3] - 8;
                break;
            }
            {
                /* Hold px + pw in v0 so py stays in v1 instead of swapping to v0. */
                register s16 x1 asm("v0") = px + pw;
                ft4->x1 = x1;
                ft4->x3 = x1;
                ft4->y0 = py;
                ft4->y1 = py;
                ft4->x0 = px;
                ft4->x2 = px;
                ft4->y2 = py + ph;
                ft4->y3 = py + ph;
            }
            {
                u8 tw;
                u8 v1;
                u8 v2;
                u8 u0b;
                u8 u1v;
                /* Keep GetClut's X argument in a0 across the scheduling-boundary folds below. */
                register s32 cx asm("a0");
                s32 pal;
                ft4->u0 = D_8007EBAC[dir].u;
                ft4->v0 = D_8007EBAC[dir].v;
                cx = 0x160;
                ph = D_8007EBAC[dir].h;
                tw = D_8007EBAC[dir].w;
                ft4->u2 = ft4->u0;
                v1 = ft4->v0;
                pal = palette;
                u0b = ft4->u0;
                /* Identical arms collapse in jump2 after sched2, keeping the palette add and v1 store in order. */
                if (p) {
                    pal = pal + 0x1E3;
                } else {
                    pal = pal + 0x1E3;
                }
                ft4->v1 = v1;
                if (p) {
                    u1v = u0b + tw;
                } else {
                    u1v = u0b + tw;
                }
                ft4->u1 = u1v;
                v2 = ph + ft4->v0;
                ft4->v2 = v2;
                ft4->v3 = v2;
                ft4->u3 = ft4->u1;
                ft4->clut = GetClut(cx, pal);
            }
            ft4->tpage = tpage;
            {
                WinPolyFT4 *dst = (WinPolyFT4 *)D_1F800164;
                *dst = *ft4;
                AddPrim(D_1F8001E0 + 8, dst);
                D_1F800164 += sizeof(WinPolyFT4);
            }
        }
    }

    pts[0][0] = p->r[0];
    pts[0][1] = p->r[1];
    pts[1][0] = p->r[0] + p->r[2] - 8;
    pts[1][1] = p->r[1];
    pts[2][0] = p->r[0];
    pts[2][1] = p->r[1] + p->r[3] - 8;
    pts[3][0] = p->r[0] + p->r[2] - 8;
    pts[3][1] = p->r[1] + p->r[3] - 8;

    for (i = 0; i < 4; i++) {
        WinSprt *dst;
        SetSprt(spr);
        spr->r = 0x80;
        spr->g = 0x80;
        spr->b = 0x80;
        spr->x = pts[i][0];
        spr->y = pts[i][1];
        spr->u = D_8007EB84[i].u;
        spr->v = D_8007EB84[i].v;
        spr->w = 8;
        spr->h = 8;
        spr->clut = GetClut(0x160, palette + 0x1E3);
        dst = (WinSprt *)D_1F800164;
        *dst = *spr;
        AddPrim(D_1F8001E0 + 8, dst);
        D_1F800164 += sizeof(WinSprt);
    }

    pts[0][0] = p->r[0] + 8;
    pts[0][1] = p->r[1];
    pts[0][2] = p->r[0] + p->r[2] - 8;
    pts[0][3] = p->r[1];
    pts[0][4] = p->r[0] + 8;
    pts[0][5] = p->r[1] + 8;
    pts[0][6] = p->r[0] + p->r[2] - 8;
    pts[0][7] = p->r[1] + 8;

    pts[1][0] = p->r[0] + 8;
    pts[1][1] = p->r[1] + p->r[3] - 8;
    pts[1][2] = p->r[0] + p->r[2] - 8;
    pts[1][3] = p->r[1] + p->r[3] - 8;
    pts[1][4] = p->r[0] + 8;
    pts[1][5] = p->r[1] + p->r[3];
    pts[1][6] = p->r[0] + p->r[2] - 8;
    pts[1][7] = p->r[1] + p->r[3];

    pts[2][0] = p->r[0];
    pts[2][1] = p->r[1] + 8;
    pts[2][2] = p->r[0] + 8;
    pts[2][3] = p->r[1] + 8;
    pts[2][4] = p->r[0];
    pts[2][5] = p->r[1] + p->r[3] - 8;
    pts[2][6] = p->r[0] + 8;
    pts[2][7] = p->r[1] + p->r[3] - 8;

    pts[3][0] = p->r[0] + p->r[2] - 8;
    pts[3][1] = p->r[1] + 8;
    pts[3][2] = p->r[0] + p->r[2];
    pts[3][3] = p->r[1] + 8;
    pts[3][4] = p->r[0] + p->r[2] - 8;
    pts[3][5] = p->r[1] + p->r[3] - 8;
    pts[3][6] = p->r[0] + p->r[2];
    pts[3][7] = p->r[1] + p->r[3] - 8;

    for (i = 0; i < 4; i++) {
        WinPolyFT4 *dst;
        ((u8 *)ft4)[3] = 9;
        ft4->code = 0x2C;
        ft4->r = 0x80;
        ft4->g = 0x80;
        ft4->b = 0x80;
        ft4->x0 = pts[i][0];
        ft4->y0 = pts[i][1];
        ft4->x1 = pts[i][2];
        ft4->y1 = pts[i][3];
        ft4->x2 = pts[i][4];
        ft4->y2 = pts[i][5];
        ft4->x3 = pts[i][6];
        ft4->y3 = pts[i][7];
        ft4->u0 = D_8007EB8C[i].u0;
        ft4->v0 = D_8007EB8C[i].v0;
        ft4->u1 = D_8007EB8C[i].u1;
        ft4->v1 = D_8007EB8C[i].v1;
        ft4->u2 = D_8007EB8C[i].u2;
        ft4->v2 = D_8007EB8C[i].v2;
        ft4->u3 = D_8007EB8C[i].u3;
        ft4->v3 = D_8007EB8C[i].v3;
        ft4->clut = GetClut(0x160, palette + 0x1E3);
        ft4->tpage = tpage;
        dst = (WinPolyFT4 *)D_1F800164;
        *dst = *ft4;
        AddPrim(D_1F8001E0 + 8, dst);
        D_1F800164 += sizeof(WinPolyFT4);
    }

    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    if (palette != 0) {
        tile->r = 0;
        tile->g = 0x50;
        tile->b = 0;
    } else {
        tile->r = 0xF8;
        tile->g = 0xE8;
        tile->b = 0xD8;
    }
    tile->x = p->r[0] + 8;
    tile->y = p->r[1] + 8;
    tile->w = p->r[2] - 16;
    tile->h = p->r[3] - 16;
    {
        WinTile *dst = (WinTile *)D_1F800164;
        *dst = *tile;
        AddPrim(D_1F8001E0 + 8, dst);
        D_1F800164 += sizeof(WinTile);
    }
    {
        u8 *mode = D_1F800164;
        SetDrawMode(mode, 0, 0, tpage, NULL);
        AddPrim(D_1F8001E0 + 8, mode);
        D_1F800164 += 12;
    }
}

/* Project object origin with GTE and draw a scaled shaded semitransparent quad. */
void func_8004CC84(Obj *obj_arg) {
    /* Pin callee-saved locals to preserve retail register assignment across jump2 barriers. */
    register Obj *obj asm("s3") = obj_arg;
    s32 clipped;
    register s32 xy asm("s1");
    register WinPolyFT4 *q asm("s2");
    register u8 *part asm("s0");
    u8 w, h;
    s32 failed;

    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &D_1F8000C0 into a saved register. */
        register GteMatrix *m1 asm("a0") = &D_1F8000C0.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &D_1F8000C0.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        clipped = 1;
    } else {
        gte_stsxy(&D_1F800070);
        gte_stszotz(&D_1F800074);
        clipped = 0;
    }
    if (clipped) {
        return;
    }
    {
        register u16 *anim asm("v0");
        register s16 *base asm("v1");
        s32 part_off;
        register WinPolyFT4 *q_arg asm("a0");
        register u16 b asm("v0");

        anim = *(u16 * volatile *)&obj->unk24;
        base = *(s16 * volatile *)&obj->unk3C;
        xy = D_1F800070;
        /* Identical-arm branch collapses in jump2 after keeping base and xy loads before part and q. */
        if (base) {
            part = (u8 *)(*(volatile s32 *)&obj->unk3C);
            q = (WinPolyFT4 *)D_1F800164;
        } else {
            part = (u8 *)(*(volatile s32 *)&obj->unk3C);
            q = (WinPolyFT4 *)D_1F800164;
        }
        {
            u32 idx = *anim;
            q_arg = q;
            base += idx * 2;
        }
        part_off = base[1];
        /* Identical-arm branch collapses in jump2 after keeping a0 copy before q->r/g/b
           and loading b before part += part_off. */
        if (xy) {
            q->code = 0x2C;
            q->r = obj->unkB4;
            q->g = obj->unkB4;
            b = obj->unkB4;
        } else {
            q->code = 0x2C;
            q->r = obj->unkB4;
            q->g = obj->unkB4;
            b = obj->unkB4;
        }
        part += part_off;
        q->b = b;
        SetSemiTrans(q_arg, 1);
    }
    q->tpage = obj->unk1E;
    {
        /* Keep u in v0 and v in v1 across the jump2 barrier. */
        register u32 u asm("v0");
        register u32 v_reg asm("v1");

        u = *(volatile u8 *)(part + 0);
        v_reg = *(volatile u8 *)(part + 1);
        w = part[0xA];
        h = part[0xB];
        *(volatile u8 *)&q->u0 = u;
        /* Identical-arm branch collapses in jump2 after keeping q->u0 store before w + u. */
        if (obj) {
            *(volatile u8 *)&q->v0 = v_reg;
            *(volatile u8 *)&q->v1 = v_reg;
            *(volatile u8 *)&q->u1 = w + u;
            *(volatile u8 *)&q->u2 = u;
            *(volatile u8 *)&q->v2 = v_reg + h;
            *(volatile u8 *)&q->u3 = w + u;
            *(volatile u8 *)&q->v3 = v_reg + h;
        } else {
            *(volatile u8 *)&q->v0 = v_reg;
            *(volatile u8 *)&q->v1 = v_reg;
            *(volatile u8 *)&q->u1 = w + u;
            *(volatile u8 *)&q->u2 = u;
            *(volatile u8 *)&q->v2 = v_reg + h;
            *(volatile u8 *)&q->u3 = w + u;
            *(volatile u8 *)&q->v3 = v_reg + h;
        }
        q->x0 = (s16)xy + ((s8)part[0xE] * (u16)obj->unkB8) / 200;
        q->y0 = (xy >> 16) + ((s8)part[0xF] * (u16)obj->unkB8) / 200;
        {
            s32 dx = (s32)(w * (u16)obj->unkB8) / 100;
            /* Reload y0 into v1 and x0 into v0 around the multiply-divide. */
            register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
            register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

            q->y1 = y0;
            q->x2 = x0;
            q->x1 = *(volatile u16 *)&q->x0 + dx - 1;
        }
        q->y2 = q->y0 + ((s32)(h * (u16)obj->unkB8) / 100) - 1;
    }
    q->x3 = q->x1;
    q->y3 = q->y2;
    {
        s32 z;
        u32 flag;
        s32 offset;
        register u32 start asm("v0");
        u32 *entry;
        u32 previous;
        u16 clut;

        clut = obj->unk8;
        z = D_1F800074;
        /* Identical-arm branch collapses in jump2 after keeping flag load right before clut store. */
        if (obj) {
            flag = 0x09000000;
            *(u16 *)((u8 *)q + 0xE) = clut;
        } else {
            flag = 0x09000000;
            *(u16 *)((u8 *)q + 0xE) = clut;
        }
        offset = (obj->unkF + z) * 4;
        start = (u32)(D_1F8001E0 + 16);
        if (offset < 0) {
            offset = 0;
        }
        entry = (u32 *)(offset + start);
        if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
            failed = 1;
        } else {
            previous = *entry;
            *entry = (u32)q;
            q->tag = previous | flag;
            failed = 0;
        }
    }
    if (!failed) {
        D_1F800164 += sizeof(*q);
    }
}

/* Runs func_80045EFC over a queue of pointers. First pass (D_1F8001C6 == 0) drains the queue at
 * D_1F800228/D_1F800248 while recording its start/count in D_1F80026C/D_1F800256; later passes replay
 * the recorded list. */
void func_8004CFE0(void) {
    if (D_1F8001C6 != 0) {
        s32 n = D_1F800256;
        void **q = D_1F80026C;
        while (n != 0) {
            func_80045EFC(*q++);
            n--;
        }
    } else {
        D_1F800256 = D_1F800248;
        D_1F80026C = D_1F800228;
        while (D_1F800248 != 0) {
            void *e = *D_1F800228++;
            D_1F800248--;
            func_80045EFC(e);
        }
    }
}

/* Same as func_8004CFE0 for another queue (D_1F800224/D_1F80024C, recorded in D_1F800268/D_1F800254). */
void func_8004D0C0(void) {
    if (D_1F8001C6 != 0) {
        s32 n = D_1F800254;
        void **q = D_1F800268;
        while (n != 0) {
            func_80045EFC(*q++);
            n--;
        }
    } else {
        D_1F800254 = D_1F80024C;
        D_1F800268 = D_1F800224;
        while (D_1F80024C != 0) {
            void *e = *D_1F800224++;
            D_1F80024C--;
            func_80045EFC(e);
        }
    }
}

/* Draws object o's model: copies the base camera matrix (func_80024AEC) into scratch D_1F800000,
 * rotates o's position (+0x12/+0x16/+0x1A) by the view matrix D_1F8000C0 and adds the view
 * translation, sets it as the GTE translation, then renders model o+0xA0 into OT slot o+0xF. */
void func_8004D1A0(u8 *o) {
    GteMatrix *m = &D_1F800000;
    GteSVec *v;
    func_80024AEC(m);
    v = &D_1F800060;
    v->x = A16(o, 0x12);
    D_1F800060.y = A16(o, 0x16);
    D_1F800060.z = A16(o, 0x1A);
    SetRotMatrix(&D_1F8000C0.mat);
    ApplyRotMatrix(v, m->t);
    m->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetTransMatrix(m);
    func_80026694(PTR(o, 0xA0), D_1F8001E0 + 0x10 + (s8)o[0xF] * 4, o, o[0xA4]);
}

/* Render the model with its rotation axes selected by the frame parity. */
void func_8004D2A8(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;

    func_80024AEC(&D_1F800020);
    switch (D_1F8001C8 & 1) {
    case 0:
        D_1F800060.x = *(s32 *)(obj + 0x84);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        D_1F800060.x = *(s32 *)(obj + 0x8C);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x84);
        break;
    }
    RotMatrix(&D_1F800060, &D_1F800020);
    position = &D_1F800068;
    position->x = A16(obj, 0x12);
    matrix = &D_1F800000;
    D_1F800068.y = A16(obj, 0x16);
    D_1F800068.z = A16(obj, 0x1A);
    MulMatrix0(&D_1F8000C0.mat, &D_1F800020, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    func_80026694(PTR(obj, 0xA0), D_1F8001E0 + 0x10 + (s8)obj[0xF] * 4, obj, obj[0xA4]);
}

/* Render the animated model with its rotation axes selected by the frame parity. */
void func_8004D448(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;

    func_80024AEC(&D_1F800020);
    switch (D_1F8001C8 & 1) {
    case 0:
        D_1F800060.x = *(s32 *)(obj + 0x84);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        D_1F800060.x = *(s32 *)(obj + 0x8C);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x84);
        break;
    }
    RotMatrix(&D_1F800060, &D_1F800020);
    position = &D_1F800068;
    position->x = A16(obj, 0x12);
    matrix = &D_1F800000;
    D_1F800068.y = A16(obj, 0x16);
    D_1F800068.z = A16(obj, 0x1A);
    MulMatrix0(&D_1F8000C0.mat, &D_1F800020, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    func_80026E48(PTR(obj, 0xA0), D_1F8001E0 + 0x10 + (s8)obj[0xF] * 4, obj, PTR(obj, 0xA8), obj[0xA4]);
}

extern Vec3W D_1F800040;
extern void RotMatrixZ(s32, void *);
extern void ScaleMatrix(void *, void *);

/* Render the model with separate axis rotations and the object's scale. */
void func_8004D5F0(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;
    Vec3W *scale;

    func_80024AEC(&D_1F800020);
    switch (D_1F8001C8 & 1) {
    case 0:
        D_1F800060.x = *(s32 *)(obj + 0x84);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        D_1F800060.x = *(s32 *)(obj + 0x8C);
        D_1F800060.y = *(s32 *)(obj + 0x88);
        D_1F800060.z = *(s32 *)(obj + 0x84);
        break;
    }
    scale = &D_1F800040;
    scale->x = S16(obj, 0x74);
    D_1F800040.y = S16(obj, 0x76);
    D_1F800040.z = S16(obj, 0x78);
    RotMatrixZ(*(s32 *)(obj + 0x8C), &D_1F800020);
    RotMatrixX(*(s32 *)(obj + 0x84), &D_1F800020);
    RotMatrixY(*(s32 *)(obj + 0x88), &D_1F800020);
    position = &D_1F800068;
    position->x = A16(obj, 0x12);
    matrix = &D_1F800000;
    D_1F800068.y = A16(obj, 0x16);
    D_1F800068.z = A16(obj, 0x1A);
    MulMatrix0(&D_1F8000C0.mat, &D_1F800020, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    func_80026694(PTR(obj, 0xA0), D_1F8001E0 + 0x10 + (s8)obj[0xF] * 4, obj, obj[0xA4]);
}

/* Rotate the model and translate it by the fixed display offsets. */
void func_8004D7E0(u8 *obj) {
    GteMatrix *rotation = &D_1F800020;
    GteMatrix *base;
    GteMatrix *matrix;
    GteSVec *angles;
    GteSVec *position;

    func_80024AEC(rotation);
    base = &D_1F800090;
    func_80024AEC(base);
    angles = &D_1F800060;
    angles->x = *(s32 *)(obj + 0x84);
    D_1F800060.y = *(s32 *)(obj + 0x88);
    D_1F800060.z = *(s32 *)(obj + 0x8C);
    RotMatrix(angles, rotation);
    position = &D_1F800068;
    position->x = A16(obj, 0x12);
    matrix = &D_1F800000;
    D_1F800068.y = A16(obj, 0x16);
    D_1F800068.z = A16(obj, 0x1A);
    MulMatrix0(base, rotation, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] -= 160;
    D_1F800000.t[1] += 120;
    D_1F800000.t[2] += 544;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    func_800279E8(PTR(obj, 0xA0), (s32)(D_1F8001E0 + 0x10 + (s8)obj[0xF] * 4), (s32)obj);
}

/* Like func_8004D1A0 but the model has its own rotation: local matrix = view (D_1F8000C0) x
 * o+0x48, then translates by the rotated position and renders o+0xA0 via func_80026694. */
void func_8004D91C(u8 *o) {
    GteSVec *v = &D_1F800060;
    GteMatrix *m;
    v->x = A16(o, 0x12);
    D_1F800060.y = A16(o, 0x16);
    D_1F800060.z = A16(o, 0x1A);
    m = &D_1F800000;
    MulMatrix0(&D_1F8000C0.mat, o + 0x48, m);
    ApplyRotMatrix(v, m->t);
    m->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(m);
    SetTransMatrix(m);
    func_80026694(PTR(o, 0xA0), D_1F8001E0 + 0x10 + (s8)o[0xF] * 4, o, o[0xA4]);
}

/* Same as func_8004D91C but renders with the animated-model routine func_80026E48 (anim data o+0xA8). */
void func_8004DA28(u8 *o) {
    GteSVec *v = &D_1F800060;
    GteMatrix *m;
    v->x = A16(o, 0x12);
    D_1F800060.y = A16(o, 0x16);
    D_1F800060.z = A16(o, 0x1A);
    m = &D_1F800000;
    MulMatrix0(&D_1F8000C0.mat, o + 0x48, m);
    ApplyRotMatrix(v, m->t);
    m->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(m);
    SetTransMatrix(m);
    func_80026E48(PTR(o, 0xA0), D_1F8001E0 + 0x10 + (s8)o[0xF] * 4, o, PTR(o, 0xA8), o[0xA4]);
}

/* Renders the D_800B00F8 model list (count at +3, pointers from +4) with the view matrix; stage
 * 0x60009 uses its overlay renderer func_8011F5C4, otherwise func_80027600. */
void func_8004DB3C(void) {
    s32 i;
    ModelList *l;
    SetRotMatrix(&D_1F8000C0.mat);
    SetTransMatrix(&D_1F8000C0.mat);
    l = (ModelList *)D_800B00F8;
    if (*(s32 *)&D_8009BCC8 == 0x60009) {
        for (i = 0; i < l->count; i++) {
            func_8011F5C4(l->models[i], D_1F8001E0 + 0x10);
        }
    } else {
        for (i = 0; i < l->count; i++) {
            func_80027600(l->models[i], D_1F8001E0 + 0x10);
        }
    }
}

/* Same as func_8004CFE0 for a third queue (D_1F800230/D_1F800242, recorded in D_1F800274/D_1F800258). */
void func_8004DC34(void) {
    if (D_1F8001C6 != 0) {
        s32 n = D_1F800258;
        void **q = D_1F800274;
        while (n != 0) {
            func_80045EFC(*q++);
            n--;
        }
    } else {
        D_1F800258 = D_1F800242;
        D_1F800274 = D_1F800230;
        while (D_1F800242 != 0) {
            void *e = *D_1F800230++;
            D_1F800242--;
            func_80045EFC(e);
        }
    }
}

void func_8004DFA0(Obj *);
void func_8004E244(Obj *);
void func_800EBA58(Obj *);
void func_800EA3A4(Obj *);
void func_8011DA28(Obj *);
void func_80116308(Obj *);

/* Replay the saved queue or save and drain the current one. */
void func_8004DD14(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (D_1F8001C6) {
        count = D_1F80025A;
        queue = D_1F800270;
        while (count) {
            obj = *queue++;
            count--;
            switch (obj->unkA) {
            case 0:
                func_8004A300(obj);
                break;
            case 1:
                func_8004DFA0(obj);
                break;
            case 2:
                func_8004E244(obj);
                break;
            case 3:
                if (D_800A539A & 2) {
                    func_800EBA58(obj);
                } else {
                    func_800EA3A4(obj);
                }
                break;
            case 4:
                if (D_8009BCA0.unk28 == 4) {
                    func_8011DA28(obj);
                }
                if (D_8009BCA0.unk28 == 12) {
                    func_80116308(obj);
                }
                break;
            }
        }
    } else {
        D_1F80025A = D_1F800240;
        D_1F800270 = D_1F80022C;
        while (D_1F800240) {
            obj = *D_1F80022C++;
            D_1F800240--;
            switch (obj->unkA) {
            case 0:
                func_8004A300(obj);
                break;
            case 1:
                func_8004DFA0(obj);
                break;
            case 2:
                func_8004E244(obj);
                break;
            case 3:
                if (D_800A539A & 2) {
                    func_800EBA58(obj);
                } else {
                    func_800EA3A4(obj);
                }
                break;
            case 4:
                if (D_8009BCA0.unk28 == 4) {
                    func_8011DA28(obj);
                }
                if (D_8009BCA0.unk28 == 12) {
                    func_80116308(obj);
                }
                break;
            }
        }
    }
}

/* Submit visible sprite parts at the object's depth, optionally overriding the palette. */
void func_8004DFA0(Obj *obj) {
    s16 depth, tpage;
    u8 *mode, *f;
    SprtPrim *p;
    SprFrameRef *t;
    s32 n;

    if (((u8 *)obj)[0xB] == 2) {
        depth = S16(obj, 0xE);
    } else {
        depth = (s8)((u8 *)obj)[0xF];
    }
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + (depth * 4 + 0xC90), mode);
    D_1F800164 += 12;
    t = (SprFrameRef *)obj->unk3C;
    t += *(u16 *)obj->unk24;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    do {
        p = (SprtPrim *)D_1F800164;
        p->w = f[0xA];
        p->h = f[0xB];
        p->x = obj->x.h.i + (s8)f[0xE];
        p->y = obj->y.h.i + (s8)f[0xF];
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->unkD >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->unkD & 1) {
                p->clut = obj->unk8;
            }
            AddPrim(D_1F8001E0 + (depth * 4 + 0xC90), p);
            D_1F800164 += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, obj->unk1E + tpage, 0);
    AddPrim(D_1F8001E0 + (depth * 4 + 0xC90), mode);
    D_1F800164 += 12;
}

typedef struct {
    s16 tpage;
    s16 x, y;
    u8 u, v;
    s16 w, h;
    s16 clutX, clutY;
    s16 semiTrans;
} SpritePart;

extern SpritePart *D_8007EBEC[];

/* Emit each sprite part and its draw mode at the object's ordering-table depth. */
void func_8004E244(Obj *obj) {
    SpritePart *part = D_8007EBEC[obj->unk3];
    SprtPrim *p;
    u8 *mode;

    while (part->tpage != 0x7FFF) {
        p = (SprtPrim *)D_1F800164;
        SetSprt(p);
        SetSemiTrans(p, part->semiTrans);
        p->r = 128;
        p->g = 128;
        p->b = 128;
        p->code |= 1;
        p->w = part->w;
        p->h = part->h;
        p->x = obj->x.h.i + part->x;
        p->y = obj->y.h.i + part->y;
        p->u = part->u;
        p->v = part->v;
        p->clut = GetClut(part->clutX, part->clutY);
        AddPrim(D_1F8001E0 + (obj->unkF * 4 + 0xC90), p);
        D_1F800164 += sizeof(SprtPrim);
        mode = D_1F800164;
        SetDrawMode(mode, 0, 0, part->tpage, 0);
        AddPrim(D_1F8001E0 + (obj->unkF * 4 + 0xC90), mode);
        D_1F800164 += 12;
        part++;
    }
}

/* Probably a timer/trigger check: unless D_8009C618==3, arm D_800B0778 to 120 and call func_8004E468 when it reaches 0 and bit0 of D_800B0770 is set. */
void func_8004E3EC(void) {
    u8 *p = D_800B0770;
    if (D_8009C618 != 3) {
        if (D_8009BCA7 != 0) {
            D_800B0778 = 0x78;
        }
        if (D_800B0778 == 0 && (*p & 1)) {
            func_8004E468(p);
        }
    }
}

extern Pos16 D_8007EC5C[];
/* Draws the HUD: sets the tpage from the current draw env, draws the HUD parts, then the 3 item slots (highlighting the selected one, or ones flagged in D_800B07C8). */
void func_8004E468(u8 *p) {
    DrawEnvBuf env;
    s32 i;
    GetDrawEnv(&env);
    func_8004F24C(env.tpage, 1);
    func_8004E590(p, 0x18, 0xD0);
    func_8004E714(p, 0x12C, 0x10);
    func_8004E900(p, 0x24, 0x1C, *(s16 *)(p + 0x52));
    func_8004ED80(p, 0x48, 0x10);
    for (i = 0; i < 3; i++) {
        if (D_8009BCF8 == D_8007EC68[i]) {
            func_8004EB10(p, i, D_8007EC5C[i].x, D_8007EC5C[i].y, 0);
        } else if (D_800B07C8[i]) {
            func_8004EB10(p, i, D_8007EC5C[i].x, D_8007EC5C[i].y, 1);
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    SprFrameRef *sprites;
    s16 **segments;
    u16 **backdrops;
    u16 **digits;
    u16 **items;
    u8 pad2C[4];
    u16 *counterFrame;
    u16 *slotFrame;
    u8 pad38[4];
    u8 value[8];
    u8 pad44[0x64 - 0x44];
    u8 palette[3];
} HudDigits;

/* Draw one or two digits for the HUD counter, then its accompanying sprite. */
void func_8004E590(void *p, s32 px, s32 py) {
    s16 x = px, y = py;
    u8 *counter = &D_8009BCE8;

    if (*counter - 1 >= 10) {
        u16 frame = *((HudDigits *)p)->digits[(*counter - 1) / 10];
        func_8004F2CC(p, (s16)(x - 5), y, frame);
        func_8004F2CC(p, (s16)(x + 5), y, *((HudDigits *)p)->digits[(*counter - 1) % 10]);
    } else {
        u16 frame = *((HudDigits *)p)->digits[*counter - 1];
        func_8004F2CC(p, x, y, frame);
    }
    func_8004F2CC(p, x, (s16)(y - 4), *((HudDigits *)p)->counterFrame);
    func_8004F24C(21, 1);
}

/* Skip leading zeroes, then size the HUD backdrop for the displayed digits. */
void func_8004E714(void *obj, s32 px, s32 py) {
    s16 x = px, y = py;
    s32 i, count = 0;
    u8 *digit = ((HudDigits *)obj)->value;
    s32 offset, n;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;

    for (i = 0, offset = -68; i < 8; i++) {
        if (i == 7 || *digit || count) {
            func_8004F2CC(obj, (s16)(x + offset), y, *((HudDigits *)obj)->digits[*digit]);
            count++;
        }
        digit++;
        offset += 8;
    }
    count -= 4;
    if (count < 0) {
        count = 0;
    }
    t = ((HudDigits *)obj)->sprites;
    t += *((HudDigits *)obj)->backdrops[count];
    f = PTR(obj, 0x18) + t->off;
    n = t->unk0;
    do {
        p = (SprtPrim *)D_1F800164;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 1);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = A16(f, 2);
        n--;
        f += 0x10;
        AddPrim(D_1F8001E0 + 4, p);
        D_1F800164 += sizeof(SprtPrim);
    } while (n);
    func_8004F24C(21, 1);
}

extern u16 *D_80012208[];

/* Draw the HUD segments with a palette selected by the current filled count. */
void func_8004E900(void *obj, s32 px, s32 py, s32 amount) {
    s16 x = px, y = py, filled = amount;
    s32 i;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;

    for (i = 0; i < D_8009BCD9; i++) {
        t = ((HudDigits *)obj)->sprites;
        t += *((HudDigits *)obj)->segments[i];
        p = (SprtPrim *)D_1F800164;
        f = PTR(obj, 0x18) + t->off;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        if (i < filled) {
            if (filled < 3) {
                p->clut = GetClut(0x170, 0x1F7);
            } else if (filled < 5) {
                p->clut = GetClut(0x170, 0x1F6);
            } else if (filled < 7) {
                p->clut = GetClut(0x170, 0x1F5);
            } else {
                p->clut = GetClut(0x170, 0x1F4);
            }
        } else {
            p->clut = GetClut(0x170, 0x1F8);
        }
        AddPrim(D_1F8001E0 + 4, p);
        D_1F800164 += sizeof(SprtPrim);
    }
    func_8004F3DC(obj, x, y, *D_80012208[filled]);
    func_8004F24C(21, 1);
}

extern s16 D_8007EC70[], D_8007EC78[];
extern s16 D_8007EC80[][3];

/* Draw an item slot, its optional icon and the two layers of its bar. */
void func_8004EB10(void *obj, s32 slot, s32 px, s32 py, s32 flag) {
    s16 x = px, y = py, showIcon = flag;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;
    TileRect rect;

    if (showIcon) {
        func_8004F2CC(obj, (s16)(x + 8), y, *((HudDigits *)obj)->items[D_8009C100[slot] + 1]);
    }
    t = ((HudDigits *)obj)->sprites;
    t += *((HudDigits *)obj)->slotFrame;
    p = (SprtPrim *)D_1F800164;
    f = PTR(obj, 0x18) + t->off;
    SetSprt(p);
    p->code |= 1;
    p->x = x;
    p->y = y;
    p->u = f[0];
    p->v = f[1];
    p->w = f[0xA];
    p->h = f[0xB];
    p->clut = GetClut(0x150, slot * 4 + (s16)(((HudDigits *)obj)->palette[slot] + 0x1E4));
    AddPrim(D_1F8001E0 + 4, p);
    D_1F800164 += sizeof(SprtPrim);
    func_8004F24C(20, 1);

    rect.x = x + 19;
    rect.y = y + 2;
    if (!showIcon && D_8009C40C[D_8007EC70[slot]] && D_8009BCF8 == D_8007EC78[slot]) {
        rect.w = D_8009C104[3];
    } else {
        rect.w = D_8009C104[slot];
    }
    rect.h = 4;
    func_8004F510(&rect, 255, 255, 0);
    rect.x = x + 19;
    rect.y = y + 2;
    rect.w = 61;
    rect.h = 4;
    func_8004F510(&rect, D_8007EC80[slot][0], D_8007EC80[slot][1], D_8007EC80[slot][2]);
}

extern u16 *D_80012310, *D_80012314, *D_80012318;
extern u16 *D_8001232C, *D_80012330, *D_80012334;

/* Draw the selected HUD sprite and set its texture page. */
void func_8004ED80(void *obj, s32 px, s32 py) {
    s16 x = px, y = py;
    SprtPrim *p;
    SprFrameRef *t;
    u8 *f;

    switch (D_8009C61A) {
    case 0:
        func_8004F3DC(obj, x, y, *D_80012318);
        func_8004F24C(20, 1);
        break;
    case 5:
        func_8004F3DC(obj, x, y, *D_8001232C);
        func_8004F24C(21, 1);
        break;
    case 6:
        func_8004F3DC(obj, x, y, *D_80012330);
        func_8004F24C(21, 1);
        break;
    case 7:
        func_8004F3DC(obj, x, y, *D_80012334);
        func_8004F24C(21, 1);
        break;
    case 8:
        func_8004F3DC(obj, x, y, *D_80012310);
        func_8004F24C(20, 1);
        break;
    case 9:
        t = *(SprFrameRef **)((u8 *)obj + 0x18);
        t += *D_80012314;
        p = (SprtPrim *)D_1F800164;
        f = PTR(obj, 0x18) + t->off;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = 0x7E14;
        AddPrim(D_1F8001E0 + 4, p);
        D_1F800164 += sizeof(SprtPrim);
        func_8004F24C(20, 1);
        break;
    }
}

/* Draw the text list, clearing and skipping entries marked to wait one frame. */
void func_8004EFA8(s32 list) {
    DrawEnvBuf env;
    SprtPrim *p;
    s32 i;
    s16 id;

    GetDrawEnv(&env);
    func_8004F24C(env.tpage, 1);
    for (i = 0; i < D_800A39B0[list].count; i++) {
        id = D_800A4140[list][i].id;
        if (id & 0x8000) {
            D_800A4140[list][i].id = id & 0x7FFF;
            continue;
        }
        p = (SprtPrim *)D_1F800164;
        SetSprt(p);
        p->code |= 1;
        id &= 0xFFF;
        if (D_800A5140[id].unk9 == 0) {
            p->x = D_800A39B0[list].x + D_800A4140[list][i].x;
            if (D_800A5140[id].advance > 10) {
                p->y = D_800A39B0[list].y + D_800A4140[list][i].y - 2;
            } else {
                p->y = D_800A39B0[list].y + D_800A4140[list][i].y;
            }
        } else {
            p->x = D_800A39B0[list].x + D_800A4140[list][i].x - 11;
            p->y = D_800A39B0[list].y + D_800A4140[list][i].y - 10;
        }
        p->u = D_800A5140[id].x * 4;
        p->v = D_800A5140[id].y;
        p->w = D_800A5140[id].advance;
        p->h = D_800A5140[id].height;
        p->clut = GetClut(0x160, 0x1E3);
        AddPrim(D_1F8001E0 + 4, p);
        D_1F800164 += sizeof(SprtPrim);
    }
    func_8004F24C(0, 1);
}

/* Allocate a DR_MODE primitive from the prim pool (D_1F800164), set tpage, link into OT slot z. */
void func_8004F24C(s32 tpage, s32 z) {
    u8 *prim = D_1F800164;
    SetDrawMode(prim, 0, 0, (s16)tpage, 0);
    AddPrim(D_1F8001E0 + z * 4, prim);
    D_1F800164 += 0xC;
}

/* Emits a semi-transparent SPRT for frame idx of sprite bank o+0x18 (table of 4-byte entries whose
 * +2 is the offset of a frame record: u,v at +0, clut at +2, w,h at +0xA/+0xB, s8 x/y offsets at
 * +0xE/+0xF) at (x, y) into OT slot 1. */
void func_8004F2CC(u8 *o, s32 px, s32 py, u16 idx) {
    SprtPrim *p;
    s16 x = px, y = py;
    u8 *f;
    SprFrameRef *t = *(SprFrameRef **)(o + 0x18);
    t += idx;
    p = (SprtPrim *)D_1F800164;
    f = PTR(o, 0x18) + t->off;
    SetSprt(p);
    p->code |= 1;
    SetSemiTrans(p, 0);
    p->x = x + (s8)f[0xE];
    p->y = y + (s8)f[0xF];
    p->u = f[0];
    p->v = f[1];
    p->w = f[0xA];
    p->h = f[0xB];
    p->clut = A16(f, 2);
    AddPrim(D_1F8001E0 + 4, p);
    D_1F800164 += 0x14;
}

/* Multi-part version of func_8004F2CC: frame idx of bank o+0x18 is {count, offset} and points at
 * count consecutive 16-byte part records, each emitted as a semi-transparent SPRT. */
void func_8004F3DC(u8 *o, s16 x, s16 y, u16 idx) {
    SprtPrim *p;
    u8 *f;
    s32 n;
    SprFrameRef *t = *(SprFrameRef **)(o + 0x18);
    t += idx;
    f = PTR(o, 0x18) + t->off;
    n = t->unk0;
    do {
        p = (SprtPrim *)D_1F800164;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = A16(f, 2);
        n--;
        f += 0x10;
        AddPrim(D_1F8001E0 + 4, p);
        D_1F800164 += 0x14;
    } while (n != 0);
}

/* Allocate a TILE primitive (code 0x60) with colour r,g,b and the given rect, add to OT slot 1. */
void func_8004F510(TileRect *rect, u8 r, u8 g, u8 b) {
    TilePrim *prim = (TilePrim *)D_1F800164;
    prim->len = 3;
    prim->code = 0x60;
    prim->r = r;
    prim->g = g;
    prim->b = b;
    prim->x = rect->x;
    prim->y = rect->y;
    prim->w = rect->w;
    prim->h = rect->h;
    AddPrim(D_1F8001E0 + 4, prim);
    D_1F800164 += 0x10;
}

typedef struct {
    s16 x, y;
    u8 *text;
} MenuLine;

typedef struct {
    u8 tag[3], len, r, g, b, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} MenuQuad;

extern u8 D_1F8003CD;
extern MenuLine D_8007ED10[], D_8007ED30[], D_8007ED50[], D_8007ED70[];
extern u8 D_8007EC94[][2];
extern s16 *D_800123E4[];
extern Pos16 D_8007ED98[];

/* Draw the shaded background, menu labels, selection highlight and textured panels. */
void func_8004F5A4(void) {
    TilePrim *tile;
    SprtPrim *sprite;
    MenuQuad *quad;
    u8 *mode, *text, *part;
    MenuLine *line;
    s32 layout, page;
    s16 x, y, count;
    u8 glyph;
    /* Keep width in a0 through both X stores, freeing v0 for the coordinate loads. */
    register u8 width __asm__("$4");
    SprFrameRef *frame;

    tile = (TilePrim *)D_1F800164;
    tile->x = 0;
    tile->y = 0;
    tile->w = 320;
    tile->h = 240;
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 32;
    tile->g = 32;
    tile->b = 32;
    AddPrim(D_1F8001E0 + 16, tile);
    D_1F800164 += sizeof(TilePrim);
    mode = D_1F800164;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + 16, mode);
    D_1F800164 += 12;
    /* Other values leave line and layout unset in the original. */
    switch (D_1F8003CD) {
    case 0:
        line = D_8007ED70;
        layout = 1;
        break;
    case 1:
        line = D_8007ED10;
        layout = 0;
        break;
    case 2:
        line = D_8007ED30;
        layout = 2;
        break;
    case 3:
        layout = 2;
        line = D_8007ED50;
        break;
    }
    while (line->x != -1) {
        x = line->x;
        y = line->y;
        text = line->text;
        while (*text != 255) {
            glyph = *text++;
            if (glyph) {
                sprite = (SprtPrim *)D_1F800164;
                sprite->len = 4;
                sprite->code = 0x65;
                SetSemiTrans(sprite, 0);
                sprite->x = x;
                sprite->y = y;
                sprite->u = D_8007EC94[glyph][0];
                sprite->v = D_8007EC94[glyph][1];
                sprite->w = 8;
                sprite->h = 16;
                sprite->clut = GetClut(352, 483);
                AddPrim(D_1F8001E0 + 4, sprite);
                D_1F800164 += sizeof(SprtPrim);
            }
            x += 8;
        }
        line++;
    }
    mode = D_1F800164;
    page = GetGraphType() == 1 || GetGraphType() == 2 ? 36 : 20;
    SetDrawMode(mode, 0, 0, page, 0);
    AddPrim(D_1F8001E0 + 4, mode);
    D_1F800164 += 12;
    tile = (TilePrim *)D_1F800164;
    switch (layout) {
    case 0:
        tile->x = 116;
        tile->y = 72 + D_8009C10B[0] * 16;
        tile->w = 80;
        tile->h = 16;
        break;
    case 1:
        tile->x = 132;
        tile->y = 72 + D_8009C10B[0] * 16;
        tile->w = 56;
        tile->h = 16;
        break;
    case 2:
        tile->x = 120 + D_8009C10B[0] * 52;
        tile->y = 104;
        tile->w = 24;
        tile->h = 16;
        break;
    }
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 255;
    tile->g = 255;
    tile->b = 0;
    AddPrim(D_1F8001E0 + 4, tile);
    D_1F800164 += sizeof(TilePrim);
    frame = &((SprFrameRef *)D_1F8002D8)[*D_800123E4[layout]];
    count = frame->unk0;
    part = (u8 *)D_1F8002D8 + frame->off;
    do {
        quad = (MenuQuad *)D_1F800164;
        quad->len = 9;
        quad->code = 0x2D;
        SetSemiTrans(quad, 1);
        *(u32 *)&quad->uv0 = *(u32 *)part;
        *(u32 *)&quad->uv1 = *(u32 *)(part + 4);
        quad->uv2 = *(u32 *)(part + 8);
        quad->uv3 = *(u32 *)(part + 12);
        quad->tpage = 20;
        quad->x0 = D_8007ED98[layout].x + (s8)part[14];
        quad->y0 = D_8007ED98[layout].y + (s8)part[15];
        width = part[10];
        quad->x2 = quad->x0;
        quad->x1 = quad->x0 + width;
        quad->y1 = quad->y0;
        quad->y2 = quad->y0 + part[11];
        quad->x3 = quad->x1;
        quad->y3 = quad->y2;
        quad->clut = GetClut(352, 485);
        quad->tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 36 : 20;
        AddPrim(D_1F8001E0 + 4, quad);
        D_1F800164 += sizeof(MenuQuad);
        part += 16;
    } while (--count);
}

/* Draw a full-screen fade tile in gray or blue between two draw-mode packets. */
void func_8004FB54(s32 shade) {
    u8 *mode = D_1F800164;
    TilePrim *tile;
    s32 tpage;

    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(D_1F8001E0 + 16, mode);
    D_1F800164 += 12;
    tile = (TilePrim *)D_1F800164;
    tile->x = 0;
    tile->y = 0;
    tile->w = 320;
    tile->h = 240;
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    if (D_8009BCA4 == 2) {
        tile->r = 0;
        tile->g = 0;
        tile->b = shade;
    } else {
        tile->r = shade;
        tile->g = shade;
        tile->b = shade;
    }
    AddPrim(D_1F8001E0 + 16, tile);
    D_1F800164 += sizeof(TilePrim);
    mode = D_1F800164;
    if (D_1F8003D1 == 1 || D_8009BCA4 == 1 || D_8009BCA4 == 2) {
        tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 0x80 : 0x20;
    } else {
        tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 0x100 : 0x40;
    }
    SetDrawMode(mode, 0, 0, tpage, 0);
    AddPrim(D_1F8001E0 + 16, mode);
    D_1F800164 += 12;
}

/* Builds four 2D points from polar coordinates (func_8002296C/func_8002293C are probably
 * cos/sin-scaled lookups): p[0..1] at angle+0x140, p[2..3] at angle+0xC0 (radius r/2), and
 * p[4..7] = those points offset by the vector (angle, len). Probably a rotated quad. */
void func_8004FD28(s16 *p, s32 angle, s16 r, s16 len) {
    u32 ang = angle & 0xFF;
    s32 a;
    s32 h;
    s16 dx, dy;
    a = (ang + 0x140) & 0xFF;
    h = r >> 1;
    p[0] = func_8002296C(a, h);
    p[1] = func_8002293C(a, h);
    a = (ang + 0xC0) & 0xFF;
    p[2] = func_8002296C(a, h);
    p[3] = func_8002293C(a, h);
    dx = func_8002296C(ang, len);
    dy = func_8002293C(ang, len);
    p[4] = p[0] + dx;
    p[5] = p[1] + dy;
    p[6] = p[2] + dx;
    p[7] = p[3] + dy;
}

/* Update one or both trail quads, or clear their corners for other modes. */
void func_8004FE24(obj, x, y)
    Obj *obj;
    s16 x, y;
{
    TrailQuads *queue = (TrailQuads *)D_8009B6A0;

    switch (queue->mode) {
    case 1:
        {
            TrailQuads *trail = (TrailQuads *)D_8009B6A0;
            s16 *p;

            trail->angle[0] = (*(s16 *)&obj->unkAA + 128) & 255;
            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = func_8002296C(a, 8);
                corners[1] = func_8002293C(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = func_8002296C(a, 8);
                corners[3] = func_8002293C(a, 8);
                dx = func_8002296C(ang, len);
                dy = func_8002293C(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)D_8009B6A0;
            trail->origin[0].x = x;
            trail->origin[0].y = y;
            p = trail->points[0];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        return;
    case 2:
        {
            TrailQuads *trail = (TrailQuads *)D_8009B6A0;
            s16 *p;

            trail->angle[1] = (*(s16 *)&obj->unkAA + 128) & 255;
            {
                s16 *corners = trail->points[1];
                s32 angle = trail->angle[1];
                s16 len = trail->length[1];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = func_8002296C(a, 8);
                corners[1] = func_8002293C(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = func_8002296C(a, 8);
                corners[3] = func_8002293C(a, 8);
                dx = func_8002296C(ang, len);
                dy = func_8002293C(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)D_8009B6A0;
            trail->origin[1].x = x;
            trail->origin[1].y = y;
            p = trail->points[1];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        {
            TrailQuads *trail = (TrailQuads *)D_8009B6A0;
            s16 *p;

            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = func_8002296C(a, 8);
                corners[1] = func_8002293C(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = func_8002296C(a, 8);
                corners[3] = func_8002293C(a, 8);
                dx = func_8002296C(ang, len);
                dy = func_8002293C(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)D_8009B6A0;
            p = trail->points[0];
            p[0] += trail->origin[0].x;
            p[2] += trail->origin[0].x;
            p[4] += trail->origin[0].x;
            p[6] += trail->origin[0].x;
            p[1] += trail->origin[0].y;
            p[3] += trail->origin[0].y;
            p[5] += trail->origin[0].y;
            p[7] += trail->origin[0].y;
        }
        return;
    case 3:
        {
            TrailQuads *trail = (TrailQuads *)D_8009B6A0;
            s16 *p;

            trail->angle[0] = (*(s16 *)&obj->unkAA + 128) & 255;
            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = func_8002296C(a, 8);
                corners[1] = func_8002293C(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = func_8002296C(a, 8);
                corners[3] = func_8002293C(a, 8);
                dx = func_8002296C(ang, len);
                dy = func_8002293C(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)D_8009B6A0;
            trail->origin[0].x = x;
            trail->origin[0].y = y;
            p = trail->points[0];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        {
            TrailQuads *trail = (TrailQuads *)D_8009B6A0;
            s16 *p;

            {
                s16 *corners = trail->points[1];
                s32 angle = trail->angle[1];
                s16 len = trail->length[1];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = func_8002296C(a, 8);
                corners[1] = func_8002293C(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = func_8002296C(a, 8);
                corners[3] = func_8002293C(a, 8);
                dx = func_8002296C(ang, len);
                dy = func_8002293C(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)D_8009B6A0;
            p = trail->points[1];
            p[0] += trail->origin[1].x;
            p[2] += trail->origin[1].x;
            p[4] += trail->origin[1].x;
            p[6] += trail->origin[1].x;
            p[1] += trail->origin[1].y;
            p[3] += trail->origin[1].y;
            p[5] += trail->origin[1].y;
            p[7] += trail->origin[1].y;
        }
        return;
    }
    {
        /* Keep the fallback pointer in s2 and the length in s3, opposite the active cases. */
        TrailQuads *clear;
        s16 *p;
        register TrailQuads *current __asm__("$18") = (TrailQuads *)D_8009B6A0;
        current->angle[0] = (*(s16 *)&obj->unkAA + 128) & 255;
        {
            s16 *corners = current->points[0];
            s32 angle = current->angle[0];
            s16 len = current->length[0];
            u32 ang = angle & 0xFF;
            s32 a;
            s16 dx, dy;

            a = (ang + 0x140) & 0xFF;
            corners[0] = func_8002296C(a, 8);
            corners[1] = func_8002293C(a, 8);
            a = (ang + 0xC0) & 0xFF;
            corners[2] = func_8002296C(a, 8);
            corners[3] = func_8002293C(a, 8);
            dx = func_8002296C(ang, len);
            dy = func_8002293C(ang, len);
            corners[4] = corners[0] + dx;
            corners[5] = corners[1] + dy;
            corners[6] = corners[2] + dx;
            corners[7] = corners[3] + dy;
        }
        clear = (TrailQuads *)D_8009B6A0;
        p = clear->points[0];
        p[0] = p[2] = p[4] = p[6] = 0;
        p[1] = p[3] = p[5] = p[7] = 0;
        p = clear->points[1];
        p[0] = p[2] = p[4] = p[6] = 0;
        p[1] = p[3] = p[5] = p[7] = 0;
    }
}

/* Decrement the s16 timer at +0x98 by a1, clamping at 0. */
void func_800505B0(u8 *p, u8 a1) {
    if (*(s16 *)(p + 0x98) != 0) {
        *(s16 *)(p + 0x98) -= a1;
        if (*(s16 *)(p + 0x98) <= 0) {
            *(s16 *)(p + 0x98) = 0;
        }
    }
}

/* Classify a contact, updating the source and recording eligible targets. */
u32 func_800505E8(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s32 result; /* The source kind must be 0, 1 or 4 through 10. */
    s32 *contact;

    switch (a->unk2) {
    case 0:
        result = 1;
        a->unk0 = 2;
        a->unkA5 = 0;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 1:
        result = 0;
        a->unkA5 = 0;
        a->unk0 = 2;
        a->unk4 = 2;
        a->unk5 = 0;
        a->unk6 = 0;
        break;
    case 10:
        result = 7;
        a->unk6A = 1;
        a->unk0 = 2;
        break;
    case 4:
        result = 0;
        a->unk0 = 2;
        a->unk4 = 2;
        a->unkA5 = 0;
        a->unk5 = 1;
        a->unk6 = 0;
        break;
    case 5:
    case 6:
    case 7:
        result = a->unk2 - 1;
        a->unk6A = 1;
        a->unk0 = 2;
        if ((b->unk1C & 0x7F) == 4) {
            S16(a, 0xA8) = 0x4FF;
        }
        break;
    case 8:
        result = 2;
        contact = &D_8009BC9C;
        b->unk68 = 0;
        *contact = 0;
        a->unkA5 = 0;
        a->unk0 = 2;
        if (S16(a, 0xA8) > 0x500) {
            S16(a, 0xA8) = 0x4FF;
        }
        if ((b->unk1C & 0x7F) == 4) {
            switch (b->unk2) {
            case 0x24:
                D_8009BC9C = (s32)b;
                b->unk68 = 1;
                a->unk69 = 1;
                a->x.h.i = b->x.h.i;
                a->y.h.i = b->y.h.i + 18;
                break;
            case 2:
            case 4:
            case 5:
            case 0x1D:
                D_8009BC9C = (s32)b;
                /* fall through */
            case 3:
            case 6:
            case 11:
            case 0x39:
                b->unk68 = 1;
                a->unk69 = 1;
                if (a->y.h.i < b->y.h.i) {
                    a->y.h.i = b->y.h.i + 4;
                }
                break;
            default:
                a->unk69 = 0;
                break;
            }
        } else if ((b->unk1C & 0x7F) == 2) {
            switch (b->unk2) {
            case 0x38:
                if (!b->unk3) {
                    a->unk69 = 0;
                    break;
                }
                *contact = (s32)b;
                a->x.h.i = b->x.h.i;
                a->y.h.i = b->y.h.i + 8;
                /* fall through */
            case 0xE:
                b->unk68 = 1;
                a->unk69 = 1;
                break;
            default:
                a->unk69 = 0;
                break;
            }
        } else {
            a->unk69 = 0;
        }
        break;
    case 9:
        result = 3;
        D_8009BC9C = 0;
        a->unkA5 = 0;
        a->unk0 = 2;
        if (S16(a, 0xA8) > 0x500) {
            S16(a, 0xA8) = 0x4FF;
        }
        if ((b->unk1C & 0x7F) == 4) {
            switch (b->unk2) {
            case 0x24:
            case 2:
            case 4:
            case 5:
            case 0x1D:
                D_8009BC9C = (s32)b;
                /* fall through */
            case 3:
            case 6:
            case 11:
            case 0x39:
                b->unk68 = 1;
                a->unk69 = 1;
                if (a->y.h.i < b->y.h.i) {
                    a->y.h.i = b->y.h.i + 4;
                }
                break;
            default:
                a->unk69 = 0;
                break;
            }
        } else if ((b->unk1C & 0x7F) == 2) {
            switch (b->unk2) {
            case 0xE:
                b->unk68 = 1;
                a->unk69 = 1;
                break;
            default:
                a->unk69 = 0;
                break;
            }
        } else {
            a->unk69 = 0;
        }
        break;
    }
    if (a->unk2 != 1 && a->unk98 == 2) {
        result += 6;
    }
    return result;
}

/* Apply a contact response and suppress the effect for kind 13. */
s32 func_800508E4(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 7:
        result = 1;
        break;
    case 4:
    case 5:
    case 10:
        result = 1;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 0:
    case 3:
    case 9:
        result = 2;
        break;
    case 13:
        b[0x68] = 0;
        result = -1;
        break;
    case 6:
    case 11:
    case 12:
        result = 2;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }

    if (result < 0) {
        result = 0;
    } else {
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    }
    return result;
}

/* Map each of the fourteen contact kinds to a reaction code. */
s32 func_800509F4(u8 *a, u8 *b) {
    s32 result;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 4:
        result = 1;
        break;
    case 5:
        result = 2;
        break;
    case 7:
    case 10:
        result = 3;
        break;
    case 11:
        result = 4;
        break;
    case 3:
    case 6:
    case 9:
    case 12:
        result = 5;
        break;
    case 0:
        result = 6;
        break;
    case 13:
        result = 7;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8(6);
        break;
    }
    return result;
}

/* Select a contact reaction and skip the effect for kind 13 on type 4. */
s32 func_80050AD0(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        result = 1;
        break;
    case 13:
        if ((b[0x1C] & 0x7F) == 4) {
            b[0x68] = 0;
            return result;
        }
        /* fall through */
    case 0:
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
        result = 2;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }
    func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
    func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    return result;
}

/* Select a contact reaction, effect and sound, leaving kind 0 silent. */
s32 func_80050BBC(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 0:
        result = 2;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
        result = 2;
        /* fall through */
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        func_8001FFE8(7);
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8(6);
        break;
    }
    return result;
}

/* Reset the target timer on reaction 2 and play the contact effect. */
s32 func_80050C94(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 0:
        result = 2;
        S16(b, 0x98) = 0;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        func_8001FFE8(7);
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
        result = 2;
        func_8001FFE8(7);
        S16(b, 0x98) = 0;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8(6);
        break;
    }
    return result;
}

/* Reduce or clear the target timer according to the contact kind. */
s32 func_80050D80(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 4:
        func_8001FFE8(7);
        if (S16(b, 0x98)) {
            S16(b, 0x98)--;
        }
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        b[0x68] = 0;
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8(6);
        break;
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        func_8001FFE8(7);
        S16(b, 0x98) = 0;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 5:
        func_8001FFE8(7);
        S16(b, 0x98) -= 2;
        if (S16(b, 0x98) < 0) {
            S16(b, 0x98) = 0;
        }
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 0:
        S16(b, 0x98) = 0;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    }
    return result;
}

/* Update the contact timer and return 2 when kinds 0, 9 or 12 clear it. */
s32 func_80050EA0(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 9:
    case 12:
        func_8001FFE8(7);
        /* fall through */
    case 0:
        result = 2;
        S16(b, 0x98) = 0;
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 1:
    case 4:
    case 5:
        func_8001FFE8(6);
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        b[0x68] = 0;
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8(6);
        break;
    case 3:
    case 6:
    case 7:
    case 10:
    case 13:
        func_8001FFE8(7);
        if (S16(b, 0x98)) {
            S16(b, 0x98)--;
        }
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 11:
        func_8001FFE8(7);
        S16(b, 0x98) -= 2;
        if (S16(b, 0x98) < 0) {
            S16(b, 0x98) = 0;
        }
        func_800224FC(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    }
    return result;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 func_80050FE0(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Resolve a box hit horizontally or put the source on the upper edge. */
s16 func_80051090(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height, top;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk70 + a->unk70;
    if ((u16)(dy + height) > a->unk72 + b->unk72) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = (b->unk72 - b->unk70) + (a->unk72 - a->unk70);
        y = height;
    }
    if (x - dx < y - dy || height > 0) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unkA6 = width < 0 ? 2 : 3;
        return 2;
    }
    if (a->unk9C & 1) {
        return 0;
    }
    a->unkB0 = 0;
    top = b->y.h.i - (b->unk70 + a->unk70);
    a->y.h.frac = 0;
    a->unk69 = 1;
    a->unk7E = 0;
    a->y.h.i = top;
    b->unk69 = 1;
    return 1;
}

/* Separate an overlapping pair along the axis with less penetration. */
s16 func_80051284(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk70 + a->unk70;
    if ((u16)(dy + height) > a->unk72 + b->unk72) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = (b->unk72 - b->unk70) + (a->unk72 - a->unk70);
        y = height;
    }
    if (x - dx < y - dy) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unkA6 = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->unk9C & 1) {
            return 0;
        }
        a->y.h.i = b->y.h.i + height;
        a->unkB0 = 0;
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->unk7E = 0;
        b->unk69 = 1;
        return 1;
    }
    a->y.h.i = b->y.h.i + height;
    if (a->unk7E < 0) {
        a->unk7E = 0;
    }
    return 3;
}

/* Return the side of least overlap, or -1 when the boxes do not meet. */
s32 func_80051488(Obj *a, Obj *b) {
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return -1;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk70 + a->unk70;
    if ((u16)(dy + height) > a->unk72 + b->unk72) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = (bw - bx) + (aw - ax);
    }
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (b->unk72 - b->unk70) + (a->unk72 - a->unk70);
    }
    if (width - dx < height - dy) {
        return x >= 0;
    }
    if (y <= 0) {
        return 3;
    }
    return 2;
}

/* Classify a contact using the target facing and the source's extra X margin. */
s32 func_80051604(Obj *a, Obj *b) {
    s16 dx, dy, x, y;
    s16 bx, bw, width, height;
    s16 margin, depth;

    margin = a->unk44->h.i - b->unk44->h.i + 45;
    if ((u16)margin >= 91) {
        return -1;
    }
    if (b->unk2E & 1) {
        bx = b->unk6E - b->unk6C;
    } else {
        bx = b->unk6C;
    }
    margin = a->unkAC == 1;
    width = margin + (bx + a->unk6C);
    dx = a->unk40->h.i - b->unk40->h.i;
    bw = b->unk6E;
    if ((u16)(dx + width) > bw + a->unk6E + margin * 2) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk70 + a->unk70;
    if ((u16)(dy + height) > a->unk72 + b->unk72) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        if (b->unk2E & 1) {
            bx = b->unk6C;
        } else {
            bx = bw - b->unk6C;
        }
        width = margin + (bx + (a->unk6E - a->unk6C));
    }
    depth = width - dx;
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (a->unk72 - a->unk70) + (b->unk72 - b->unk70);
    }
    dy = height - dy;
    if (y <= 5) {
        if (depth < dy) {
            return x >= 0;
        }
        return 2;
    }
    if (depth >= dy) {
        return 3;
    }
    return x >= 0;
}

/* Prioritize shallow upper-edge contacts before checking the sides. */
s32 func_80051804(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height;
    u16 test;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk70 + a->unk70;
    test = dy + height;
    if (test > a->unk72 + b->unk72) {
        return 0;
    }
    /* Keep this shallow contact test separate from the full overlap test. */
    if ((u16)(height - (s16)-dy) < 12) {
        if (a->unk9C & 1) {
            return 0;
        }
        a->unkB0 = 0;
        goto upperEdge;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unkA6 = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->unk9C & 1) {
            return 0;
        }
        a->unkB0 = 0;
upperEdge:
        /* Bind all three loads so the source height stays after the contact reset. */
        {
            register u32 targetHeight __asm__("v0") = (u16)b->unk70;
            register u32 targetY __asm__("v1") = (u16)b->y.h.i;
            register u32 sourceHeight __asm__("a0") = (u16)a->unk70;
            top = targetY - (targetHeight + sourceHeight);
        }
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->unk7E = 0;
        a->y.h.i = top;
        b->unk69 = 3;
        if (a->unk9C & 2) {
            b->unk69 = 1;
        }
        return 1;
    }
    a->y.h.i = b->y.h.i + ((b->unk72 - b->unk70) + (a->unk72 - a->unk70));
    if (a->unk7E < 0) {
        a->unk7E = 0;
    }
    return 3;
}

/* Separate side contacts and choose a horizontal impulse on upper-edge hits. */
s32 func_80051A18(Obj *a, Obj *b) {
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 by, ay, bh, ah;
    s16 width, height;
    u16 test;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    test = dy + (b->unk70 + a->unk70);
    if (test > a->unk72 + b->unk72) {
        return 0;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unkA6 = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->unk9C & 1) {
            a->unk40->h.i = b->unk40->h.i + width;
            return 2;
        }
        top = b->y.h.i - (b->unk70 + a->unk70);
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->y.h.i = top;
        b->unk69 = 1;
        if (originalX >= 0) {
            a->unkBE = 8;
            a->unkB0 = 2;
        } else {
            a->unkBE = 9;
            a->unkB0 = -2;
        }
        return 1;
    }
    bh = b->unk72;
    by = b->unk70;
    ah = a->unk72;
    ay = a->unk70;
    if ((bh - by) + (ah - ay) - dy < 5) {
        height = (bh - by) + (ah - ay);
        a->y.h.i = b->y.h.i + height;
        if (a->unk7E < 0) {
            a->unk7E = 0;
            b->unk69 = 1;
            if (b->unk2 == 5) {
                b->unk69 = 4;
            }
        }
        return 3;
    }
    a->unk40->h.i = b->unk40->h.i + width;
    a->unkA6 = width < 0 ? 2 : 3;
    return 2;
}

/* Overlap test of a against solid b; on contact pushes a out along x to b's left or right edge,
 * sets a+0xA6 to the side (2 = left, 3 = right) and returns 2; returns 0 if no contact. */
s32 func_80051C98(u8 *a, u8 *b) {
    s32 pad[1];
    u16 bw, aw, sw;
    u16 dx;
    s16 be, ae;
    s16 d;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    bw = A16(b, 0x6C);
    aw = A16(a, 0x6C);
    sw = bw + aw;
    be = S16(b, 0x6E);
    ae = S16(a, 0x6E);
    if ((u16)(dx + sw) > be + ae) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dx < 0) {
        d = -sw;
    } else {
        d = (be - bw) + (ae - aw);
    }
    A16(PTR(a, 0x40), 2) = A16(PTR(b, 0x40), 2) + d;
    a[0xA6] = d < 0 ? 2 : 3;
    return 2;
}

/* Overlap of a against platform b along z: if a is at/below b's front (dz <= 0) and a's flag
 * 0x9C bit0 is clear, snaps a to b's near z edge, clears a's z-velocity fields (+0x14, +0x7E, +0xB0),
 * marks both +0x69 and returns 1; if a is beyond, pushes a to b's far edge, clamps +0x7E >= 0 and
 * returns 3. Returns 0 if no overlap. */
s32 func_80051DA4(u8 *a, u8 *b) {
    s32 pad[1];
    u16 dz, bd, ad, bz;
    s16 be, ae;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    dz = A16(a, 0x16) - A16(b, 0x16);
    bz = A16(b, 0x16);
    bd = A16(b, 0x70);
    ad = A16(a, 0x70);
    be = S16(b, 0x72);
    ae = S16(a, 0x72);
    if ((u16)(dz + (bd + ad)) > ae + be) {
        return 0;
    }
    if ((s16)dz <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        S16(a, 0xB0) = 0;
        dz = A16(b, 0x16) - (A16(b, 0x70) + A16(a, 0x70));
        S16(a, 0x14) = 0;
        a[0x69] = 1;
        S16(a, 0x7E) = 0;
        A16(a, 0x16) = dz;
        b[0x69] = 1;
        return 1;
    }
    A16(a, 0x16) = bz + ((be - bd) + (ae - ad));
    if (S16(a, 0x7E) < 0) {
        S16(a, 0x7E) = 0;
    }
    return 3;
}

extern s16 D_8007EDD0[][2];

/* Shift the target by its subtype offsets and resolve contact in a wider, shorter box. */
void func_80051EE0(Obj *a, Obj *b) {
    s16 *offset;
    s16 offX, offY;
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 width;
    u16 test;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return;
    }
    offset = D_8007EDD0[b->unkC];
    offX = *offset++;
    offY = *offset;
    dx = a->unk40->h.i - (b->unk40->h.i + offX);
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax + 8;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > (bw + 16) + aw) {
        return;
    }
    dy = a->y.h.i - (b->y.h.i + offY);
    test = dy - 8 + (b->unk70 + a->unk70);
    if (test > a->unk72 + b->unk72 - 16) {
        return;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx + 8) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = width + (b->unk40->h.i + offX);
        return;
    }
    if (dy < 5) {
        if (a->unk9C & 1) {
            return;
        }
        top = (s16)(b->y.h.i + offY + 8) - (b->unk70 + a->unk70);
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->y.h.i = top;
        b->unk69 = 1;
        if (originalX >= 0) {
            a->unkBE = 8;
            a->unkB0 = 2;
        } else {
            a->unkBE = 9;
            a->unkB0 = -2;
        }
        return;
    }
    a->y.h.i = b->y.h.i + offY + ((b->unk72 - b->unk70) + (a->unk72 - a->unk70));
    if (a->unk7E < 0) {
        a->unk7E = 0;
    }
}

/* Clears b+0x69, then on overlap: unless b's type (+2) is 0x26 set a+0xA0 = 4; set b+0x69 = 1. */
void func_80052100(u8 *a, u8 *b) {
    s16 hit;

    b[0x69] = 0;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        if (b[2] != 0x26) {
            a[0xA0] = 4;
        }
        b[0x69] = 1;
    }
}

/* Clear b's contact flag, then set both objects' contact state if they overlap. */
void func_800521E0(u8 *a, u8 *b) {
    s16 hit;

    b[0x69] = 0;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        a[0xA8] = 3;
        a[0xA0] = 1;
        b[0x69] = 1;
    }
}

/* Wrapper for func_80051090. */
void func_800522B4(void *a0, void *a1) {
    func_80051090(a0, a1);
}

/* Collision handler: if func_80051488 reports 3 and a is in state 1, grab b (b->state=2) and set a state 2 with link a+0xE4=b. */
void func_800522D4(u8 *a0, u8 *a1) {
    s16 r = func_80051488((Obj *)a0, (Obj *)a1);
    if (r != -1 && r == 3 && a0[0xAC] == 1) {
        a1[0] = 2;
        a1[4] = 2;
        a1[5] = 0;
        a1[6] = 0;
        a1[0x69] = 0;
        *(u8 **)(a0 + 0xE4) = a1;
        a0[0xAC] = 2;
    }
}

/* Overlap test between a and b (same box test as func_80052624); on hit sets a+0x6A=1 and puts b into state 4/2. Probably: b was hit or collected. */
void func_80052350(u8 *a, u8 *b) {
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        a[0x6A] = 1;
        b[0] = 4;
        b[4] = 2;
        b[5] = 0;
        b[6] = 0;
    }
}

/* Classify a hit by X side for a shallow overlap or by Y side otherwise. */
s32 func_8005242C(u8 *first, u8 *second) {
    Obj *a = (Obj *)first;
    Obj *b = (Obj *)second;
    s16 dx, dy, x, width;
    u16 test;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return -1;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    width = b->unk6C + a->unk6C;
    if ((u16)(dx + width) > b->unk6E + a->unk6E) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    test = dy + (b->unk70 + a->unk70);
    if (test > a->unk72 + b->unk72) {
        return -1;
    }
    D_1F80019E = 0;
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = (b->unk6E - b->unk6C) + (a->unk6E - a->unk6C);
    }
    if ((u16)(width - dx) < 4) {
        return x >= 0;
    }
    if (dy <= 0) {
        return 3;
    }
    return 2;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). On overlap clears D_1F80019E and returns 1 if a is right of b (else 0); -1 if no overlap. */
s32 func_80052558(u8 *a, u8 *b) {
    s32 dx;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) <= S16(a, 0x72) + S16(b, 0x72)) {
        D_1F80019E = 0;
        return (s16)dx >= 0;
    }
    return -1;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap, -1 otherwise. */
s32 func_80052624(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return -1;
    }
    return 1;
}

/* Box overlap test like func_80052624, but if b's flag bit (+0x2E & 1) is set b's x offset is
 * mirrored (0x6E-0x6C). Returns 1 on overlap, -1 otherwise. */
s32 func_800526E4(u8 *a, u8 *b) {
    u16 ox;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    if (A16(b, 0x2E) & 1) {
        ox = A16(b, 0x6E) - A16(b, 0x6C);
    } else {
        ox = A16(b, 0x6C);
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (ox + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return -1;
    }
    return 1;
}

/* Apply the contact response after shifting the box by the subtype offsets. */
void func_800527C8(u8 *a, u8 *b) {
    s16 *offset;
    s16 x, y;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 45) >= 91) {
        return;
    }
    offset = D_8007EDD0[b[0xC]];
    x = *offset++;
    y = *offset;
    if ((u16)(A16(PTR(a, 0x40), 2) - (A16(PTR(b, 0x40), 2) + x) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return;
    }
    if ((u16)(A16(a, 0x16) - (A16(b, 0x16) + y) - 4 + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72) - 4) {
        return;
    }
    {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (func_800505E8(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
    }
    D_1F80019E = 0;
}

/* Set the target facing and contact byte after a successful side hit. */
void func_800529A8(u8 *a, u8 *b) {
    s32 result;
    s32 contact;
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            D_1F80019E = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("s3") = 1;

                side = right;
            }
        }
    }

    if (side < 0) {
        return;
    }
    result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        result = 1;
        break;
    case 13:
        if ((b[0x1C] & 0x7F) == 4) {
            b[0x68] = 0;
            contact = result;
            goto setFacing;
        }
        /* fall through */
    case 0:
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
        result = 2;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }
    func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
    func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    contact = result;
setFacing:
    if (contact && a[2] != 10) {
        b[0x68] = S16(a, 0x98);
        S16(b, 0x2E) = side & 1;
    }
}

/* Apply the contact reaction and update the target facing or placement. */
void func_80052B88(Obj *a, Obj *b) {
    s32 placed;
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = -1;
    } else {
        hit = 1;
    }
    if (hit < 0) {
        return;
    }
    func_80050BBC((u8 *)a, (u8 *)b);
    if (a->unk2 == 10) {
        return;
    }
    if ((u8)(a->unk2 - 5) < 3) {
        Obj *effect = func_800183E4();

        if (effect) {
            effect->unk0 = 2;
            effect->unk2 = 0x5B;
            effect->unk90 = a;
            effect->unk94 = b;
            b->unk0 = 5;
            b->unk40->h.i = a->unk40->h.i + ((D_1F80019E & 3) << 2);
            b->y.h.i = a->y.h.i;
            b->unk44->h.i = a->unk44->h.i;
            placed = 1;
        } else {
            placed = 0;
        }
        if (placed) {
            D_1F80019E = 0;
            return;
        }
    }
    b->unk68 = 1;
    if (a->unk2 == 1) {
        b->unk2E = a->unk2E & 1;
    } else if (a->unk2E < 6) {
        b->unk2E = a->unk2E & 1;
    } else {
        b->unk2E = 2;
    }
    D_1F80019E = 0;
}

void func_8011EDBC(u8 *, u8 *);

/* Select the target state on contact, with a separate handler for stage 3, ID 4. */
void func_80052D5C(u8 *a, u8 *b) {
    s16 hit;

    if (D_8009BCC8 == 3 && b[3] == 4) {
        func_8011EDBC(a, b);
        return;
    }
    do {
        u16 ox;

        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
            hit = -1;
            break;
        }
        if (A16(b, 0x2E) & 1) {
            ox = A16(b, 0x6E) - A16(b, 0x6C);
        } else {
            ox = A16(b, 0x6C);
        }
        if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (ox + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            hit = -1;
            break;
        }
        hit = 1;
    } while (0);
    if (hit != -1) {
        S16(b, 0x7A) = A16(a, 0x2E) & 1;
        switch (func_80050C94(a, b)) {
        case 0:
            break;
        case 1:
            b[0] = 3;
            b[4] = 2;
            b[5] = 0;
            b[6] = 0;
            break;
        default:
            func_800E92D4(500, S16(b, 0x12), S16(b, 0x16), S16(b, 0x1A));
            b[0] = 2;
            A16(b, 0x2E) = 1 - (A16(a, 0x2E) & 1);
            b[4] = 2;
            b[5] = 2;
            b[6] = 0;
            break;
        }
        D_1F80019E = 0;
    }
}

/* Apply a contact when the side test finds an overlap. */
void func_80052F20(u8 *a, u8 *b) {
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            D_1F80019E = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("v0") = 1;

                side = right;
            }
        }
    }
    if (side >= 0) {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (func_800505E8(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
    }
}

/* Apply a box contact and stop the scan on overlap. */
void func_800530F0(u8 *a, u8 *b) {
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = -1;
    } else {
        hit = 1;
    }
    if (hit >= 0) {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (func_800505E8(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
        D_1F80019E = 0;
    }
}

void func_80124B38(Obj *, Obj *);
void func_801233E0(Obj *, Obj *);
void func_8011EC1C(Obj *, Obj *);
void func_8011E254(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_800532B4(Obj *a, Obj *b) {
    switch (D_8009BCC8) {
    case 0:
        func_80124B38(a, b);
        break;
    case 1:
        func_801233E0(a, b);
        break;
    case 3:
        func_8011EC1C(a, b);
        break;
    case 4:
        func_8011E254(a, b);
        break;
    }
}

/* Propagate a side hit to the other two members of the linked group. */
void func_8005334C(u8 *a, u8 *b) {
    u8 *first, *second;
    s32 result;
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            D_1F80019E = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("s3") = 1;

                side = right;
            }
        }
    }

    if (side < 0) {
        return;
    }
    result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (func_800505E8(a, b)) {
    case 1:
    case 7:
        result = 1;
        break;
    case 4:
    case 5:
    case 10:
        result = 1;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 0:
    case 3:
    case 9:
        result = 2;
        break;
    case 13:
        b[0x68] = 0;
        result = -1;
        break;
    case 6:
    case 11:
    case 12:
        result = 2;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }

    if (result < 0) {
        result = 0;
    } else {
        func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        func_8001FFE8((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    }
    if (result) {
        /* The group selector must be 0 or 1. */
        switch (b[3]) {
        case 0:
            first = PTR(b, 0x94);
            second = PTR(first, 0x94);
            break;
        case 1:
            first = PTR(b, 0x90);
            second = PTR(b, 0x94);
            break;
        }
        b[0x68] = side | 2;
        first[0x68] = side | 2;
        second[0x68] = side | 2;
    }
}

void func_801248A0(Obj *, Obj *);
void func_8011E3E4(Obj *, Obj *);
void func_8011FC7C(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_80053588(Obj *a, Obj *b) {
    switch (D_8009BCC8) {
    case 0:
        func_801248A0(a, b);
        break;
    case 4:
        func_8011E3E4(a, b);
        break;
    case 10:
        func_8011FC7C(a, b);
        break;
    }
}

/* Collision handler: like func_800522D4 using func_80051090; also clears D_1F80019E on any hit. */
void func_80053608(u8 *a0, u8 *a1) {
    s16 r = func_80051090(a0, a1);
    if (r != 0) {
        if (a0[0xAC] == 1 && r == 1) {
            a1[0] = 2;
            a1[4] = 2;
            a1[5] = 1;
            a1[6] = 0;
            a1[0x69] = 0;
            *(u8 **)(a0 + 0xE4) = a1;
            a0[0xAC] = 2;
        }
        D_1F80019E = 0;
    }
}

/* Advance the second object on overlap or on an eligible contact. */
void func_8005368C(u8 *a, u8 *b) {
    if (b[0] & 2) {
        s16 hit;

        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
            (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            hit = 0;
        } else {
            hit = 1;
        }
        if (hit) {
            b[0] = 2;
            b[4] = 2;
            b[5] = 7;
        }
    } else {
        s16 contact = func_80051284(a, b);

        if (contact != 0 && contact == 1 && a[0xAC] == 1 && b[0] != 3) {
            b[0] = 6;
            b[4] = 2;
            b[5] = 0;
            PTR(a, 0xE4) = b;
            a[0xAC] = 2;
            func_800224FC(2, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            D_1F80019E = 0;
        }
    }
}

/* Handle subtype 50 by overlap alone, or resolve a box hit and update the source. */
void func_80053808(u8 *a, u8 *b) {
    s16 contact;

    if (a[0x9E] || a[0xC8]) {
        return;
    }
    if (b[0xC] == 50) {
        if (D_8009C12F == 0xFF &&
            (u16)(A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2) + (A16(a, 0x6C) + A16(b, 0x6C))) <= S16(a, 0x6E) + S16(b, 0x6E) &&
            (u16)(A16(a, 0x16) - A16(b, 0x16) + (A16(a, 0x70) + A16(b, 0x70))) <= S16(a, 0x72) + S16(b, 0x72)) {
            a[0xA0] = 1;
            a[0xA8] = 9;
        }
        return;
    }
    contact = func_80051284(a, b);
    if (contact) {
        if (a[0xA6] & 2) {
            a[0xA6] += 2;
        }
        if (contact == 1) {
            if (b[0] & 4) {
                if (a[0xAC] == 1) {
                    b[0] = 2;
                    b[4] = 2;
                    b[5] = 0;
                    b[6] = 0;
                    b[0x69] = 0;
                    PTR(a, 0xE4) = b;
                    a[0xAC] = 2;
                    func_800224FC(2, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                }
                D_1F80019E = 0;
            } else if (S16(PTR(a, 0x40), 2) > S16(PTR(b, 0x40), 2)) {
                a[0xBE] = 8;
                S16(a, 0xB0) = 2;
            } else {
                a[0xBE] = 9;
                S16(a, 0xB0) = -2;
            }
        }
    }
}

void func_801242E8(Obj *, Obj *);
void func_8011F158(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_800539E0(Obj *a, Obj *b) {
    if (D_8009BCC8 == 0) {
        func_801242E8(a, b);
    } else {
        func_8011F158(a, b);
    }
}

void func_80124CC8(Obj *, Obj *);
void func_8011F218(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_80053A1C(Obj *a, Obj *b) {
    if (D_8009BCC8 == 0) {
        func_80124CC8(a, b);
    } else {
        func_8011F218(a, b);
    }
}

void func_80123D24(Obj *, Obj *);
void func_8011EF08(Obj *, Obj *);
void func_8011E170(Obj *, Obj *);
void func_8011F650(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_80053A58(Obj *a, Obj *b) {
    switch (D_8009BCC8) {
    case 0:
        func_80123D24(a, b);
        break;
    case 3:
        func_8011EF08(a, b);
        break;
    case 4:
        func_8011E170(a, b);
        break;
    case 9:
        func_8011F650(a, b);
        break;
    }
}

void func_80123748(Obj *, Obj *);
void func_8011D178(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void func_80053AF0(Obj *a, Obj *b) {
    if (D_8009BCC8 == 1) {
        func_80123748(a, b);
    } else {
        func_8011D178(a, b);
    }
}

/* Call func_80051284; on result 1 push a->0x40 position by b->0x80 << 8. */
void func_80053B30(u8 *a0, u8 *a1) {
    a1[0x69] = 0;
    if (func_80051284(a0, a1) == 1) {
        **(s32 **)(a0 + 0x40) += *(s16 *)(a1 + 0x80) << 8;
    }
}

/* Wrapper for func_80051284. */
void func_80053B94(void *a0, void *a1) {
    func_80051284(a0, a1);
}

/* Resolve vertical overlap, allowing up to eight units before a lower-edge correction. */
s32 func_80053BB4(u8 *a, u8 *b) {
    s32 pad[1]; /* Preserve the collision handler's stack frame. */
    s32 delta;
    /* Keep the Y difference separate from the second height across the overlap test. */
    register u32 dy __asm__("a1");
    u16 top, bd, ad, by;
    s16 be, ae;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) +
              (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    {
        register u32 y __asm__("v0") = A16(a, 0x16);
        dy = y - A16(b, 0x16);
    }
    by = A16(b, 0x16);
    bd = A16(b, 0x70);
    ad = A16(a, 0x70);
    be = S16(b, 0x72);
    ae = S16(a, 0x72);
    {
        register s32 test __asm__("v1") = bd + ad;
        if ((u16)(dy + test) > ae + be) {
            return 0;
        }
    }
    {
        register s32 shifted __asm__("v0") = dy << 16;
        delta = shifted >> 16;
    }
    if (delta <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        S16(a, 0xB0) = 0;
        top = A16(b, 0x16) - (A16(b, 0x70) + A16(a, 0x70));
        S16(a, 0x14) = 0;
        a[0x69] = 1;
        S16(a, 0x7E) = 0;
        A16(a, 0x16) = top;
        b[0x69] = 1;
        return 1;
    }
    if (!a[0x9C]) {
        return 0;
    }
    if (delta < 9) {
        return 3;
    }
    A16(a, 0x16) = by + ((be - bd) + (ae - ad));
    if (S16(a, 0x7E) < 0) {
        S16(a, 0x7E) = 0;
    }
    return 3;
}

/* Dispatch interaction by b[0xC] type: 3 -> func_80053BB4 (conditional), 4 -> func_80051C98, else func_80051284. */
void func_80053D14(u8 *a0, u8 *a1) {
    switch (a1[0xC]) {
    case 3:
        if (D_8009BCC8 == 1 || (D_8009C62B & 0x40)) {
            func_80053BB4(a0, a1);
        }
        break;
    case 4:
        func_80051C98(a0, a1);
        break;
    default:
        func_80051284(a0, a1);
        break;
    }
}

/* Scan active source objects against targets selected by the source kind. */
void func_80053DA0(void) {
    s16 count = D_1F800244;
    Obj **outer = (Obj **)D_1F800218;
    Obj **inner;
    Obj *a, *b;
    s32 mode;

    if (!D_1F800248) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->unk0 & 1) || !a->unkA5) {
            continue;
        }
        inner = (Obj **)D_1F800228;
        mode = a->unk2 >= 5 && a->unk2 <= 7;
        D_1F80019E = D_1F800248;
        while (D_1F80019E) {
            b = *inner++;
            D_1F80019E--;
            switch (mode) {
            case 0:
                if ((b->unk0 & 1) && (b->unk3 == 0 || b->unk3 == 2)) {
                    func_80052B88(a, b);
                }
                break;
            case 1:
                if (b->unk0 != 5 && (b->unk0 & 3)) {
                    func_80052B88(a, b);
                }
                break;
            }
        }
    }
}

void func_8011BEE4(u8 *, u8 *);
void func_8011C334(u8 *, u8 *);
void func_8011C620(Obj *, Obj *);
void func_8011D0E0(Obj *, Obj *);
void func_8011EAF4(Obj *, Obj *);
void func_8011EB3C(Obj *, Obj *);
void func_8011EC28(u8 *, u8 *);
void func_8011F2B4(Obj *, Obj *);
void func_8011F884(Obj *, Obj *);
void func_8011FD70(Obj *, Obj *);
void func_8011FEE4(Obj *, Obj *);
void func_80124DF0(Obj *, Obj *);
void func_80124EC0(Obj *, Obj *);
void func_80124F60(Obj *, Obj *);
void func_80124FC8(Obj *, Obj *);
void func_801250E8(Obj *, Obj *);
void func_8012523C(Obj *, Obj *);
void func_8012533C(Obj *, Obj *);

/* Dispatch active target contacts by type for each enabled source. */
void func_80053F08(void) {
    s16 count = D_1F800244;
    Obj **outer = (Obj **)D_1F800218;
    Obj **inner;
    Obj *a, *b;

    if (!D_1F800246) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->unk0 & 1) || !a->unkA5) {
            continue;
        }
        inner = (Obj **)D_1F80021C;
        D_1F80019E = D_1F800246;
        while (D_1F80019E) {
            b = *inner++;
            D_1F80019E--;
            if (!(b->unk0 & 1)) {
                continue;
            }
            switch (b->unk2) {
            case 0:
                func_8012523C(a, b);
                break;
            case 1:
                func_80124DF0(a, b);
                break;
            case 2:
                func_80052D5C((u8 *)a, (u8 *)b);
                break;
            case 10:
                func_8011FD70(a, b);
                break;
            case 11:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 4:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 14:
                func_80052F20((u8 *)a, (u8 *)b);
                break;
            case 18:
                func_80124F60(a, b);
                break;
            case 6:
                func_801250E8(a, b);
                break;
            case 7:
                func_8005334C((u8 *)a, (u8 *)b);
                break;
            case 8:
                func_80124FC8(a, b);
                break;
            case 30:
                func_8011EAF4(a, b);
                break;
            case 16:
            case 26:
            case 28:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 39:
                func_8011D0E0(a, b);
                break;
            case 17:
                func_8012533C(a, b);
                break;
            case 19:
                func_80124EC0(a, b);
                break;
            case 33:
                func_8011FEE4(a, b);
                break;
            case 40:
                func_8011F2B4(a, b);
                break;
            case 41:
                func_8011EC28((u8 *)a, (u8 *)b);
                break;
            case 56:
                func_8011EB3C(a, b);
                break;
            case 58:
                func_8011F884(a, b);
                break;
            case 59:
            case 60:
            case 61:
            case 62:
            case 63:
            case 64:
            case 65:
            case 66:
                func_8011C620(a, b);
                break;
            case 71:
                func_8011BEE4((u8 *)a, (u8 *)b);
                break;
            case 79:
                func_8011C334((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

void func_8011D25C(u8 *, u8 *);
void func_8011E680(Obj *, Obj *);
void func_8011E6CC(Obj *, Obj *);
void func_8011E768(Obj *, Obj *);
void func_8011E818(u8 *, u8 *);
void func_8011E838(Obj *, Obj *);
void func_8011E8D4(u8 *, u8 *);
void func_8011F634(u8 *, u8 *);
void func_8011FC08(Obj *, Obj *);
void func_801202E0(Obj *, Obj *);
void func_80120710(Obj *, Obj *);
void func_80124BA0(Obj *, Obj *);
void func_80124C1C(u8 *, u8 *);
void func_80124C74(u8 *, u8 *);
void func_80124CCC(Obj *, Obj *);
void func_80124D6C(Obj *, Obj *);
void func_80124E1C(Obj *, Obj *);
void func_801252F4(u8 *, u8 *);

/* Dispatch contact pairs against the active targets in the second queue. */
void func_80054618(void) {
    s16 count = D_1F800244;
    Obj **outer = (Obj **)D_1F800218;
    Obj **inner;
    Obj *a, *b;

    if (!D_1F80024C) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->unk0 & 1) || !a->unkA5) {
            continue;
        }
        inner = (Obj **)D_1F800224;
        D_1F80019E = D_1F80024C;
        while (D_1F80019E) {
            b = *inner++;
            D_1F80019E--;
            if (!(b->unk0 & 1)) {
                continue;
            }
            switch (b->unk2) {
            case 0:
                func_800529A8((u8 *)a, (u8 *)b);
                break;
            case 1:
                func_80124D6C(a, b);
                break;
            case 2:
                func_80124CC8(a, b);
                break;
            case 3:
                func_800527C8((u8 *)a, (u8 *)b);
                break;
            case 4:
                if (D_8009BCC8 == 0) {
                    func_80124CC8(a, b);
                } else {
                    func_8011F218(a, b);
                }
                break;
            case 5:
                func_80124E1C(a, b);
                break;
            case 11:
            case 12:
                func_80124C1C((u8 *)a, (u8 *)b);
                break;
            case 6:
            case 66:
            case 67:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 10:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 20:
                func_80124BA0(a, b);
                break;
            case 21:
                func_80124CCC(a, b);
                break;
            case 15:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            D_1F80019E = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->unk68 = 1;
                        b->unk9E = 0;
                        switch (func_800505E8(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->unk68 = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->unk6A = 1;
                            a->unk0 = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->unk9E = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            func_800224FC(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                func_8001FFE8(6);
                            } else {
                                func_8001FFE8(7);
                            }
                        }
                    }
                }
                break;
            case 28:
                func_8011FC08(a, b);
                break;
            case 29:
                func_8011D25C((u8 *)a, (u8 *)b);
                break;
            case 35:
                func_801252F4((u8 *)a, (u8 *)b);
                break;
            case 40:
                func_8011E8D4((u8 *)a, (u8 *)b);
                break;
            case 31:
                func_8011E818((u8 *)a, (u8 *)b);
                break;
            case 46:
                func_8011F634((u8 *)a, (u8 *)b);
                break;
            case 47:
                func_80124C74((u8 *)a, (u8 *)b);
                break;
            case 36:
                func_8011E680(a, b);
                break;
            case 34:
                func_8011E768(a, b);
                break;
            case 51:
                func_801202E0(a, b);
                break;
            case 52:
                func_8011E838(a, b);
                break;
            case 57:
                func_800530F0((u8 *)a, (u8 *)b);
                break;
            case 49:
                func_80120710(a, b);
                break;
            case 30:
                func_8011E6CC(a, b);
                break;
            }
        }
    }
}

void func_8011BCE0(Obj *, Obj *);
void func_8011C6B4(Obj *, Obj *);
void func_8011D208(Obj *, Obj *);
void func_8011D23C(Obj *, Obj *);
void func_8011DC04(Obj *, Obj *);
void func_8011E660(Obj *, Obj *);
void func_8011E67C(Obj *, Obj *);
void func_8011E748(Obj *, Obj *);
void func_8011E78C(Obj *, Obj *);
void func_8011E868(Obj *, Obj *);
void func_8011E964(Obj *, Obj *);
void func_8011F7C0(Obj *, Obj *);
void func_8011FFA8(Obj *, Obj *);
void func_80120404(Obj *, Obj *);
void func_80123390(u8 *, u8 *);
void func_80123EE0(Obj *, Obj *);
void func_80124054(Obj *, Obj *);
void func_80124200(Obj *, Obj *);
void func_80124240(Obj *, Obj *);
void func_80124260(Obj *, Obj *);
void func_80124280(Obj *, Obj *);
void func_80124318(Obj *, Obj *);
void func_8012437C(Obj *, Obj *);
void func_801243AC(Obj *, Obj *);
void func_801243DC(Obj *, Obj *);
void func_801244E8(Obj *, Obj *);
void func_801245FC(Obj *, Obj *);
void func_801246C4(Obj *, Obj *);
void func_80125FFC(u8 *, u8 *);

/* Dispatch player contacts in the target queue at D_1F800224. */
void func_80054D60(Obj *a) {
    Obj **inner = (Obj **)D_1F800224;
    Obj *b;

    D_1F80019E = D_1F80024C;
    while (D_1F80019E) {
        b = *inner++;
        D_1F80019E--;
        if (!(b->unk0 & 1)) {
            continue;
        }
        switch (b->unk2) {
        case 0:
            func_80051090(a, b);
            break;
        case 1:
            func_80124200(a, b);
            break;
        case 2:
            func_80124280(a, b);
            break;
        case 3:
            func_80051EE0(a, b);
            break;
        case 4:
            if (D_8009BCC8 == 0) {
                func_801242E8(a, b);
            } else {
                func_8011F158(a, b);
            }
            break;
        case 5:
            func_8012437C(a, b);
            break;
        case 6:
            func_801245FC(a, b);
            break;
        case 7:
            switch (D_8009BCC8) {
            case 0:
                func_80123D24(a, b);
                break;
            case 3:
                func_8011EF08(a, b);
                break;
            case 4:
                func_8011E170(a, b);
                break;
            case 9:
                func_8011F650(a, b);
                break;
            }
            break;
        case 9:
            func_80124054(a, b);
            break;
        case 10:
            func_80124318(a, b);
            break;
        case 11:
            func_80051DA4((u8 *)a, (u8 *)b);
            break;
        case 12:
            func_801243AC(a, b);
            break;
        case 20:
            func_80123EE0(a, b);
            break;
        case 21:
            func_801243DC(a, b);
            break;
        case 14:
            func_801244E8(a, b);
            break;
        case 15:
            func_801246C4(a, b);
            break;
        case 23:
            func_80124240(a, b);
            break;
        case 24:
            func_80124260(a, b);
            break;
        case 18:
            func_80123390((u8 *)a, (u8 *)b);
            break;
        case 26:
            {
                s16 hit;

                b->unk69 = 0;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    if (b->unk2 != 38) {
                        ((u8 *)a)[0xA0] = 4;
                    }
                    b->unk69 = 1;
                }
            }
            break;
        case 28:
            func_8011F7C0(a, b);
            break;
        case 29:
            func_8011D23C(a, b);
            break;
        case 35:
            func_80125FFC((u8 *)a, (u8 *)b);
            break;
        case 40:
            func_8011E964(a, b);
            break;
        case 37:
            func_8011E868(a, b);
            break;
        case 38:
            {
                s16 hit;

                b->unk69 = 0;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    if (b->unk2 != 38) {
                        ((u8 *)a)[0xA0] = 4;
                    }
                    b->unk69 = 1;
                }
            }
            break;
        case 31:
            func_8011E78C(a, b);
            break;
        case 56: {
            s16 hit;

            b->unk69 = 0;

            if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (hit) {
                ((u8 *)a)[0xA8] = 3;
                ((u8 *)a)[0xA0] = 1;
                b->unk69 = 1;
            }
            break;
        }
        case 36:
            func_8011E660(a, b);
            break;
        case 34:
            func_8011E748(a, b);
            break;
        case 51:
            func_8011FFA8(a, b);
            break;
        case 52:
            func_8011DC04(a, b);
            break;
        case 59:
            func_8011D208(a, b);
            break;
        case 49:
            func_80120404(a, b);
            break;
        case 66:
            func_8011C6B4(a, b);
            break;
        case 67:
            func_8011BCE0(a, b);
            break;
        case 50:
        case 68:
            {
                b->unk69 = 0;
                if (func_80051284((u8 *)a, (u8 *)b) == 1) {
                    a->unk40->w += b->unk80 << 8;
                }
            }
            break;
        case 69:
            {
                switch (b->unkC) {
                case 3:
                    if (D_8009BCC8 == 1 || (D_8009C62B & 0x40)) {
                        func_80053BB4((u8 *)a, (u8 *)b);
                    }
                    break;
                case 4:
                    func_80051C98((u8 *)a, (u8 *)b);
                    break;
                default:
                    func_80051284((u8 *)a, (u8 *)b);
                    break;
                }
            }
            break;
        case 30:
            func_8011E67C(a, b);
            break;
        }
    }
}

void func_8011BB50(Obj *, Obj *);
void func_8011BC04(Obj *, Obj *);
void func_8011BDA4(Obj *, Obj *);
void func_8011BF60(Obj *, Obj *);
void func_8011C0B0(Obj *, Obj *);
void func_8011C1A8(u8 *, u8 *);
void func_8011C270(Obj *, Obj *);
void func_8011C384(Obj *, Obj *);
void func_8011C47C(Obj *, Obj *);
void func_8011CF54(Obj *, Obj *);
void func_8011D6F8(Obj *, Obj *);
void func_8011E858(Obj *, Obj *);
void func_8011E978(Obj *, Obj *);
void func_8011E984(Obj *, Obj *);
void func_8011EC90(Obj *, Obj *);
void func_8011EE24(Obj *, Obj *);
void func_8011EFD4(Obj *, Obj *);
void func_8011F070(Obj *, Obj *);
void func_8011F490(Obj *, Obj *);
void func_8011F710(Obj *, Obj *);
void func_8011FA14(Obj *, Obj *);
void func_8011FFAC(Obj *, Obj *);
void func_80120278(Obj *, Obj *);
void func_801204C4(Obj *, Obj *);
void func_801235F8(Obj *, Obj *);
void func_80123680(Obj *, Obj *);
void func_8012370C(u8 *, u8 *);
void func_80125274(Obj *, Obj *);
void func_80125354(Obj *, Obj *);
void func_8012543C(Obj *, Obj *);
void func_801254DC(Obj *, Obj *);
void func_80125584(Obj *, Obj *);
void func_80125630(Obj *, Obj *);
void func_801257A8(Obj *, Obj *);
void func_8012589C(Obj *, Obj *);
void func_801259DC(Obj *, Obj *);
void func_80125BB4(Obj *, Obj *);
void func_80125DA8(Obj *, Obj *);
void func_80125EF4(Obj *, Obj *);

/* Dispatch player contacts in the target queue at D_1F80021C when enabled. */
void func_8005548C(Obj *a) {
    Obj **inner;
    Obj *b;

    if (!D_8009BCA2) {
        return;
    }
    inner = (Obj **)D_1F80021C;
    D_1F80019E = D_1F800246;
    while (D_1F80019E) {
        b = *inner++;
        D_1F80019E--;
        if (!(b->unk0 & 1)) {
            continue;
        }
        switch (b->unk2) {
        case 0:
            func_80125630(a, b);
            break;
        case 1:
            func_80125274(a, b);
            break;
        case 2:
            switch (D_8009BCC8) {
            case 0:
                func_80124B38(a, b);
                break;
            case 1:
                func_801233E0(a, b);
                break;
            case 3:
                func_8011EC1C(a, b);
                break;
            case 4:
                func_8011E254(a, b);
                break;
            }
            break;
        /* Separate cases let GCC hoist the state value shared by both paths. */
        case 4:
            {
                s16 r = func_80051090((u8 *)a, (u8 *)b);
                if (r != 0) {
                    if (a->unkAC == 1 && r == 1) {
                        b->unk0 = 2;
                        b->unk4 = 2;
                        b->unk5 = 1;
                        b->unk6 = 0;
                        b->unk69 = 0;
                        *(Obj **)((u8 *)a + 0xE4) = b;
                        a->unkAC = 2;
                    }
                    D_1F80019E = 0;
                }
            }
            break;
        case 27:
            {
                s16 r = func_80051090((u8 *)a, (u8 *)b);
                if (r != 0) {
                    if (a->unkAC == 1 && r == 1) {
                        b->unk0 = 2;
                        b->unk4 = 2;
                        b->unk5 = 1;
                        b->unk6 = 0;
                        b->unk69 = 0;
                        *(Obj **)((u8 *)a + 0xE4) = b;
                        a->unkAC = 2;
                    }
                    D_1F80019E = 0;
                }
            }
            break;
        case 3:
        case 18:
            func_8012543C(a, b);
            break;
        case 6:
            func_80125584(a, b);
            break;
        case 7:
            switch (D_8009BCC8) {
            case 0:
                func_801248A0(a, b);
                break;
            case 4:
                func_8011E3E4(a, b);
                break;
            case 10:
                func_8011FC7C(a, b);
                break;
            }
            break;
        case 8:
            func_801257A8(a, b);
            break;
        case 31:
            if (D_8009BCC8 == 1) {
                func_80123748(a, b);
            } else {
                func_8011D178(a, b);
            }
            break;
        case 9:
            func_801259DC(a, b);
            break;
        case 10:
            func_8011FFAC(a, b);
            break;
        case 11:
            func_80125BB4(a, b);
            break;
        case 14:
            func_8005368C((u8 *)a, (u8 *)b);
            break;
        case 15:
            func_80125DA8(a, b);
            break;
        case 17:
            func_80125EF4(a, b);
            break;
        case 21:
            func_801254DC(a, b);
            break;
        case 19:
            func_8012589C(a, b);
            break;
        case 26:
            func_8011F710(a, b);
            break;
        case 28:
            func_801204C4(a, b);
            break;
        case 23:
            func_80123680(a, b);
            break;
        case 22:
            func_801235F8(a, b);
            break;
        case 29:
            func_8011F070(a, b);
            break;
        case 30:
            func_8011E978(a, b);
            break;
        case 33:
            func_80120278(a, b);
            break;
        case 34:
            func_8012370C((u8 *)a, (u8 *)b);
            break;
        case 40:
            func_8011F490(a, b);
            break;
        case 41:
            func_8011EC90(a, b);
            break;
        case 43:
            func_80125354(a, b);
            break;
        case 36:
            func_8011EFD4(a, b);
            break;
        case 55:
            func_8011EE24(a, b);
            break;
        case 56:
            func_8011E984(a, b);
            break;
        case 57:
            func_8011E858(a, b);
            break;
        case 58:
            func_8011FA14(a, b);
            break;
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
            func_8011C47C(a, b);
            break;
        case 67:
            func_8011C384(a, b);
            break;
        case 70:
            func_8011BB50(a, b);
            break;
        case 71:
            func_8011BDA4(a, b);
            break;
        case 72:
            func_8011BF60(a, b);
            break;
        case 73:
            func_8011C0B0(a, b);
            break;
        case 75:
            func_8011C1A8((u8 *)a, (u8 *)b);
            break;
        case 24:
        case 35:
        case 50:
        case 78:
        case 85:
        case 88:
        case 89:
        case 90:
            func_80053808((u8 *)a, (u8 *)b);
            break;
        case 79:
            func_8011C270(a, b);
            break;
        case 80:
            func_8011BC04(a, b);
            break;
        case 83:
            func_8011D6F8(a, b);
            break;
        case 39:
            func_8011CF54(a, b);
            break;
        case 87:
            func_80051284(a, b);
            break;
        }
    }
}

/* Update queued objects that overlap the supplied object. */
void func_80055A44(u8 *obj) {
    if (*(u8 *)&D_8009BCA0 == 0 && D_8009C618 != 3) {
        void **entry = D_1F800228;

        D_1F80019E = D_1F800248;
        while (D_1F80019E != 0) {
            u8 *other = *entry++;
            s16 hit;

            --D_1F80019E;
            if (!(other[0] & 3)) {
                continue;
            }
            if ((u16)(A16(PTR(obj, 0x44), 2) - A16(PTR(other, 0x44), 2) + 0x2D) >= 0x5B ||
                (u16)((A16(PTR(obj, 0x40), 2) - A16(PTR(other, 0x40), 2)) + (A16(obj, 0x6C) + A16(other, 0x6C))) > S16(obj, 0x6E) + S16(other, 0x6E) ||
                (u16)((A16(obj, 0x16) - A16(other, 0x16)) + (A16(obj, 0x70) + A16(other, 0x70))) > S16(obj, 0x72) + S16(other, 0x72)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (hit) {
                obj[0x6A] = 1;
                other[0] = 4;
                other[4] = 2;
                other[5] = 0;
                other[6] = 0;
            }
        }
    }
}

extern s16 D_80114670[][4];
void func_8011D858(void);
void func_80057044(void);
void func_80056E00(void);
void func_80057188(void);
void func_80125AB4(Obj *);
void func_80053DA0(void);
void func_800574BC(void);

/* Load the player's frame bounds and run the object contact passes. */
void func_80055BA0(void) {
    Obj *player;
    s16 *bounds;

    if (D_1F8001A5) {
        return;
    }
    if (*(s32 *)&D_8009BCC8 == 6) {
        func_8011D858();
        return;
    }
    bounds = D_80114670[D_800A53BC[1]];
    D_800A5404 = *bounds++;
    D_800A5406 = *bounds++;
    D_800A5408 = *bounds++;
    D_800A540A = *bounds++;
    func_80057044();
    func_80056E00();
    func_80057188();
    player = &D_800A5398;
    switch (player->unk0) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 7:
        switch (player->unk9E) {
        case 0:
        case 5:
        case 6:
            func_80054D60(player);
            break;
        }
        func_80055A44((u8 *)player);
        if (!(D_8009BCAA | D_8009BCA7)) {
            func_8005548C(player);
            if (!D_1F8001A4 && D_1F8001D4->unk4C == 1 && D_8009C618 != 3 &&
                player->y.h.i > D_800A38EA + 152) {
                player->unk0 = 5;
                player->unk4 = 2;
                player->unk5 = 3;
                player->unk6 = 0;
            }
        }
        break;
    case 4:
    case 6:
        func_80055A44((u8 *)player);
        if (!(D_8009BCAA | D_8009BCA7)) {
            if (!D_1F8001A4 && D_1F8001D4->unk4C == 1 && D_8009C618 != 3 &&
                player->y.h.i > D_800A38EA + 152) {
                player->unk0 = 5;
                player->unk4 = 2;
                player->unk5 = 3;
                player->unk6 = 0;
            }
        }
        break;
    }
    if (!(D_8009BCAA | D_8009BCA7) && !D_8009BCC8 && D_8009BCCA == 2) {
        func_80125AB4(player);
    }
    func_80053F08();
    func_80053DA0();
    func_80054618();
    func_800574BC();
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 func_80055E0C(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Resolve a shallow side hit or place the source on the upper edge. */
s32 func_80055ED4(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    aw = a->unk6E;
    ax = a->unk6C;
    bx = b->unk6C;
    width = bx + (aw - ax);
    bw = b->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->unk72;
    height = b->unk70 + (ah - a->unk70);
    if ((u16)(dy + height) > ah + b->unk72) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unk9D = width < 0 ? 2 : 3;
        return 2;
    }
    if (a->unk9C & 1) {
        return 0;
    }
    top = b->y.h.i - (b->unk70 + (a->unk72 - a->unk70));
    a->y.h.frac = 0;
    a->unk69 = 1;
    a->y.h.i = top;
    return 1;
}

/* Prefer the upper edge for a shallow hit before checking the other sides. */
s32 func_8005606C(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah, sourceY, targetY;
    u16 test;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    aw = a->unk6E;
    ax = a->unk6C;
    bx = b->unk6C;
    width = bx + (aw - ax);
    bw = b->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    sourceY = a->y.h.i;
    targetY = b->y.h.i;
    dy = sourceY - targetY;
    ah = a->unk72;
    height = b->unk70 + (ah - a->unk70);
    test = dy + height;
    if (test > ah + b->unk72) {
        return 0;
    }
    /* A signed halfword for the rise keeps this test separate from the overlap check. */
    if ((u16)(height - (s16)-dy) < 12) {
        a->y.h.i = targetY - height;
        a->y.h.frac = 0;
        a->unk69 = 1;
        return 1;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unk9D = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->unk9C & 1) {
            return 0;
        }
        top = b->y.h.i - (b->unk70 + (a->unk72 - a->unk70));
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->unk1C == 2 && *(u16 *)&a->unk4 == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + (a->unk70 + (b->unk72 - b->unk70));
    return 3;
}

/* Separate a hit along the axis with less overlap, subject to the source state. */
s32 func_80056284(Obj *a, Obj *b) {
    s16 dx, dy, x, y, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    aw = a->unk6E;
    ax = a->unk6C;
    bx = b->unk6C;
    width = bx + (aw - ax);
    bw = b->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->unk72;
    height = b->unk70 + (ah - a->unk70);
    if ((u16)(dy + height) > ah + b->unk72) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = a->unk70 + (b->unk72 - b->unk70);
        y = height;
    }
    if (x - dx < y - dy) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unk9D = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->unk9C & 1) {
            return 0;
        }
        top = b->y.h.i + height;
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->unk1C == 2 && *(u16 *)&a->unk4 == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + height;
    return 3;
}

/* Apply a one-unit outward X step when placing the source on the upper edge. */
s32 func_80056498(Obj *a, Obj *b) {
    s16 dx, dy, x, y, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    aw = a->unk6E;
    ax = a->unk6C;
    bx = b->unk6C;
    width = bx + (aw - ax);
    bw = b->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->unk72;
    height = b->unk70 + (ah - a->unk70);
    if ((u16)(dy + height) > ah + b->unk72) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = a->unk70 + (b->unk72 - b->unk70);
        y = height;
    }
    if (x - dx < y - dy) {
        a->unk40->h.i = b->unk40->h.i + width;
        a->unk9D = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->unk9C & 1) {
            return 0;
        }
        if (width < 0) {
            a->unk40->h.i--;
        } else {
            a->unk40->h.i++;
        }
        top = b->y.h.i + height;
        a->y.h.frac = 0;
        a->unk69 = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->unk1C == 2 && *(u16 *)&a->unk4 == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + height;
    return 3;
}

/* Push-out variant of func_80051C98 where a's x extent is (0x6E - 0x6C) (like func_80056D24);
 * side stored in a+0x9D. Returns 2 on contact, 0 otherwise. */
s32 func_800566E4(u8 *a, u8 *b) {
    s8 pad[1];
    u16 aw, bw, sw;
    u16 dx;
    u16 ae;
    s16 be;
    s16 d;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    aw = A16(a, 0x6C);
    bw = A16(b, 0x6C);
    sw = bw + (A16(a, 0x6E) - aw);
    be = S16(b, 0x6E);
    if ((u16)(dx + sw) > be + S16(a, 0x6E)) {
        return 0;
    }
    ae = A16(a, 0x72);
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (u16)(ae - A16(a, 0x70)))) > (s16)ae + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dx < 0) {
        d = -sw;
    } else {
        d = aw + (be - bw);
    }
    A16(PTR(a, 0x40), 2) = A16(PTR(b, 0x40), 2) + d;
    a[0x9D] = d < 0 ? 2 : 3;
    return 2;
}

/* Resolve depth overlap on either side and report the applied contact. */
s32 func_80056804(u8 *a, u8 *b) {
    s32 x_offset, z_offset;
    s32 dz;
    u16 bz;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if (A16(a, 0x2E) & 1) {
        x_offset = A16(a, 0x6C);
    } else {
        x_offset = A16(a, 0x6E) - A16(a, 0x6C);
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + x_offset)) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    dz = A16(a, 0x16) - (bz = A16(b, 0x16));
    z_offset = A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70));
    if ((u16)(dz + z_offset) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dz <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        A16(a, 0x16) = bz - z_offset;
        A16(a, 0x14) = 0;
        a[0x69] = 1;
        return 1;
    }
    if (a[0x1C] == 2 && A16(a, 4) == 0x102) {
        return 0;
    }
    A16(a, 0x16) = A16(b, 0x16) + (A16(a, 0x70) + (A16(b, 0x72) - A16(b, 0x70)));
    return 3;
}

/* Transfer the source flag on shallow side hits and stop the scan on upper hits. */
void func_80056970(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 ax, aw, ah;
    s16 width, height;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return;
    }
    if (a->unk2E & 1) {
        ax = a->unk6C;
    } else {
        ax = a->unk6E - a->unk6C;
    }
    width = b->unk6C + ax;
    dx = a->unk40->h.i - b->unk40->h.i;
    aw = a->unk6E;
    if ((u16)(dx + width) > b->unk6E + aw) {
        return;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->unk72;
    height = b->unk70 + (ah - a->unk70);
    if ((u16)(dy + height) > ah + b->unk72) {
        return;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        if (a->unk2E & 1) {
            ax = aw - a->unk6C;
        } else {
            ax = a->unk6C;
        }
        width = ax + (b->unk6E - b->unk6C);
        x = width;
    }
    if ((u16)(x - dx) < 9) {
        if (a->unk68) {
            b->unk68 = a->unk68;
            b->unk2E = a->unk2E & 1;
            a->unk68 = 0;
        }
        a->unk40->h.i = b->unk40->h.i + width;
        if (width < 0) {
            a->unk9D = 2;
        } else {
            a->unk9D = 3;
        }
        return;
    }
    if (a->unk9C & 1) {
        return;
    }
    top = b->y.h.i - (b->unk70 + (a->unk72 - a->unk70));
    D_1F80019E = 0;
    a->y.h.frac = 0;
    a->unk69 = 1;
    a->y.h.i = top;
    if (a->unk1C == 2) {
        switch (a->unk2) {
        case 2:
            b->unk69 = 2;
            break;
        case 0x22:
            a->unk0 = 2;
            a->unk5 = 5;
            break;
        }
    }
}

/* If a is type 0x22/0x2C and overlaps b (using b sizes only), reset a state to 2 and increment b counter at +6. */
void func_80056BBC(u8 *a, u8 *b) {
    if (a[2] == 0x22 || a[2] == 0x2C) {
        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) < 0x5B &&
            (u16)(A16(b, 0x6C) + (A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2))) <= S16(b, 0x6E) &&
            (u16)(A16(b, 0x70) + (A16(a, 0x16) - A16(b, 0x16))) <= S16(b, 0x72)) {
            a[0] = 2;
            a[4] = 2;
            a[5] = 0;
            a[6] = 0;
            b[6]++;
        }
    }
}

void func_80125FE8(Obj *, Obj *);
void func_8011F67C(Obj *, Obj *);

/* Forward the pair to the stage-specific contact handler. */
void func_80056C84(Obj *a, Obj *b) {
    switch (D_8009BCC8) {
    case 0:
        func_80125FE8(a, b);
        break;
    case 3:
        func_8011F67C(a, b);
        break;
    }
}

void func_80126048(Obj *, Obj *);
void func_8011F6DC(Obj *, Obj *);

/* Forward the pair to the stage-specific contact handler. */
void func_80056CD4(Obj *a, Obj *b) {
    switch (D_8009BCC8) {
    case 0:
        func_80126048(a, b);
        break;
    case 3:
        func_8011F6DC(a, b);
        break;
    }
}

/* Set b+0x68 when the one-sided box overlaps. */
void func_80056D24(u8 *a, u8 *b) {
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        b[0x68] = 1;
    }
}

extern u8 D_8007EE64[];
void func_80120C78(Obj *, Obj *);
void func_80120B3C(Obj *, Obj *);

/* Scan queued object pairs and dispatch contact handlers by target kind. */
void func_80056E00(void) {
    s16 count = D_1F800246;
    Obj **outer = (Obj **)D_1F80021C;
    Obj **inner;
    Obj *a, *b;

    while (count != 0) {
        a = *outer++;
        count--;
        if (a->unk0 == 2 || !D_8007EE64[a->unk2]) {
            continue;
        }
        inner = (Obj **)D_1F80021C;
        D_1F80019E = D_1F800246;
        while (D_1F80019E != 0) {
            b = *inner++;
            D_1F80019E--;
            if (b->unk0 == 2) {
                continue;
            }
            switch (b->unk2) {
            case 4:
                if ((s16)func_80055ED4(a, b)) {
                    D_1F80019E = 0;
                }
                break;
            case 6:
                if ((s16)func_800566E4((u8 *)a, (u8 *)b)) {
                    D_1F80019E = 0;
                }
                break;
            case 7:
                if ((s16)func_80056498(a, b)) {
                    D_1F80019E = 0;
                }
                break;
            case 0xE:
            case 0x10:
                if ((s16)func_80056284(a, b)) {
                    D_1F80019E = 0;
                }
                break;
            case 0x1C:
                func_80120C78(a, b);
                break;
            case 0x21:
                func_80120B3C(a, b);
                break;
            }
        }
    }
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 func_80056F94(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Stage 0, area 1 only: for every active kind-7 object (type nonzero, +0xC == 1, +0x69 clear) in the
 * D_1F80021C list, finds the first active kind-11 object in the D_1F800228 queue and runs the stage
 * overlay handler func_801262AC on the pair. D_1F80019E is used as the inner loop counter. */
void func_80057044(void) {
    s16 n;
    u8 **p;
    u8 **q;
    u8 *o;
    u8 *e;
    if (*(s32 *)&D_8009BCC8 == 0x10000) {
    n = D_1F800246;
    p = (u8 **)D_1F80021C;
    while (n != 0) {
        o = *p++;
        n--;
        if ((o[0] & 3) && o[2] == 7 && o[3] != 0 && o[0xC] == 1 && o[0x69] == 0) {
            q = (u8 **)D_1F800228;
            D_1F80019E = D_1F800248;
            while (D_1F80019E != 0) {
                e = *q;
                D_1F80019E--;
                q++;
                if ((e[0] & 3) && e[2] == 11) {
                    func_801262AC(o, e);
                    break;
                }
            }
        }
    }
    }
}

extern u8 D_8007EDFC[];
void func_80125E94(Obj *, Obj *);
void func_80125FA4(Obj *, Obj *);
void func_801260C0(Obj *, Obj *);
void func_8012608C(Obj *, Obj *);
void func_80127414(Obj *, Obj *);
void func_80127314(Obj *, Obj *);
void func_801209E4(Obj *, Obj *);
void func_8012738C(Obj *, Obj *);
void func_80126BC4(Obj *, Obj *);
void func_801203D4(Obj *, Obj *);
void func_8011ED24(Obj *, Obj *);
void func_8011F720(Obj *, Obj *);
void func_8011C840(Obj *, Obj *);
void func_80120CB4(Obj *, Obj *);
void func_80120D60(Obj *, Obj *);
void func_8011ED98(u8 *, u8 *);

/* Dispatch eligible source objects to active contact targets. */
void func_80057188(void) {
    s16 count = D_1F800246;
    Obj **outer = (Obj **)D_1F80021C;
    Obj **inner;
    Obj *a, *b;

    if (!D_1F80024C) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (a->unk0 == 2 || !D_8007EDFC[a->unk2]) {
            continue;
        }
        inner = (Obj **)D_1F800224;
        D_1F80019E = D_1F80024C;
        while (D_1F80019E) {
            b = *inner++;
            D_1F80019E--;
            if (!(b->unk0 & 1)) {
                continue;
            }
            switch (b->unk2) {
            case 0:
                func_80056970(a, b);
                break;
            case 1:
                func_80125E94(a, b);
                break;
            case 2:
                func_80125FA4(a, b);
                break;
            case 4:
                switch (D_8009BCC8) {
                case 0:
                    func_80125FE8(a, b);
                    break;
                case 3:
                    func_8011F67C(a, b);
                    break;
                }
                break;
            case 6:
                func_801260C0(a, b);
                break;
            case 0xA:
                func_8012608C(a, b);
                break;
            case 0xF:
                func_80127414(a, b);
                break;
            case 0x14:
                func_80127314(a, b);
                break;
            case 0x1C:
                func_801209E4(a, b);
                break;
            case 0x20:
                if ((a->unk2 == 0x22 || a->unk2 == 0x2C) &&
                    (u16)(a->unk44->h.i - b->unk44->h.i + 45) <= 90 &&
                    (u16)(a->unk40->h.i - b->unk40->h.i + b->unk6C) <= b->unk6E &&
                    (u16)(a->y.h.i - b->y.h.i + b->unk70) <= b->unk72) {
                    a->unk0 = 2;
                    a->unk4 = 2;
                    a->unk5 = 0;
                    a->unk6 = 0;
                    b->unk6++;
                }
                break;
            case 0x21:
                func_8012738C(a, b);
                break;
            case 0x23:
                func_80126BC4(a, b);
                break;
            case 0x28:
                func_801203D4(a, b);
                break;
            case 0x1F:
                func_8011ED24(a, b);
                break;
            case 0x22:
                func_8011F720(a, b);
                break;
            case 0x42:
            case 0x43:
                func_8011C840(a, b);
                break;
            case 0x34:
                func_80120CB4(a, b);
                break;
            case 0x33:
                func_80120D60(a, b);
                break;
            case 0x1E:
                func_8011ED98((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

/* Test active objects in the second queue against the contact targets. */
void func_800574BC(void) {
    s16 count = D_1F800248;
    Obj **outer = (Obj **)D_1F800228;
    Obj **inner;
    Obj *a, *b;

    if (!D_1F80024C) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->unk0 & 1)) {
            continue;
        }
        inner = (Obj **)D_1F800224;
        D_1F80019E = D_1F80024C;
        while (D_1F80019E) {
            b = *inner++;
            D_1F80019E--;
            if (!(b->unk0 & 1)) {
                continue;
            }
            switch (b->unk2) {
            case 0:
                func_80056970(a, b);
                break;
            case 1:
                func_80125E94(a, b);
                break;
            case 2:
                func_80125FA4(a, b);
                break;
            case 4:
                switch (D_8009BCC8) {
                case 0:
                    func_80126048(a, b);
                    break;
                case 3:
                    func_8011F6DC(a, b);
                    break;
                }
                break;
            case 6:
                func_801260C0(a, b);
                break;
            case 0xF:
                func_80127414(a, b);
                break;
            case 0x14:
                func_80127314(a, b);
                break;
            case 0x1C:
                func_801209E4(a, b);
                break;
            case 0x23:
                func_80126BC4(a, b);
                break;
            case 0x28:
                func_801203D4(a, b);
                break;
            case 0x1F:
                func_8011ED24(a, b);
                break;
            case 0x22:
                func_8011F720(a, b);
                break;
            case 0x1B: {
                s16 hit;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    b->unk68 = 1;
                }
                break;
            }
            case 0x34:
                func_80120CB4(a, b);
                break;
            case 0x33:
                func_80120D60(a, b);
                break;
            case 0x1E:
                func_8011ED98((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_800577F4(void) {
    switch (D_8009BCC8) {
    case 0:
        func_8012C03C();
        break;
    case 1:
        func_8012E2FC();
        break;
    case 3:
        func_80123EC8();
        break;
    case 4:
        func_80122A00();
        break;
    }
}
