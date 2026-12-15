#include "common.h"
#include "agentC_script.h"
#include "agentC_obj.h"

extern s32 D_8007D6A0;
extern u8 *D_8009C974; /* current script bytecode */
typedef struct { s16 vx, vy, vz, pad; } AgentC_SVECTOR;
extern s32 RotTransPers(AgentC_SVECTOR *, s32 *, s32 *, s32 *);
extern u8 *D_1F800354;
#define DECOMP_BUF ((void *)0x801FBE00) /* fixed scratch buffer for unpacked data, no symbol in the original */
#define TEXLOAD_BUF ((void *)0x801FB000) /* fixed staging buffer for texture/CLUT loads, no symbol in the original */
extern void func_80036F98(u8 *);
extern void func_800384F0(u8 *, s32);
extern u8 D_800A5435;
extern void func_80034C14(u8 *);
extern void func_800186E0(u8 *);
extern s8 D_800A547B;
extern u8 D_800A545F;
extern u8 *D_8009B6A0;

extern s16 D_80011040[], D_80011048[], D_80011050[];
extern s16 D_800110D0[], D_800110D8[], D_800110E0[];

/* Choose the player's animation sequence by object mode and direction. */
void func_8003473C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_80011040;
            break;
        case 4:
        case 5:
            D_800A53BC = D_80011048;
            break;
        case 6:
        case 7:
            D_800A53BC = D_80011050;
            break;
        }
        break;
    case 1:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_800110D0;
            break;
        case 4:
        case 5:
            D_800A53BC = D_800110D8;
            break;
        case 6:
        case 7:
            D_800A53BC = D_800110E0;
            break;
        }
        break;
    case 2:
        break;
    }
}

extern s16 D_80011058[], D_80011060[], D_80011068[];
extern s16 D_800110E8[], D_800110F0[], D_800110F8[];

/* Choose the player's animation sequence by object mode and direction. */
void func_8003481C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_80011058;
            break;
        case 4:
        case 5:
            D_800A53BC = D_80011060;
            break;
        case 6:
        case 7:
            D_800A53BC = D_80011068;
            break;
        }
        break;
    case 1:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_800110E8;
            break;
        case 4:
        case 5:
            D_800A53BC = D_800110F0;
            break;
        case 6:
        case 7:
            D_800A53BC = D_800110F8;
            break;
        }
        break;
    case 2:
        break;
    }
}

extern s16 D_80010FE0[], D_80011000[], D_80011020[];
extern s16 D_80011070[], D_80011090[], D_800110B0[];

/* Choose the player's animation sequence by object mode and direction. */
void func_800348FC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_80010FE0;
            break;
        case 4:
        case 5:
            D_800A53BC = D_80011000;
            break;
        case 6:
        case 7:
            D_800A53BC = D_80011020;
            break;
        }
        break;
    case 1:
        switch (obj->unk2E) {
        case 0:
        case 1:
        case 2:
        case 3:
            D_800A53BC = D_80011070;
            break;
        case 4:
        case 5:
            D_800A53BC = D_80011090;
            break;
        case 6:
        case 7:
            D_800A53BC = D_800110B0;
            break;
        }
        break;
    case 2:
        break;
    }
}


/* Probably projects a point: (func_8002296C/293C of (r, c[0])) plus
   (func_800229CC/299C of (2*c[2] - r, c[1])) into *ox / *oy. */
void func_800349DC(s16 *c, s32 r, s16 *ox, s16 *oy) {
    s16 a;
    s16 b;
    s16 t;
    a = func_8002296C(r, c[0]);
    b = func_8002293C(r, c[0]);
    if ((s16)r < c[2]) {
        t = c[2] + (c[2] - r);
    } else {
        t = c[2] - (r - c[2]);
    }
    *ox = a + func_800229CC(t, c[1]);
    *oy = b + func_8002299C(t, c[1]);
}

extern s16 D_8009C968;
extern s16 D_8009C96A;
extern s16 D_8009C96C;

/* Probably sets up a dialogue/portrait window object (o+0xAC becomes the
   current window D_8009B6A0): texture mode by graph type, two CLUTs,
   window geometry (D_8009C968..C96C) and position above the player. */
void func_80034AB8(u8 *o) {
    u8 *p;
    s32 v;
    D_8009B6A0 = o + 0xAC;
    if (o[6] == 0) {
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
        p = D_8009B6A0;
        *(s16 *)(o + 0xB0) = 0;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x80;
        } else {
            v = 0x20;
        }
        *(s16 *)(p + 8) = v;
        *(s16 *)(D_8009B6A0 + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(D_8009B6A0 + 0xA) = GetClut(0x80, 0x1F0);
        D_8009C968 = 0xF;
        D_8009C96A = 8;
        D_8009C96C = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->unk2 = D_800A5398.unk40->h.i;
        *(s16 *)(o + 0x16) = D_800A5398.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->unk2 = D_800A5398.unk44->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_80034C14);

/* Run func_80034C14 while obj[5] (mode) is 0, 1 or 2. */
void func_80036440(u8 *obj) {
    switch (obj[5]) {
    case 0:
        func_80034C14(obj);
        break;
    case 1:
        func_80034C14(obj);
        break;
    case 2:
        func_80034C14(obj);
        break;
    }
}

/* Object update (like func_8003A4F8): init window (func_80034AB8), run
   (anim + func_80036440 inlined), on D_800A545F tear down. */
void func_80036494(u8 *o) {
    if (D_800A545F != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
        func_80034AB8(o);
        o[4]++;
        break;
    case 1:
        func_80022E44(o);
        switch (o[5]) {
        case 0:
            func_80034C14(o);
            break;
        case 1:
            func_80034C14(o);
            break;
        case 2:
            func_80034C14(o);
            break;
        }
        break;
    case 2:
        D_8009B6A0[0xC] = 0;
        *D_8009B698 = 0;
        if (--D_800A547B < 0) {
            D_800A547B = 0;
        }
        o[4] = 3;
        break;
    case 3:
        func_800186E0(o);
        break;
    }
}

/* If obj[6] == 0: clear halfword 0x22 and call func_800384F0(obj, D_8009C61A - 5). */
void func_800365DC(u8 *obj) {
    if (obj[6] == 0) {
        *(s16 *)(obj + 0x22) = 0;
        func_800384F0(obj, D_8009C61A - 5);
    }
}

/* NONMATCHING: 1/233 words differ because GCC folds the doubled angle margin. */
INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_80036618);


/* Check whether the player is within both coordinate bounds of the object. */
s32 func_800369BC(Obj *obj, s16 rx, s16 ry) {
    if ((u16)(rx + (D_800A53D8[1] - obj->unk40->h.i)) <= rx * 2) {
        return (u16)(ry + (D_800A53AE - obj->y.h.i)) <= ry * 2;
    }
    return 0;
}

/* Probably the angle/direction from obj to the player in the x/pos.y plane
   (both points passed by value as packed s16 pairs). */
s16 func_80036A28(Obj *obj) {
    SVec2 b;
    SVec2 a;
    a.x = obj->unk40->h.i;
    a.y = obj->y.h.i;
    b.x = D_800A5398.unk40->h.i;
    b.y = D_800A5398.y.h.i;
    return func_8002331C(a, b);
}

extern s16 func_80044620(u8 *, s32, s32);
extern void func_800EA35C(s32, s32, s32, s32);
extern void func_800EEDE0(u8 *);
extern u8 D_800A545E;
extern u16 D_8007D60C[];

/* Slow the airborne object, trigger landing effects and report the end of flight. */
s32 func_80036A8C(Obj *obj) {
    u16 terrain;
    s32 type;
    s32 done = 0;

    obj->unk84 = 0x200;
    obj->unk88 = (obj->unk88 + 0x100) & 0xFFF;
    *(s16 *)obj->padA8 -= 0x200;
    obj->unk80 = func_8002296C(obj->unkAA, *(s16 *)obj->padA8);
    obj->unk82 = func_8002293C(obj->unkAA, *(s16 *)obj->padA8);
    func_80022874(obj);
    if (obj->unk0 == 1 && func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
        func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        terrain = D_1F800282;
        type = (terrain >> 5) & 15;
        if (!(terrain & 0x3000) && type < 4 && type != 0) {
            func_800EA35C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, (u8)obj->unk2E);
        }
        func_8001FFE8(5);
        *(s16 *)obj->padA8 = 0x4FF;
    }
    D_800A5424 = 0;
    if (*(s16 *)obj->padA8 < 0x500) {
        u16 flags = obj->unk2E;
        s16 index;
        u16 angle;
        u8 *state;
        index = (flags << 1) + flags;
        angle = D_8007D60C[index];
        state = D_8009B698;
        *(u16 *)&obj->unkAA = angle;
        D_800A5435 = 0;
        state[0] = 0;
        func_800EEDE0((u8 *)obj);
        done = 1;
    }
    return done;
}

extern s16 func_80036618(u8 *);

/* Set the timer after target selection and return 1 for a target with greater Y. */
inline s32 func_80036C14(u8 *obj) {
    s32 r = 0;
    switch (func_80036618(obj)) {
    case 0:
    case 1:
        *(s16 *)(obj + 0x20) = 5;
        break;
    case 2:
        *(s16 *)(obj + 0x20) = 5;
        r = 1;
        break;
    }
    return r;
}

/* Select a direction and start phase 3 for a target with greater Y, otherwise phase 2. */
void func_80036C88(Obj *obj) {
    u16 flags = obj->unk2E;
    s16 index;
    s16 result;

    index = flags + (flags << 1);
    func_8003473C(obj);
    func_80022A24(&D_800A5398, 0);
    *(u16 *)&obj->unkAC = D_8007D60C[index];
    switch (obj->unk2E & 7) {
    case 0:
    case 2:
        *(s16 *)&obj->unkAA = 0;
        break;
    case 1:
    case 3:
        *(s16 *)&obj->unkAA = 0x7F;
        break;
    case 4:
        *(s16 *)&obj->unkAA = 0x20;
        break;
    case 5:
        *(s16 *)&obj->unkAA = 0x60;
        break;
    case 6:
    case 7:
        *(s16 *)&obj->unkAA = 0x40;
        break;
    }
    obj->unk7A = 2;
    D_800A5424 = 0;
    result = func_80036C14((u8 *)obj);
    if (!result) {
        obj->unk6 = 2;
    } else {
        obj->unk6 = 3;
    }
}

/* Test whether the player's mode blocks the transition in func_80036DF8. */
inline s16 func_80036DB0(void) {
    s16 result = 0;

    switch (D_800A539D) {
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 21:
    case 22:
    case 23:
    case 27:
    case 29:
    case 30:
    case 32:
    case 33:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 46:
    case 47:
    case 48:
    case 51:
    case 52:
    case 53:
    case 54:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 69:
        result++;
        break;
    }
    return result;
}

/* Select the next player mode or send this object to teardown. */
void func_80036DF8(Obj *obj) {
    if (D_800A5436 == 4 || D_800A5436 == 7) {
        s8 *state = (s8 *)D_8009B698;
        if (!state[4]) {
            D_800A545E = 1;
            state[0] = 2;
            obj->unk5 = 1;
            D_800A539D = 24;
            D_800A539E = 1;
            return;
        }
    } else if (!func_80036DB0()) {
        obj->unk5 = 0;
        D_800A545E = 1;
        D_8009B698[0] = 2;
        switch (D_800A5434) {
        case 0:
            D_800A539D = 3;
            D_800A539E = 1;
            break;
        case 1:
            D_800A5424 = 0;
            D_800A539D = 4;
            if (D_8009B698[8]) {
                D_800A539E = 2;
            } else {
                D_800A539E = 1;
            }
            break;
        case 2:
            D_800A539D = 4;
            D_800A5424 = 0;
            D_800A539E = 3;
            break;
        }
        return;
    }
    obj->unk4 = 2;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_80036F98);

/* Run func_80036F98 while obj[5] (mode) is 0, 1 or 2. */
void func_80038358(u8 *obj) {
    switch (obj[5]) {
    case 0:
        func_80036F98(obj);
        break;
    case 1:
        func_80036F98(obj);
        break;
    case 2:
        func_80036F98(obj);
        break;
    }
}

/* Object update for another script-driven character: init (func_800365DC
   inlined), run (anim + func_80038358 inlined), on D_800A545F decrement
   D_800A547B and free. */
void func_800383AC(u8 *o) {
    if (D_800A545F != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
        if (o[6] == 0) {
            *(s16 *)(o + 0x22) = 0;
            func_800384F0(o, D_8009C61A - 5);
        }
        o[4]++;
        break;
    case 1:
        func_80022E44(o);
        switch (o[5]) {
        case 0:
            func_80036F98(o);
            break;
        case 1:
            func_80036F98(o);
            break;
        case 2:
            func_80036F98(o);
            break;
        }
        break;
    case 2:
        if (--D_800A547B < 0) {
            D_800A547B = 0;
        }
        o[4] = 3;
        break;
    case 3:
        func_800186E0(o);
        break;
    }
}

extern u8 *D_1F800340;
extern u8 D_800A53A7;

/* Start the animation at the player’s position and reset the motion fields. */
void func_800384F0(u8 *obj, s32 animation) {
    /* Keep both reads of the scratchpad table pointer. */
    u8 *volatile *table = &D_1F800340;
    u8 *offsets = *table;
    u8 *base = *table;
    /* The unsigned shift preserves the original address calculation. */
    s32 offset = *(s32 *)((u32)offsets + ((u32)animation << 2) + 4);
    u8 layer;

    obj[0xA4] = 1;
    *(u8 **)(obj + 0xA0) = base + offset;
    layer = D_800A53A7;
    obj[0xA] = 0x11;
    obj[0xF] = layer - 2;
    *(s16 *)(obj + 0x12) = D_800A53AA;
    *(s16 *)(obj + 0x16) = D_800A53AE;
    *(s16 *)(obj + 0x1A) = D_800A53B2;
    *(s32 *)(obj + 0x84) = 0;
    *(s32 *)(obj + 0x88) = 0;
    *(s32 *)(obj + 0x8C) = 0;
}


extern s32 csqrt(s32);

extern s32 abs(s32);

/* Calculate the distance to the player in the horizontal and vertical plane. */
inline s16 func_80038570(Obj *obj) {
    s32 dx = obj->unk40->h.i - D_800A53D8[1];
    s32 dy;
    s32 horizontal;

    dx = abs(dx);
    horizontal = dx * dx;
    dy = obj->y.h.i - D_800A53AE;
    dy = abs(dy);
    return (s16)(csqrt((horizontal + dy * dy) * 4096) >> 12);
}

/* Identical copy of func_80034AB8 (window setup for another object type). */
void func_800385EC(u8 *o) {
    u8 *p;
    s32 v;
    D_8009B6A0 = o + 0xAC;
    if (o[6] == 0) {
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
        p = D_8009B6A0;
        *(s16 *)(o + 0xB0) = 0;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x80;
        } else {
            v = 0x20;
        }
        *(s16 *)(p + 8) = v;
        *(s16 *)(D_8009B6A0 + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(D_8009B6A0 + 0xA) = GetClut(0x80, 0x1F0);
        D_8009C968 = 0xF;
        D_8009C96A = 8;
        D_8009C96C = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->unk2 = D_800A5398.unk40->h.i;
        *(s16 *)(o + 0x16) = D_800A5398.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->unk2 = D_800A5398.unk44->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
}

extern s32 D_800A53C8; /* player 0x30 */
extern s32 D_800A53CC; /* player 0x34 */
extern s32 D_8009BC9C;
extern s16 D_800A544C, D_800A5412;

/* Set the target position, distance and direction for the next motion phase. */
void func_80038748(Obj *obj) {
    D_8009B6A0[0xD] = 0;
    func_8001FFE8(0x26);
    D_800A5398.padC8[0] = 1; /* D_800A5460 */
    D_800A5398.unk30 = obj->unk40->h.i;
    D_800A5398.unk34 = obj->y.h.i + 4;
    D_800A544C = func_80038570(obj);
    if (!D_800A5434) {
        D_800A544C -= 16;
    }
    if (D_800A544C < 40) {
        D_800A544C = 40;
    }
    D_800A5412 = func_80036A28(obj);
    obj->unk90 = (Obj *)D_8009BC9C;
    obj->unk5 = 3;
    obj->unk6 = 0;
}

extern s16 func_80045310(Obj *, s32, s32);

/* Handle landing and start the next phase if the reach check fails. */
s32 func_8003887C(Obj *obj) {
    s16 reached;
    u16 ground;
    u16 terrain;
    s32 type;

    if (obj->unk0 == 1 && func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
        obj->unk0 = 2;
        obj->unkA5 = 0;
        obj->unk69 = 0;
        if (!D_800A5436) {
            ground = D_1F800282;
            if (!(ground & 0x800)) {
                if (ground & 2) {
                    obj->unk69 = 1;
                }
            }
        }
        terrain = D_1F800282;
        type = (terrain >> 5) & 15;
        if (!(terrain & 0x3000) && type < 4 && type != 0) {
            func_800EA35C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, (u8)obj->unk2E);
        }
        func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        func_8001FFE8(5);
        *(s16 *)obj->padA8 = 0x4FF;
    }
    if (obj->unk69 && D_800A5436 != 4 && D_800A5436 != 7) {
        reached = 0;
        switch ((s8)D_8009B698[7]) {
        case 0:
        case 2:
            if (func_80045310(&D_800A5398, (s16)(D_800A53D8[1] + 16), (s16)(D_800A53AE + D_800A5408))) {
                obj->unk69 = 0;
                reached++;
            }
            break;
        case 1:
        case 3:
            if (func_80045310(&D_800A5398, (s16)(D_800A53D8[1] - 16), (s16)(D_800A53AE + D_800A5408))) {
                obj->unk69 = 0;
                reached++;
            }
            break;
        }
        if (!reached) {
            func_80038748(obj);
            return 1;
        }
    } else {
        obj->unk69 = 0;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_80038AC0);

extern s32 D_800A5420; /* player 0x88 */

/* Probably "ride a moving platform": follow the linked object at 0x90
   (its unk40->unk2 / pos.y, +8 for type 2), moving self and the player by
   its per-frame delta. Ends (state 2, window and flags cleared) when the
   player leaves mode 0x32. */
void func_8003A10C(u8 *o) {
    u8 *l = *(u8 **)(o + 0x90);
    u16 dx;
    u16 dy;
    switch (o[6]) {
    case 0:
        D_8009B6A0[0xC] = 1;
        *(s16 *)(D_8009B6A0 + 0x30) = 0;
        *(s16 *)(D_8009B6A0 + 0x32) = 0;
        o[6]++;
        if (l != NULL) {
            *(u16 *)(o + 0x7C) = (*(S16Pair **)(l + 0x40))->unk2;
            if ((l[0x1C] & 0x7F) == 2) {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16) + 8;
            } else {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16);
            }
        }
        break;
    case 1:
        if (l != NULL) {
            s32 *p;
            dx = (*(S16Pair **)(l + 0x40))->unk2 - *(u16 *)(o + 0x7C);
            if ((l[0x1C] & 0x7F) == 2) {
                dy = *(u16 *)(o + 0x7E) - 8;
                dy = *(u16 *)(l + 0x16) - dy;
            } else {
                dy = *(u16 *)(l + 0x16) - *(u16 *)(o + 0x7E);
            }
            (*(S16Pair **)(o + 0x40))->unk2 += dx;
            *(u16 *)(o + 0x16) += dy;
            p = &D_800A53C8;
            *p += (s16)dx;
            D_800A53CC += (s16)dy;
            *(u16 *)(o + 0x7C) = (*(S16Pair **)(l + 0x40))->unk2;
            if ((l[0x1C] & 0x7F) == 2) {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16) + 8;
            } else {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16);
            }
        }
        *(s32 *)(o + 0x8C) = D_800A5420;
        break;
    }
    if (D_800A539D != 0x32) {
        u8 *w = D_8009B6A0;
        u8 *q;
        w[0xC] = 0;
        q = D_8009B698;
        *(s16 *)(w + 0x32) = 0;
        *(s16 *)(w + 0xE) = 0;
        D_800A5435 = 0;
        *q = 0;
        D_800A545E = 0;
        o[4] = 2;
        o[5] = 0;
        o[6] = 0;
        D_8009BC9C = 0;
    }
}

/* Set rotation from the direction outside phases 6 and 7. */
inline void func_8003A310(Obj *obj) {
    if ((u32)(obj->unk6 - 6) < 2) {
        return;
    }
    switch (obj->unk2E) {
    case 0:
    case 1:
    case 2:
    case 3:
        obj->unk8C = 0;
        break;
    case 4:
        obj->unk8C = 0x20;
        break;
    case 5:
        obj->unk8C = 0xE0;
        break;
    case 6:
        obj->unk8C = 0x40;
        break;
    case 7:
        obj->unk8C = 0xC0;
        break;
    }
}

extern void func_80038AC0(u8 *);

/* Keep the three rotation switches separate, one per mode, then handle platforms. */
void func_8003A384(u8 *obj) {
    switch (obj[5]) {
    case 0:
        func_80038AC0(obj);
        func_8003A310((Obj *)obj);
        break;
    case 1:
        func_80038AC0(obj);
        func_8003A310((Obj *)obj);
        break;
    case 2:
        func_80038AC0(obj);
        func_8003A310((Obj *)obj);
        break;
    case 3:
    case 4:
        func_8003A10C(obj);
        break;
    }
}

extern void func_800385EC(u8 *);

/* Object update: init (func_800385EC), run (anim + func_8003A384); when
   D_800A545F is set go to state 2, which clears two linked entries and
   decrements counter D_800A547B (floored at 0) before freeing in state 3. */
void func_8003A4F8(u8 *o) {
    if (D_800A545F != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
        func_800385EC(o);
        o[4]++;
        break;
    case 1:
        func_80022E44(o);
        func_8003A384(o);
        break;
    case 2:
        D_8009B6A0[0xC] = 0;
        *D_8009B698 = 0;
        if (--D_800A547B < 0) {
            D_800A547B = 0;
        }
        o[4] = 3;
        break;
    case 3:
        func_800186E0(o);
        break;
    }
}

/* Setter for D_8007D6A0. */
void func_8003A604(s32 a0) {
    D_8007D6A0 = a0;
}

extern u8 *func_8003A8A8(u8, u8 *, u8);

/* Unpack entry idx of archive arc (offset table at arc+4) into dst: an LZ
   stream of flag bytes, each bit selecting a back-reference (expanded by
   func_8003A8A8) or a literal byte. If tag != -1 a 16-byte header
   {0x10, 0, 1, tag} is written first (probably a TIM header). */
void func_8003A614(u8 *arc, s32 idx, u8 *dst, s32 tag) {
    s32 *t;
    s32 n;
    u8 *p;
    u8 flags;
    u8 a;
    u8 c;

    t = (s32 *)(arc + 4);
    t += idx;
    n = t[1] - t[0];
    if (tag != -1) {
        ((s32 *)dst)[0] = 0x10;
        ((s32 *)dst)[1] = 0;
        ((s32 *)dst)[2] = 1;
        ((s32 *)dst)[3] = tag;
        dst += 0x10;
    }
    p = arc + t[0];
    while (1) {
        flags = *p++;
        if (--n <= 0) {
            break;
        }
        if (flags & 0x1) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x2) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x4) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x8) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x10) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x20) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x40) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x80) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = func_8003A8A8(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_8003A8A8);

extern u8 *D_1F800348;

/* Probably loads a character portrait: for obj->unk2 == 0 (big, archive
   D_1F800348) or 1..3 (small, D_1F800350) unpack entry *obj->unk24 to
   0x801FB000 and clear its VRAM area, then upload the CLUT and remember
   the entry in D_8009B698 slot D_1F8001F4. */
void func_8003B0D4(u8 *o) {
    TileRect r;
    switch (o[2]) {
    case 0:
        func_8003A614(D_1F800348, **(u16 **)(o + 0x24), TEXLOAD_BUF, 0);
        r.y = 2;
        r.w = 0x10;
        r.h = 0x50;
        r.x = D_1F8001F4 << 4;
        ClearImage(&r, 0, 0, 0);
        break;
    case 1:
    case 2:
    case 3:
        func_8003A614(D_1F800350, **(u16 **)(o + 0x24), TEXLOAD_BUF, 0);
        r.y = 2;
        r.w = 0xE;
        r.h = 0x3A;
        r.x = D_1F8001F4 << 4;
        ClearImage(&r, 0, 0, 0);
        break;
    }
    func_80017498(TEXLOAD_BUF, (s16)((D_1F8001F4 << 4) + 1), 4, 0x80, 0x1E0);
    ((u16 *)D_8009B698)[D_1F8001F4 + 0x14] = **(u16 **)(o + 0x24);
}

/* Project the origin, unpack its screen coordinates, and return the projection result. */
s32 func_8003B214(void *unused, s16 *result) {
    AgentC_SVECTOR origin;
    s32 projected, depth, flags;
    s32 point;
    s32 projection;

    origin.vx = 0;
    origin.vy = 0;
    origin.vz = 0;
    projection = RotTransPers(&origin, &projected, &depth, &flags);
    point = projected;
    result[0] = point;
    result[1] = point >> 16;
    return projection;
}

/* Unpack an archive entry, then load its contents from the staging buffer. */
void func_8003B26C(s32 index) {
    u8 *base = D_1F800354;
    s32 offset = *(s32 *)(base + ((u32)index << 2));

    func_8003EF50(base + offset, DECOMP_BUF);
    func_80017498(DECOMP_BUF, 0x20, 0, 0x80, 0x1EF);
}

extern char D_80013798[]; /* "Not Script File" */
extern s32 printf(const char *, ...);

/* Attach script file `file` to context ctx: check the magic, copy the 64
   labels, set the file (0x80) and code (0x84) pointers and clear unk88.
   Returns 0, or -2 (after printing "Not Script File") on a bad magic. */
s32 func_8003B2C8(ScriptHeader *file, ScriptCtx *ctx) {
    ScriptHeader hdr;
    s32 n;

    hdr = *file;
    if (*(u32 *)hdr.magic != 0x530057) {
        printf(D_80013798);
        D_8009CA04 = 0;
        return -2;
    }
    for (n = 0; n < 0x40; n++) {
        ctx->labels[n] = hdr.labels[n];
    }
    *(ScriptHeader **)((u8 *)ctx + 0x80) = file;
    *(u8 **)((u8 *)ctx + 0x84) = (u8 *)file + 0x88;
    ctx->unk88 = 0;
    return 0;
}

/* Start script ctx at label: returns 1 if already running, 2 if the label is empty, else
   resets stack/vars, sets pc and returns 0. */
s32 func_8003B410(ScriptCtx *ctx, s32 label) {
    s32 i;
    if (ctx->unk88 != 0) {
        return 1;
    }
    if (ctx->labels[label] == 0) {
        return 2;
    }
    ctx->unk88 = 1;
    ctx->pc = ctx->labels[label] - 1;
    ctx->sp = 0;
    for (i = 0x4F; i >= 0; i--) {
        ctx->vars[i] = 0; /* clears vars and the operand registers after them */
    }
    return 0;
}

/* Reset a script context: clear the 64-entry object table D_8009E640, clear unk88 and pc. */
void func_8003B478(ScriptCtx *ctx) {
    s32 i;
    for (i = 0x3F; i >= 0; i--) {
        D_8009E640[i] = NULL;
    }
    ctx->unk88 = 0;
    ctx->pc = 0;
}

/* Read an unaligned little-endian u16 from a byte stream. */
u16 func_8003B4A0(u8 *src) {
    u16 v;
    s32 i;
    for (i = 0; i < 2; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

/* Read an unaligned 32-bit value from a byte stream. */
s32 func_8003B4D8(u8 *src) {
    s32 v;
    s32 i;
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

/* Fetch a script operand: a local var (indexed by *p) or, if imm, a 32-bit immediate at p. */
s32 func_8003B510(u8 *p, u8 imm) {
    ScriptCtx *ctx = D_8009E458;
    s32 v;
    s32 i;
    if (imm == 0) {
        return ctx->vars[*p];
    }
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *p++;
    }
    return v;
}

/* Set current script context unk89 from the sign of a0 (0 -> 0, <0 -> 1, >0 -> 2). */
void func_8003B574(s32 a0) {
    ScriptCtx *ctx = D_8009E458;
    if (a0 == 0) {
        ctx->unk89 = 0;
    } else if (a0 < 0) {
        ctx->unk89 = 1;
    } else {
        ctx->unk89 = 2;
    }
}

/* Script wait tick: increment counter, set unk88 (done) once it reaches the target. */
void func_8003B5A4(void) {
    ScriptCtx *ctx = D_8009E458;
    if (++ctx->unk11D0 >= ctx->unk11D4) {
        ctx->unk88 = 1;
    }
}

/* NONMATCHING notes: variable assignment, GCC folds the source index into the opcode address, 1/45 words differ. */
INCLUDE_ASM("asm/nonmatchings/main_8003473C", func_8003B5D8);

/* Swap the two indexed script variables and advance past both operands. */
void func_8003B68C(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 *op = (u8 *)(ctx->pc + (u32)code);
    s32 first = op[1];
    s32 second = op[2];
    s32 left = ctx->vars[first];
    s32 right = ctx->vars[second];

    ctx->vars[first] = right;
    ctx->vars[second] = left;
    ctx->pc += 3;
}

/* Script op: vars[operand] = func_80022570() (u16, probably a random number). */
void func_8003B6E4(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 idx = D_8009C974[ctx->pc + 1];
    ctx->vars[idx] = func_80022570();
    ctx->pc += 2;
}

/* Script op ARGS n, {flag, var|imm32}...: fetch n operands (func_8003B510
   inlined) and store them in the argument registers unk1190.. (var0..). */
void func_8003B750(void) {
    s32 off = 2;
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    s32 vals[16];
    s32 n;
    s32 i;

    s32 *pv = vals;

    n = code[ctx->pc + 1];
    for (i = 0; i < n; i++) {
        u8 *q = code + (ctx->pc + off);
        u8 imm = *q;
        u8 *p;
        ScriptCtx *c = D_8009E458;
        s32 r;
        p = ++q;
        if (imm == 0) {
            r = c->vars[*p];
        } else {
            s32 v;
            s32 j;
            for (j = 0; j < 4; j++) {
                ((u8 *)&v)[j] = *p++;
            }
            r = v;
        }
        vals[i] = r;
        if (imm == 0) {
            off += 2;
        } else {
            off += 5;
        }
    }
    for (i = 0; i < n; i++) {
        (&ctx->unk1190)[i] = pv[i];
    }
    ctx->pc += off;
}
