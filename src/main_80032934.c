#include "common.h"

extern u16 D_8009BCC8;
extern void func_8011BB54(void);
extern void func_80119894(void);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80032934);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80032DB4);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_8003301C);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_800330EC);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_800332CC);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80033374);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80033404);

INCLUDE_ASM("asm/nonmatchings/main_80032934", func_80033488);

/* Empty stub. */
void func_80033858(void) {
}

/* Dispatch on D_8009BCC8 (probably stage): 0 -> func_8011BB54, 3 -> func_80119894. */
void func_80033860(void) {
    if (D_8009BCC8 == 0) {
        func_8011BB54();
    } else if (D_8009BCC8 == 3) {
        func_80119894();
    }
}
