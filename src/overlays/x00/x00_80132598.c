#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80132598);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_801327B8);

/* NONMATCHING notes: The model and layer stores use different scheduling and registers (4/51 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133408);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_801334D4);

extern void *D_8013A5B8;

/* Launch the sprite and accelerate it downward until it becomes inactive. */
void func_8013364C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unk2E = 0;
        obj->unk7C = 0x200;
        obj->unk7E = -0x400;
        obj->unk8 = GetClut(256, 496);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 0x40;
        if (obj->unk7E > 0x780) {
            obj->unk7E = 0x780;
        }
        if (!obj->unk1) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133748);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133A04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133CC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80132598", func_80133F64);
