#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8011E964);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8011F884);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8011FA14);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8011FC7C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8011FFA8);

/* Run the hit reaction when the object is within the target bounds and radius. */
void func_801202E0(Obj *obj, Obj *other) {
    if ((u16)((u16)obj->unk44->h.i - (u16)other->unk44->h.i + 45) < 91) {
        s32 dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;

        if ((u16)(other->unk6C + dx) <= other->unk6E) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->unk70 + dy) <= other->unk72) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance <= other->unk6C) {
                    func_800508E4((u8 *)obj, (u8 *)other);
                }
            }
        }
    }
}

extern s32 func_80056284(Obj *obj, Obj *other);

/* Clear the scratch counter when the object-pair check succeeds. */
void func_801203D4(Obj *obj, Obj *other) {
    if (func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_80120404);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_801205F4);

extern s16 D_8012E618[];

/* Check the height-dependent contact bounds and copy the facing bit on a hit. */
void func_80120710(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s32 distance;
    s16 dx;
    s16 *offset;

    if (other->unk0 & 4) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->unk70 + (u16)obj->unk70);
    if ((u16)distance > obj->unk72 + other->unk72) {
        return;
    }
    height = -dy - 24;
    offset = D_8012E618;
    if (height < 0) {
        height = 0;
    }
    distance = (u16)offset[height >> 3];
    dx = obj->unk40->h.i - (other->unk40->h.i + distance) +
         (other->unk6C + obj->unk6C);
    if ((u16)dx <= other->unk6E + obj->unk6E) {
        if (func_800508E4((u8 *)obj, (u8 *)other)) {
            other->unk2E = obj->unk2E & 1;
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_80120854);

/* NONMATCHING notes: 33/43 words differ in subtype dispatch and argument reloads, as in func_8011DC04. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_80120CB4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_80120D60);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_80120ECC);

void func_8012124C(Obj *);
void func_80121390(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_801211D8(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_8012124C(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121390(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011E964", func_8012124C);

/* Copy the parent’s low rotation byte into the object. */
void func_80121390(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121418(Obj *);
void func_8012184C(Obj *);
void func_801219C8(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void func_801213A4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_80121418(obj);
        part = obj->unk94;
        func_8012184C(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_801219C8(part);
        part->unk6 = obj->unk6;
    }
}
