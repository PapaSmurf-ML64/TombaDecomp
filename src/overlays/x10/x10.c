#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80115930);

void func_80115930(Obj *obj);

/* Run the object update. */
void func_80115E38(Obj *obj) {
    func_80115930(obj);
}
