#include "common.h"
extern s16 D_1F8000E6;
extern void func_8002A9FC(u8 *);
extern void func_8002AD74(u8 *);
extern s32 D_1F800198;
extern u8 D_800B0B88[];
extern void (*D_8007C68C[])(u8 *);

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
extern void func_801151F8(void);
extern void func_800E84BC(void);
extern void func_800E7E70(void);
extern void func_80115234(void);
extern void func_800E7FE0(void);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002B704);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002BAB8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002BB9C);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002C7D8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CA40);

/* Probably the player's idle/recover step: decays D_1F8000E6 by 2 and speed +0x24 by 0x80 toward zero (clearing +0x71..0x73 once stopped), then func_8002A9FC and func_8002AD74. */
void func_8002CB58(u8 *o) {
    s32 v;
    if (D_1F8000E6 != 0) {
        if (D_1F8000E6 > 0) {
            D_1F8000E6 -= 2;
            if (D_1F8000E6 < 0) D_1F8000E6 = 0;
        } else {
            D_1F8000E6 += 2;
            if (D_1F8000E6 > 0) D_1F8000E6 = 0;
        }
    }
    v = *(s32 *)(o + 0x24);
    if (v != 0) {
        if (v > 0) {
            *(s32 *)(o + 0x24) = v - 0x80;
        } else {
            *(s32 *)(o + 0x24) = v + 0x80;
        }
    } else {
        o[0x71] = 0;
        o[0x72] = 0;
        o[0x73] = 0;
    }
    func_8002A9FC(o);
    func_8002AD74(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CC20);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CD7C);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CEF8);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002CFF4);

INCLUDE_ASM("asm/nonmatchings/main_8002B704", func_8002D4C8);

/* Dispatch on D_8009BCCA (probably current area/mode): 0/2 -> func_800E7E70, 1/3 -> func_80115234 (overlay code). */
void func_8002D534(void) {
    switch (D_8009BCCA) {
    case 0:
    case 2:
        func_800E7E70();
        break;
    case 1:
    case 3:
        func_80115234();
        break;
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0/2 -> func_800E7FE0, 1/3 -> func_801151F8 (overlay code). */
void func_8002D5AC(void) {
    switch (D_8009BCCA) {
    case 0:
    case 2:
        func_800E7FE0();
        break;
    case 1:
    case 3:
        func_801151F8();
        break;
    }
}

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

/* Dispatch on D_8009BCCA (probably current area/mode): 1 -> func_801151F8, 0/2 -> func_800E84BC (overlay code). */
void func_8002D714(void) {
    switch (D_8009BCCA) {
    case 1:
        func_801151F8();
        break;
    case 0:
    case 2:
        func_800E84BC();
        break;
    }
}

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

/* Runs the update handler D_8007C68C[type] for each active entry of D_800B0B88 (45 entries of 0xD4 bytes), index kept in scratchpad D_1F800198. */
void func_8002DB3C(void) {
    u8 *p = D_800B0B88;
    void (**tbl)(u8 *) = D_8007C68C;
    for (D_1F800198 = 0; D_1F800198 < 0x2D; D_1F800198++, p += 0xD4) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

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

/* Spawns a type-0xD child object of `src` (one depth layer in front), copying its position and variant. */
void func_8002E404(u8 *src) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0xD;
        o[3] = 1;
        o[0xC] = src[2];
        o[0xF] = src[0xF] - 1;
        *(u8 **)(o + 0x90) = src;
        *(s16 *)(o + 0x12) = *(s16 *)(src + 0x12);
        *(s16 *)(o + 0x16) = *(s16 *)(src + 0x16);
        *(s16 *)(o + 0x1A) = *(s16 *)(src + 0x1A);
        *(s16 *)(o + 0xAC) = *(s16 *)(src + 0xAC);
    }
}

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
