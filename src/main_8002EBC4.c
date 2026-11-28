#include "common.h"
extern s32 D_1F800398;
extern void func_800316EC(u8 *, s32);
extern s32 D_1F8002D8;
extern s32 D_80012368[];
extern void func_800229FC(u8 *);
extern u8 *func_800183E4(void);

extern void func_80030800(s32, s32, void *, s32, s32);
extern void (*D_8007C848[])(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002EBC4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002ED1C);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002EF20);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F05C);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F138);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F220);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F404);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F56C);

/* Call the handler in D_8007C848 selected by state byte [3]. */
void func_8002F7C8(u8 *obj) {
    D_8007C848[obj[3]](obj);
}

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F804);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_8002F948);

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

/* Wrapper: func_80030800(a0, a1, a2, 1, -1). */
void func_800307AC(s32 a0, s32 a1, void *a2) {
    func_80030800(a0, a1, a2, 1, -1);
}

/* Wrapper: func_80030800(a0, a1, a2, 1, a3). */
void func_800307D4(s32 a0, s32 a1, void *a2, s16 a3) {
    func_80030800(a0, a1, a2, 1, a3);
}

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030800);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030A54);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030E30);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80030EF8);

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800316EC);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031868);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031908);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031B18);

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
    func_800229FC(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800322A4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80032374);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800324B4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800325C0);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800327D8);
