#include "common.h"
#include "agentS_obj.h"

/* Text/sprite draw request passed to func_800E8B6C. */
typedef struct OptText {
    s16 x;
    s16 y;
    s16 kind;
    s16 pad;
    void *data;  /* 0x08 */
    void *font;  /* 0x0C */
    void *extra; /* 0x10 */
} OptText;

extern void func_800E8814(void);
extern void func_800E7EFC(void);
extern void func_800E82F4(void);
extern void func_800E8570(s32 page);
extern void func_800E8964(s16 x, s16 y, s32 idx);
extern void func_800E8B6C(OptText *t, s32 a, s32 b, s32 c);
extern void *D_8009C998;
extern u8 D_800E9C64[];
extern u8 D_800E9DD4[];
extern s16 D_800EA36C;
extern s16 D_800EA370;
extern s16 D_800EA374;
extern s16 D_800EA378;
extern u16 D_800EA37C;
extern u8 D_1F8001CF;
extern u8 D_8009C9E4;
extern u8 D_8009E450;
extern s16 D_8009E744;
extern s16 D_800EA2EC[];
extern void *D_800E9C90[];
extern void *D_800E9CF4[];
extern void *D_800E9D08[];
extern u8 D_800E9348[];
extern u8 D_800E9648[];
extern u8 D_800E9DBC[];

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E73C0);

/* Return immediately. */
void func_800E75C4(void) {
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E75CC);

/* Option page 1 task: 0x2000 exits, 0x4000 cycles D_8009E744 through
   0..5; redraws the page every frame. */
s32 func_800E7960(void) {
    u16 step = D_1F8001D4->unk4E;

    switch (step) {
    case 0:
        D_1F8001D4->unk4E = step + 1;
        break;
    case 1:
        if (D_1F8001FC & 0x2000) {
            func_800204E0(10, 10);
            D_1F8001D4->unk4E = 0;
            D_1F8001D4->unk4C = 1;
        } else if (D_1F8001FC & 0x4000) {
            func_8001FFE8(8);
            if (++D_8009E744 >= 6) {
                D_8009E744 = 0;
            }
            func_80023A3C();
        }
        func_8001F6D4();
        break;
    }
    func_800E7EFC();
    return 0;
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E7A48);

/* Installs D_800E9C64 as the current handler table (D_8009C998). */
void func_800E7D5C(void) {
    D_8009C998 = D_800E9C64;
}

/* Calls func_800E73C0(D_800E9DD4, 0, 0, 1). */
void func_800E7D74(void) {
    func_800E73C0(D_800E9DD4, 0, 0, 1);
}

/* Resets the option-screen view parameters. */
void func_800E7DA4(void) {
    D_800EA378 = 0x1000;
    D_800EA36C = 0;
    D_800EA370 = 0;
    D_800EA374 = 0;
    D_800EA37C = 0x40;
}

extern u8 D_800E9E14[];
extern u8 D_800E9E44[];

/* Probably animates the option title: a decaying bounce (|sin| scaled by
   D_800EA378, which shrinks by 0x20 per frame), then draws the two title
   layers. */
void func_800E7DDC(s32 *paused) {
    if (*paused == 0) {
        D_800EA370 = (s16)func_8002299C((u8)D_800EA37C, D_800EA378) >> 4;
        if (D_800EA370 < 0) {
            D_800EA370 = -D_800EA370;
        }
        D_800EA37C += 2;
        if (D_800EA378 > 0) {
            D_800EA378 -= 0x20;
        }
    }
    func_800E73C0(D_800E9E14, 0, (s16)-D_800EA370, 0);
    func_800E73C0(D_800E9E44, 0, 0, 0);
}

/* Probably redraws option page 0. */
void func_800E7EB0(void) {
    D_1F8001CF = 1;
    func_800E8160();
    func_800E83EC(D_8009C9E4, D_8009E450);
    func_800E8814();
}

/* Probably redraws option page 1. */
void func_800E7EFC(void) {
    D_1F8001CF = 1;
    func_800E82F4();
    func_800E8570(D_8009E744);
    func_800E8814();
}

/* Probably redraws option page 2. */
void func_800E7F40(void) {
    D_1F8001CF = 1;
    func_800E8680();
    func_800E8814();
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E7F74);

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8160);

/* Draws a semi-transparent green 0x38 x 0x18 tile at (0x60, 0x3C)
   (probably the page-1 selection highlight). */
void func_800E82F4(void) {
    u32 *prim;

    prim = D_1F800164;
    SCR->len = 3;
    SCR->code = 0x60;
    SCR->r0 = 0;
    SCR->g0 = 0xFF;
    SCR->b0 = 0;
    SCR->code = 0x62;
    SCR->x0 = 0x60;
    SCR->y0 = 0x3C;
    SCR->w = 0x38;
    SCR->h = 0x18;
    *(STile *)prim = *SCR;
    {
        u32 *ot = D_1F8001E0;
        *prim = (*prim & 0xFF000000) | (ot[6] & 0xFFFFFF);
        D_1F800164 = (u32 *)((u8 *)D_1F800164 + 0x10);
        ot[6] = (ot[6] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E83EC);

extern s16 *D_800EA2A4[];
extern s16 D_800E9EE4[];

/* Draws option page 1: sprite list `page`, the shared list D_800E9EE4 and
   three text labels. */
void func_800E8570(s32 page) {
    s32 tpage = GetTPage(0, 0, 0x200, 0);
    s16 *p = D_800EA2A4[page];

    while (*p != -1) {
        s16 *q = p;
        p += 8;
        func_800E7F74(q, (s16)tpage, 0);
    }
    p = D_800E9EE4;
    while (*p != -1) {
        s16 *q = p;
        p += 8;
        func_800E7F74(q, (s16)tpage, 0);
    }
    func_800E8964(0x60, 0xB0, 0x14);
    func_800E8964(0x60, 0xC0, 0x16);
    func_800E8964(0x20, 0x48, 0x17);
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8680);

/* NONMATCHING notes: draws 16-byte sprite list D_800EA2EC until -1; best 6 words, prologue scheduling (sw s0 / lui s0 order). */
INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8814);

/* Draws text entry `idx` (kind 6) at (x, y). */
void func_800E889C(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 6;
    t.data = D_800E9C90[idx];
    t.font = D_800E9348;
    t.extra = D_800E9CF4[idx];
    func_800E8B6C(&t, 0, 1, 1);
}

/* Draws text entry `idx` (kind 9). */
void func_800E8908(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 9;
    t.data = D_800E9D08[idx];
    t.font = D_800E9648;
    func_800E8B6C(&t, 0, 1, 0);
}

/* Draws text entry `idx` (kind 2) with extra data D_800E9DBC. */
void func_800E8964(s16 x, s16 y, s32 idx) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 2;
    t.data = D_800E9D08[idx];
    t.font = D_800E9648;
    t.extra = D_800E9DBC;
    func_800E8B6C(&t, 0, 1, 2);
}

/* Draws text entry `idx` (kind 9) with caller-chosen mode. */
void func_800E89CC(s16 x, s16 y, s32 idx, s32 mode) {
    OptText t;

    t.x = x;
    t.y = y;
    t.kind = 9;
    t.data = D_800E9D08[idx];
    t.font = D_800E9648;
    func_800E8B6C(&t, 0, 1, mode);
}

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8A24);

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8B6C);

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E8E78);

INCLUDE_ASM("asm/overlays/optsub00/nonmatchings/optsub00", func_800E90CC);
