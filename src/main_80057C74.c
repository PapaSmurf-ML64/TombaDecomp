#include "common.h"

extern u16 D_8009BCC8;
extern void func_8005B1F8(void *);
extern void func_80125C84(void);
extern void func_8011F188(void);
extern u8 *func_80018694(void);
extern void func_8005A184(u8 *);
extern void (*D_8007F988[])(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80057C74);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_800580BC);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058464);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058960);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058E14);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_800593EC);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059514);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059638);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005975C);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059A40);

/* Dispatch on D_8009BCC8 (probably current stage): 0 -> func_80125C84, else func_8011F188. */
void func_80059B1C(void) {
    if (D_8009BCC8 == 0) {
        func_80125C84();
    } else {
        func_8011F188();
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059B58);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059F7C);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A074);

/* Allocate an entry via func_80018694, init it (active = 1, type = a0) and run func_8005A184 on it. */
void func_8005A108(u8 a0) {
    u8 *e = func_80018694();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
        func_8005A184(e);
    }
}

/* Allocate an entry via func_80018694 and init it (active = 1, type byte [2] = a0). */
void func_8005A148(u8 a0) {
    u8 *e = func_80018694();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A184);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A3B0);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A508);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A660);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005A7E0);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005AA98);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005AF70);

/* NONMATCHING notes: init-once (stage/area copy); GCC hoists the state reload above the stage store */
INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005B1A4);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005B1F8);

/* Call the handler in D_8007F988 selected by state byte [3]. */
void func_8005B350(u8 *obj) {
    D_8007F988[obj[3]](obj);
}
