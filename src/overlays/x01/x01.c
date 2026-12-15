#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80115910);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01", func_80115CE0);

void func_80115CE0(Obj *obj);

/* Run the object update. */
void func_801167E0(Obj *obj) {
    func_80115CE0(obj);
}
