#include "common.h"
#include "gte_macros.h"

extern s16 D_800B0778;
extern u8 D_1F8001BA;
void func_8001D610(s32);
extern s32 D_80012354[];
extern u8 D_80014C94[], D_80014C8C[];
/* Per-type sprite setup table (12-byte entries). */
typedef struct {
    u16 unk0;   /* -> obj +0x1E */
    u8 pad2[2];
    s16 unk4;   /* index into scratchpad D_1F8002C8[] (texture/model data) */
    u8 pad6[2];
    s32 *tbl;   /* per-variant anim data */
} AnimSetA;
extern AnimSetA D_8007D2E8[];
typedef struct { s32 x, y, z; } Vec3A;
extern u8 *D_8009B6A0;
extern s32 D_1F8002CC;
extern void func_800E7DF8(Obj *, s32, s32);
extern void func_800E8A30(Obj *, s32, s32);
extern void func_800E8758(Obj *, s32, s32);
void func_800316EC(u8 *, s16);
extern s32 D_80012368[];

extern void (*D_8007C848[])(u8 *);

/* Follow the parent at an eight-pixel offset selected by its direction. */
void func_8002EBC4(u8 *o) {
    Obj *obj = (Obj *)o;
    Obj *parent;

    if (!obj->inView) {
        func_80023020(obj);
    }
    switch (obj->substate) {
    case 0:
        obj->substate++;
        /* fall through */
    case 1:
        parent = obj->parent;
        obj->dirFlags = parent->dirFlags & 7;
        switch (obj->dirFlags) {
        case 0:
        case 2:
            obj->unk88 = 0x40;
            obj->rot = 0xE0;
            break;
        case 1:
        case 3:
            obj->unk88 = 0x40;
            obj->rot = 0x20;
            break;
        case 4:
            obj->unk88 = 0x60;
            obj->rot = 0;
            break;
        case 5:
            obj->unk88 = 0x20;
            obj->rot = 0;
            break;
        case 6:
            obj->unk88 = 0x80;
            obj->rot = 0x20;
            break;
        case 7:
            obj->unk88 = 0;
            obj->rot = 0xE0;
            break;
        }
        obj->x.h.i = parent->x.h.i + func_8002296C(obj->unk88, 8);
        obj->y.h.i = parent->y.h.i + func_8002293C(obj->unk88, 8);
        obj->z.h.i = parent->z.h.i;
        if (func_80022A50(obj)) {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    }
}

extern s8 D_80012014[];
extern u8 D_80011F0D[][4];

/* Follow the player and select the variant-1 sprite's frame and rotation. */
void func_8002ED1C(u8 *o) {
    Obj *obj = (Obj *)o;

    obj->inView = D_800A5398.inView;
    obj->rot = 0;
    if (D_800A5398.substate == 2 && D_800A5398.velY2 >= -199 && D_800A5398.unk9C) {
        obj->anim = ((void **)D_80014C8C)[0];
        func_800229FC(obj);
#ifdef VERSION_JP
        if (D_800A5398.velY2 > 0 && *(u16 *)D_800A5398.anim == 0x55) {
#else
        if (D_800A5398.velY2 > 0 && *(u16 *)D_800A5398.anim == 0x47) {
#endif
            obj->rot = D_800A5398.rot;
        }
    } else if (D_800A5398.substate == 4 && D_800A5398.velY2 >= -199) {
        obj->anim = ((void **)D_80014C8C)[0];
        func_800229FC(obj);
        if (D_800A5398.velY2 > 0) {
            obj->rot = D_800A5398.rot;
        }
    } else {
        s32 angle;
        obj->anim = ((void **)D_80014C8C)[1];
        func_800229FC(obj);
        angle = D_800A5398.rot;
        obj->rot = (D_800A5398.dirFlags & 1 ? angle - 32 : angle + 32) & 0xFF;
    }
    obj->xRef->h.i = D_800A5398.xRef->h.i;
    obj->y.h.i = D_800A5398.y.h.i + 4;
    obj->xRef2->h.i = D_800A5398.xRef2->h.i;
    obj->depth = D_800A5398.depth + 1;
    obj->depth = D_800A5398.depth + D_80011F0D[D_80012014[*(u16 *)D_800A5398.anim]][0];
    if (!D_800A5398.padC8[1]) {
        obj->state = 3;
    }
}

/* Object state machine on +4 for a two-variant object (+3 = 0/1): 0 init anim (D_80014C94 / D_80014C8C), 1 run func_80022E44 then func_8002EBC4 / func_8002ED1C, 2 advance, 3 free. */
void func_8002EF20(u8 *o) {
    switch (o[4]) {
    case 0:
        switch (o[3]) {
        case 0:
            *(u8 **)(o + 0x24) = D_80014C94;
            func_800229FC((Obj *)o);
            o[4] = 1;
            o[5] = 0;
            o[6] = 0;
            break;
        case 1:
            *(u8 **)(o + 0x24) = D_80014C8C;
            func_800229FC((Obj *)o);
            o[4] = 1;
            o[5] = 1;
            o[6] = 0;
            break;
        }
        break;
    case 1:
        func_80022E44(o);
        switch (o[3]) {
        case 0:
            func_8002EBC4(o);
            break;
        case 1:
            func_8002ED1C(o);
            break;
        }
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Spawns a type-0x12 sprite child of `src` at integer (x, y, z), taking its frame/clut from D_8009B6A0. */
void func_8002F05C(Obj *src, s32 x, s32 y, s32 z) {
    Obj *o = (Obj *)func_800183E4();
    if (o != NULL) {
        s16 t;
        u16 u;
        u8 *p;
        o->active = 1;
        o->type = 0x12;
        t = src->dirFlags;
        p = D_8009B6A0;
        o->x.w = x << 16;
        o->y.w = y << 16;
        o->z.w = z << 16;
        o->dirFlags = t;
        o->unk1E = *(s16 *)(p + 8);
        u = *(u16 *)(p + 0xA);
        o->unkA = 8;
        o->depth = -0x1C;
        o->unkD = 1;
        o->subtype = 0;
        *(u16 *)((u8 *)o + 8) = u;
        {
            s32 m = D_1F8002CC;
            o->dispatchList |= 0x80;
            o->unk1D = 0x4D;
            *(Obj **)((u8 *)o + 0x90) = src;
            o->model = m;
        }
    }
}

/* If D_8009C260 is set, spawns a type-0x12 sprite at the player's position facing the same way (probably a shadow/effect). */
void func_8002F138(void) {
    Obj *o;
    if (D_8009C260 != 0) {
        o = (Obj *)func_800183E4();
        if (o != NULL) {
            o->active = 1;
            o->type = 0x12;
            o->dirFlags = D_800A5398.dirFlags & 1;
            o->x = D_800A5398.x;
            o->y = D_800A5398.y;
            o->z = D_800A5398.z;
            o->unk1E = 0;
            o->unk8 = GetClut(0x80, 0x1F3);
            o->unkD = 1;
            o->unkA = 8;
            o->subtype = 1;
            o->depth = ((u8 *)&D_800A5398)[0xF] + 1;
            {
                s32 t = D_1F8002CC;
                o->dispatchList |= 0x80;
                o->unk1D = 0x4D;
                o->model = t;
            }
        }
    }
}

extern u8 D_80014CB4[];

/* Track the player's position and choose the sprite height. */
void func_8002F220(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (obj->substate == 0) {
            obj->anim = D_80014CB4;
            func_800229FC(obj);
            /* Store X before reading the player state. */
            *(volatile s16 *)&obj->x.h.i = D_800A5398.x.h.i;
            if (*(u16 *)&D_800A5398.state == 0x405) {
                obj->y.h.i = -36;
            } else {
                if (D_800A5398.y.h.i < -241 && D_800A5398.xRef->h.i >= 243) {
                    obj->y.h.i = -240;
                } else {
#ifdef VERSION_JP
                    obj->y.h.i = -36;
#else
                    obj->y.h.i = -40;
#endif
                }
            }
            obj->z.h.i = D_800A5398.z.h.i;
            obj->state = 1;
            obj->substate = 0;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->substate) {
        case 0:
            obj->substate++;
            /* fall through */
        case 1:
            obj->xRef->h.i = D_800A5398.xRef->h.i;
            if (D_800A5398.y.h.i < -241 && D_800A5398.xRef->h.i >= 243) {
                obj->y.h.i = -240;
            } else {
#ifdef VERSION_JP
                obj->y.h.i = -36;
#else
                obj->y.h.i = -40;
#endif
            }
            obj->xRef2->h.i = D_800A5398.xRef2->h.i;
            obj->dirFlags = D_800A5398.dirFlags & 1;
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

#define HI16(p) (((s16 *)&(p))[1])
/* Object state machine on +4: 0 = place in front of the player (8 px toward its facing, 16 below) with anim D_80012354[type], 1 = animate (func_80022E44/func_80022A50) while +1 is set, 2 advance, 3 free. */
void func_8002F404(Obj *o) {
    switch (o->state) {
    case 0:
        if (o->substate == 0) {
            s32 b;
            s16 z;
            o->anim = (void *)D_80012354[o->subtype];
            func_800229FC(o);
            b = HI16(D_800A5398.x);
            if (D_800A5398.dirFlags & 1) {
                HI16(o->x) = b + 8;
            } else {
                HI16(o->x) = b - 8;
            }
            HI16(o->y) = HI16(D_800A5398.y) + 0x10;
            z = HI16(D_800A5398.z);
            o->state = 1;
            o->substate = 0;
            HI16(o->z) = z;
        }
        break;
    case 1:
        func_80022E44((u8 *)o);
        if (o->inView != 0) {
            switch (o->substate) {
            case 0:
                o->substate++;
            case 1:
                if (func_80022A50((u8 *)o)) {
                    o->state = 2;
                }
                break;
            }
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        func_80018780((u8 *)o);
        break;
    }
}

/* Start the sprite near the player and oscillate it as it rises. */
void func_8002F56C(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (!obj->substate) {
            s32 type = obj->subtype;
            obj->anim = (void *)D_80012354[obj->variant + type];
            func_800229FC(obj);
            obj->x.h.i = D_800A5398.x.h.i;
            obj->y.h.i = D_800A5398.y.h.i - 8;
            obj->z.h.i = D_800A5398.z.h.i;
            obj->depth = D_800A5398.depth - 1;
            obj->state = 1;
            obj->substate = 0;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->inView) {
            switch (obj->substate) {
            case 0:
                obj->timer = 200;
                obj->unk84 = 0;
                switch (obj->variant) {
                case 0:
                    obj->velX2 = 16;
                    obj->velY2 = -0x100;
                    obj->unk88 = 1;
                    break;
                case 1:
                    obj->velX2 = 14;
                    obj->velY2 = -0x140;
                    obj->unk88 = 2;
                    break;
                case 2:
                    obj->velX2 = 18;
                    obj->velY2 = -0x180;
                    obj->unk88 = 1;
                    break;
                case 3:
                    obj->velX2 = 17;
                    obj->velY2 = -0x200;
                    obj->unk88 = 1;
                    break;
                case 4:
                    obj->velX2 = 15;
                    obj->velY2 = -0x220;
                    obj->unk88 = 2;
                    break;
                case 5:
                    obj->velX2 = 16;
                    obj->velY2 = -0x240;
                    obj->unk88 = 1;
                    break;
                }
                obj->substate++;
                /* fall through */
            case 1:
                obj->unk84 = (obj->unk84 + obj->unk88) & 0xFF;
                obj->xRef->h.i = func_8002296C(obj->unk84, obj->velX2);
                obj->y.w -= 0x10000;
                if (--obj->timer == 0) {
                    obj->state = 2;
                }
                break;
            }
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Call the handler in D_8007C848 selected by state byte [3]. */
void func_8002F7C8(u8 *obj) {
    D_8007C848[obj[3]](obj);
}

/* Spawns a type-0x13 child sprite of `src` at its position; mode a1 == 0 uses clut (0x80,0x1F0) and texture D_1F8002CC, otherwise frame 0x14 with texture D_1F8002D8 one layer in front of the player. */
void func_8002F804(Obj *src, s16 mode, s32 param) {
    Obj *o = (Obj *)func_800183E4();
    if (o != NULL) {
        o->active = 1;
        o->type = 0x13;
        o->dirFlags = src->dirFlags;
        *(Vec3A *)&o->x = *(Vec3A *)&src->x;
        if (mode == 0) {
            o->unk1E = 0;
            o->unk8 = GetClut(0x80, 0x1F0);
            o->unkD = 0x81;
            {
                s32 m = D_1F8002CC;
                o->unkA = 8;
                o->depth = -7;
                o->subtype = mode;
                o->variant = param;
                o->unk1D = 0x4D;
                o->parent = src;
                o->model = m;
                o->dispatchList |= 0x80;
            }
        } else {
            s8 t;
            s32 m;
            *(s16 *)((u8 *)o + 0x1E) = 0x14;
            o->unkD = 0;
            m = D_1F8002D8;
            o->unkA = 2;
            o->subtype = mode;
            o->variant = param;
            o->model = m;
            t = D_800A5398.depth;
            o->dispatchList |= 0x80;
            o->unk1D = 0x4D;
            o->parent = src;
            o->depth = t - 1;
        }
    }
}

#ifndef VERSION_JP
/* Clears D_8009C377 and runs the player's per-type routine (overlay code) selected by player type +2. */
void func_8002F948(void) {
    u8 *t = &D_800A5398.type;
    D_8009C377 = 0;
    switch (*t) {
    case 0:
        if (D_8009BCC8 == 9) {
            func_800EDDDC(&D_800A5398, 0, 0);
        }
        break;
    case 1:
        func_800E7DF8(&D_800A5398, 0, *(s16 *)&D_800A5398.dirFlags);
        break;
    case 2:
        func_800E8A30(&D_800A5398, 0, *(s16 *)&D_800A5398.dirFlags);
        break;
    case 3:
        func_800E8758(&D_800A5398, 0, *(s16 *)&D_800A5398.dirFlags);
        break;
    }
}
#endif

typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        s16 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextCmdObj;

#ifdef VERSION_JP
extern s16 D_jp_80075ACC[];
#define TEXT_RESET_PLAYER() do {} while (0)
#else
#define TEXT_RESET_PLAYER() \
    { \
        s32 ptype = D_800A539A; \
        D_8009C377 = 0; \
        switch (ptype) { \
        case 0: \
            if (D_8009BCC8 == 9) { \
                func_800EDDDC(&D_800A5398, 0, 0); \
            } \
            break; \
        case 1: \
            func_800E7DF8(&D_800A5398, 0, (s16)D_800A53C6); \
            break; \
        case 2: \
            func_800E8A30(&D_800A5398, 0, (s16)D_800A53C6); \
            break; \
        case 3: \
            func_800E8758(&D_800A5398, 0, (s16)D_800A53C6); \
            break; \
        } \
    }
#endif

/* Process the timed text command stream, pause inputs, world-anchor GTE projection, and expiry. */
void func_8002FA24(Obj *obj) {
    TextCmdObj *t = (TextCmdObj *)obj;
    /* Scratchpad buffers accessed as literal pointers in the original. */
    GteMatrix *m00 = (GteMatrix *)0x1F800000;
    GteMatrix *m20 = (GteMatrix *)0x1F800020;
    GteSVec *v40 = (GteSVec *)0x1F800040;
    GteSVec *v48 = (GteSVec *)0x1F800048;
    s32 *sxy = (s32 *)0x1F800050;

    switch (t->obj.state) {
    case 0:
        t->text.index = 0;
        t->obj.substate = 0;
        t->obj.state++;
        break;
    case 1:
        if (++t->obj.unk22 >= 60) {
            t->obj.unk22 = 0;
        }
        if ((s16)t->text.unkC6 != -1) {
            if (D_8009BCC8 == 6) {
                D_800B0778 = 4;
            } else {
                D_800B0778 = 120;
            }
        }
        switch (t->obj.substate) {
        case 0:
#ifdef VERSION_JP
            if (D_8009C9D8[0] & D_1F8003C8) {
#else
            if (D_1F8001FC & D_1F8003C6) {
#endif
                t->obj.timer = 1;
            }
            while (1) {
                s16 cmd;

                if (--t->obj.timer != 0) {
                    break;
                }
                t->obj.timer = t->text.delay;
                cmd = *t->text.commands++;
                switch (cmd) {
                case -1:
                    t->text.delay = 0;
                    t->obj.timer = 2;
                    func_80030E30(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.state = 2;
                    break;
                case -2:
                    t->text.delay = 1;
                    t->obj.timer = 2;
                    func_80030E30(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.state = 3;
                    break;
                case -13:
#ifdef VERSION_JP
                    t->obj.timer = 2;
                    *(s16 **)((u8 *)t + 0x94) -= 1;
#else
                    *(s16 **)((u8 *)t + 0x94) -= 1;
                    TEXT_RESET_PLAYER();
                    t->obj.timer = 2;
#endif
                    break;
#ifndef VERSION_JP
                case -14:
                    D_8009C377 = *t->text.commands++;
                    *(s16 *)((u8 *)t + 0x20) = 1;
                    break;
#endif
                case -3:
                    t->text.cursorX = 8;
                    t->text.cursorY += 13;
                    t->obj.timer = 1;
                    break;
                case -11:
                    t->text.unkB8 = 1;
                    t->obj.timer = 1;
                    break;
                case -4:
#ifdef VERSION_JP
                    if (t->text.delay == 1) {
#else
                    if (t->text.delay == 2) {
#endif
                        t->obj.timer = 180;
                    }
                    t->obj.substate = 1;
                    break;
                case -5:
                    func_80030E30(t->text.list);
                    D_800A39B0[t->text.list].count = 0;
                    t->text.cursorX = 8;
#ifdef VERSION_JP
                    t->text.cursorY = 8;
#else
                    t->text.cursorY = 6;
#endif
                    t->obj.timer = 1;
                    break;
                case -6: {
                    u16 ox = t->text.x + (t->text.width >> 1);
                    u16 oy = t->text.y + t->text.height + 48;

                    t->text.width = *t->text.commands++;
                    t->text.height = *t->text.commands++;
                    t->text.dx = -(t->text.width >> 1);
                    t->text.dy = -t->text.height - 48;
                    t->text.x = ox + t->text.dx;
                    t->text.y = oy + t->text.dy;
                    t->text.cursorX = 8;
#ifdef VERSION_JP
                    t->text.cursorY = 8;
#else
                    t->text.cursorY = 6;
#endif
                    t->obj.timer = 1;
                    break;
                }
                case -10: {
                    s32 dx = *t->text.commands++;
                    s32 dy = *t->text.commands++;

                    t->text.x += dx;
                    t->text.y += dy;
                    t->obj.timer = 1;
                    break;
                }
                case -7:
                    t->obj.timer = *t->text.commands++;
                    break;
                case -8:
                    t->text.unkC6 = *t->text.commands++;
                    t->text.unkB6 = *t->text.commands++;
#ifndef VERSION_JP
                    if (t->text.unkB6 == 8) {
                        t->text.unkB6 = 0xFFFF;
                    }
                    D_8009C377 = 1;
#endif
                    t->obj.timer = 1;
                    break;
                case -9:
                    t->text.index = *t->text.commands++;
                    t->obj.timer = 1;
                    break;
                default: {
                    s16 n = D_800A39B0[t->text.list].count++;
                    s32 slot = func_80030A54(t->text.list, cmd & 0xFFF, 0);

                    if ((cmd & 0x7000) == 0x4000) {
                        D_800A4140[t->text.list][n].id = slot | 0xC000;
                        D_800A4140[t->text.list][n].x = t->text.width - 16;
                        D_800A4140[t->text.list][n].y = t->text.height - 16;
                        D_800A4140[t->text.list][n].clut = GetClut(0x150, t->text.index + 0x1F0);
                    } else {
                        D_800A4140[t->text.list][n].id = slot | 0x8000;
                        D_800A4140[t->text.list][n].x = t->text.cursorX;
                        D_800A4140[t->text.list][n].y = t->text.cursorY;
                        D_800A4140[t->text.list][n].clut = GetClut(0x150, t->text.index + 0x1F0);
                    }
                    switch (cmd & 0x7000) {
                    case 0x5000:
                        t->text.cursorX += D_800A5140[(s16)slot].advance;
                        t->obj.timer = 1;
                        break;
                    case 0x6000:
                        break;
                    default:
                        t->text.cursorX += D_800A5140[(s16)slot].advance;
                        break;
                    }
#ifndef VERSION_JP
                    if (D_1F8001FC & D_1F8003C6) {
                        t->obj.timer = 1;
                    }
#endif
                    if ((s16)t->text.unkC6 != -1) {
                        if (--t->text.unkCC == 0) {
#ifdef VERSION_JP
                            func_8001FFE8(D_jp_80075ACC[t->text.unkC6]);
#else
                            func_80020058(11, t->text.unkC6);
#endif
                            t->text.unkCC = 3;
                        }
                    }
                    break;
                }
                }
            }
            break;
        case 1:
            if (t->text.unkB8 == 0) {
                switch (t->text.delay) {
#ifdef VERSION_JP
                case 6:
                case 12:
                    if (D_1F8001FC & D_1F8003C8) {
                        t->obj.substate = 0;
                    }
                    break;
                case 1:
                    if (--t->obj.timer == 0 || (D_1F8001FC & D_1F8003C8)) {
                        t->obj.timer = 1;
                        t->obj.substate = 0;
                    }
                    break;
#else
                case 3:
                case 6:
                    if (D_1F8001FC & D_1F8003C6) {
                        t->obj.substate = 0;
                    }
                    break;
                case 2:
                    if (--t->obj.timer == 0 || (D_1F8001FC & D_1F8003C6)) {
                        t->obj.timer = 1;
                        t->obj.substate = 0;
                    }
                    break;
#endif
                }
            } else {
#ifdef VERSION_JP
                if (D_1F8001BA == 0 && (D_1F8001FC & 0x10)) {
#else
                if (D_1F8001BA == 0 && (D_1F8001FC & 0x4000)) {
#endif
                    func_80020058(10, 10);
                    func_8001D610(4);
                    t->text.delay = 0;
                    t->obj.timer = 2;
                    func_80030E30(t->text.list);
                    t->obj.state = 2;
                    t->obj.substate = 0;
                }
#ifdef VERSION_JP
                if (D_1F8001FC & 0x40) {
                    func_80020058(27, 28);
                    t->obj.substate = 0;
                }
#else
                if (D_1F8001FC & 0x2000) {
                    func_80020058(27, 28);
                    t->obj.timer = 1;
                    t->obj.substate = 0;
                }
#endif
            }
            break;
        }
        if (t->obj.dirFlags != 0) {
            func_80024AEC(m20);
            v40->x = t->obj.unk30;
            v40->y = t->obj.unk34;
            v40->z = t->obj.unk38;
            MulMatrix0(&D_1F8000C0.mat, m20, m00);
            ApplyRotMatrix(v40, m00->t);
            m00->t[0] += D_1F8000C0.mat.t[0];
            m00->t[1] += D_1F8000C0.mat.t[1];
            m00->t[2] += D_1F8000C0.mat.t[2];
            SetRotMatrix(m00);
            SetTransMatrix(m00);
            v48->x = 0;
            v48->y = 0;
            v48->z = 0;
            gte_ldv0(v48);
            gte_rtps();
            {
                s32 xy;
                s32 sy;
                s32 nx, ny;

                gte_stsxy(sxy);
                xy = *sxy;
                t->obj.x.h.i = xy;
                sy = *sxy >> 16;
                nx = xy + t->text.dx;
                t->text.x = nx;
                t->obj.z.h.i = 0;
                ny = (xy >> 16) + t->text.dy;
                t->text.y = ny;
                t->obj.y.h.i = sy;
            }
        }
#ifdef VERSION_JP
        if ((s16)t->text.x < 0) {
            t->text.x = 0;
        }
        if ((s16)t->text.y < 0) {
            t->text.y = 0;
        }
#else
        if ((s16)t->text.x < 8) {
            t->text.x = 8;
        }
#ifdef VERSION_EU
        if ((s16)t->text.y < 24) {
            t->text.y = 24;
        }
#else
        if ((s16)t->text.y < 8) {
            t->text.y = 8;
        }
#endif
#endif
        {
            s16 margin;

#ifdef VERSION_JP
            margin = 320 - (t->text.x + t->text.width);
#else
            margin = 312 - (t->text.x + t->text.width);
#endif
            if (margin < 0) {
                t->text.x += margin;
            }
#ifdef VERSION_JP
            margin = 224 - (t->text.y + t->text.height);
#elif defined(VERSION_EU)
            margin = 232 - (t->text.y + t->text.height);
#else
            margin = 216 - (t->text.y + t->text.height);
#endif
            if (margin < 0) {
                t->text.y += margin;
            }
        }
        D_800A39B0[t->text.list].x = t->text.x;
        D_800A39B0[t->text.list].y = t->text.y;
        if (D_800A39B0[t->text.list].count != -1) {
            t->obj.inView = 1;
            func_80018C40(&t->obj);
        }
        if ((s16)t->text.unkD2 != -1) {
            if (--t->text.unkD2 == 0) {
                func_80030E30(t->text.list);
                TEXT_RESET_PLAYER();
                t->obj.state = 3;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(&t->obj);
        break;
    }
}
#undef TEXT_RESET_PLAYER

/* Build the position list and return the text object allocated by func_80030800. */
void *func_80030734(s32 a0, s32 a1, s16 a2, s16 a3) {
    s16 buf[6];
    buf[1] = a2;
    buf[3] = a3;
    buf[5] = 0;
    return func_80030800(a0, a1, buf, 0, -1);
}

/* Like func_80030734 but with a caller-supplied last argument. */
void func_8003076C(s32 a0, s32 a1, s16 a2, s16 a3, s16 a4) {
    s16 buf[6];
    buf[1] = a2;
    buf[3] = a3;
    buf[5] = 0;
    func_80030800(a0, a1, buf, 0, a4);
}

/* Wrapper: return func_80030800(a0, a1, a2, 1, -1). */
void *func_800307AC(s32 a0, s32 a1, void *a2) {
    return func_80030800(a0, a1, a2, 1, -1);
}

/* Wrapper: return func_80030800(a0, a1, a2, 1, a3). */
void *func_800307D4(s32 a0, s32 a1, void *a2, s16 a3) {
    return func_80030800(a0, a1, a2, 1, a3);
}

typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        u8 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextObject;

/* Reserve a list, initialize its text object and locate the first command. */
void *func_80030800(s32 group, s32 message, void *pos, s32 mode, s32 arg) {
    s16 *coords = pos;
    s32 flag = mode;
    u16 param = arg;
    s32 i, available;
    TextObject *t;
    u32 offset;
    u8 *base;

    for (i = 0; (available = i < 4); i++) {
        if (D_800A39B0[i].count == -1) {
            t = func_800183E4();
            if (t) {
                t->obj.active = 1;
                t->obj.type = 0x1A;
                t->obj.unkA = 10;
                t->obj.variant = group;
                t->obj.unk1E = 20;
                t->obj.depth = 50;
                t->obj.unk2C = 0;
                t->obj.dirFlags = flag;
                if ((s16)flag) {
                    t->obj.unk30 = coords[1];
                    t->obj.unk34 = coords[3];
                    t->obj.unk38 = coords[5];
                } else {
                    t->obj.x.w = coords[1] << 16;
                    t->obj.y.w = coords[3] << 16;
                    t->obj.z.w = 0;
                }
                switch (D_8009C9E4) {
                case 0:
#ifdef VERSION_JP
                    t->text.delay = 12;
#else
                    t->text.delay = 6;
#endif
                    break;
                case 1:
#ifdef VERSION_JP
                    t->text.delay = 6;
#else
                    t->text.delay = 3;
#endif
                    break;
                case 2:
#ifdef VERSION_JP
                    t->text.delay = 1;
#else
                    t->text.delay = 2;
#endif
                    break;
                }
                t->text.width = 256;
                t->text.height = 48;
                t->text.unkB6 = 0xFFFF;
                t->text.unkB8 = 0;
                t->text.dx = -(*(volatile u16 *)&t->text.width >> 1);
                t->text.dy = -*(volatile u16 *)&t->text.height - 48;
                t->text.x = coords[1] + t->text.dx;
                t->text.y = coords[3] + t->text.dy;
                t->text.unkC6 = 0xFFFF;
                t->text.list = i;
                t->text.unkCC = 1;
                t->text.cursorX = 8;
#ifdef VERSION_JP
                t->text.cursorY = 8;
#else
                t->text.cursorY = 6;
#endif
                t->text.unkD2 = param;
                t->obj.timer = 1;
                t->obj.unk22 = 0;
                D_800A39B0[i].count = 0;
                base = (u8 *)*(volatile s32 *)D_1F800398;
                t->text.index = *(u16 *)(base + group * 2 + 16) + message;
                offset = t->text.index * 2;
                base = (u8 *)*(volatile s32 *)D_1F800398;
                base += *(u16 *)(base + 8);
                base += *(u16 *)(base + offset);
                t->text.commands = base;
                return t;
            }
        }
    }
    /* Exhausting the four lists leaves the loop test false and returns NULL. */
    return (void *)available;
}

typedef struct { u32 addr : 24; u32 len : 8; } TextTag;
void SetDrawLoad(void *packet, TileRect *rect);

/* The three uploads share the source cursor and rectangle. */
#define UPLOAD_TEXT_ROWS(rows, offsetY) { \
    packet = (TextTag *)D_1F800164; \
    rect.x = D_800A5140[slot].x; \
    rect.y = D_800A5140[slot].y + (offsetY); \
    rect.w = width; \
    rect.h = (rows); \
    SetDrawLoad(packet, &rect); \
    dest = (u16 *)(packet + 4); \
    for (i = 0; i < width * (rows); i++) { \
        *dest++ = *src++; \
    } \
    packet->addr = ((TextTag *)D_1F8001E0)[1].addr; \
    ((TextTag *)D_1F8001E0)[1].addr = (u32)packet; \
    D_1F800164 += 0x44; \
}

/* Share a cached image or upload it to the last available slot. */
s32 func_80030A54(u16 list, s32 item, s32 bank) {
    s16 slot = -1;
    s16 key = (bank << 12) | (item & 0xFFF);
    s32 i;
    u16 *src, *dest;
    u16 width, height, advance, attr;
    TextTag *packet;
    TileRect rect;

    for (i = 0; i < 60; i++) {
        if (D_800A5140[i].id == key) {
            D_800A5140[i].mask |= 1 << list;
            return (s16)i;
        }
        if (D_800A5140[i].id == -1) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    D_800A5140[slot].mask |= 1 << list;
    src = (u16 *)D_1F800398[bank];
    dest = (u16 *)((item * 2) + (u32)src);
    src = (u16 *)((u8 *)src + dest[0x48]);
    width = *src++;
    height = *src++;
    advance = *src++;
    attr = *src++;
    D_800A5140[slot].id = key;
    D_800A5140[slot].unk8 = 0;
    D_800A5140[slot].advance = advance;
    D_800A5140[slot].height = height;
    D_800A5140[slot].unk9 = attr;

    if (width * height < 27) {
        UPLOAD_TEXT_ROWS(height, 0);
    } else {
        UPLOAD_TEXT_ROWS(height >> 1, 0);
        UPLOAD_TEXT_ROWS(height >> 1, height >> 1);
    }
    return slot;
}

#undef UPLOAD_TEXT_ROWS

/* Releases list a0: clears bit a0 in the owner mask of every slot it references (freeing slots whose mask drops to 0) and marks the list empty (-1). */
void func_80030E30(s32 n) {
    s32 i;
    s32 unused[2];
    if (D_800A39B0[n].count != -1) {
        for (i = 0; i < D_800A39B0[n].count; i++) {
            s32 k = D_800A4140[n][i].id;
            D_800A5140[k].mask &= ~(1 << n);
            if (D_800A5140[k].mask == 0) {
                D_800A5140[k].id = -1;
            }
        }
        D_800A39B0[n].count = -1;
    }
}

