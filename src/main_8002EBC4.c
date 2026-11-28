#include "common.h"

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

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031628);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800316EC);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031868);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031908);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031B18);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031C90);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031F00);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80031F88);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80032230);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800322A4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_80032374);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800324B4);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800325C0);

INCLUDE_ASM("asm/nonmatchings/main_8002EBC4", func_800327D8);
