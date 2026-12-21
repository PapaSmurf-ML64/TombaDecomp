#include "common.h"
#include "agentM4_list.h"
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

    if (!obj->unk1) {
        func_80023020(obj);
    }
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        /* fall through */
    case 1:
        parent = obj->unk90;
        obj->unk2E = parent->unk2E & 7;
        switch (obj->unk2E) {
        case 0:
        case 2:
            obj->unk88 = 0x40;
            obj->unk8C = 0xE0;
            break;
        case 1:
        case 3:
            obj->unk88 = 0x40;
            obj->unk8C = 0x20;
            break;
        case 4:
            obj->unk88 = 0x60;
            obj->unk8C = 0;
            break;
        case 5:
            obj->unk88 = 0x20;
            obj->unk8C = 0;
            break;
        case 6:
            obj->unk88 = 0x80;
            obj->unk8C = 0x20;
            break;
        case 7:
            obj->unk88 = 0;
            obj->unk8C = 0xE0;
            break;
        }
        obj->x.h.i = parent->x.h.i + func_8002296C(obj->unk88, 8);
        obj->y.h.i = parent->y.h.i + func_8002293C(obj->unk88, 8);
        obj->z.h.i = parent->z.h.i;
        if (func_80022A50(obj)) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

extern s8 D_80012014[];
extern u8 D_80011F0D[][4];

/* Follow the player and select the variant-1 sprite's frame and rotation. */
void func_8002ED1C(u8 *o) {
    Obj *obj = (Obj *)o;

    obj->unk1 = D_800A5398.unk1;
    obj->unk8C = 0;
    if (D_800A5398.unk5 == 2 && D_800A5398.unk7E >= -199 && D_800A5398.unk9C) {
        obj->unk24 = ((void **)D_80014C8C)[0];
        func_800229FC(obj);
        if (D_800A5398.unk7E > 0 && *(u16 *)D_800A5398.unk24 == 0x47) {
            obj->unk8C = D_800A5398.unk8C;
        }
    } else if (D_800A5398.unk5 == 4 && D_800A5398.unk7E >= -199) {
        obj->unk24 = ((void **)D_80014C8C)[0];
        func_800229FC(obj);
        if (D_800A5398.unk7E > 0) {
            obj->unk8C = D_800A5398.unk8C;
        }
    } else {
        s32 angle;
        obj->unk24 = ((void **)D_80014C8C)[1];
        func_800229FC(obj);
        angle = D_800A5398.unk8C;
        obj->unk8C = (D_800A5398.unk2E & 1 ? angle - 32 : angle + 32) & 0xFF;
    }
    obj->unk40->h.i = D_800A5398.unk40->h.i;
    obj->y.h.i = D_800A5398.y.h.i + 4;
    obj->unk44->h.i = D_800A5398.unk44->h.i;
    obj->unkF = D_800A5398.unkF + 1;
    obj->unkF = D_800A5398.unkF + D_80011F0D[D_80012014[*(u16 *)D_800A5398.unk24]][0];
    if (!D_800A5398.padC8[1]) {
        obj->unk4 = 3;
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
        o->unk0 = 1;
        o->unk2 = 0x12;
        t = src->unk2E;
        p = D_8009B6A0;
        o->x.w = x << 16;
        o->y.w = y << 16;
        o->z.w = z << 16;
        o->unk2E = t;
        o->unk1E = *(s16 *)(p + 8);
        u = *(u16 *)(p + 0xA);
        o->unkA = 8;
        o->unkF = -0x1C;
        o->unkD = 1;
        o->unk3 = 0;
        *(u16 *)((u8 *)o + 8) = u;
        {
            s32 m = D_1F8002CC;
            o->unk1C |= 0x80;
            o->unk1D = 0x4D;
            *(Obj **)((u8 *)o + 0x90) = src;
            o->unk3C = m;
        }
    }
}

/* If D_8009C260 is set, spawns a type-0x12 sprite at the player's position facing the same way (probably a shadow/effect). */
void func_8002F138(void) {
    Obj *o;
    if (D_8009C260 != 0) {
        o = (Obj *)func_800183E4();
        if (o != NULL) {
            o->unk0 = 1;
            o->unk2 = 0x12;
            o->unk2E = D_800A5398.unk2E & 1;
            o->x = D_800A5398.x;
            o->y = D_800A5398.y;
            o->z = D_800A5398.z;
            o->unk1E = 0;
            o->unk8 = GetClut(0x80, 0x1F3);
            o->unkD = 1;
            o->unkA = 8;
            o->unk3 = 1;
            o->unkF = ((u8 *)&D_800A5398)[0xF] + 1;
            {
                s32 t = D_1F8002CC;
                o->unk1C |= 0x80;
                o->unk1D = 0x4D;
                o->unk3C = t;
            }
        }
    }
}

extern u8 D_80014CB4[];

/* Track the player's position and choose the sprite height. */
void func_8002F220(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (obj->unk5 == 0) {
            obj->unk24 = D_80014CB4;
            func_800229FC(obj);
            /* Store X before reading the player state. */
            *(volatile s16 *)&obj->x.h.i = D_800A5398.x.h.i;
            if (*(u16 *)&D_800A5398.unk4 == 0x405) {
                obj->y.h.i = -36;
            } else {
                if (D_800A5398.y.h.i < -241 && D_800A5398.unk40->h.i >= 243) {
                    obj->y.h.i = -240;
                } else {
                    obj->y.h.i = -40;
                }
            }
            obj->z.h.i = D_800A5398.z.h.i;
            obj->unk4 = 1;
            obj->unk5 = 0;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            /* fall through */
        case 1:
            obj->unk40->h.i = D_800A5398.unk40->h.i;
            if (D_800A5398.y.h.i < -241 && D_800A5398.unk40->h.i >= 243) {
                obj->y.h.i = -240;
            } else {
                obj->y.h.i = -40;
            }
            obj->unk44->h.i = D_800A5398.unk44->h.i;
            obj->unk2E = D_800A5398.unk2E & 1;
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

#define HI16(p) (((s16 *)&(p))[1])
/* Object state machine on +4: 0 = place in front of the player (8 px toward its facing, 16 below) with anim D_80012354[type], 1 = animate (func_80022E44/func_80022A50) while +1 is set, 2 advance, 3 free. */
void func_8002F404(Obj *o) {
    switch (o->unk4) {
    case 0:
        if (o->unk5 == 0) {
            s32 b;
            s16 z;
            o->unk24 = (void *)D_80012354[o->unk3];
            func_800229FC(o);
            b = HI16(D_800A5398.x);
            if (D_800A5398.unk2E & 1) {
                HI16(o->x) = b + 8;
            } else {
                HI16(o->x) = b - 8;
            }
            HI16(o->y) = HI16(D_800A5398.y) + 0x10;
            z = HI16(D_800A5398.z);
            o->unk4 = 1;
            o->unk5 = 0;
            HI16(o->z) = z;
        }
        break;
    case 1:
        func_80022E44((u8 *)o);
        if (o->unk1 != 0) {
            switch (o->unk5) {
            case 0:
                o->unk5++;
            case 1:
                if (func_80022A50((u8 *)o)) {
                    o->unk4 = 2;
                }
                break;
            }
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780((u8 *)o);
        break;
    }
}

/* Start the sprite near the player and oscillate it as it rises. */
void func_8002F56C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (!obj->unk5) {
            s32 type = obj->unk3;
            obj->unk24 = (void *)D_80012354[obj->unkC + type];
            func_800229FC(obj);
            obj->x.h.i = D_800A5398.x.h.i;
            obj->y.h.i = D_800A5398.y.h.i - 8;
            obj->z.h.i = D_800A5398.z.h.i;
            obj->unkF = D_800A5398.unkF - 1;
            obj->unk4 = 1;
            obj->unk5 = 0;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk1) {
            switch (obj->unk5) {
            case 0:
                obj->unk20 = 200;
                obj->unk84 = 0;
                switch (obj->unkC) {
                case 0:
                    obj->unk7C = 16;
                    obj->unk7E = -0x100;
                    obj->unk88 = 1;
                    break;
                case 1:
                    obj->unk7C = 14;
                    obj->unk7E = -0x140;
                    obj->unk88 = 2;
                    break;
                case 2:
                    obj->unk7C = 18;
                    obj->unk7E = -0x180;
                    obj->unk88 = 1;
                    break;
                case 3:
                    obj->unk7C = 17;
                    obj->unk7E = -0x200;
                    obj->unk88 = 1;
                    break;
                case 4:
                    obj->unk7C = 15;
                    obj->unk7E = -0x220;
                    obj->unk88 = 2;
                    break;
                case 5:
                    obj->unk7C = 16;
                    obj->unk7E = -0x240;
                    obj->unk88 = 1;
                    break;
                }
                obj->unk5++;
                /* fall through */
            case 1:
                obj->unk84 = (obj->unk84 + obj->unk88) & 0xFF;
                obj->unk40->h.i = func_8002296C(obj->unk84, obj->unk7C);
                obj->y.w -= 0x10000;
                if (--obj->unk20 == 0) {
                    obj->unk4 = 2;
                }
                break;
            }
        }
        break;
    case 2:
        obj->unk4++;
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
        o->unk0 = 1;
        o->unk2 = 0x13;
        o->unk2E = src->unk2E;
        *(Vec3A *)&o->x = *(Vec3A *)&src->x;
        if (mode == 0) {
            o->unk1E = 0;
            o->unk8 = GetClut(0x80, 0x1F0);
            o->unkD = 0x81;
            {
                s32 m = D_1F8002CC;
                o->unkA = 8;
                o->unkF = -7;
                o->unk3 = mode;
                o->unkC = param;
                o->unk1D = 0x4D;
                o->unk90 = src;
                o->unk3C = m;
                o->unk1C |= 0x80;
            }
        } else {
            s8 t;
            s32 m;
            *(s16 *)((u8 *)o + 0x1E) = 0x14;
            o->unkD = 0;
            m = D_1F8002D8;
            o->unkA = 2;
            o->unk3 = mode;
            o->unkC = param;
            o->unk3C = m;
            t = D_800A5398.unkF;
            o->unk1C |= 0x80;
            o->unk1D = 0x4D;
            o->unk90 = src;
            o->unkF = t - 1;
        }
    }
}

/* Clears D_8009C377 and runs the player's per-type routine (overlay code) selected by player type +2. */
void func_8002F948(void) {
    u8 *t = &D_800A5398.unk2;
    D_8009C377 = 0;
    switch (*t) {
    case 0:
        if (D_8009BCC8 == 9) {
            func_800EDDDC(&D_800A5398, 0, 0);
        }
        break;
    case 1:
        func_800E7DF8(&D_800A5398, 0, *(s16 *)&D_800A5398.unk2E);
        break;
    case 2:
        func_800E8A30(&D_800A5398, 0, *(s16 *)&D_800A5398.unk2E);
        break;
    case 3:
        func_800E8758(&D_800A5398, 0, *(s16 *)&D_800A5398.unk2E);
        break;
    }
}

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

/* Process the timed text command stream, pause inputs, world-anchor GTE projection, and expiry. */
void func_8002FA24(Obj *obj) {
    TextCmdObj *t = (TextCmdObj *)obj;
    /* Scratchpad buffers accessed as literal pointers in the original. */
    GteMatrix *m00 = (GteMatrix *)0x1F800000;
    GteMatrix *m20 = (GteMatrix *)0x1F800020;
    GteSVec *v40 = (GteSVec *)0x1F800040;
    GteSVec *v48 = (GteSVec *)0x1F800048;
    s32 *sxy = (s32 *)0x1F800050;

    switch (t->obj.unk4) {
    case 0:
        t->text.index = 0;
        t->obj.unk5 = 0;
        t->obj.unk4++;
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
        switch (t->obj.unk5) {
        case 0:
            if (D_1F8001FC & D_1F8003C6) {
                t->obj.unk20 = 1;
            }
            while (1) {
                s16 cmd;

                if (--t->obj.unk20 != 0) {
                    break;
                }
                t->obj.unk20 = t->text.delay;
                cmd = *t->text.commands++;
                switch (cmd) {
                case -1:
                    t->text.delay = 0;
                    t->obj.unk20 = 2;
                    func_80030E30(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.unk4 = 2;
                    break;
                case -2:
                    t->text.delay = 1;
                    t->obj.unk20 = 2;
                    func_80030E30(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.unk4 = 3;
                    break;
                case -13:
                    *(s16 **)((u8 *)t + 0x94) -= 1;
                    TEXT_RESET_PLAYER();
                    t->obj.unk20 = 2;
                    break;
                case -14:
                    D_8009C377 = *t->text.commands++;
                    *(s16 *)((u8 *)t + 0x20) = 1;
                    break;
                case -3:
                    t->text.cursorX = 8;
                    t->text.cursorY += 13;
                    t->obj.unk20 = 1;
                    break;
                case -11:
                    t->text.unkB8 = 1;
                    t->obj.unk20 = 1;
                    break;
                case -4:
                    if (t->text.delay == 2) {
                        t->obj.unk20 = 180;
                    }
                    t->obj.unk5 = 1;
                    break;
                case -5:
                    func_80030E30(t->text.list);
                    D_800A39B0[t->text.list].count = 0;
                    t->text.cursorX = 8;
                    t->text.cursorY = 6;
                    t->obj.unk20 = 1;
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
                    t->text.cursorY = 6;
                    t->obj.unk20 = 1;
                    break;
                }
                case -10: {
                    s32 dx = *t->text.commands++;
                    s32 dy = *t->text.commands++;

                    t->text.x += dx;
                    t->text.y += dy;
                    t->obj.unk20 = 1;
                    break;
                }
                case -7:
                    t->obj.unk20 = *t->text.commands++;
                    break;
                case -8:
                    t->text.unkC6 = *t->text.commands++;
                    t->text.unkB6 = *t->text.commands++;
                    if (t->text.unkB6 == 8) {
                        t->text.unkB6 = 0xFFFF;
                    }
                    D_8009C377 = 1;
                    t->obj.unk20 = 1;
                    break;
                case -9:
                    t->text.index = *t->text.commands++;
                    t->obj.unk20 = 1;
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
                        t->obj.unk20 = 1;
                        break;
                    case 0x6000:
                        break;
                    default:
                        t->text.cursorX += D_800A5140[(s16)slot].advance;
                        break;
                    }
                    if (D_1F8001FC & D_1F8003C6) {
                        t->obj.unk20 = 1;
                    }
                    if ((s16)t->text.unkC6 != -1) {
                        if (--t->text.unkCC == 0) {
                            func_80020058(11, t->text.unkC6);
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
                case 3:
                case 6:
                    if (D_1F8001FC & D_1F8003C6) {
                        t->obj.unk5 = 0;
                    }
                    break;
                case 2:
                    if (--t->obj.unk20 == 0 || (D_1F8001FC & D_1F8003C6)) {
                        t->obj.unk20 = 1;
                        t->obj.unk5 = 0;
                    }
                    break;
                }
            } else {
                if (D_1F8001BA == 0 && (D_1F8001FC & 0x4000)) {
                    func_80020058(10, 10);
                    func_8001D610(4);
                    t->text.delay = 0;
                    t->obj.unk20 = 2;
                    func_80030E30(t->text.list);
                    t->obj.unk4 = 2;
                    t->obj.unk5 = 0;
                }
                if (D_1F8001FC & 0x2000) {
                    func_80020058(27, 28);
                    t->obj.unk20 = 1;
                    t->obj.unk5 = 0;
                }
            }
            break;
        }
        if (t->obj.unk2E != 0) {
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
        if ((s16)t->text.x < 8) {
            t->text.x = 8;
        }
        if ((s16)t->text.y < 8) {
            t->text.y = 8;
        }
        {
            s16 margin;

            margin = 312 - (t->text.x + t->text.width);
            if (margin < 0) {
                t->text.x += margin;
            }
            margin = 216 - (t->text.y + t->text.height);
            if (margin < 0) {
                t->text.y += margin;
            }
        }
        D_800A39B0[t->text.list].x = t->text.x;
        D_800A39B0[t->text.list].y = t->text.y;
        if (D_800A39B0[t->text.list].count != -1) {
            t->obj.unk1 = 1;
            func_80018C40(&t->obj);
        }
        if ((s16)t->text.unkD2 != -1) {
            if (--t->text.unkD2 == 0) {
                func_80030E30(t->text.list);
                TEXT_RESET_PLAYER();
                t->obj.unk4 = 3;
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
                t->obj.unk0 = 1;
                t->obj.unk2 = 0x1A;
                t->obj.unkA = 10;
                t->obj.unkC = group;
                t->obj.unk1E = 20;
                t->obj.unkF = 50;
                t->obj.unk2C = 0;
                t->obj.unk2E = flag;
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
                    t->text.delay = 6;
                    break;
                case 1:
                    t->text.delay = 3;
                    break;
                case 2:
                    t->text.delay = 2;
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
                t->text.cursorY = 6;
                t->text.unkD2 = param;
                t->obj.unk20 = 1;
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

/* Position the text list, expire it, and release its slot ownership. */
void func_80030EF8(u8 *o) {
    u8 state = o[4];

    switch (state) {
    case 0:
        o[4] = state + 1;
        if (*(u16 *)(o + 0xB6) == 2 && *(u16 *)(o + 0xB4) == 0) {
            *(u16 *)(o + 0x20) = 40;
        } else {
            *(u16 *)(o + 0x20) = 120;
        }
        break;
    case 1:
        D_800A39B0[*(u16 *)(o + 0xCA)].x = *(u16 *)(o + 0xBE);
        D_800A39B0[*(u16 *)(o + 0xCA)].y = *(u16 *)(o + 0xC0);
        o[1] = 1;
        func_80018C40(o);
        if (--*(s16 *)(o + 0x20) == 0 || D_800A39B0[*(u16 *)(o + 0xCA)].state == -1) {
            D_800A39B0[*(u16 *)(o + 0xCA)].state = -1;
            goto advance;
        }
        break;
    case 2: {
        s32 i;
        s32 list = *(u16 *)(o + 0xCA);

        for (i = 0; i < D_800A39B0[list].count; i++) {
            s32 k = D_800A4140[(u16)list][i].id;
            u16 mask = D_800A5140[k].mask & ~(1u << (u16)list);

            D_800A5140[k].mask = mask;
            if (mask == 0) {
                D_800A5140[k].id = -1;
            }
            list = *(u16 *)(o + 0xCA);
        }
        D_800A39B0[*(u16 *)(o + 0xCA)].count = -1;
    advance:
        o[4]++;
        break;
    }
    case 3:
        func_80018780(o);
        break;
    }
}

/* NONMATCHING: stage text lookup and line advance registers, 24/321 words differ. */
extern u8 D_8009BCAB;
extern u8 *D_8007CF6C[], D_8007CF44[], *D_8007D288[];
extern u16 D_8007D05C[], D_8007D1AC[];
extern u8 D_8007D274[];
extern s8 D_8007D2D8[];
void func_80031628(u8 *, s32);

/* Reserve a message list and append the selected stage text and its decorations. */
u8 *func_80031124(s32 id, s32 mode) {
    s32 i;
    /* Keep both stage lookups in saved registers across allocation and the
       text block base separate from the temporary table address. */
    register u8 *pair asm("s1");
    register u8 *entry asm("s5");
    register u8 *base asm("a1");
    TextObject *t;
    s16 *commands;
    s16 skip;
    s16 v;
    u16 orgX;
    u16 *start;

    D_8009BCAB = 0xFF;
    for (i = 2; i >= 0; i--) {
        if (D_800A39B0[i].count == -1) {
            D_8009BCAB = i;
            D_800A39B0[i].state = i;
            break;
        }
    }
    if (D_8009BCAB == 0xFF) {
        return NULL;
    }
    if (mode == 1) {
        func_8001FFE8(12);
    }
    if ((u32)(mode - 2) < 2) {
        pair = D_8007CF6C[id] + D_8009BCC8 * 2;
        if (pair[0] == 0xFF) {
            pair = D_8007CF44 + D_8009BCC8 * 2;
        }
    } else {
        entry = D_8007D288[D_8009BCC8] + id;
    }
    skip = 0;
    t = func_800183E4();
    if (t) {
        t->obj.unk0 = 1;
        t->obj.unk2 = 0x1C;
        t->obj.unkA = 12;
        /* Byte offsets keep GCC from reordering initialization around the
           list index load and folding the position reads below. */
        *(u16 *)((u8 *)t + 0x1E) = 20;
        *(u16 *)((u8 *)t + 0x2C) = 0;
        t->obj.unkF = 0;
        *(s32 *)((u8 *)t + 0x10) = 160 << 16;
        t->obj.y.w = (180 - (3 - D_8009BCAB) * 20) << 16;
        t->obj.z.w = 0;
        t->text.delay = id;
        t->text.unkB6 = mode;
        switch (mode) {
        case 0:
            t->text.width = D_8007D05C[id] + 96;
            break;
        case 1:
            t->text.width = D_8007D05C[id] + 120;
            break;
        case 2:
        case 3:
            t->text.width = D_8007D1AC[id] + 16;
            break;
        }

        /* Center the text and set up the origin and cursor. Volatile reads
           preserve the reloads of the offsets and list index. */
        orgX = *(u16 *)((u8 *)t + 0x12);
        *(u16 *)((u8 *)t + 0xC4) = 20;
        *(u16 *)((u8 *)t + 0xC6) = 0xFFFF;
        *(u16 *)((u8 *)t + 0xBA) = -(*(u16 *)((u8 *)t + 0xC2) >> 1);
        *(u16 *)((u8 *)t + 0xBC) = 0;
        *(u16 *)((u8 *)t + 0xC0) = *(u16 *)((u8 *)t + 0x16) + *(volatile u16 *)((u8 *)t + 0xBC);
        *(u16 *)((u8 *)t + 0xBE) = orgX + *(volatile u16 *)((u8 *)t + 0xBA);
        *(u16 *)((u8 *)t + 0xCA) = D_8009BCAB;
        *(u16 *)((u8 *)t + 0xCC) = 1;
        *(u16 *)((u8 *)t + 0xCE) = 8;
        *(u16 *)((u8 *)t + 0xD0) = 6;
        *(u16 *)((u8 *)t + 0x20) = 1;
        *(u16 *)((u8 *)t + 0x22) = 0;
        D_800A39B0[((volatile TextObject *)t)->text.list].count = 0;

        base = (u8 *)D_1F800398[0];
        if ((u32)(mode - 2) < 2) {
            start = (u16 *)(pair[0] * 2 + (u32)base);
            t->text.index = start[8] + pair[1];
        } else {
            u32 stage = D_8009BCC8;
            u16 value = *entry;
            start = (u16 *)(base + (D_8007D274[stage] * 2 + 16));
            if ((u8)value == 0xFF) {
                /* Reuse the command pointer for the fallback byte pair. */
                commands = (s16 *)(D_8007CF44 + stage * 2);
                start = (u16 *)(((u8 *)commands)[0] * 2 + (u32)base);
                t->text.index = start[8] + ((u8 *)commands)[1];
            } else {
                t->text.index = value + *start;
            }
        }
        if (mode == 1) {
            s32 j;
            for (j = 0; ; j++) {
                if (D_8007D2D8[j] == -1) {
                    func_80031628((u8 *)t, 0);
                    break;
                }
                if (D_8007D2D8[j] == id) {
                    func_80031628((u8 *)t, 1);
                    break;
                }
            }
        }

        base = (u8 *)D_1F800398[0];
        base += *(s16 *)(base + 8);
        start = (u16 *)(base + t->text.index * 2);
        commands = (s16 *)(base + (s16)*start);
        while (1) {
            v = *commands++;
            if ((u16)(v + 2) < 2) {
                if (mode == 0 || mode == 3) {
                    func_80031628((u8 *)t, 2);
                }
                break;
            }
            if (skip && v != -12) {
                continue;
            }
            switch (v) {
            case -1:
            case -2:
            case -3:
            case -4:
            case -7:
                break;
            case -5:
                t->text.cursorX = t->text.x + 8;
                t->text.cursorY = t->text.y + 8;
                break;
            case -6: {
                u16 half, y, x;
                /* Keep height separate from the reloaded Y offset. */
                register u16 height asm("v1") = t->text.height;

                half = t->text.width >> 1;
                commands += 2;
                t->text.dx = -half;
                t->text.dy = 0;
                y = ((volatile TextObject *)t)->text.y + height;
                t->text.y = y + ((volatile TextObject *)t)->text.dy;
                x = ((volatile TextObject *)t)->text.x + half;
                t->text.x = x + ((volatile TextObject *)t)->text.dx;
                break;
            }
            case -8:
                t->text.unkC6 = *commands++;
                break;
            case -12:
                if (mode != 1) {
                    skip ^= 1;
                }
                break;
            default:
                func_800316EC((u8 *)t, v);
                break;
            }
        }
    }
    return (u8 *)t;
}

/* Walks the halfword command list a1 of the table at scratchpad D_1F800398 and calls func_800316EC for each entry; -1/-2 end, -3/-7 are skipped, -6 skips two more words. */
void func_80031628(u8 *o, s32 idx) {
    u8 *base = (u8 *)D_1F800398[0];
    u8 *tbl = base + *(s16 *)(base + 8);
    s16 *p;
    s16 v;
    idx *= 2;
    p = (s16 *)(tbl + *(s16 *)(tbl + idx));
    while (1) {
        v = *p++;
        if ((u16)(v + 2) < 2) break;
        if (v == -3) continue;
        if (v == -7) continue;
        if (v == -6) { p += 2; continue; }
        func_800316EC(o, v);
    }
}

/* Appends command v to list o+0xCA: allocates a slot via func_80030A54(list, v & 0xFFF) and records it with a position (type 0x4000: o+0xC2/0xC4 - 16, else the cursor o+0xCE/0xD0); except for type 0x6000 the cursor x advances by the slot's width. */
void func_800316EC(u8 *o, s16 v) {
    s32 n;
    s32 id;
    s32 k;
    n = D_800A39B0[*(u16 *)(o + 0xCA)].count++;
    id = func_80030A54(*(u16 *)(o + 0xCA), v & 0xFFF, 0);
    if ((v & 0x7000) == 0x4000) {
        D_800A4140[*(u16 *)(o + 0xCA)][n].id = id | 0x4000;
        D_800A4140[*(u16 *)(o + 0xCA)][n].x = *(u16 *)(o + 0xC2) - 0x10;
        D_800A4140[*(u16 *)(o + 0xCA)][n].y = *(u16 *)(o + 0xC4) - 0x10;
    } else {
        D_800A4140[*(u16 *)(o + 0xCA)][n].id = id;
        D_800A4140[*(u16 *)(o + 0xCA)][n].x = *(u16 *)(o + 0xCE);
        D_800A4140[*(u16 *)(o + 0xCA)][n].y = *(u16 *)(o + 0xD0);
    }
    k = v & 0x7000;
    switch (k) {
    case 0x5000:
    default:
        *(u16 *)(o + 0xCE) += D_800A5140[id].advance;
        break;
    case 0x6000:
        break;
    }
}

void func_800EF7C0(Obj *);
void func_800F5D5C(Obj *);
void func_800EFC0C(Obj *);
void func_800F026C(Obj *);
void func_800F0A60(Obj *);
void func_800F0590(Obj *);

/* Dispatch the current stage to its info2 object handler. */
void func_80031868(Obj *obj) {
    switch (D_8009BCC8) {
    case 5:
        func_800EF7C0(obj);
        break;
    case 11:
        func_800F5D5C(obj);
        break;
    case 16:
        func_800EFC0C(obj);
        break;
    case 17:
        func_800F026C(obj);
        break;
    case 8:
        func_800F0A60(obj);
        break;
    case 19:
        func_800F0590(obj);
        break;
    }
}

extern u8 D_80012680[];
s32 GetGraphType(void);

/* Initialize, animate, or release the rising sprite. */
void func_80031908(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s16 depth;
        u8 palette;
        Fix32 *z;

        obj->unk4 = state + 1;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            depth = 0xA5;
        } else {
            depth = 0x35;
        }
        palette = obj->unkC;
        obj->unk1E = depth;
        obj->unkF = -9;
        obj->unkA = 0xE;
        obj->unkD = 0x81;
        /* Preserve the original store order across the texture and position setup. */
        *(volatile s16 *)&obj->unk8 = GetClut(0x160, palette + 0x1F1);
        *(volatile u16 *)&obj->unk2E = 0;
        *(void **)((u8 *)obj + 0x24) = D_80012680;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D8;
        *(s32 *)((u8 *)obj + 0x30) = D_1F80016A * 0x10000;
        z = obj->unk44;
        *(s16 *)((u8 *)obj + 0x16) = D_1F80016E;
        z->h.i = D_1F800172;
        obj->unk82 = -0xC00;
        obj->unk20 = 1;
        obj->unkB4 = 0x80;
        obj->unkB6 = 0;
        obj->unkB8 = 0x64;
        func_800229FC(obj);
        break;
    }
    case 1: {
        s16 offset;

        obj->unk1 = 1;
        func_80018C40(obj);
        if (--obj->unk20 == 0) {
            obj->unk20 = 1;
            if (--obj->unkB4 == 0) {
                obj->unk4++;
            }
        }
        obj->unkB6 = (obj->unkB6 + 8) & 0xFF;
        obj->unkB8 += 2;
        offset = func_8002299C(obj->unkB6, 0x10);
        obj->unk40->w = obj->unk30 + offset * 0x10000;
        obj->y.w += obj->unk82 * 0x10;
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Timed object: 0 init (anim D_800122B0[variant], timer = +0xB4), 1 wait the timer, then reload it from +0xB6 and run func_80018C40 each frame until it expires again; 2 advance, 3 free. */
void func_80031B18(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unkA = 7;
        o->unkF = -0x14;
        *(s16 *)((u8 *)o + 0x1E) = 0x14;
        o->unkD = 0;
        o->unk3C = D_1F8002D8;
        o->unk24 = (void *)D_800122B0[o->unkC];
        func_800229FC(o);
        o->unk5 = 0;
        o->unk20 = *(s16 *)((u8 *)o + 0xB4);
        o->unk4++;
        break;
    case 1:
        switch (o->unk5) {
        case 0:
            if (--o->unk20 == 0) {
                o->unk20 = *(s16 *)((u8 *)o + 0xB6);
                o->unk5++;
            }
            break;
        case 1:
            if (--o->unk20 == 0) {
                o->unk4++;
            }
            o->unk1 = 1;
            func_80018C40((u8 *)o);
            break;
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780((u8 *)o);
        break;
    }
}

extern void *D_80012364;

/* Spawn sprites at random offsets on alternating frames, then animate or release them. */
void func_80031C90(Obj *obj) {
    Obj *child;
    /* Both paths pass the selected sprite directly to the shared animation call. */
    register Obj *sprite __asm__("$4");
    u32 model;
    void *anim;
    u16 seed;
    s32 radius, angle;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if ((D_1F8001F8 + D_1F800198) & 1) {
                if (--obj->unk20 == -1) {
                    obj->unk4 = 3;
                } else {
                    child = func_800183E4();
                    if (child) {
                        seed = func_80022570();
                        radius = ((seed & 1) << 11) + 0x800;
                        angle = seed & 0xF0;
                        child->unk40->w = obj->unk40->w;
                        child->y.w = obj->y.w;
                        child->unk44->w = obj->unk44->w;
                        child->unk40->w += (D_8007DB88[angle] * radius) >> 4;
                        child->y.w += (D_8007D988[angle] * radius) >> 4;
                        child->unk4 = 1;
                        child->unk0 = 1;
                        child->unk2 = 0x31;
                        child->unk2E = 1;
                        child->unkA = 0;
                        child->unkB = 0;
                        child->unkF = 0;
                        child->unk1E = 0x14;
                        child->unkD = 1;
                        child->unk8 = ((child->unkC + 0x1FC) << 6) | 0x17;
                        /* Group the model and animation loads after the position writes. */
                        do {
                            model = D_1F8002D8;
                            anim = D_80012364;
                            sprite = child;
                        } while (0);
                        goto init;
                    }
                }
            }
            break;
        case 1:
            obj->unk4 = 1;
            obj->unk0 = 1;
            obj->unk2 = 0x31;
            obj->unk2E = 1;
            obj->unkA = 0;
            obj->unkB = 0;
            obj->unkF = 0;
            obj->unk1E = 0x14;
            obj->unkD = 1;
            obj->unk8 = ((obj->unkC + 0x1FC) << 6) | 0x17;
            do {
                model = D_1F8002D8;
                anim = D_80012364;
                sprite = obj;
            } while (0);
init:
            sprite->unk24 = anim;
            sprite->unk3C = model;
            func_800229FC(sprite);
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawns an object of type 0x31 at (a0, a1, a2) (integer coords, stored as 16.16). */
void func_80031F00(s32 x, s32 y, s32 z) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x31;
        o[3] = 0;
        o[0xC] = 0;
        **(s32 **)(o + 0x40) = x << 16;
        *(s32 *)(o + 0x14) = y << 16;
        **(s32 **)(o + 0x44) = z << 16;
        *(s16 *)(o + 0x20) = 0x20;
    }
}

void func_80032230(u8 *o);

/* Emit type-0x32 sprites on alternate updates or animate a single sprite. */
void func_80031F88(Obj *obj) {
    Obj *child;
    u16 random, seed;
    s16 radius;
    s32 bit;
    s32 angle;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if ((D_1F8001F8 + D_1F800198) & 1) {
                if (--obj->unk20 == -1) {
                    obj->unk4 = 3;
                } else {
                    child = func_800183E4();
                    if (child) {
                        seed = func_80022570();
                        bit = seed & 1;
                        radius = bit;
                        random = seed;
                        switch (obj->unkC) {
                        case 0:
                            radius = (radius << 11) + 0x800;
                            *(s16 *)&child->unkAC = 0;
                            child->unkA = 0;
                            break;
                        case 1:
                            radius = radius * 0xC00 + 0xC00;
                            *(s16 *)&child->unkAC = func_80022570() & 1;
                            if (*(s16 *)&child->unkAC) {
                                child->unkA = 1;
                                child->unk64 = 0x1800;
                            } else {
                                child->unkA = 0;
                            }
                            break;
                        case 2:
                            radius = (radius << 12) + 0x1000;
                            *(s16 *)&child->unkAC = 1;
                            child->unkA = 1;
                            child->unk64 = 0x1800;
                            break;
                        }
                        angle = random & 0xF0;
                        child->unk40->w = obj->unk40->w;
                        child->y.w = obj->y.w;
                        child->unk44->w = obj->unk44->w;
                        child->unk40->w += (D_8007DB88[angle] * (s32)radius) >> 4;
                        child->y.w += (D_8007D988[angle] * (s32)radius) >> 4;
                        child->unk4 = 1;
                        func_80032230((u8 *)child);
                    }
                }
            }
            break;
        case 1:
            obj->unk4 = 1;
            func_80032230((u8 *)obj);
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (*(s16 *)&obj->unkAC == 1) {
            obj->unk64 += 0x200;
        }
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Probably an object init: sets class/type 0x32, timers and flags, takes the model pointer from D_1F8002D8 and the per-variant data from D_80012368[+0xAC], then calls func_800229FC. */
void func_80032230(u8 *o) {
    o[0] = 1;
    o[2] = 0x32;
    *(s16 *)(o + 0x2E) = 1;
    *(s8 *)(o + 0xF) = -0x1E;
    *(s16 *)(o + 0x1E) = 0x14;
    o[0xD] = 0x80;
    o[0xB] = 0;
    *(s32 *)(o + 0x3C) = D_1F8002D8;
    *(s32 *)(o + 0x24) = D_80012368[*(s16 *)(o + 0xAC)];
    func_800229FC((Obj *)o);
}

/* Spawns a type-0x32 object with variant a0 at (a1, a2, a3); +0x20 is set per variant (0x10/0x18/0x20). */
void func_800322A4(u8 var, s32 x, s32 y, s32 z) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x32;
        o[3] = 0;
        o[0xC] = var;
        **(s32 **)(o + 0x40) = x << 16;
        *(s32 *)(o + 0x14) = y << 16;
        **(s32 **)(o + 0x44) = z << 16;
        switch (o[0xC]) {
        case 0:
            *(s16 *)(o + 0x20) = 0x10;
            break;
        case 1:
            *(s16 *)(o + 0x20) = 0x18;
            break;
        case 2:
            *(s16 *)(o + 0x20) = 0x20;
            break;
        }
    }
}

/* Object init from D_8007D2E8[type] (type 9 uses entry 0): sets +0x1E, the texture data and anim pointer, then common sprite flags; advances state +4. */
void func_80032374(Obj *o) {
    if (o->unk3 != 9) {
        o->unk1E = D_8007D2E8[o->unk3].unk0;
        o->unk3C = D_1F8002C8[D_8007D2E8[o->unk3].unk4];
        o->unk24 = (void *)D_8007D2E8[o->unk3].tbl[o->unkC];
    } else {
        o->unk1E = D_8007D2E8[0].unk0;
        o->unk3C = D_1F8002C8[D_8007D2E8[0].unk4];
        o->unk24 = (void *)D_8007D2E8[0].tbl[0];
    }
    func_800229FC(o);
    o->unkA = 0xD;
    o->unkD = 0x80;
    o->unkF = -7;
    o->unk8C = 0;
    o->unk6B = 0;
    o->unk1C |= 0x80;
    o->unk4++;
}

/* Object step on sub-state +6: 0 = init (anim data from D_8007D2F0[type][variant], copy player layer, priority 0x7F or 0x40 when D_8009BCF8 == 3), 1 = run func_80022A50 and switch to state 2 when it finishes or +1 clears. */
void func_800324B4(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk24 = (void *)D_8007D2E8[o->unk3].tbl[o->unkC];
        func_800229FC(o);
        o->unk1 = D_800A5398.unk1;
        o->unkF = D_800A5398.unkF - 1;
        o->unk6B = 0x7F;
        if (D_8009BCF8 == 3) {
            o->unk6B = 0x40;
        }
        o->unk6++;
        break;
    case 1:
        if (func_80022A50((u8 *)o)) {
            o->unk4 = 2;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        if (o->unk1 == 0) {
            o->unk4 = 2;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

extern s16 D_800A5478;

/* Follow the player and fade until the object timer expires. */
void func_800325C0(Obj *obj) {
    s16 timer;
    u8 brightness;
    u8 next_brightness;
    s16 x;

    switch (obj->unk6) {
    case 0:
        obj->unk24 = (void *)D_8007D2E8[obj->unk3].tbl[obj->unkC];
        func_800229FC(obj);
        obj->unk20 = 180;
        obj->unk6++;
        /* Fall through to the first update. */
    case 1:
        if (obj->unkC == 0 && (D_1F8001F8 & 3) == 0) {
            func_80028A74(0, 0, 0xFF, 2);
        }
        func_80022A50((u8 *)obj);
        obj->unk20--;
        obj->unk1 = D_800A5398.unk1;
        timer = obj->unk20;
        if (timer > 60) {
            brightness = obj->unk6B;
            if (brightness < 0x7F) {
                next_brightness = brightness + 8;
            } else {
                next_brightness = brightness;
            }
        } else if (timer < 0) {
            if (D_800A5478 > 0) {
                D_800A5398.unk0 = 3;
            } else {
                D_800A5398.unk0 = 1;
            }
            D_800A5464 = 3;
            obj->unk6B = 0;
            obj->unk4 = 2;
            goto position;
        } else if (obj->unk6B != 0) {
            next_brightness = obj->unk6B - 2;
        } else {
            next_brightness = 0;
        }
        obj->unk6B = next_brightness;
    position:
        {
            s32 player_x = ((s16 *)D_800A5398.unk40)[1];
            s16 *out = (s16 *)obj->unk40;
            if (D_800A5398.unk2E & 1) {
                x = player_x + 4;
            } else {
                x = player_x - 4;
            }
            out[1] = x;
        }
        ((s16 *)&obj->y)[1] = ((s16 *)&D_800A5398.y)[1] - 8;
        ((s16 *)obj->unk44)[1] = ((s16 *)D_800A5398.unk44)[1];
        switch (obj->unkC) {
        case 0:
            obj->unkF = D_800A5398.unkF + 1;
            break;
        case 1:
            obj->unkF = D_800A5398.unkF - 1;
            break;
        }
        break;
    }
}

/* Object that follows the player (state +6: 0 init with a 60-frame timer, 1 run): fades priority +0x6B in/out with the timer, then sticks to the player's position offset by facing. */
void func_800327D8(Obj *o) {
    s16 t;
    u8 u;
    u8 v;
    s16 v2;
    switch (o->unk6) {
    case 0:
        o->unk24 = (void *)D_8007D2E8[0].tbl[0];
        func_800229FC(o);
        o->unk20 = 0x3C;
        o->unk6++;
    case 1:
        func_80022A50((u8 *)o);
        o->unk20--;
        o->unk1 = D_800A5398.unk1;
        t = o->unk20;
        if (t > 0x20) {
            u = o->unk6B;
            if (u < 0x7F) {
                v = u + 8;
            } else {
                v = u;
            }
        } else if (t < 0) {
            o->unk6B = 0;
            o->unk4 = 2;
            goto pos;
        } else {
            v = o->unk6B;
            if (v != 0) {
                v -= 8;
            } else {
                v = 0;
            }
        }
        o->unk6B = v;
    pos:
        {
            s32 b = ((s16 *)D_800A5398.unk40)[1];
            s16 *q = (s16 *)o->unk40;
            if (D_800A5398.unk2E & 1) {
                v2 = b + 4;
            } else {
                v2 = b - 4;
            }
            q[1] = v2;
        }
        ((s16 *)&o->y)[1] = ((s16 *)&D_800A5398.y)[1] - 8;
        ((s16 *)o->unk44)[1] = ((s16 *)D_800A5398.unk44)[1];
        o->unkF = D_800A5398.unkF - 1;
        break;
    }
}
