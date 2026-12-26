#include "common.h"
extern SAnimSet info2_npcAnimSetsA[];
extern SAnimSet info2_npcAnimSetsB[];
extern SAnimSet info2_npcAnimSetsC[];
extern SAnimSet info2_npcAnimSetsD[];
extern SAnimSet info2_npcAnimSetsE[];
extern u8 g_Info2LayoutPhase;
extern SAnimSet info2_animSets[];
typedef struct { u16 unk0; u16 pad[5]; } SU16x12;
typedef struct { s16 unk0; s16 pad[5]; } SS16x12;
extern SU16x12 info2_npcTpages[];
extern SS16x12 info2_npcTexSlots[];
typedef struct SAnimSet32 {
    void *anims;
    u8 pad4[0x1C];
} SAnimSet32;
typedef struct STypeAttr {
    u16 tpage;
    s16 pad2;
    s16 idx;
    s16 pad6;
    void **anims;
} STypeAttr;
extern void (*g_InfoObjHandlers[])(Obj *obj);
extern void *g_MapAnimIdleDown;
extern void *g_MapAnimIdleDownSide, *g_MapAnimIdleSide, *g_MapAnimIdleUpSide, *g_MapAnimIdleUp, *g_MapAnimWalkDown,
    *g_MapAnimWalkDownSide, *g_MapAnimWalkSide, *g_MapAnimWalkUpSide, *g_MapAnimWalkUp, *g_MapAnimRunDown,
    *g_MapAnimRunDownSide, *g_MapAnimRunSide, *g_MapAnimRunUpSide, *g_MapAnimRunUp;
s32 rand(void);
extern void *g_MapAnimFidget[];
extern void *g_MapAnimTalk[];
extern void *g_MapAnimCheer[];
void info2_UpdateDirAnim(Obj *obj);
extern u8 g_AreaTransitionState;
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void Pad_AnalogToButtons(void);
void info2_PlayerRectTriggerCheck(Obj *obj);
extern u16 sp_PadPrev;
extern u8 g_RawPadBuf[];
extern u16 info2_mapSprites[][6];
extern u8 *info2_mapCellFlags; 
extern u16 *sp_MapViewHeader;
extern u8 *sp_MapViewClut;
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern void info2_MapCopyLayer(s32 layer, u8 *buf);
extern u8 *info2_mapLayerConfig;
extern u8 sp_ContactFlag, g_PlayerHitFlag;
extern s16 *g_PlayerAnim;
extern s16 info2_areaBounds[][4];
extern Obj **sp_ObjList2;
extern s16 sp_ObjList2Count;
extern s16 info2_npcRewardTable[][4], info2_npcVariantMap[];
extern void *info2_npcWalkAnims[];
extern SAnimSet32 info2_npcAnimSets32[];
extern s16 info2_npcTextGroups[][4], info2_npcTextIds[][4];
extern s16 info2_npcAnimIds[][4];
extern void *g_InfoNpcAnimTable[];
extern SBoxAttr info2_objBoxesA[];
extern STypeAttr info2_objTypesB[];
extern STypeAttr info2_objTypesC[];

/* Source file of the info2 overlay whose rodata starts at 0x800E78F0 (jtbl_800E78F0).
 * The text boundary is provisional: the file starts after info2_CharUpdateA, at or
 * before info2_CharSetVariantE2. */

/* Probably: place the object by progress counter g_Info2LayoutPhase: at 2 it
   becomes variant 0xB at (-4, 0x193), at 3 variant 0xC at (-3, 0x193),
   each time with unkE = 2. Nothing changes if the variant is already set. */
void info2_CharSetVariantE2(Obj *obj) {
    switch (g_Info2LayoutPhase) {
    case 0:
    case 1:
    case 4:
        break;
    case 2:
        if (obj->animSelect != 0xB) {
            obj->depthLayer = 2;
            obj->animSelect = 0xB;
            obj->x.h.i = -4;
            obj->y.h.i = 0x193;
        }
        break;
    case 3:
        if (obj->animSelect != 0xC) {
            obj->depthLayer = 2;
            obj->animSelect = 0xC;
            obj->x.h.i = -3;
            obj->y.h.i = 0x193;
        }
        break;
    }
}

/* Probably: in mode 5 (unkB8) place the object as info2_CharSetVariantE2 does, then
   show it (unk6B = 0x80) when the map selection g_PlayerBrightness is 0 and unkB6
   is 0, or when g_PlayerBrightness equals unkB6's low byte; else hide it. Then
   mark it active and draw it. */
void info2_CharDrawActive(Obj *obj) {
    if ((u16)obj->workB == 5) {
        switch (g_Info2LayoutPhase) {
        case 0:
        case 1:
        case 4:
            break;
        case 2:
            if (obj->animSelect != 0xB) {
                obj->depthLayer = 2;
                obj->animSelect = 0xB;
                obj->x.h.i = -4;
                obj->y.h.i = 0x193;
            }
            break;
        case 3:
            if (obj->animSelect != 0xC) {
                obj->depthLayer = 2;
                obj->animSelect = 0xC;
                obj->x.h.i = -3;
                obj->y.h.i = 0x193;
            }
            break;
        }
    }
    if (g_PlayerBrightness != 0) {
        if (g_PlayerBrightness == *(u8 *)&obj->workA) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->workA != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
    obj->inView = 1;
    ObjList3_Push(obj);
}

void info2_CharDrawActive(Obj *obj);

/* Initialize the character, run its update and release it. */
void info2_CharTaskB(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->tpage = info2_objTypesC[obj->subtype].tpage;
        *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesC[obj->subtype].idx];
        obj->renderFlags = 1;
        obj->anim = info2_objTypesC[obj->subtype].anims[obj->animSelect];
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        if (obj->workA != 0) {
            obj->brightness = 0;
            obj->clut = 0x7FC8;
        } else {
            obj->brightness = 0x80;
            obj->clut = 0x7FC8;
        }
        *(s8 *)&obj->depth = -0xC;
        obj->dispatchList |= 0x80;
        obj->state++;
        break;
    case 1:
        info2_CharDrawActive(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern STypeAttr info2_objTypesD[];

/* Initialize the character from info2_objTypesD. */
void info2_CharInitTableFDE04(Obj *obj) {
    obj->tpage = info2_objTypesD[obj->subtype].tpage;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesD[obj->subtype].idx];
    obj->renderFlags = 1;
    obj->anim = info2_objTypesD[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    if (obj->workA != 0) {
        obj->brightness = 0;
        obj->clut = 0x7FC8;
    } else {
        obj->brightness = 0x80;
        obj->clut = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    obj->state++;
}
