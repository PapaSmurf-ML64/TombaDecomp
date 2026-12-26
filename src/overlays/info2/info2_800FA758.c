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

/* Source file of the info2 overlay whose rodata starts at 0x800E7D44 (jtbl_800E7D44).
 * The text boundary is provisional: the file starts after info2_DialogueThreeSpeakers, at or
 * before info2_DialogueMoveUpRight. */

/* Alternate five lines, advance progress and move both speakers up and right. */
void info2_DialogueMoveUpRight(Obj *obj) {
    Obj *first = g_ScriptObjSlots[9];
    Obj *second = g_ScriptObjSlots[10];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        first->substate = 2;
        first->substate2 = 0;
        second->substate = 2;
        second->substate2 = 0;
        obj->substate2 = 2;
        g_PlayerSubstate = 4;
        g_PlayerSubstate2 = 0;
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 5, &pos);
        info2_SetDirAnimRememberA(first, 8, 0);
        g_InputLocked = 1;
        g_EventLocked = 1;
        break;
    case 2:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 6, &pos);
            info2_SetDirAnimRememberA(second, 8, 0);
            info2_SetDirAnimRememberA(first, 0, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 7, &pos);
            info2_SetDirAnimRememberA(first, 8, 0);
            info2_SetDirAnimRememberA(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 4:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 8, &pos);
            info2_SetDirAnimRememberA(second, 8, 0);
            info2_SetDirAnimRememberA(first, 0, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 9, &pos);
            info2_SetDirAnimRememberA(first, 8, 0);
            info2_SetDirAnimRememberA(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (first->parent->state == 2) {
            u8 *progress = &g_EvHideAndGoSeek;

            first->parent->state = 3;
            (*progress)++;
            obj->substate2++;
            info2_SetDirAnimRememberA(first, 0, 0);
            info2_SetDirAnimRememberA(second, 0, 0);
            Audio_StartUncachedEntry(0x61, 0, 0);
        }
        break;
    case 7:
        first->dirFlags = 1;
        second->dirFlags = 1;
        info2_SetDirAnimRememberA(first, 4, 0);
        info2_SetDirAnimRememberA(second, 4, 0);
        obj->clut = 200;
        obj->substate2++;
        break;
    case 8:
        first->x.h.i += 2;
        first->y.h.i -= 2;
        second->x.h.i += 2;
        second->y.h.i -= 2;
        if (--obj->clut <= 0) {
            obj->substate2++;
        }
        break;
    case 9:
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerSubstate = 1;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_Info2LayoutPhase;
extern u8 g_Info2VisitCount;

/* Probably advances a pair of one-shot progress flags (1 -> 2) and picks the
   next sub-state: 2 if C310 is set, 1 after bumping C30F, 3 after C312. */
void info2_PickProgressSubstate(Obj *obj) {
    u8 next;

    if (g_Info2LayoutPhase == 1) {
        next = 2;
    } else if (g_Info2SpeakerFlagA == 1) {
        g_Info2SpeakerFlagA++;
        next = 1;
    } else if (g_Info2VisitCount == 1) {
        g_Info2VisitCount++;
        next = 3;
    } else {
        return;
    }
    obj->substate = next;
    obj->substate2 = 0;
}

/* Progress step: three timed stages each bumping g_Info2LayoutPhase, then put the
   player back to state 1 and reset. */
void info2_AdvanceProgressC310(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_Player.state = 4;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->clut = 0x1E;
        obj->substate2++;
        break;
    case 1:
        if (--obj->clut <= 0) {
            u8 *p = &g_Info2LayoutPhase;
            (*p)++;
            obj->clut = 0x1E;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->clut <= 0) {
            u8 *p = &g_Info2LayoutPhase;
            (*p)++;
            obj->substate2++;
        }
        break;
    case 3: {
        u8 *p = &g_Info2LayoutPhase;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        (*p)++;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

extern Obj *g_SceneSpeakerObjB;

/* Probably: scripted scene with the speaker g_SceneSpeakerObjB, by step unk6:
   0 = start the talk and spawn the helper (kind 2/1); 1 = when it reaches
   state 2, spawn the next one (kind 2/2); 2 = when that one reaches state
   2, play sound 0x3E; 3 = restore player control. The original copies the
   position before loading the speaker pointer, so that first copy reads a
   stale register; this C keeps that order. */
void info2_SceneStepC310Alt(Obj *obj) {
    Obj *speaker;
    SPos pos;
    Obj *helper;

    pos = *(SPos *)&speaker->x;
    speaker = g_SceneSpeakerObjB;
    switch (obj->substate2) {
    case 0:
        speaker->substate = 2;
        speaker->substate2 = 0;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        speaker->parent = Text_CreateDefault(2, 1, &pos);
        info2_SetDirAnimRememberA(speaker, 8, 0);
        obj->substate2++;
        break;
    case 1:
        if (speaker->parent->state == 2) {
            speaker->parent->state = 3;
            pos = *(SPos *)&speaker->x;
            speaker->parent = Text_CreateDefault(2, 2, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        helper = speaker->parent;
        if (helper->state == 2) {
            helper->state = 3;
            Audio_StartUncachedEntry(0x3E, 0, 1);
            obj->substate2++;
        }
        break;
    case 3:
        info2_SetDirAnimRememberA(speaker, 0, 0);
        speaker->substate = 0;
        speaker->substate2 = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerSubstate = 1;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_Info2LayoutPhase;
extern u8 g_Info2VisitCount;
void info2_AdvanceProgressC310(Obj *obj);
void info2_SceneStepC310Alt(Obj *obj);

/* Sub-state dispatcher: 0 = pick the next step from progress flags (same as
   info2_PickProgressSubstate), 1-3 = run that step. */
void info2_ProgressStepDispatch(Obj *obj) {
    u8 next;

    switch (obj->substate) {
    case 0:
        if (g_Info2LayoutPhase == 1) {
            next = 2;
        } else if (g_Info2SpeakerFlagA == 1) {
            g_Info2SpeakerFlagA++;
            next = 1;
        } else if (g_Info2VisitCount == 1) {
            g_Info2VisitCount++;
            next = 3;
        } else {
            break;
        }
        obj->substate = next;
        obj->substate2 = 0;
        break;
    case 1:
        info2_DialogueMoveUpRight(obj);
        break;
    case 2:
        info2_AdvanceProgressC310(obj);
        break;
    case 3:
        info2_SceneStepC310Alt(obj);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseD(u8 *task) {
    task[4] = 3;
}

void info2_PopulateAreaActorsD(Obj *obj);

/* Initialize the progress task, dispatch its current step, or close it. */
void info2_AreaTaskD(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsD(obj);
        obj->state++;
        break;
    case 1:
        {
            u8 next;

            switch (obj->substate) {
            case 0:
                if (g_Info2LayoutPhase == 1) {
                    next = 2;
                } else if (g_Info2SpeakerFlagA == 1) {
                    g_Info2SpeakerFlagA++;
                    next = 1;
                } else if (g_Info2VisitCount == 1) {
                    g_Info2VisitCount++;
                    next = 3;
                } else {
                    break;
                }
                obj->substate = next;
                obj->substate2 = 0;
                break;
            case 1:
                info2_DialogueMoveUpRight(obj);
                break;
            case 2:
                info2_AdvanceProgressC310(obj);
                break;
            case 3:
                info2_SceneStepC310Alt(obj);
                break;
            }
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

extern Info2Spawn *info2_spawnListE;
extern Info2Prop info2_propsStageE[];

/* Select the stage variant, allocate actors and props, and reset both movement flags. */
void info2_PopulateAreaActorsE(Obj *parent) {
    Info2Prop *p;
    s16 i;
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
        Info2Spawn *list = info2_spawnListE;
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
    i = 0;
    for (p = info2_propsStageE; p->id != 255; p++) {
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
    g_Info2CharStopCur[0] = 0;
    g_Info2CharStopCur[1] = 0;
}

void info2_SetDirAnimRememberB(Obj *obj, s16 anim, s16 frame);

/* Alternate the two speakers through five messages, then restore player control. */
void info2_TwoSpeakerDialogue(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        obj->clut = 60;
        pos = *(SPos *)&first->x;
        obj->substate2++;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        break;
    case 1:
        if (--obj->clut == 0) {
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 0, &pos);
            info2_SetDirAnimRememberB(first, 8, 0);
            obj->substate2++;
        }
        break;
    case 2:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 1, &pos);
            info2_SetDirAnimRememberB(second, 8, 0);
            info2_SetDirAnimRememberB(first, 0, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 2, &pos);
            info2_SetDirAnimRememberB(first, 8, 0);
            info2_SetDirAnimRememberB(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 4:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 3, &pos);
            info2_SetDirAnimRememberB(second, 8, 0);
            info2_SetDirAnimRememberB(first, 0, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 4, &pos);
            info2_SetDirAnimRememberB(first, 8, 0);
            info2_SetDirAnimRememberB(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (first->parent->state == 2) {
            u8 *progress = &g_EvHideAndGoSeek;

            first->parent->state = 3;
            (*progress)++;
            obj->substate2++;
            info2_SetDirAnimRememberB(first, 0, 0);
            Audio_StartUncachedEntry(76, 0, 0);
        }
        break;
    case 7:
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern Obj *g_SceneSpeakerObjE;
extern u8 g_Info2SceneCountA;

/* Run the dialogue, advance the progress counters, and restore player control. */
void info2_RunDialogue(Obj *obj) {
    s32 phase = obj->substate2;
    Obj *speaker = g_SceneSpeakerObjE;

    switch (phase) {
    case 0: {
        SPos pos;

        pos = *(SPos *)&speaker->x;
        speaker->parent = Text_CreateDefault(2, 6, &pos);
        info2_SetDirAnimRememberB(speaker, 8, 0);
        obj->substate2 = 1;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        break;
    }
    case 1: {
        Obj *text = speaker->parent;

        if (text->state == 2) {
            u8 *progress = &g_EvHideAndGoSeek;

            text->state = 3;
            (*progress)++;
            obj->substate2 = 2;
            Audio_StartUncachedEntry(0x63, 0, 0);
            g_Info2SceneCountA++;
        }
        break;
    }
    case 2:
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Probably: walk the player onto a moving object, request the next stop and walk off. */
void info2_WalkOntoMovingObj(Obj *obj) {
    /* The task uses the two halves of unk24 as a trigger index and timer. */
    s16 index = *(u16 *)&obj->anim >= 4;
    s16 *coord;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        obj->substate2++;
        switch (*(u16 *)&obj->anim & 3) {
        case 0:
            g_PlayerDirFlags = 0;
            break;
        case 1:
            g_PlayerDirFlags = 6;
            break;
        case 2:
            g_PlayerDirFlags = 4;
            break;
        }
        g_PlayerState = 4;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        break;
    case 1:
        g_PlayerSubstate = 1;
        g_PlayerSubstate2 = 0;
        g_Info2CharStopTarget[index] = *(u16 *)&obj->anim & 3;
        obj->substate3 = 0;
        obj->substate2++;
        break;
    case 2:
        if ((g_Info2CharStopCur[index] & 3) == (*(u16 *)&obj->anim & 3)) {
            obj->substate2++;
        }
        break;
    case 3:
        switch (obj->substate3) {
        case 0:
            switch (*(u16 *)&obj->anim & 3) {
            case 0:
                g_PlayerDirFlags = 0;
                ((u16 *)&obj->anim)[1] = 14;
                break;
            case 1:
                g_PlayerDirFlags = 6;
                ((u16 *)&obj->anim)[1] = 10;
                break;
            case 2:
                g_PlayerDirFlags = 4;
                ((u16 *)&obj->anim)[1] = 14;
                break;
            }
            g_PlayerSubstate = 2;
            g_PlayerSubstate2 = 0;
            obj->substate3++;
            break;
        case 1:
            if (--((u16 *)&obj->anim)[1] == 0) {
                obj->substate2++;
            } else {
                switch (*(u16 *)&obj->anim & 3) {
                case 0:
                    coord = &g_PlayerX;
                    (*coord)++;
                    break;
                case 1:
                    coord = &g_PlayerY;
                    (*coord)++;
                    break;
                case 2:
                    coord = &g_PlayerX;
                    (*coord)--;
                    break;
                }
            }
            break;
        }
        break;
    case 4:
        g_PlayerSubstate = 1;
        g_PlayerSubstate2 = 0;
        switch (*(u16 *)&obj->anim & 3) {
        /* Separate end stops preserve the three-way dispatch. */
        case 0:
            g_Info2CharStopTarget[index] = 1;
            break;
        case 1:
            g_Info2CharStopTarget[index] = (g_Info2CharStopCur[index] & 0x80) ? 0 : 2;
            break;
        case 2:
            g_Info2CharStopTarget[index] = 1;
            break;
        }
        g_Player.active = 4;
        g_Info2CharStopCur[index] |= 0x40;
        obj->substate3 = 0;
        obj->substate2++;
        break;
    case 5:
        if ((g_Info2CharStopCur[index] & 3) != (*(u16 *)&obj->anim & 3)) {
            obj->substate2++;
        }
        break;
    case 6:
        switch (obj->substate3) {
        case 0:
            switch (g_Info2CharStopCur[index] & 3) {
            case 0:
                g_PlayerDirFlags = 4;
                ((u16 *)&obj->anim)[1] = 30;
                break;
            case 1:
                g_PlayerDirFlags = 2;
                ((u16 *)&obj->anim)[1] = 18;
                break;
            case 2:
                g_PlayerDirFlags = 0;
                ((u16 *)&obj->anim)[1] = 30;
                break;
            }
            g_PlayerSubstate = 2;
            g_PlayerSubstate2 = 0;
            obj->substate3++;
            break;
        case 1:
            if (--((u16 *)&obj->anim)[1] == 0) {
                obj->substate2++;
            } else {
                switch (g_Info2CharStopCur[index] & 3) {
                case 0:
                    coord = &g_PlayerX;
                    (*coord)--;
                    break;
                case 1:
                    coord = &g_PlayerY;
                    (*coord)--;
                    break;
                case 2:
                    coord = &g_PlayerX;
                    (*coord)++;
                    break;
                }
            }
            break;
        }
        break;
    case 7:
        switch (g_Info2CharStopCur[index] & 3) {
        case 0:
            g_PlayerDirFlags = 4;
            break;
        case 1:
            g_PlayerDirFlags = 2;
            break;
        case 2:
            g_PlayerDirFlags = 0;
            break;
        }
        g_PlayerSubstate = 1;
        g_PlayerSubstate2 = 0;
        obj->substate2++;
        break;
    case 8:
        g_Info2CharStopCur[index] &= ~0x40;
        g_Player.active = 3;
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        break;
    }
}

extern s16 info2_sceneCoords[7][2];

/* Checks the player position against 7 small trigger points (sub-state 3,
   remembering the index in unk24) and four fixed areas (sub-states 8-11). */
void info2_CheckSevenTriggerPoints(Obj *obj) {
    s32 i;
    s16 *tbl;
    s16 *xp;
    s16 *yp;
    s16 x, y;
    u8 next;

    i = 0;
    tbl = &info2_sceneCoords[0][0];
    yp = tbl + 1;
    xp = tbl;
    x = g_PlayerX;
    y = g_PlayerY;
    for (; i < 7; yp += 2, i++, xp += 2) {
        if (x >= *xp && y >= *yp && *xp + 2 >= x && *yp + 2 >= y) {
            obj->substate = 3;
            obj->substate2 = 0;
            *(s16 *)&obj->anim = i;
            break;
        }
    }
    if (x >= 0x64 && x < 0x81 && y >= 0x1A4 && y < 0x1AD) {
        obj->substate = 8;
        obj->substate2 = 0;
        return;
    }
    if (x >= 0x6E && x < 0x81 && y >= 0x15C && y < 0x163) {
        next = 9;
    } else if (x >= 0x118 && x < 0x129 && y >= 0x10C && y < 0x111) {
        next = 0xB;
    } else if (x >= 0x127 && x < 0x139 && y >= 0x196 && y < 0x19B) {
        next = 0xA;
    } else {
        return;
    }
    obj->substate = next;
    obj->substate2 = 0;
}


/* Walk the player upward for 84 frames, advancing progress on the first walk. */
void info2_ScriptedWalkUp84(Obj *obj) {
    s16 *py;
    s32 next;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerX = 116;
        g_PlayerY = 426;
        g_PlayerDirFlags = 2;
        g_PlayerInView = 0;
        g_PlayerState = 4;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        next = 2;
        if (g_Info2CharAnimOffset) {
            next = 1;
        }
        obj->substate2 = next;
        obj->clut = 84;
        break;
    case 1:
        if (--obj->clut >= 0) {
            s16 *y = &g_PlayerY;
            (*y)--;
            if (obj->clut >= 11) {
                g_PlayerInView = 0;
            }
        } else {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerInView = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 2:
        if (--obj->clut >= 0) {
            py = &g_PlayerY;
            (*py)--;
            if (obj->clut == 42) {
                g_Info2CharAnimOffset = 1;
            }
            if (obj->clut >= 11) {
                g_PlayerInView = 0;
            }
        } else {
            g_Info2CharAnimOffset = 2;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerInView = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Scripted player walk: 0 = lock the game, place the player at (0x74,
   0x15A) and start an 84-frame timer; 1 = move the player down one pixel per
   frame, then unlock and reset. */
void info2_ScriptedWalkA(Obj *obj) {
    s16 *py;

    switch (obj->substate2) {
    case 0:
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        g_Player.x.h.i = 0x74;
        g_Player.y.h.i = 0x15A;
        g_Player.dirFlags = 6;
        g_Player.inView = 0;
        g_Player.state = 4;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->clut = 0x54;
        obj->substate2++;
        break;
    case 1:
        if (--obj->clut >= 0) {
            py = &g_Player.y.h.i;
            (*py)++;
            if (obj->clut >= 0xB) {
                g_Player.inView = 0;
            }
        } else {
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_Player.inView = 1;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Scripted player walk (cf. info2_ScriptedWalkA): start at (0x12E, 0x197) and
   walk up (and left every other frame down to x 0x120) for 145 frames. */
void info2_ScriptedWalkB(Obj *obj) {
    s16 t;

    switch (obj->substate2) {
    case 0:
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        g_Player.x.h.i = 0x12E;
        g_Player.y.h.i = 0x197;
        g_Player.dirFlags = 2;
        g_Player.inView = 0;
        g_Player.state = 4;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->clut = 0x91;
        obj->substate2++;
        break;
    case 1:
        t = obj->clut - 1;
        obj->clut = t;
        if (t >= 0) {
            if (t & 1) {
                s16 *px = &g_Player.x.h.i;
                if (*px >= 0x121) {
                    *px = *px - 1;
                }
            }
            {
                s16 *py = &g_Player.y.h.i;
                (*py)--;
            }
            if (obj->clut >= 0xB) {
                g_Player.inView = 0;
            }
        } else {
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_Player.inView = 1;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}


/* Move the player during the event and restore control when its timer expires. */
void info2_EventTimedPlayerMove(Obj *obj) {
    u8 unused[1]; /* Preserve the original eight-byte stack frame. */

    switch (obj->substate2) {
    case 0: {
        u8 state;

        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerX = 0x120;
        g_PlayerY = 0x110;
        g_PlayerDirFlags = 6;
        g_PlayerInView = 0;
        g_PlayerState = 4;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        state = obj->substate2;
        obj->clut = 0x91;
        obj->substate2 = state + 1;
        break;
    }
    case 1: {
        s16 timer = --obj->clut;

        if (timer >= 0) {
            if (timer & 1) {
                s16 *x = &g_PlayerX;
                s16 pos = *x;

                if (pos < 0x12E) {
                    *x = pos + 1;
                }
            }
            {
                s16 *y = &g_PlayerY;
                ++*y;
            }
            if ((s16)obj->clut >= 11) {
                g_PlayerInView = 0;
            }
        } else {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerInView = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    }
}

/* Probably: scripted scene by step unk6 around a helper object. The
   original never sets `actor` (nor `pos` before step 2): both are left
   over from the caller, so this C leaves them uninitialized too. */
void info2_EventTriggerStep(Obj *obj) {
    Obj *actor;
    SPos pos;
    Obj *helper;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&actor->x;
        actor->parent = Text_CreateDefault(2, 7, &pos);
        info2_SetDirAnimRememberB(actor, 8, 0);
        obj->substate2++;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        break;
    case 1:
        helper = actor->parent;
        if (helper->state == 2) {
            helper->state = 3;
            actor->dirFlags = 1;
            info2_SetDirAnimRememberB(actor, 8, 0);
            obj->clut = 0x3C;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->clut <= 0) {
            actor->parent = Text_CreateDefault(2, 8, &pos);
            actor->dirFlags = 3;
            info2_SetDirAnimRememberB(actor, 8, 0);
            obj->substate2++;
        }
        break;
    case 3:
        helper = actor->parent;
        if (helper->state == 2) {
            helper->state = 3;
            Inventory_Add(0x3E, 1, 1);
            info2_SetDirAnimRememberB(actor, 0, 0);
            obj->substate2++;
            Audio_InvalidateAndRestart(0x62, 1);
        }
        break;
    case 4:
        g_InputLocked = 0;
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_PlayerActionId = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_Info2SceneFlagC;
extern u8 g_Info2SpeakerFlagB;
void info2_CheckSevenTriggerPoints(Obj *obj);

/* Picks the next sub-state (unk5) from the selector, progress flags and the
   current stage/area. */
void info2_PickNextSubstate(Obj *obj) {
    obj->substate2 = 0;
    if (g_PlayerBrightness == 4 && g_EvHideAndGoSeek == 0) {
        obj->substate++;
    } else if (g_Info2SceneCountA == 1) {
        obj->substate = 2;
    } else {
        info2_CheckSevenTriggerPoints(obj);
    }
    if (g_GameState.itemUseActive == 1) {
        if (g_PlayerBrightness == 5 && g_GameState.activeItemId == 0x3D) {
            obj->substate = 4;
        }
    } else {
        u8 *p = &g_EvINeedABomb;
        u8 c = *p;
        if (c == 2) {
            *p = c + 1;
            obj->substate = 5;
        }
    }
    {
        u8 *p = &g_Info2SceneFlagC;
        u8 c = *p;
        u8 next;
        if (c == 1) {
            *p = c + 1;
            next = 7;
        } else if (g_Info2SpeakerFlagB == 1) {
            g_Info2SpeakerFlagB = 0;
            next = 6;
        } else {
            return;
        }
        obj->substate = next;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void info2_ResetSubstateA(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void info2_ResetSubstateB(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void info2_ResetSubstateC(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Step dispatcher by unk5: 0 to 4 and 8 to 11 run their step function,
   5 to 7 return to step 0 once unk6 is 0. */
void info2_AreaStepDispatch(Obj *obj) {
    switch (obj->substate) {
    case 0:
        info2_PickNextSubstate(obj);
        break;
    case 1:
        info2_TwoSpeakerDialogue(obj);
        break;
    case 2:
        info2_RunDialogue(obj);
        break;
    case 3:
        info2_WalkOntoMovingObj(obj);
        break;
    case 4:
        info2_EventTriggerStep(obj);
        break;
    case 5:
    case 6:
    case 7:
        if (obj->substate2 == 0) {
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 8:
        info2_ScriptedWalkUp84(obj);
        break;
    case 9:
        info2_ScriptedWalkA(obj);
        break;
    case 10:
        info2_ScriptedWalkB(obj);
        break;
    case 11:
        info2_EventTimedPlayerMove(obj);
        break;
    }
}

/* Task entry: 0 = set up (info2_PopulateAreaActorsE), 1 = run the step dispatcher of
   info2_AreaStepDispatch, 2 = go to 3, 3 = free (ObjPool10_Free). */
void info2_AreaTaskE(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsE(obj);
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            info2_PickNextSubstate(obj);
            break;
        case 1:
            info2_TwoSpeakerDialogue(obj);
            break;
        case 2:
            info2_RunDialogue(obj);
            break;
        case 3:
            info2_WalkOntoMovingObj(obj);
            break;
        case 4:
            info2_EventTriggerStep(obj);
            break;
        case 5:
        case 6:
        case 7:
            if (obj->substate2 == 0) {
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        case 8:
            info2_ScriptedWalkUp84(obj);
            break;
        case 9:
            info2_ScriptedWalkA(obj);
            break;
        case 10:
            info2_ScriptedWalkB(obj);
            break;
        case 11:
            info2_EventTimedPlayerMove(obj);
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

extern Info2Spawn *info2_spawnListF;

/* Populate the object slots from the spawn list, retaining each entry's index. */
void info2_PopulateIndexedSlots(Obj *parent) {
        register Info2Spawn *list __asm__("s3") = info2_spawnListF;
    Info2Spawn *p;
    Obj *obj;
    s32 i, next;
    register s32 id __asm__("v0");
    s32 end;
    s32 kind;

    i = 0;
    p = list;
    if (p->id == 255) {
        return;
    }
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
            obj->parent = parent;
        }
        p = &list[(s16)next];
        id = p->id;
        i = next;
    } while (id != end);
}

/* Calls Anim_Tick while sub-state byte 5 is zero. */
void info2_AnimWhileSub0(u8 *task) {
    if (task[5] == 0) {
        Anim_Tick();
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseE(u8 *task) {
    task[4] = 3;
}

/* Object task: 0 = init (info2_PopulateIndexedSlots), 1 = animate while sub-state is 0,
   2 = close, 3 = free (ObjPool10_Free). */
void info2_AreaTaskF(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateIndexedSlots(obj);
        obj->state++;
        break;
    case 1:
        if (obj->substate == 0) {
            Anim_Tick(obj);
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

extern Info2Spawn *info2_spawnListG;
extern Info2Prop info2_propsStageG[];

/* Populate actors and props, filtering slots 5 and 7 through 9 by progress. */
void info2_PopulateAreaActorsF(Obj *parent) {
    Info2Spawn *list = info2_spawnListG;
    Info2Spawn *p;
    Info2Prop *prop;
    void **slots;
    s16 i;
    u8 *flags;
    s32 end, group;

    i = 0;
    p = list;
    if (p->id == 255) {
        goto props;
    }
    /* Reach g_LeafButterflyReadyFlag at offset 0x179 from the shared progress base. */
    flags = &g_EvLeafButterflies;
    end = 255;
    group = 13;
    slots = g_ScriptObjSlots;
    for (; p->id != end; p = &list[++i]) {
        Obj *obj;

        if (i == 5 && g_Info2TakeOutSubPhase != 4) {
            continue;
        }
        if (i == 7 && (*flags == end || !flags[0x179])) {
            continue;
        }
        if (i == 8 && g_EvLeafButterflies == end) {
            continue;
        }
        if (i == 9 && (*flags == end || !flags[0x179])) {
            continue;
        }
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
            if (i >= 10) {
                continue;
            }
            if (i >= 7) {
                obj->active = 2;
            }
        }
    }
props:
    i = 0;
    /* Assigning prop in the test keeps the index increment on allocation failure. */
    for (; (prop = &info2_propsStageG[i])->id != 255; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj) {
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
            obj->workB = prop->base;
        }
    }
}

extern Obj *g_SceneGroupFirstObj, *g_SceneGroupLastObj;
void info2_SetDirAnimIfChangedB(Obj *obj, s32 mode, s32 arg);

/* Run the two-message scene, fade down and move the last actor before returning control. */
void info2_TwoMsgFadeScene(Obj *obj) {
    Obj *first = g_SceneGroupFirstObj;
    Obj *second = g_SceneSpeakerObjB;
    Obj *last = g_SceneGroupLastObj;
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (g_GameplayActive) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerDirFlags = 6;
            g_PlayerState = 4;
            g_PlayerSubstate = 3;
            g_PlayerSubstate2 = 0;
            first->substate = 2;
            first->substate2 = 0;
            last->substate = 2;
            last->substate2 = 0;
            obj->clut = 120;
            obj->substate2++;
        }
        break;
    case 1:
        if (--obj->clut <= 0) {
            first->dirFlags = 2;
            pos = *(SPos *)&first->x;
            info2_SetDirAnimIfChangedB(first, 8, 0);
            first->parent = Text_CreateDefault(3, 14, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(3, 15, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            first->dirFlags = 3;
            info2_SetDirAnimIfChangedB(first, 4, 0);
            obj->clut = 130;
            obj->substate2++;
        }
        break;
    case 4:
        first->y.h.i += 2;
        if (--obj->clut <= 0) {
            first->state = 3;
            g_PlayerDirFlags = 2;
            g_PlayerState = 4;
            g_PlayerSubstate = 3;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 5:
        if (!g_AreaTransitionState) {
            g_CameraTransitionFlag = 1;
            obj->clut = 128;
            obj->substate2++;
        }
        break;
    case 6:
        Gfx_DrawScreenFade(obj->clut);
        info2_SetDirAnimIfChangedB(second, 15, 0);
        second->substate = 2;
        second->substate2 = 0;
        last->depthLayer = 2;
        last->depth = -12;
        obj->substate2++;
        break;
    case 7:
        obj->clut -= 16;
        Gfx_DrawScreenFade(obj->clut);
        if (obj->clut <= 0) {
            obj->clut = 120;
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->clut <= 0) {
            obj->clut = 60;
            second->state = 3;
            last->dirFlags = 0;
            obj->substate2++;
        }
        break;
    case 9:
        last->y.h.i++;
        if (--obj->clut <= 0) {
            obj->clut = 60;
            last->dirFlags = 0;
            last->state = 3;
            Inventory_Add(0x5D, 1, 1);
            obj->substate2++;
        }
        break;
    case 10:
        if (--obj->clut <= 0) {
            obj->clut = 200;
            Audio_InvalidateAndRestart(0xB2, 0);
            obj->substate2++;
        }
        break;
    case 11:
        if (--obj->clut <= 0) {
            g_PlayerDirFlags = 2;
            g_CameraTransitionFlag = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern Obj *g_SceneSpeakerObj;
extern Obj *g_PlayerParent;
extern u8 g_Info2AreaTriggerC, g_EvImSoHungry, g_LeafButterflyReadyFlag;

/* Probably: event task with the speaker g_SceneSpeakerObj, by step unk5:
   0 = wait for flag C33F (from events 30 and 31 while C15E is set, go to
   1) or for C337 (go to 4); 1 = start the talk facing the player and spawn
   the helper (kind 3/1) into g_PlayerParent; 2 = when it reaches state 2, play
   cue 0x52 and event 0x37 twice, then wait 200 updates; 3 = face the
   player and restore control; 4 = info2_TwoMsgFadeScene. */
void info2_AreaSceneDispatchF(Obj *obj) {
    Obj *speaker = g_SceneSpeakerObj;
    SPos pos;
    s16 dir;

    switch (obj->substate) {
    case 0:
        if (g_Info2AreaTriggerC != 0) {
            if ((u32)(g_ActiveItemId - 30) < 2 && g_EvImSoHungry != 0xFF) {
                obj->substate = 1;
            }
            g_Info2AreaTriggerC = 0;
            g_ItemUseActive = 0;
        } else if (g_EvLeafButterflies != 0xFF && g_LeafButterflyReadyFlag != 0) {
            obj->substate = 4;
        }
        break;
    case 1:
        pos = *(SPos *)&g_Player.x;
        dir = 3;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerState = 4;
        g_PlayerSubstate = 3;
        g_PlayerSubstate2 = 0;
        speaker->substate = 2;
        speaker->substate2 = 0;
        if (g_PlayerY < speaker->y.h.i) {
            dir = 1;
        }
        speaker->dirFlags = dir;
        info2_SetDirAnimIfChangedB(speaker, 8, 0);
        g_PlayerParent = Text_CreateDefault(3, 1, &pos);
        obj->substate++;
        break;
    case 2:
        if (g_PlayerParent->state == 2) {
            g_PlayerParent->state = 3;
            Audio_InvalidateAndRestart(0x52, 1);
            Inventory_Add(0x37, 1, 1);
            Inventory_Add(0x37, 1, 1);
            obj->clut = 200;
            obj->substate++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            dir = 3;
            if (g_PlayerY < speaker->y.h.i) {
                dir = 1;
            }
            speaker->dirFlags = dir;
            info2_SetDirAnimIfChangedB(speaker, 0, 0);
            g_ItemUseActive = 0;
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            speaker->state = 1;
            speaker->substate = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 4:
        info2_TwoMsgFadeScene(obj);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void info2_TaskCloseF(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (info2_PopulateAreaActorsF), 1 = update, 2 = close, 3 = free
   (ObjPool10_Free). */
void info2_AreaTaskG(Obj *obj) {
    switch (obj->state) {
    case 0:
        info2_PopulateAreaActorsF(obj);
        obj->state++;
        break;
    case 1:
        info2_AreaSceneDispatchF(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
