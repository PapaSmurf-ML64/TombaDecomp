#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80128590", func_80128590);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80128590", func_80128780);

void func_80128590(Obj *);
void func_80128780(Obj *);

/* Select the update for the current substate. */
void func_80128900(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80128590(obj);
        break;
    case 2:
        func_80128780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80128590", func_8012897C);

void func_8012897C(Obj *obj);

/* Animate or run the active substate. */
void func_80128B68(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_8012897C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80128590", func_80128BB8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80128590", func_80128D7C);

void func_80128D7C(Obj *obj);
void func_80128BB8(Obj *obj);

/* Update the actor and wait for variant 3 to finish animating before release. */
void func_80128F34(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128D7C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128BB8(obj);
        break;
    case 2:
        if (obj->unkBA == 3) {
            func_80022E44(obj);
            func_80022A50(obj);
            if (obj->unk1 == 0) {
                obj->unk4 = 3;
            }
        } else {
            obj->unk4++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
