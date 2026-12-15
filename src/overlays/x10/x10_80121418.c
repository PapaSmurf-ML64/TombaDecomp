#include "common.h"
#include "agentS_obj.h"

void func_80121418(Obj *);
void func_8012184C(Obj *);
void func_801219C8(Obj *);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80121418);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_8012184C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_801219C8);

void func_80121B98(Obj *);
void func_80121E4C(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80121B24(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80121B98(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121E4C(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80121B98);

/* Copy the parent’s low rotation byte into the object. */
void func_80121E4C(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121ED4(Obj *);

/* Run the same update on the object and both child parts. */
void func_80121E60(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_80121ED4(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121ED4(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80121ED4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80122268);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_801223F0);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80122650);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_801227E8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80122A28);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80121418", func_80123038);
