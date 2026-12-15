#include "common.h"
#include "agentS_obj.h"


INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012A6E8", func_8012A6E8);

extern volatile u32 D_1F8002D0;

/* Initialize the sprite, update its animation, or release it. */
void func_8012B208(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        /* Keep the two setup stores before the scratchpad texture load. */
        ((volatile Obj *)obj)->unk1E = 1;
        ((volatile Obj *)obj)->unkD = 0;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
