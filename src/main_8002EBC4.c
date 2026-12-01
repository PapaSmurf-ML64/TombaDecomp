#include "common.h"
extern s32 D_800122B0[];
extern s32 D_80012354[];
extern u8 D_80014C94[], D_80014C8C[];
void func_8002EBC4(u8 *);
void func_8002ED1C(u8 *);
/* Per-type sprite setup table (12-byte entries). */
typedef struct {
    u16 unk0;   /* -> obj +0x1E */
    u8 pad2[2];
    s16 unk4;   /* index into scratchpad D_1F8002C8[] (texture/model data) */
    u8 pad6[2];
    s32 *tbl;   /* per-variant anim data */
} AnimSetA;
extern AnimSetA D_8007D2E8[];
extern u8 D_8009BCF8;
typedef struct { s32 x, y, z; } Vec3A;
extern u8 *D_8009B6A0;
extern s32 D_1F8002CC;
extern u8 D_8009C377, D_8009C260;
extern void func_800EDDDC(Obj *, s32, s32);
extern void func_800E7DF8(Obj *, s32, s32);
extern void func_800E8A30(Obj *, s32, s32);
extern void func_800E8758(Obj *, s32, s32);
extern u16 GetClut(s32, s32);
typedef struct { s16 count, state, x, y; } ListHdrA;
typedef struct { s16 id; u8 pad2[2]; s16 x; s16 y; } ListEntA;
typedef struct { s16 id; u16 mask; u8 pad4[2]; u8 unk6; u8 pad7[3]; } SlotA;
extern ListHdrA D_800A39B0[];
extern ListEntA D_800A4140[][0x80];
extern SlotA D_800A5140[];
extern s32 D_1F800398;
void func_800316EC(u8 *, s16);
s32 func_80030A54(u16, s32, s32);
extern s32 D_80012368[];

extern void (*D_8007C848[])(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002EBC4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002ED1C);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F220);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F56C);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002FA24);

/* Wrapper: build a 3-entry s16 pair list (second halves a2, a3, 0) and call func_80030800(a0, a1, list, 0, -1). */
void func_80030734(s32 a0, s32 a1, s16 a2, s16 a3) {
    s16 buf[6];
    buf[1] = a2;
    buf[3] = a3;
    buf[5] = 0;
    func_80030800(a0, a1, buf, 0, -1);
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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030800);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030A54);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031124);

/* Walks the halfword command list a1 of the table at scratchpad D_1F800398 and calls func_800316EC for each entry; -1/-2 end, -3/-7 are skipped, -6 skips two more words. */
void func_80031628(u8 *o, s32 idx) {
    u8 *base = (u8 *)D_1F800398;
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
        *(u16 *)(o + 0xCE) += D_800A5140[id].unk6;
        break;
    case 0x6000:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031868);

extern s16 D_1F80016E, D_1F800172;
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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031C90);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031F88);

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
extern u8 D_800A5464;
void func_80028A74(u8, u8, u8, u8);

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
