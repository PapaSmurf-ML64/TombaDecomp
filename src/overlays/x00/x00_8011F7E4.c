#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011F7E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011FA84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011FBE0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011FF1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120054);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120474);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_801205CC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8012095C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120A6C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120BC0);

/* Spawn a type 0x44 object at the supplied integer coordinates. */
Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        obj->unkC = variant;
        obj->unk0 = 1;
        obj->unk2 = 0x44;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
    return obj;
}

typedef struct {
    u8 pad[0xB4];
    Obj *parts[6];
} X00PartController;

/* Enter state 2 on the six objects referenced by the controller. */
void func_80120E30(X00PartController *controller) {
    controller->parts[0]->unk4 = 2;
    controller->parts[1]->unk4 = 2;
    controller->parts[2]->unk4 = 2;
    controller->parts[3]->unk4 = 2;
    controller->parts[4]->unk4 = 2;
    controller->parts[5]->unk4 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120E78);
