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

/* Inline helpers from the code before this file (no code is emitted for
 * the ones not called here). */
/* Bring both integer coordinates back inside the object's movement bounds. */
static inline void clampPosition(Obj *obj) {
    if (obj->unk40->h.i < obj->unk74) {
        obj->unk40->h.i = obj->unk74;
    }
    if (obj->unk40->h.i > obj->unk78) {
        obj->unk40->h.i = obj->unk78;
    }
    if (obj->y.h.i < obj->unk76) {
        obj->y.h.i = obj->unk76;
    }
    if (obj->y.h.i > obj->unk7A) {
        obj->y.h.i = obj->unk7A;
    }
}

/* Select the direction's animation using the table's index and restart rules. */
static inline void setWalkAnimation(Obj *obj, WalkTable table) {
    s16 anim = obj->unk2E + 4;

    if (table == WALK_DD84 || table == WALK_DFFC) {
        if (anim != obj->unkD2) {
            obj->unk24 = (table == WALK_DFFC ? D_800FDFFC : D_800FDD84)[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
    } else {
        if (table == WALK_DEC0) {
            obj->unk24 = D_800FDEC0[obj->unk3].anims[anim];
        } else if (table == WALK_DEFC) {
            obj->unk24 = D_800FDEFC[obj->unk3].anims[obj->unk2E + 4];
        } else {
            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
        }
        func_80022A24(obj, 0);
        if (table == WALK_DF6C) {
            obj->unkD2 = anim;
        }
    }
}

/* Reverse at the selected boundary and update the walking animation. */
static inline void walkPath(Obj *obj, WalkPath path, WalkTable table) {
    switch (obj->unk6) {
    case 0:
        if (path == WALK_HORIZONTAL) {
            obj->unk2E &= 0xE;
        } else {
            obj->unk2E |= 1;
        }
        if (path == WALK_HORIZONTAL || path == WALK_OPPOSITE_SIGN) {
            obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        } else if (path == WALK_SAME_SIGN) {
            obj->unk7C = obj->unk2E & 2 ? 128 : -128;
        }
        if (path != WALK_HORIZONTAL) {
            obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        }
        setWalkAnimation(obj, table);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            if (path != WALK_VERTICAL) {
                obj->unk40->w += obj->unk7C * 256;
            }
            if (path != WALK_HORIZONTAL) {
                obj->y.w += obj->unk7E * 256;
            }
        }
        obj->unk69 = 0;
        if ((path == WALK_HORIZONTAL || path == WALK_OPPOSITE_SIGN)
                ? (u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74
                : (u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            clampPosition(obj);
            obj->unk2E ^= 2;
            if (path != WALK_VERTICAL) {
                obj->unk7C = -obj->unk7C;
            }
            if (path != WALK_HORIZONTAL) {
                obj->unk7E = -obj->unk7E;
            }
            setWalkAnimation(obj, table);
        }
        break;
    }
}

/* Start the selected animation and hide the character
   when unkB6 is set. */
static inline void initCharacterDDD0(Obj *obj) {
    obj->unk1E = D_800FDDD0[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDD0[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDDD0[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
        obj->unk8 = 0x7FC8;
    } else {
        obj->unk6B = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->unkF = -0xC;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Source file of the info2 overlay whose rodata starts at 0x800E78F0 (jtbl_800E78F0).
 * The text boundary is provisional: the file starts after func_800EF270, at or
 * before func_800EFA88. */

/* Probably: place the object by progress counter D_8009C310: at 2 it
   becomes variant 0xB at (-4, 0x193), at 3 variant 0xC at (-3, 0x193),
   each time with unkE = 2. Nothing changes if the variant is already set. */
void func_800EFA88(Obj *obj) {
    switch (D_8009C310) {
    case 0:
    case 1:
    case 4:
        break;
    case 2:
        if (obj->unkB4 != 0xB) {
            obj->unkE = 2;
            obj->unkB4 = 0xB;
            obj->x.h.i = -4;
            obj->y.h.i = 0x193;
        }
        break;
    case 3:
        if (obj->unkB4 != 0xC) {
            obj->unkE = 2;
            obj->unkB4 = 0xC;
            obj->x.h.i = -3;
            obj->y.h.i = 0x193;
        }
        break;
    }
}

/* Probably: in mode 5 (unkB8) place the object as func_800EFA88 does, then
   show it (unk6B = 0x80) when the map selection D_800A5403 is 0 and unkB6
   is 0, or when D_800A5403 equals unkB6's low byte; else hide it. Then
   mark it active and draw it. */
void func_800EFB10(Obj *obj) {
    if ((u16)obj->unkB8 == 5) {
        switch (D_8009C310) {
        case 0:
        case 1:
        case 4:
            break;
        case 2:
            if (obj->unkB4 != 0xB) {
                obj->unkE = 2;
                obj->unkB4 = 0xB;
                obj->x.h.i = -4;
                obj->y.h.i = 0x193;
            }
            break;
        case 3:
            if (obj->unkB4 != 0xC) {
                obj->unkE = 2;
                obj->unkB4 = 0xC;
                obj->x.h.i = -3;
                obj->y.h.i = 0x193;
            }
            break;
        }
    }
    if (D_800A5403 != 0) {
        if (D_800A5403 == *(u8 *)&obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    obj->unk1 = 1;
    func_80018C40(obj);
}

void func_800EFB10(Obj *obj);

/* Initialize the character, run its update and release it. */
void func_800EFC0C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        initCharacterDDD0(obj);
        break;
    case 1:
        func_800EFB10(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern STypeAttr D_800FDE04[];

/* Object init from type table D_800FDE04 (see func_800EF658). */
static inline void initCharacterDE04(Obj *obj) {
    obj->unk1E = D_800FDE04[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE04[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDE04[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
        obj->unk8 = 0x7FC8;
    } else {
        obj->unk6B = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->unkF = -0xC;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the character from D_800FDE04. */
void func_800EFD80(Obj *obj) {
    initCharacterDE04(obj);
}
