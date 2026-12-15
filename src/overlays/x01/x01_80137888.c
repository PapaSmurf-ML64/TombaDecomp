#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80137888", func_80137888);

extern void *D_8013DAA4;

/* Initialize the sprite and advance its state when the animation ends. */
void func_80137F84(u8 *obj) {
    u8 state = obj[4];

    switch (state) {
    case 0:
        obj[0] = 2;
        *(s16 *)(obj + 0x1E) = 7;
        ((s8 *)obj)[0xF] = -9;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        obj[0xD] = 128;
        *(s32 *)(obj + 0x3C) = *(u32 *)0x1F8002D4;
        *(void **)(obj + 0x24) = D_8013DAA4;
        func_800229FC((Obj *)obj);
        goto advance;
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
        advance:
            obj[4]++;
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_8001872C((Obj *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80137888", func_80138084);
