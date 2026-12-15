#include "common.h"
#include "agentS_obj.h"
extern SAnimSet D_800FDBD8[];
extern SAnimSet D_800FDD84[];
extern SAnimSet D_800FDEC0[];
extern SAnimSet D_800FDEFC[];
extern SAnimSet D_800FDF6C[];
extern u8 D_8009C310;
extern SAnimSet D_800FDFFC[];
typedef struct { u16 unk0; u16 pad[5]; } SU16x12;
typedef struct { s16 unk0; s16 pad[5]; } SS16x12;
extern SU16x12 D_800FDBD4[];
extern SS16x12 D_800FDBD6[];
typedef struct SAnimSet32 {
    void *anims;
    u8 pad4[0x1C];
} SAnimSet32;
typedef struct STypeAttr {
    u16 unk1E;
    s16 pad2;
    s16 idx;
    s16 pad6;
    void **anims;
} STypeAttr;
extern void (*D_8007C5D4[])(Obj *obj);
extern void *D_80010814;
extern void *D_80010818, *D_8001081C, *D_80010820, *D_80010824, *D_80010828,
    *D_8001082C, *D_80010830, *D_80010834, *D_80010838, *D_8001083C,
    *D_80010840, *D_80010844, *D_80010848, *D_8001084C;
s32 rand(void);
extern void *D_80010850[];
extern void *D_8001086C[];
extern void *D_80010860[];
void func_800E91CC(Obj *obj);
void func_800ED18C(Obj *obj, s32 x, s32 y, s32 angle);
extern u8 D_8009BCDD;
void func_800227A4(Obj *obj, s32 angle, s32 speed);
void *memcpy(void *, const void *, s32);
void func_800288C4(void);
void func_800EA1F0(Obj *obj);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];
extern u16 D_800FDCB8[][6];
extern u8 *D_800FDCB0; 
extern u16 *D_1F800390;
extern u8 *D_1F800394;
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern void func_800EBE5C(s32 layer, u8 *buf);
extern u8 *D_800FDCB4;
extern u8 D_1F8001A5, D_800A5401;
extern s16 *D_800A53BC;
extern s16 D_800FDBDC[][4];
extern Obj **D_1F80021C;
extern s16 D_1F800246;
extern s16 D_800FDCF4[][4], D_800FDD44[];
extern void *D_80106448[];
extern SAnimSet32 D_80106458[];
extern s16 D_800FDD54[][4], D_800FDD56[][4];
extern s16 D_800FDD58[][4];
extern void *D_800122FC[];
typedef enum {
    WALK_VERTICAL,
    WALK_HORIZONTAL,
    WALK_SAME_SIGN,
    WALK_OPPOSITE_SIGN
} WalkPath;
typedef enum {
    WALK_DD84,
    WALK_DEC0,
    WALK_DEFC,
    WALK_DF6C,
    WALK_DFFC
} WalkTable;
extern SBoxAttr D_800FDD7C[];
extern STypeAttr D_800FDDC4[];
extern STypeAttr D_800FDDD0[];
void func_800EFB10(Obj *obj);
extern STypeAttr D_800FDE04[];
void func_800EFE84(Obj *obj);
extern STypeAttr D_800FDE34[];
extern SBoxAttr D_800FDE58[];
extern volatile u8 D_8009C269;
extern u16 D_800FDE70;
extern s16 D_800FDE74;
extern void **D_800FDE78;
extern u8 D_8009C311;
extern SBoxAttr D_800FDEB8[];
extern u8 D_8009C149;
extern u8 D_8009C14A;
extern u8 D_8009C312;
extern SBoxAttr D_800FDEF4[];
extern u8 D_8009C16F;
extern SBoxAttr D_800FDF64[];
extern SBoxAttr D_800FDFA0[];
void func_800F4334(Obj *obj);
extern SBoxAttr D_800FDFF4[];
extern u8 D_8009C1BE;
extern STypeAttr D_800FE054[];
extern u8 D_8009C141;
extern Obj *D_8009E66C;
extern u8 D_8009BCA6;

/* Source file of the info2 overlay whose rodata starts at 0x800E7D10 (jtbl_800E7D10).
 * The text boundary is provisional: the file starts after func_800F9424, at or
 * before func_800F984C. */

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2_800F984C", func_800F984C);

/* Calls func_800F984C when sub-state byte 5 is 1. */
void func_800F9F68(u8 *task) {
    switch (task[5]) {
    case 0:
        break;
    case 1:
        func_800F984C(task);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800F9FA0(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800F9670), 1 = run sub-state 1, 2 = close,
   3 = free. */
void func_800F9FAC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800F9670(obj);
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_800F984C(obj);
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2_800F984C", func_800FA054);

/* Return immediately. */
void func_800FA310(void) {
}

/* Return immediately. */
void func_800FA318(void) {
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FA320(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800FA054), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800FA32C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FA054(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2_800F984C", func_800FA3C4);
