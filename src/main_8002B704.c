#include "common.h"

extern u16 D_8009BCCA;
extern s32 D_8009BCBC;
extern u8 *func_800183E4(void);
extern s32 D_800A38DC;
extern s16 D_8007D988[];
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

extern s32 D_800A38DC;
extern s16 D_8007D988[]; /* probably a sine table indexed in 360ths */

/* Scaled table lookup of D_800A38DC (8.8 fixed, wrapped by 360); result
   *567/4096, biased by -20 when positive, +20 otherwise. */
s16 func_8002D964(void) {
    s32 t = D_800A38DC;
    s32 v = D_8007D988[(t >> 8) / 360] * 567 >> 12;
    if (t > 0) {
        v -= 20;
    } else {
        v += 20;
    }
    return v;
}

/* Table lookup D_8007D988[(D_800A38DC >> 8) / 360] scaled by 1027/4096 (probably a sine/angle table). */
s32 func_8002D9D4(void) {
    return (D_8007D988[(D_800A38DC >> 8) / 360] * 1027) >> 12;
}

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

/* If D_8009BCBC == 0, allocate an entry via func_800183E4 and init it as type 0xD with param a0 at +0xC. */
void func_8002E3B0(u8 a0) {
    u8 *e;
    if (D_8009BCBC == 0) {
        e = func_800183E4();
        if (e != NULL) {
            e[0] = 1;
            e[2] = 0xD;
            e[0xC] = a0;
        }
    }
}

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
