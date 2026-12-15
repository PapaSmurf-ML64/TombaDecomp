#include "common.h"

INCLUDE_ASM("asm/nonmatchings/main_8005788C", func_8005788C);

/* Set animation index a1 (+0xAC), fetch frame pointer from table at +0xA8 into +0x24, then refresh via func_800229FC. */
void func_80057C3C(u8 *p, s16 a1) {
    *(s16 *)(p + 0xAC) = a1;
    *(s32 *)(p + 0x24) = (*(s32 **)(p + 0xA8))[a1];
    func_800229FC((Obj *)p);
}
