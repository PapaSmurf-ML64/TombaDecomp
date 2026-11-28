#include "common.h"

extern u16 D_8009BCCA;
extern u8 D_80014C94[], D_80014C8C[];
extern void func_800229FC(u8 *);
extern void func_800E80E0(void);
extern void func_80115310(void);
extern void func_800E821C(void);
extern void func_801152D8(void);
extern void func_800E8388(void);
extern void func_8011546C(void);
extern void func_80115584(void);
extern void func_80115628(void);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002B704);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002BAB8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002BB9C);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002C7D8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CA40);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CB58);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CC20);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CD7C);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CEF8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CFF4);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D4C8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D534);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D5AC);

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E80E0, else func_80115310 (overlay code). */
void func_8002D624(void) {
    if (D_8009BCCA == 0) {
        func_800E80E0();
    } else {
        func_80115310();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E821C, else func_801152D8 (overlay code). */
void func_8002D660(void) {
    if (D_8009BCCA == 0) {
        func_800E821C();
    } else {
        func_801152D8();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E8388, else func_8011546C (overlay code). */
void func_8002D69C(void) {
    if (D_8009BCCA == 0) {
        func_800E8388();
    } else {
        func_8011546C();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_80115584, else func_80115628 (overlay code). */
void func_8002D6D8(void) {
    if (D_8009BCCA == 0) {
        func_80115584();
    } else {
        func_80115628();
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D714);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D784);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D964);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D9D4);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002DA2C);

/* Empty stub. */
void func_8002DB34(void) {
}

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002DB3C);

/* Empty stub. */
void func_8002DBD0(void) {
}

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002DBD8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002DEC4);

/* Empty stub. */
void func_8002E3A8(void) {
}

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002E3B0);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002E404);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002E494);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002E964);

/* Object init: set data pointer +0x24 to D_80014C94, call func_800229FC, set bytes 4/5/6 = 1/0/0. */
void func_8002EB3C(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C94;
    func_800229FC(obj);
    obj[4] = 1;
    obj[5] = 0;
    obj[6] = 0;
}

/* Object init: set data pointer +0x24 to D_80014C8C, call func_800229FC, set bytes 4/5/6 = 1/1/0. */
void func_8002EB80(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C8C;
    func_800229FC(obj);
    obj[4] = 1;
    obj[5] = 1;
    obj[6] = 0;
}
