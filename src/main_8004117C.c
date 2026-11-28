#include "common.h"

extern u16 D_8009BCC8;
extern u8 *D_8007EB44[];
void func_80041940(s32, s32, s32, s32, s32, s32);
s16 func_80051090(void *, void *);
s16 func_80051488(void *, void *);
s16 func_80044B0C(void *, s32, s32, s32);
s16 func_80043740(void *, s32, s32, s32);
extern u8 D_8009C62B;
void func_80053BB4(void *, void *);
void func_80051C98(void *, void *);
extern s8 D_8009C618;
extern u8 D_8009BCA7;
extern s16 D_800B0778;
extern u8 D_800B0770;
void func_8004E468(void *);
extern u8 *D_1F800164;
extern u16 D_1F80019E;
void SetDrawMode(void *, s32, s32, s32, void *);
void AddPrim(void *, void *);
typedef struct {
    s16 x, y, w, h;
} TileRect;
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} TilePrim;
s16 func_80051284(void *, void *);
void func_800229FC(void *);
extern u8 *D_1F8001E0;
extern u16 D_1F800282;
extern s32 D_1F800278;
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
void func_8004C258(LocalC258 *, s32, s32);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004117C);

void func_80041754(s16 a0, s16 a1, s32 a2) {
    func_80041940(0, a0, a1, a2, 0, 0);
}

void func_80041790(s16 a0, s16 a1, s32 a2) {
    func_80041940(1, a0, a1, a2, 0, 0);
}

void func_800417CC(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(2, a0, a1, a2, a3, a4);
}

void func_80041820(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(3, a0, a1, a2, a3, a4);
}

void func_80041874(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(4, a0, a1, a2, a3, a4);
}

void func_800418C8(s16 a0, s16 a1, s32 a2) {
    func_80041940(5, a0, a1, a2, 0, 0);
}

void func_80041904(s16 a0, s16 a1, s32 a2) {
    func_80041940(8, a0, a1, a2, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80041940);

void func_80041D24(void) {
    if (D_8009BCC8 == 0) {
        func_80122688();
    } else if (D_8009BCC8 == 4) {
        func_8011D498();
    }
}

void func_80041D6C(void) {
    if (D_8009BCC8 == 0) {
        func_8012298C();
    } else if (D_8009BCC8 == 4) {
        func_8011D79C();
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80041DB4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80041FFC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042104);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042204);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042478);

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

/* NONMATCHING notes: regalloc - target keeps table ptr in $a1 and s16 index in $v0 */
INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042610);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042654);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042A40);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042C20);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042F20);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042FE4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80042FF0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800431CC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004339C);

s16 func_800436CC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_8004339C(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043740);

s16 func_80043AB0(u8 *a0, s16 a1, s16 a2, s32 a3) {
    D_1F800278 = func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043740(a0, a1, a2, (s16)((a3 & 1) | 0xFF00));
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043B3C);

s16 func_80043D2C(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043B3C(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043DA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80043F14);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044050);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044184);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800442FC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800443CC);

s16 func_80044620(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_800443CC(a0, a1, a2);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044694);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800448D4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80044B0C);

s16 func_800450FC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80044B0C(a0, a1, a2, -1);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045174);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045310);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045570);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045780);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800458B0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800459E0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045AF8);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045C54);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045D0C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80045EFC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80046264);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004637C);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004CFE0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D0C0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D1A0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D2A8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D448);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D5F0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D7E0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004D91C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DA28);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DB3C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DC34);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DD14);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004DFA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E244);

void func_8004E3EC(void) {
    u8 *p = &D_800B0770;
    if (D_8009C618 != 3) {
        if (D_8009BCA7 != 0) {
            D_800B0778 = 0x78;
        }
        if (D_800B0778 == 0 && (*p & 1)) {
            func_8004E468(p);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E468);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E590);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E714);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004E900);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004EB10);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004ED80);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004EFA8);

void func_8004F24C(s16 tpage, s32 z) {
    u8 *prim = D_1F800164;
    SetDrawMode(prim, 0, 0, tpage, 0);
    AddPrim(D_1F8001E0 + z * 4, prim);
    D_1F800164 += 0xC;
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004F2CC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004F3DC);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004FD28);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8004FE24);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800509F4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050AD0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050BBC);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050C94);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050D80);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050EA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80050FE0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051090);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051284);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051488);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051604);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051804);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051A18);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051C98);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051DA4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80051EE0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052100);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800521E0);

void func_800522B4(void *a0, void *a1) {
    func_80051090(a0, a1);
}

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052350);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005242C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052558);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052624);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800526E4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800527C8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800529A8);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052B88);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052D5C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80052F20);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800530F0);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005368C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053808);

void func_800539E0(void) {
    if (D_8009BCC8 == 0) {
        func_801242E8();
    } else {
        func_8011F158();
    }
}

void func_80053A1C(void) {
    if (D_8009BCC8 == 0) {
        func_80124CC8();
    } else {
        func_8011F218();
    }
}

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

void func_80053AF0(void) {
    if (D_8009BCC8 == 1) {
        func_80123748();
    } else {
        func_8011D178();
    }
}

void func_80053B30(u8 *a0, u8 *a1) {
    a1[0x69] = 0;
    if (func_80051284(a0, a1) == 1) {
        **(s32 **)(a0 + 0x40) += *(s16 *)(a1 + 0x80) << 8;
    }
}

void func_80053B94(void *a0, void *a1) {
    func_80051284(a0, a1);
}

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80053BB4);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055A44);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055BA0);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055E0C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80055ED4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_8005606C);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056284);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056498);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800566E4);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056804);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056970);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056BBC);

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

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056D24);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056E00);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80056F94);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80057044);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_80057188);

INCLUDE_ASM("asm/nonmatchings/main_8004117C", func_800574BC);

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

void func_80057C3C(u8 *p, s16 a1) {
    *(s16 *)(p + 0xAC) = a1;
    *(s32 *)(p + 0x24) = (*(s32 **)(p + 0xA8))[a1];
    func_800229FC(p);
}
