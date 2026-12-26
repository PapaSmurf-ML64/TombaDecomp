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
extern SBoxAttr info2_objBoxesA[];
extern STypeAttr info2_objTypesB[];
extern STypeAttr info2_objTypesC[];
void info2_CharDrawActive(Obj *obj);
extern STypeAttr info2_objTypesD[];
void info2_CharMoveThreeStops(Obj *obj);
extern STypeAttr info2_objTypesE[];
extern SBoxAttr info2_objBoxesE[];
extern volatile u8 g_FlagGotPipe;
extern u16 info2_propDefaultTpage;
extern s16 info2_propDefaultTexSlot;
extern void **info2_propAnims;
extern u8 g_Info2CharIntroSeen;
extern SBoxAttr info2_objBoxesF[];
extern u8 g_EvSlot3D;
extern u8 g_EvTreeOfKnowledgeKnows;
extern u8 g_Info2VisitCount;
extern SBoxAttr info2_objBoxesG[];
extern u8 g_EvSlot63;
extern SBoxAttr info2_objBoxesH[];
extern SBoxAttr info2_objBoxesI[];
void info2_CharInitTableFDFA0(Obj *obj);

/* Source file of the info2 overlay whose rodata starts at 0x800E7A40 (jtbl_800E7A40).
 * The text boundary is provisional: the file starts after info2_CharUpdateD, at or
 * before info2_SpawnHelperGroupC. */

extern u8 g_Info2TakeOutSubPhase, g_EvTakeOut, g_TakeOutHintFlag, g_EvImSoHungry, g_EvHideAndGoSeek;

/* Probably: spawn the helper object (kind 3/n) for variant unkBA, with n
   and the follow-up step chosen by progress flags; as info2_SpawnHelperGroupA.
   Returns the number spawned. */
s16 info2_SpawnHelperGroupC(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    switch (obj->workC) {
    case 0:
        obj->parent = Text_CreateDefault(3, 9, &pos);
        count++;
        break;
    case 1:
        obj->parent = Text_CreateDefault(3, 10, &pos);
        count++;
        break;
    case 2:
        obj->parent = Text_CreateDefault(3, 11, &pos);
        count++;
        break;
    case 3:
        if (g_Info2TakeOutSubPhase == 4) {
            if (g_EvTakeOut != 0xFF && g_TakeOutHintFlag == 0) {
                obj->parent = Text_CreateDefault(3, 5, &pos);
                obj->substate2 = 7;
                g_TakeOutHintFlag = 1;
            } else {
                obj->parent = Text_CreateDefault(3, 6, &pos);
            }
        } else if (g_EvTakeOut == 0xFF) {
            obj->parent = Text_CreateDefault(3, 6, &pos);
        } else if (g_EvTakeOut != 0) {
            obj->parent = Text_CreateDefault(3, 4, &pos);
        } else {
            obj->parent = Text_CreateDefault(3, 3, &pos);
            obj->substate2 = 4;
        }
        count++;
        break;
    case 4:
        if (g_EvImSoHungry == 0xFF) {
            obj->parent = Text_CreateDefault(3, 2, &pos);
        } else {
            obj->parent = Text_CreateDefault(3, 0, &pos);
            *(s16 *)((u8 *)obj + 0xAC) = 0x52;
            obj->substate2 = 2;
        }
        count++;
        break;
    case 5:
        if (g_EvHideAndGoSeek != 0xFF) {
            obj->parent = Text_CreateDefault(3, 0xC, &pos);
            obj->substate2 = 9;
        } else {
            obj->parent = Text_CreateDefault(3, 0xD, &pos);
        }
        count++;
        break;
    }
    return count;
}

/* Face the player, run the selected interaction and restore control after its last step. */
void info2_TalkFaceAndRestoreD(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0: {
        u16 *flags = &g_PlayerDirFlags;

        g_PlayerState = 1;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_PlayerActionId = 3;
        g_InputLocked = 1;
        *flags |= 8;
        obj->slopeAngle = obj->dirFlags;
        obj->dirFlags = obj->hitFlag - 1;
        {
            s16 anim = obj->dirFlags + 8;

            if (anim != obj->lastAnimIndex) {
                obj->anim = info2_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        if (obj->workC == 14) {
            {
                s16 anim = obj->dirFlags + 12;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = info2_animSets[obj->subtype].anims[anim];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = anim;
                }
            }
        }
        pos = *(SPos *)&obj->x;
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (!info2_SpawnHelperGroupC(obj)) {
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto finish;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_EventFlags[*(s16 *)&obj->actionId]) {
                Audio_StartUncachedEntry(*(s16 *)&obj->actionId, 0, 0);
                obj->timer = 200;
            } else {
                obj->timer = 2;
            }
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
        finish:
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            /* Keep the direction load after the player reset. */
            obj->dirFlags = *(volatile u16 *)&obj->slopeAngle;
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x9A, 1, 1);
            g_FlagYanLunchBoxActive = 1;
            obj->timer = 80;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            {
                s16 anim = obj->dirFlags + 8;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = info2_animSets[obj->subtype].anims[anim];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = anim;
                }
            }
            obj->parent = Text_CreateDefault(3, 4, &pos);
            obj->substate2++;
        }
        break;
    case 6:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(0x97, 0, 0);
            obj->timer = 200;
            obj->substate2 = 3;
        }
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            {
                s16 anim = obj->dirFlags + 8;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = info2_animSets[obj->subtype].anims[anim];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = anim;
                }
            }
            obj->parent = Text_CreateDefault(3, 6, &pos);
            obj->substate2++;
        }
        break;
    case 8:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 4;
            obj->substate2 = 3;
        }
        break;
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            /* Set the timer before testing the progress flag. */
            *(volatile s16 *)&obj->timer = 4;
            obj->substate2 = 3;
            if (g_EvHideAndGoSeek != 0xFF) {
                obj->substate2 = 15;
            }
        }
        break;
    case 15:
        if (--obj->timer <= 0) {
            obj->timer = 200;
            Health_RaiseMax();
            Audio_InvalidateAndRestart(7, 0);
            obj->substate2 = 3;
        }
        break;
    }
}

/* Probably: character task by unk5, as info2_CharUpdateD: in mode 0 the
   animation for unk2E is only restarted when it differs from unkD2. */
void info2_CharUpdateE(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0: {
                s16 anim = obj->dirFlags;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = info2_animSets[obj->subtype].anims[anim];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = anim;
                }
                obj->substate2++;
            }
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            info2_PatrolVertE(obj);
            break;
        case 2:
            info2_PatrolHorizE(obj);
            break;
        case 3:
            info2_PatrolDiagYE(obj);
            break;
        case 4:
            info2_PatrolDiagXE(obj);
            break;
        case 5:
        case 6:
            break;
        }
        if (obj->onFlaggedCell != 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        info2_TalkFaceAndRestoreD(obj);
        break;
    case 2:
        Anim_Tick(obj);
        break;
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
}

extern SBoxAttr info2_objBoxesK[];
extern u8 g_EvLeafButterflies;

/* Initialize the character object and choose its palette from its mode and progress. */
void info2_CharInitPalette(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = info2_objBoxesK[obj->subtype].box[0];
    obj->boxW = info2_objBoxesK[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesK[obj->subtype].box[2];
    obj->boxH = info2_objBoxesK[obj->subtype].box[3];
    obj->tpage = info2_objBoxesK[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesK[obj->subtype].idx];
    obj->anim = info2_objBoxesK[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->renderFlags = 0;
    if (obj->workA != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
    switch (obj->workC) {
    case 8:
        obj->renderFlags = 1;
        /* Keep the palette store ahead of the progress flag load. */
        *(volatile s16 *)&obj->clut = 0x7F48;
        if (g_EvLeafButterflies == 0xFF) {
            obj->state = 2;
        }
        break;
    case 9:
        obj->renderFlags = 1;
        obj->clut = 0x7B93;
        break;
    }
    state = *(volatile u8 *)&obj->state;
    flags = obj->dispatchList;
    state++;
    obj->dispatchList = flags | 0x80;
    obj->state = state;
}

/* Object task: 0 = init (info2_CharInitPalette), 1 = animate + update (info2_CharUpdateE),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskI(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitPalette(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_CharUpdateE(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern STypeAttr info2_objTypesJ[];

/* Object init from type table info2_objTypesJ (see info2_CharInitTableFDDC4). */
void info2_CharInitTableFE054(Obj *obj) {
    obj->tpage = info2_objTypesJ[obj->subtype].tpage;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesJ[obj->subtype].idx];
    obj->renderFlags = 1;
    obj->anim = info2_objTypesJ[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    if (obj->workA != 0) {
        obj->brightness = 0;
        obj->clut = 0x7F48;
    } else {
        obj->brightness = 0x80;
        obj->clut = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Probably sets full brightness if the object matches the selected
   character (g_PlayerBrightness), otherwise darkens it; then finishes the task. */
void info2_CharSetSelectHighlightB(Obj *obj) {
    if (g_PlayerBrightness != 0) {
        if (g_PlayerBrightness == (u8)obj->workA) {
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

/* Initialize the character, update its selection highlight, or release it. */
void info2_CharTaskSelectB(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->tpage = info2_objTypesJ[obj->subtype].tpage;
        *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesJ[obj->subtype].idx];
        obj->renderFlags = 1;
        obj->anim = info2_objTypesJ[obj->subtype].anims[obj->animSelect];
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        if (obj->workA != 0) {
            obj->brightness = 0;
            obj->clut = 0x7F48;
        } else {
            obj->brightness = 0x80;
            obj->clut = 0x7FC8;
        }
        *(s8 *)&obj->depth = -0xC;
        obj->dispatchList |= 0x80;
        obj->state++;
        break;
    case 1:
        if (g_PlayerBrightness != 0) {
            if (g_PlayerBrightness == (u8)obj->workA) {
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
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info2Spawn;

typedef struct {
    s16 id, character, base, animation;
    s16 x, y, subtype, variant;
} Info2Prop;

extern Info2Spawn *info2_stageSpawnLists[];
extern Info2Prop info2_propsStageA[];

/* Populate the area from its actor and prop lists, adjusting individual slots for progress. */
void info2_PopulateAreaActorsA(Obj *parent) {
    Info2Spawn *list, *p;
    Info2Prop *prop;
    Obj *obj;
    s16 i;
    u8 *stage = &g_BaccusRoadNpcState;
    u8 *flags;
    void **slots;
    s32 end, group;

    list = info2_stageSpawnLists[*stage];
    i = 0;
    p = list;
    if (p->id == 255) {
        goto props;
    }

    end = 255;
    group = 13;
    slots = g_ScriptObjSlots;
    /* Use g_EvilPigsDefeated as a common base for g_EvSevenFriends and g_Info2SevenFriendsFlag. */
    flags = stage + 0x3D6;
    for (; p->id != end; p = &list[++i]) {
        obj = Actor_AllocEnemy();
        if (!obj) {
            continue;
        }
        obj->active = 1;
        if (p->character == end) {
            obj->type = OBJ_ENEMY_STAGE_CONTROLLER;
            obj->drawMode = group;
            obj->dirFlags = p->base;
            obj->subtype = p->subtype;
            obj->variant = p->variant;
            obj->depthLayer = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->animSelect = p->animation;
            obj->workA = p->character;
            obj->workB = p->field12;
            obj->workC = p->field10;
            obj->animIndex = p->param[0];
            obj->animStartFrame = p->param[1];
            obj->limitX = p->param[2];
            obj->limitY = p->param[3];
            slots[i] = obj;
            obj->parent = parent;
        } else if (p->character & 0x80) {
            obj->type = 0x2E;
            obj->drawMode = group;
            obj->dirFlags = p->base;
            obj->subtype = p->subtype;
            obj->variant = p->variant;
            obj->depthLayer = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->animSelect = p->animation;
            obj->workA = p->character & 127;
            obj->workB = p->field12;
            obj->workC = p->field10;
            obj->animIndex = p->param[0];
            obj->animStartFrame = p->param[1];
            obj->limitX = p->param[2];
            obj->limitY = p->param[3];
            slots[i] = obj;
            obj->parent = parent;
        } else if (p->character & 0x40) {
            obj->type = 0x2D;
            obj->drawMode = group;
            obj->dirFlags = p->base;
            obj->subtype = p->subtype;
            obj->variant = p->variant;
            obj->depthLayer = p->id & 63;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->animSelect = p->animation;
            obj->workA = p->character & 63;
            obj->workB = p->field12;
            obj->workC = p->field10;
            obj->animIndex = p->param[0];
            obj->animStartFrame = p->param[1];
            obj->limitX = p->param[2];
            obj->limitY = p->param[3];
            slots[i] = obj;
            obj->parent = parent;
        } else {
            obj->type = 0x30;
            obj->drawMode = group;
            obj->dirFlags = p->base;
            obj->subtype = p->subtype;
            if (*flags & 0x10) {
                obj->subtype += 3;
            }
            obj->variant = p->variant;
            obj->depthLayer = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->animSelect = p->animation;
            obj->workA = p->character;
            obj->workB = p->field12;
            obj->workC = p->field10;
            obj->animIndex = p->param[0];
            obj->animStartFrame = p->param[1];
            obj->limitX = p->param[2];
            obj->limitY = p->param[3];
            slots[i] = obj;
            obj->parent = parent;
            if (obj->workC == 21) {
                if (flags[-0x482] != 1) {
                    obj->state = 2;
                }
                if (flags[-0x2E5]) {
                    obj->state = 2;
                }
            }
            if (obj->workC == 22 && g_EvRoadToBaccusLake != end) {
                obj->state = 2;
            }
            if ((!g_EvWheresBabyMouse || g_EvWheresBabyMouse == end) &&
                (!g_EvDrinkForGrownups || g_EvDrinkForGrownups == end) && g_DrinkForGrownupsSub == 2) {
                switch (i) {
                case 3:
                    obj->xRef->h.i = 0x116;
                    break;
                case 4:
                    obj->xRef->h.i = 0x142;
                    break;
                }
            }
            if (i == 11) {
                if (g_EvMousePigBag && g_EvMousePigBag != end && g_EvDrinkForGrownups == end) {
                    obj->xRef->h.i = 27;
                    obj->y.h.i = 0x1B6;
                    obj->dirFlags = 3;
                } else {
                    if (g_Info2Entry2Flag == 1 && g_AreaEntry == 2) {
                        g_PlayerXRef[1] = obj->xRef->h.i + 16;
                        g_PlayerY = obj->y.h.i;
                    }
                    if (g_EvDrinkForGrownups >= 3) {
                        obj->state = 2;
                    }
                }
            }
            if (i == 12 && g_EvPeachFlowerGas == end) {
                obj->state = 2;
            }
        }
    }
props:
    i = 0;
    /* Assigning prop in the test preserves the increment on allocation failure. */
    for (; (prop = &info2_propsStageA[i])->id != 255; i++) {
        Obj *obj = Actor_AllocEffect();

        if (!obj) {
            continue;
        }
        obj->active = 1;
        obj->type = OBJ_EFFECT_INFO2_STAGE_OBJ;
        obj->drawMode = 13;
        obj->dirFlags = 0;
        obj->subtype = prop->subtype;
        obj->variant = prop->variant;
        obj->depthLayer = prop->id;
        obj->x.h.i = prop->x;
        obj->y.h.i = prop->y;
        obj->z.h.i = 0;
        obj->animSelect = prop->animation;
        obj->workA = prop->character;
    }
    if (g_EvDrinkForGrownups == 255) {
        obj = Actor_AllocEnemy();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_ENEMY_STAGE_CONTROLLER;
            obj->drawMode = 13;
            obj->dirFlags = 3;
            obj->subtype = 5;
            obj->variant = 0;
            obj->depthLayer = 0;
            obj->x.h.i = 300;
            obj->y.h.i = 124;
            obj->z.h.i = 0;
            obj->animSelect = 3;
            obj->workA = 2;
            obj->workB = 0;
            obj->workC = 20;
            obj->animIndex = 0;
            obj->animStartFrame = 0;
            obj->limitX = 0;
            obj->limitY = 0;
            g_ScriptObjSlots[20] = obj;
            obj->parent = parent;
        }
    }
}
