#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011A1E4);

typedef struct {
    u8 subtype;
    s8 x;
    s8 y;
    s8 z;
} X09SpawnOffset;

extern X09SpawnOffset D_8012A560[];

/* Spawn a child at the signed offset selected by the table index. */
Obj *func_8011A268(Obj *parent, s32 index) {
    Obj *child = func_80018354();
    u8 subtype;

    if (child == NULL) {
        return NULL;
    }
    child->unk0 = 1;
    child->unk1D = 0;
    child->unk2 = 10;
    subtype = D_8012A560[index].subtype;
    child->unkC = 0;
    child->unkA = 0;
    child->unk2E = 1;
    child->unkF = 0;
    child->unk3 = subtype;
    child->unk30 = D_8012A560[index].x;
    child->unk34 = D_8012A560[index].y;
    child->unk38 = D_8012A560[index].z;
    child->x.w = child->unk30 * 65536 + parent->x.w;
    child->y.w = child->unk34 * 65536 + parent->y.w;
    child->z.w = child->unk38 * 65536 + parent->z.w;
    child->unk90 = parent;
    child->unk94 = NULL;
    return child;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011A36C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011A6F8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011A858);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011AA0C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_spawn", func_8011AC30);
