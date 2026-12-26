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
extern SBoxAttr info2_objBoxesK[];
extern u8 g_EvLeafButterflies;
extern STypeAttr info2_objTypesJ[];
extern u8 g_EvMousePigBag;
extern Obj *g_DialogSpeakerObj;
extern u8 g_HudHidden;

/* Source file of the info2 overlay whose rodata starts at 0x800E7D10 (jtbl_800E7D10).
 * The text boundary is provisional: the file starts after info2_SceneDispatchC292, at or
 * before info2_DialogueThreeSpeakers. */

extern u8 g_Info2DialogueSeen, g_Info2DialogueFlagC;

/* Handle three speakers and move the first with the player after both flags are set. */
void info2_DialogueThreeSpeakers(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[2];
    Obj *third = g_ScriptObjSlots[3];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (g_GameplayActive != 0) {
            if (g_EvRoadToBaccusLake == 255) {
                obj->substate2 = 3;
            } else {
                g_PlayerSubstate = 4;
                g_PlayerDirFlags = 6;
                g_PlayerSubstate2 = 0;
                g_InputLocked = 1;
                g_EventLocked = 1;
                obj->clut = 1;
                obj->substate2++;
            }
        }
        break;
    case 1:
        if (--obj->clut <= 0) {
            first->dirFlags = 1;
            pos = *(SPos *)&g_Player.x;
            g_PlayerParent = Text_CreateDefault(2, 0, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            Audio_InvalidateAndRestart(0x32, 0);
            obj->clut = 2;
            first->onFlaggedCell = 0;
            first->scriptControl = 0;
            first->substate = 0;
            first->substate2 = 0;
            second->onFlaggedCell = 0;
            second->scriptControl = 0;
            second->substate = 0;
            second->substate2 = 0;
            third->onFlaggedCell = 0;
            third->scriptControl = 0;
            third->substate = 0;
            third->substate2 = 0;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            obj->substate2++;
        }
        break;
    case 3:
        if (first->onFlaggedCell) {
            pos = *(SPos *)&g_Player.x;
            g_PlayerSubstate = 4;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerSubstate2 = 0;
            if (g_DrinkGrownupsCondA && g_DrinkGrownupsCondB) {
                g_PlayerParent = Text_CreateDefault(2, 2, &pos);
                obj->substate2 = 10;
            } else {
                g_PlayerParent = Text_CreateDefault(2, 1, &pos);
                obj->substate2 = 6;
            }
        } else if (second->onFlaggedCell) {
            pos = *(SPos *)&g_Player.x;
            g_PlayerSubstate = 4;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerSubstate2 = 0;
            if (g_DrinkGrownupsCondA && g_DrinkGrownupsCondB) {
#ifdef VERSION_JP
                g_PlayerParent = Text_CreateDefault(0, 0xB3, &pos);
#else
                g_PlayerParent = Text_CreateDefault(0, 0xCD, &pos);
#endif
            } else if (g_FlagGotPipe) {
#ifdef VERSION_JP
                g_PlayerParent = Text_CreateDefault(0, 0xB0, &pos);
#else
                g_PlayerParent = Text_CreateDefault(0, 0xCA, &pos);
#endif
                Inventory_Remove(0x40, 1);
                if (!g_DrinkGrownupsCondA) {
                    g_DrinkGrownupsCondA++;
                }
            } else {
#ifdef VERSION_JP
                g_PlayerParent = Text_CreateDefault(0, 0xAF, &pos);
#else
                g_PlayerParent = Text_CreateDefault(0, 0xC9, &pos);
#endif
            }
            obj->substate2 = 4;
        } else if (third->onFlaggedCell) {
            u8 *seen;

            pos = *(SPos *)&g_Player.x;
            g_PlayerSubstate = 4;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerSubstate2 = 0;
            if (g_DrinkGrownupsCondA && g_DrinkGrownupsCondB) {
#ifdef VERSION_JP
                g_PlayerParent = Text_CreateDefault(0, 0xB3, &pos);
#else
                g_PlayerParent = Text_CreateDefault(0, 0xCD, &pos);
#endif
            } else {
                seen = &g_Info2DialogueSeen;
                if (*seen) {
#ifdef VERSION_JP
                    g_PlayerParent = Text_CreateDefault(0, 0xB2, &pos);
#else
                    g_PlayerParent = Text_CreateDefault(0, 0xCC, &pos);
#endif
                    if (!g_DrinkGrownupsCondB) {
                        g_DrinkGrownupsCondB++;
                    }
                } else {
#ifdef VERSION_JP
                    g_PlayerParent = Text_CreateDefault(0, 0xB1, &pos);
#else
                    g_PlayerParent = Text_CreateDefault(0, 0xCB, &pos);
#endif
                    (*seen)++;
                }
            }
            obj->substate2 = 5;
        }
        break;
    case 4:
        /* The original writes step 9 before immediately returning to step 3. */
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            second->onFlaggedCell = 0;
            obj->clut = 2;
            obj->substate2 = 9;
            second->onFlaggedCell = 0;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            obj->clut = 2;
            obj->substate2 = 3;
        }
        break;
    case 5:
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            obj->clut = 2;
            third->onFlaggedCell = 0;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            obj->clut = 2;
            obj->substate2 = 3;
        }
        break;
    case 6:
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            first->onFlaggedCell = 0;
            obj->substate2 = 9;
        }
        break;
    case 9:
        first->onFlaggedCell = 0;
        second->onFlaggedCell = 0;
        third->onFlaggedCell = 0;
        g_PlayerState = 1;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerSubstate = 0;
        obj->substate2 = 3;
        break;
    case 10:
        /* Keep the X store ahead of the player Y load here and in step 12. */
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            *(volatile u16 *)&first->xRef->h.i = g_PlayerXRef[1];
            first->y.h.i = g_PlayerY - 4;
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 11:
        if (--obj->clut <= 0) {
            g_Info2Entry2Flag = 0;
            g_Info2DialogueFlagC = 1;
            obj->substate2++;
        }
        break;
    case 12: {
        s16 *x;

        Anim_Tick(&g_Player);
        /* Finish the Y update before copying X, then reload Y from its fixed-point field. */
        do {
            g_PlayerY += 2;
        } while (0);
        x = g_PlayerXRef;
        *(volatile u16 *)&first->xRef->h.i = x[1];
        first->y.h.i = ((Fix32 *)&g_PlayerY32)->h.i - 4;
        break;
    }
    }
}

/* Calls info2_DialogueThreeSpeakers when sub-state byte 5 is 1. */
void info2_RunThreeSpeakersSub1(u8 *task) {
    switch (task[5]) {
    case 0:
        break;
    case 1:
        info2_DialogueThreeSpeakers((Obj *)task);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseB(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (info2_PopulateAreaActorsB), 1 = run sub-state 1, 2 = close,
   3 = free. */
void info2_AreaTaskB(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsB(obj);
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            break;
        case 1:
            info2_DialogueThreeSpeakers(obj);
            break;
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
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

extern Info2Spawn *info2_spawnListC;
extern Info2Prop info2_propsStageC[];

extern Info2Prop *info2_propsStageD1, *info2_propsStageD2;

/* Set the stage variant, spawn the actors and move slot 1 offscreen before the props. */
void info2_PopulateAreaActorsC(Obj *parent) {
    /* Keep the parent in s1 across allocations so the index stays in s2. */
    register Obj *owner __asm__("s1") = parent;
    u8 stage;

    if (g_EvBreakTheRustyDoor) {
        stage = g_EvCivilizationMachine == 255 ? 2 : 1;
    } else {
        stage = 0;
    }
    /* Storing g_Info2CharProgressA through the game state keeps it before the first ID read. */
    ((u8 *)&g_GameState)[0x66D] = stage;
    {
        Info2Spawn *list = info2_spawnListC;
        Info2Spawn *p;
        Obj *obj;
        s32 i, next;
        /* Read the next ID before advancing i. */
        register s32 id __asm__("v0");
        s32 end;
        s32 kind;

        i = 0;
        p = list;
        if (p->id != 255) {
            end = 255;
            kind = 0x30;
            do {
                obj = Actor_AllocEnemy();
                next = i + 1;
                if (obj) {
                    obj->active = 1;
                    obj->type = kind;
                    obj->drawMode = 13;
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
                    g_ScriptObjSlots[(s16)i] = obj;
                    obj->parent = owner;
                }
                p = &list[(s16)next];
                id = p->id;
                i = next;
            } while (id != end);
        }
    }
    if (!g_EvCivilizationMachine) {
        ((Obj *)g_ScriptObjSlots[1])->x.h.i = -200;
    }
    {
        Info2Prop *p = info2_propsStageC;
        s16 i;

        i = 0;
        for (; p->id != 255; p++) {
            Obj *obj = Actor_AllocEffect();

            if (obj) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_INFO2_STAGE_OBJ;
                obj->drawMode = 13;
                obj->dirFlags = 0;
                obj->subtype = p->subtype;
                obj->variant = p->variant;
                obj->depthLayer = p->id;
                obj->x.h.i = p->x;
                obj->y.h.i = p->y;
                obj->z.h.i = 0;
                obj->animSelect = p->animation;
                if (i == 15) {
                    obj->animSelect += g_Info2CharAnimOffset;
                }
                obj->workA = p->character;
                obj->workB = i++;
            }
        }
    }
}

/* Return immediately. */
void info2_Nop9(void) {
}

/* Return immediately. */
void info2_Nop10(void) {
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseC(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (info2_PopulateAreaActorsC), 1 = update, 2 = close, 3 = free
   (ObjPool10_Free). */
void info2_AreaTaskC(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsC(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern Info2Spawn *info2_spawnListD;

/* Filter actor variants by progress and choose the prop list for the current step. */
void info2_PopulateAreaActorsD(Obj *parent) {
    /* Keep the parent in s1 across allocations so the index stays in s2. */
    register Obj *owner __asm__("s1") = parent;
    Info2Spawn *list;
    Info2Spawn *p;
    void **slots;
    s16 i;

    if (g_EvCivilizationMachine == 255) {
        g_Info2NpcDialogPhase = 3;
    } else if (g_EvBreakTheRustyDoor) {
        g_Info2NpcDialogPhase = 2;
    } else if (g_EvCivilizationMachine) {
        g_Info2NpcDialogPhase = 1;
    } else {
        g_Info2NpcDialogPhase = 0;
    }
    list = info2_spawnListD;
    i = 0;
    p = list;
    if (p->id == 255) {
        goto propsOnly;
    }
    slots = g_ScriptObjSlots;
    for (; p->id != 255; p = &list[++i]) {
        Obj *obj;

        switch (p->variant) {
        case 8:
            if (!g_Info2NpcDialogPhase) {
                continue;
            }
            break;
        /* Separate checks preserve the variant dispatch. */
        case 11:
            if (g_Info2NpcDialogPhase) {
                continue;
            }
            break;
        case 12:
            if (g_Info2NpcDialogPhase) {
                continue;
            }
            break;
        case 15:
            if (g_Info2NpcDialogPhase != 3) {
                continue;
            }
            break;
        }
        obj = Actor_AllocEnemy();

        if (obj) {
            obj->active = 1;
            obj->type = OBJ_ENEMY_STAGE_CONTROLLER;
            obj->drawMode = 13;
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
            obj->animIndex = p->x + p->param[0];
            obj->animStartFrame = p->y + p->param[1];
            obj->limitX = p->x + p->param[2];
            obj->limitY = p->y + p->param[3];
            slots[(s16)i] = obj;
            obj->parent = owner;
        }
    }
propsOnly:
    {
        Info2Prop *p = info2_propsStageD1;
        s16 i;

        if (g_Info2LayoutPhase == 4) {
            p = info2_propsStageD2;
        }
        i = 0;
        for (; p->id != 255; p++) {
            Obj *obj = Actor_AllocEffect();

            if (obj) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_INFO2_STAGE_OBJ;
                obj->drawMode = 13;
                obj->dirFlags = 0;
                obj->subtype = p->subtype;
                obj->variant = p->variant;
                obj->depthLayer = p->id;
                obj->x.h.i = p->x;
                obj->y.h.i = p->y;
                obj->z.h.i = 0;
                obj->animSelect = p->animation;
                if (i == 15) {
                    obj->animSelect += g_Info2CharAnimOffset;
                }
                obj->workA = p->character;
                obj->workB = i++;
            }
        }
    }
}
