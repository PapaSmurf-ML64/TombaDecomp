#include "common.h"

void func_8012298C(Obj *, s16 *, s32);
void func_8011D79C(Obj *, s16 *, s32);
extern u8 *D_8007EB44[];
void func_80041940(s32, s32, s32, s32, s32, s32);
s16 func_80051090(void *, void *);
s16 func_80051488(void *, void *);
s16 func_80044B0C(void *, s32, s32, s32);
s16 func_80043740(void *, s32, s32, s32);
void func_80053BB4(void *, void *);
s32 func_80051C98(u8 *, u8 *);
extern u8 D_800A539A;
void func_80046428(void *);
extern s16 D_800A38E8;
void func_800E9484(void *);
void func_800EAA5C(void *);
void func_800EA094(void *);
extern s16 D_800B0778;
void func_8004E468(u8 *);
extern s16 D_1F800256, D_1F800248;
extern void **D_1F800228, **D_1F80026C, **D_1F800224, **D_1F800230, **D_1F800274;
extern s16 D_1F80024C, D_1F800258, D_1F800242;
void func_80045EFC(void *);
extern s16 D_1F800246;
extern void **D_1F80021C;
void func_801262AC(void *, void *);
typedef struct {
    u8 unk0[3];
    u8 count;
    u8 *models[1];
} ModelList;
void RotMatrix(void *, void *);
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
extern s16 D_8007EC5E[]; /* y of slot positions; x is the halfword before */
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
u32 func_800505E8(void *, void *);
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} TilePrim;
/* Inlined object box overlap test (same as func_80052624 but returns 0/1). */
static inline s16 obj_overlap(u8 *a, u8 *b) {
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
s16 func_80051284(void *, void *);
extern u16 D_1F800282;
extern u16 *D_1F800278; /* collision record stream pointer */
s32 func_80042654(s32, s32);
s16 func_8004339C(void *, s32, s32);
s16 func_80043B3C(void *, s32, s32);
s16 func_800443CC(void *, s32, s32);
typedef struct {
    s32 pad[2];
    s16 r[4];
    s16 m;
} LocalC258;
void func_8004EFA8(s32);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004117C);

/* Thin wrapper: func_80041940 with mode 0 and zeroed extra args. */
void func_80041754(s16 a0, s16 a1, s32 a2) {
    func_80041940(0, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 1 and zeroed extra args. */
void func_80041790(s16 a0, s16 a1, s32 a2) {
    func_80041940(1, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 2. */
void func_800417CC(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(2, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 3. */
void func_80041820(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(3, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 4. */
void func_80041874(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(4, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 5 and zeroed extra args. */
void func_800418C8(s16 a0, s16 a1, s32 a2) {
    func_80041940(5, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 8 and zeroed extra args. */
void func_80041904(s16 a0, s16 a1, s32 a2) {
    func_80041940(8, a0, a1, a2, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80041940);

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80041D24(void) {
    if (D_8009BCC8 == 0) {
        func_80122688();
    } else if (D_8009BCC8 == 4) {
        func_8011D498();
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80041D6C(Obj *parent, s16 *position, s32 variant) {
    if (D_8009BCC8 == 0) {
        func_8012298C(parent, position, variant);
    } else if (D_8009BCC8 == 4) {
        func_8011D79C(parent, position, variant);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80041DB4);

/* Spawns an object (func_80018504) of class 4, kind 9 from spawn record src (+1 type, +2 param),
 * placing it at pos (x/z/y halves at +2/+6/+0xA as 16.16) and copying +0x6B from parent. */
void func_80042104(u8 *src, s16 *pos, s16 a2, s16 a3, u8 *parent) {
    u8 *o = func_80018504();
    if (o != NULL) {
        o[0] = 4;
        o[2] = 9;
        o[3] = src[1];
        o[0xC] = src[2];
        o[0xF] = D_8007E6E4[D_8007E61C[src[1]]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        S16(o, 0x80) = a2;
        S16(o, 0x82) = a3;
        o[0x6B] = parent[0x6B];
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042204);

/* Spawns a child object (class 4, kind 3) of the given type at pos (16.16 from s16 x/z/y at
 * +2/+6/+0xA), saves its initial position words (+0x10..+0x18) into +0x30..+0x38 and links it
 * from parent+0x94. */
void func_80042478(parent, type, param, pos, a4, a5) u8 *parent; s16 type; s16 param; s16 *pos; u16 a4; u16 a5; {

    u8 *o = func_80018504();
    if (o != NULL) {
        o[0] = 4;
        o[2] = 3;
        o[3] = type;
        o[0xC] = param | 0x80;
        o[0xF] = D_8007E6E4[D_8007E61C[type]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        *(Vec3W *)(o + 0x30) = *(Vec3W *)(o + 0x10);
        S16(o, 0x80) = a4;
        S16(o, 0x82) = a5;
        PTR(parent, 0x94) = o;
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80042598(void) {
    if (D_8009BCC8 == 0) {
        func_80122F64();
    } else if (D_8009BCC8 == 4) {
        func_8011D844();
    } else if (D_8009BCC8 == 10) {
        func_8011CD70();
    } else if (D_8009BCC8 == 13) {
        func_8011602C();
    }
}

/* Find the collision strip for the horizontal coordinate in the selected table. */
u8 *func_80042610(x, table)
    s16 x;
    u8 table;
{
    /* Keep the table base and sign-extension temporaries in their retail registers. */
    register u8 *base __asm__("$5") = D_8007EB44[table];
    register u32 shifted __asm__("$4") = (u32)x << 16;
    register s32 column __asm__("$2") = (s32)shifted >> 16;
    register u16 offset __asm__("$3");
    register u16 *entry __asm__("$2");

    offset = *(u16 *)(base + 8);
    base += offset;
    if (column < 0) {
        column += 7;
    }
    column >>= 3;
    entry = (u16 *)base + column;
    offset = *(volatile u16 *)entry;
    return offset + base;
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042654);

/* Probably reads floor/terrain attribute bits from D_1F800282 and caches a type code (1..3) in obj+0xA1; returns 0 if flags 0x3000 set. */
u8 func_80042978(u8 *a0) {
    u16 v = D_1F800282;
    s32 idx = (v >> 5) & 0xF;
    if (!(v & 0x3000)) {
        switch (idx) {
        case 14:
            a0[0xA1] = 2;
            break;
        case 13:
            a0[0xA1] = 3;
            break;
        case 15:
            a0[0xA1] = 1;
            break;
        }
        return a0[0xA1];
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800429EC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042C20);

s16 func_80043D2C();

/* Clamp the vertical position or probe for collisions on both sides above the object. */
s32 func_80042F20(Obj *obj) {
    /* Keep the original pointer available for the clamp and first probe. */
    Obj *saved = obj;
    s16 y = obj->y.h.i;
    s16 limit = D_800A38E8;
    s16 hit;

    if (y < limit - 136) {
        obj->y.h.i = limit - 136;
        return 1;
    }
    hit = func_80043D2C((u8 *)obj, (s16)(obj->unk40->h.i + 4), (s16)(y - 21));
    if (hit) {
        return hit;
    }
    hit = func_80043D2C((u8 *)saved, (s16)(saved->unk40->h.i - 4), (s16)(saved->y.h.i - 21));
    if (hit) {
        return hit;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042FE4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800431CC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004339C);

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_800436CC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_8004339C(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043740);

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80043AB0(u8 *a0, s16 a1, s16 a2, s32 a3) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043740(a0, a1, a2, (s16)((a3 & 1) | 0xFF00));
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043B3C);

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80043D2C(a0, a1, a2)
    u8 *a0;
    s16 a1;
    s16 a2;
{
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043B3C(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043DA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043F14);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044050);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044184);

/* Reads a 3-halfword record {top, height(neg), x-range nibbles} from the collision stream D_1F800278 (advancing it) and tests whether point (x, y) lies inside it; returns 1 if so. */
static inline s32 in_range_800442FC(s16 x, s16 lo, s16 hi) {
    x = x % 8;
    if (x < lo || lo + hi < x) {
        return 0;
    }
    return 1;
}

/* Read one span record (top, height, packed lo/hi nibbles) from the D_1F800278 stream; if y lies between top and top + height, return in_range_800442FC(x, lo, hi), else 0. */
s32 func_800442FC(x, y) s16 x; s16 y; {
    u16 h, w, top;
    s16 lo, hi, bot;
    top = *D_1F800278++;
    h = *D_1F800278++;
    w = *D_1F800278++;
    lo = w & 0xF;
    hi = (w >> 4) & 0xF;
    bot = top + h;
    if ((s16)top >= y && y >= bot) {
        return in_range_800442FC(x, lo, hi);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800443CC);

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80044620(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_800443CC(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044694);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800448D4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044B0C);

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_800450FC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80044B0C(a0, a1, a2, -1);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045174);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045310);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045570);

/* Classify the point against flagged vertical spans, including the eight-unit margin. */
static inline s32 classify_collision_spans(s32 x, s32 y, s32 z) {
    s32 count, test;
    /* Keep both inlined copies in the return register. */
    register s32 result __asm__("$2");
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags;
    s16 top;
    s16 height;
    s16 delta;

    D_1F800278 = (u16 *)func_80042654((s16)x, (s16)z);
    /* Test the signed record count directly on entry. */
    test = (s16)*D_1F800278++;
    count = test;
    goto check;
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 0x4000)) {
            D_1F800278 += 3;
            goto next;
        }
        if (!(flags & 0x10)) {
            D_1F800278 += 3;
            goto next;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        D_1F800278++;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                result = 0;
                goto done;
            }
        } else {
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                result = 2;
                goto done;
            }
            result = 1;
            goto done;
        }
next:
        /* Later checks use only the remaining count's low halfword. */
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    result = 0;
done:
    return result;
}

/* Check the vertical collision spans at the given position. */
s32 func_80045780(s32 x, s32 y, s32 z) {
    return classify_collision_spans(x, y, z);
}

/* Second entry point for the same span classification. */
s32 func_800458B0(s32 x, s32 y, s32 z) {
    return classify_collision_spans(x, y, z);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800459E0);

/* Returns 1 if a 4-vertex primitive is (probably) on screen: some y < 224 and some x < 320. */
s32 func_80045AF8(u8 *p) {
    if (*(u16 *)(p + 0xA) < 0xE0 || *(u16 *)(p + 0x12) < 0xE0 ||
        *(u16 *)(p + 0x1A) < 0xE0 || *(u16 *)(p + 0x22) < 0xE0) {
        if (*(u16 *)(p + 0x8) < 0x140 || *(u16 *)(p + 0x10) < 0x140 ||
            *(u16 *)(p + 0x18) < 0x140 || *(u16 *)(p + 0x20) < 0x140) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Insert prim into ordering table at depth a2+z (clamped >=0) if within OT bounds (0xCA0 bytes from D_1F8001E0). Returns 0 on success, 1 if out of range. */
s32 func_80045BA4(u32 *prim, u8 *ot, s32 a2, s32 z, u32 flag) {
    a2 *= 4;
    a2 += (s16)z * 4;
    if (a2 < 0) {
        a2 = 0;
    }
    a2 += (s32)ot;
    if ((u32)((u8 *)a2 - D_1F8001E0) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)a2;
        *(u32 *)a2 = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Insert prim into ordering table at depth z (clamped >=0) if within OT bounds. Returns 0 on success, 1 if out of range. */
s32 func_80045C00(u32 *prim, u8 *ot, s32 unused, s32 z, u32 flag) {
    z = (s16)z * 4;
    if (z < 0) {
        z = 0;
    }
    z += (s32)ot;
    if ((u32)((u8 *)z - D_1F8001E0) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)z;
        *(u32 *)z = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Set up a POLY_FT4 (code 0x2D) from obj: semi-trans from obj[0xD] bit7, copy UVs/clut/tpage from src, offset tpage by obj+0x1E, optional clut override. */
void func_80045C54(u8 *obj, u8 *prim, u8 *src) {
    prim[7] = 0x2D;
    SetSemiTrans(prim, obj[0xD] >> 7);
    *(u32 *)(prim + 0xC) = *(u32 *)(src + 0);
    *(u32 *)(prim + 0x14) = *(u32 *)(src + 4);
    *(u16 *)(prim + 0x1C) = *(u16 *)(src + 8);
    *(u16 *)(prim + 0x24) = *(u16 *)(src + 0xC);
    *(u16 *)(prim + 0x16) += *(u16 *)(obj + 0x1E);
    if (obj[0xD] & 1) {
        *(u16 *)(prim + 0xE) = *(u16 *)(obj + 8);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045D0C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045EFC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80046264);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80046428);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80046CDC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80046EC0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80047FC8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800487A4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80048BF0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80049134);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80049994);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004A300);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004A6A0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004AA70);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004AD8C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004AFAC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004B450);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004BAF0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004BDE4);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004C258);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004CC84);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DD14);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DFA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E244);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E590);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E714);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E900);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004EB10);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004ED80);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004EFA8);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004F5A4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004FB54);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004FE24);

/* Decrement the s16 timer at +0x98 by a1, clamping at 0. */
void func_800505B0(u8 *p, u8 a1) {
    if (*(s16 *)(p + 0x98) != 0) {
        *(s16 *)(p + 0x98) -= a1;
        if (*(s16 *)(p + 0x98) <= 0) {
            *(s16 *)(p + 0x98) = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800505E8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800508E4);

/* NONMATCHING notes: contact kind -> result 1..7 switch; .text matches, but GCC 8-aligns the jump table and this file's rodata base 0x80013B04 is 4 mod 8, so the table gains 4 pad bytes (rodata split start needs fixing). */
INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800509F4);

/* NONMATCHING notes: contact kind -> 1/2 switch with kind-13 type-4 special case; .text matches, but GCC 8-aligns the jump table and this file's rodata base 0x80013B04 is 4 mod 8, so the table gains 4 pad bytes (rodata split start needs fixing). */
INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050AD0);

/* NONMATCHING notes: contact reaction switch (cases 0 / 3,6,9,11-13 / 1,4,5,7,10 / 2,8); .text matches, but GCC 8-aligns the jump table and this file's rodata base 0x80013B04 is 4 mod 8, so the table gains 4 pad bytes (rodata split start needs fixing). */
INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050BBC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050C94);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050D80);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050EA0);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051090);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051284);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051488);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051604);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051804);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051A18);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051EE0);

/* Clears b+0x69, then on overlap: unless b's type (+2) is 0x26 set a+0xA0 = 4; set b+0x69 = 1. */
void func_80052100(u8 *a, u8 *b) {
    b[0x69] = 0;
    if (obj_overlap(a, b)) {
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
    hit = obj_overlap(a, b);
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
    s16 r = func_80051488(a0, a1);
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
    if (obj_overlap(a, b)) {
        a[0x6A] = 1;
        b[0] = 4;
        b[4] = 2;
        b[5] = 0;
        b[6] = 0;
    }
}

/* NONMATCHING notes: side-classifying overlap test (returns -1 / 0,1 by x side / 2,3 by z side, clears D_1F80019E); logic and branch layout match, temp register copies (t1..t4) differ. */
INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005242C);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800527C8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800529A8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052B88);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052D5C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052F20);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800530F0);

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_800532B4(void) {
    switch (D_8009BCC8) {
    case 0:
        func_80124B38();
        break;
    case 1:
        func_801233E0();
        break;
    case 3:
        func_8011EC1C();
        break;
    case 4:
        func_8011E254();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005334C);

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80053588(void) {
    switch (D_8009BCC8) {
    case 0:
        func_801248A0();
        break;
    case 4:
        func_8011E3E4();
        break;
    case 10:
        func_8011FC7C();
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
        if (obj_overlap(a, b)) {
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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053808);

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_800539E0(void) {
    if (D_8009BCC8 == 0) {
        func_801242E8();
    } else {
        func_8011F158();
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80053A1C(void) {
    if (D_8009BCC8 == 0) {
        func_80124CC8();
    } else {
        func_8011F218();
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80053A58(void) {
    switch (D_8009BCC8) {
    case 0:
        func_80123D24();
        break;
    case 3:
        func_8011EF08();
        break;
    case 4:
        func_8011E170();
        break;
    case 9:
        func_8011F650();
        break;
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80053AF0(void) {
    if (D_8009BCC8 == 1) {
        func_80123748();
    } else {
        func_8011D178();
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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053BB4);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053DA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053F08);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80054618);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80054D60);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005548C);

/* Update queued objects that overlap the supplied object. */
void func_80055A44(u8 *obj) {
    if (*(u8 *)&D_8009BCA0 == 0 && D_8009C618 != 3) {
        void **entry = D_1F800228;

        D_1F80019E = D_1F800248;
        while (D_1F80019E != 0) {
            u8 *other = *entry++;

            --D_1F80019E;
            if ((other[0] & 3) && obj_overlap(obj, other)) {
                obj[0x6A] = 1;
                other[0] = 4;
                other[4] = 2;
                other[5] = 0;
                other[6] = 0;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055BA0);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055ED4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005606C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056284);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056498);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056970);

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

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80056C84(void) {
    switch (D_8009BCC8) {
    case 0:
        func_80125FE8();
        break;
    case 3:
        func_8011F67C();
        break;
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80056CD4(void) {
    switch (D_8009BCC8) {
    case 0:
        func_80126048();
        break;
    case 3:
        func_8011F6DC();
        break;
    }
}

/* Box overlap variant where a's extents are (0x6E-0x6C) / (0x72-0x70); probably a one-sided hitbox. */
static inline s16 obj_overlap_56D24(u8 *a, u8 *b) {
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

/* On overlap (see obj_overlap_56D24) sets b+0x68 = 1. */
void func_80056D24(u8 *a, u8 *b) {
    if (obj_overlap_56D24(a, b)) {
        b[0x68] = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056E00);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80057188);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800574BC);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005788C);

/* Set animation index a1 (+0xAC), fetch frame pointer from table at +0xA8 into +0x24, then refresh via func_800229FC. */
void func_80057C3C(u8 *p, s16 a1) {
    *(s16 *)(p + 0xAC) = a1;
    *(s32 *)(p + 0x24) = (*(s32 **)(p + 0xA8))[a1];
    func_800229FC((Obj *)p);
}
