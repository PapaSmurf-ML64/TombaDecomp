#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012E0A4);

static inline void update_child_parts(Obj *obj, void (*update)(Obj *), void (*update_part)(Obj *)) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        update(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            update_part(part);
            part->unk6 = obj->unk6;
        }
    }
}

void func_8012E56C(Obj *);
void func_8012E6B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012E4F8(Obj *obj) {
    update_child_parts(obj, func_8012E56C, func_8012E6B0);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012E56C);

/* Copy the parent’s low rotation byte into the object. */
void func_8012E6B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012E738(Obj *);
void func_8012EBA8(Obj *);
void func_8012ED24(Obj *);

/* Update the subtype-zero object and its two distinct child parts. */
void func_8012E6C4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_8012E738(obj);
        part = obj->unk94;
        func_8012EBA8(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_8012ED24(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012E738);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012EBA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012ED24);

void func_8012EEF4(Obj *);
void func_8012F1C8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012EE80(Obj *obj) {
    update_child_parts(obj, func_8012EEF4, func_8012F1C8);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012EEF4);

/* Copy the parent’s low rotation byte into the object. */
void func_8012F1C8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012F250(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F1DC(Obj *obj) {
    update_child_parts(obj, func_8012F250, func_8012F250);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012F250);

void func_8012F658(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F5E4(Obj *obj) {
    update_child_parts(obj, func_8012F658, func_8012F658);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012F658);

/* Clear a VRAM slot and upload the selected texture and palette. */
void func_8012FA34(s16 index, s32 slot) {
    TileRect rect;

    rect.x = 448 + slot * 32;
    rect.y = 160;
    rect.w = 32;
    rect.h = 96;
    ClearImage(&rect, 0, 0, 0);
    func_8003A614(D_1F800350, index, D_800D7188, 0xA001C0);
    func_80017498(D_800D7188, (s16)(449 + slot * 32), 160, 224, 496);
}

extern void *D_8013A078;
extern u16 D_80138584[];

/* Choose the next action when the animation timer expires. */
void func_8012FAE4(Obj *obj) {
    s32 dx;
    s32 dy;

    switch (obj->unk7) {
    case 0:
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = D_8013A078;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk20 == 0) {
            u16 action = D_80138584[func_80022570() & 15];
            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        }
        break;
    }
    func_80022A50(obj);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012FC1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012FD7C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_8012FEF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80130B28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80130D14);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_801313EC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_801314B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80131BF8);

/* Return immediately. */
void func_80131EF4(void) {
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80131EFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_80132114);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8012E0A4", func_801322C4);
