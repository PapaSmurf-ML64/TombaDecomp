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
extern SBoxAttr info2_objBoxesA[];
extern STypeAttr info2_objTypesB[];
extern STypeAttr info2_objTypesC[];
void info2_CharDrawActive(Obj *obj);
extern STypeAttr info2_objTypesD[];

/* Source file of the info2 overlay whose rodata starts at 0x800E791C (jtbl_800E791C).
 * The text boundary is provisional: the file starts after info2_CharDrawActive, at or
 * before info2_CharMoveThreeStops. */

extern u8 g_Info2CharStopCur[2], g_Info2CharStopTarget[2];
extern s16 info2_scrollLimits[][3];

/* Move types 13 and 14 between three stops, or update the type 15 animation. */
void info2_CharMoveThreeStops(Obj *obj) {
    u16 type = obj->workB;
    s16 index;

    switch (type) {
    case 13:
    case 14:
        index = type - 13;
        switch (obj->substate) {
        case 0: {
            u8 current = g_Info2CharStopCur[index] & 3;
            u8 target = g_Info2CharStopTarget[index];

            if (current != target) {
                switch (current) {
                case 0:
                    obj->substate = 3;
                    break;
                case 1:
                    if (target == 2) {
                        obj->substate = 4;
                    } else {
                        obj->substate = 6;
                    }
                    break;
                case 2:
                    obj->substate = 5;
                    break;
                }
            }
            break;
        }
        case 1:
            g_Info2CharStopCur[index] = (g_Info2CharStopCur[index] & 128) + 1;
            obj->substate = 0;
            break;
        case 2:
            g_Info2CharStopCur[index] = 130;
            obj->substate = 0;
            break;
        case 3:
            if (g_Info2CharStopCur[index] & 64) {
                g_Player.x.h.i++;
            }
            if (++obj->x.h.i == info2_scrollLimits[index][1]) {
                obj->substate = 1;
            }
            break;
        case 4:
            if (g_Info2CharStopCur[index] & 64) {
                g_Player.x.h.i++;
            }
            if (++obj->x.h.i == info2_scrollLimits[index][2]) {
                obj->substate = 2;
            }
            break;
        case 5:
            if (g_Info2CharStopCur[index] & 64) {
                g_Player.x.h.i--;
            }
            if (--obj->x.h.i == info2_scrollLimits[index][1]) {
                obj->substate = 1;
            }
            break;
        case 6:
            if (g_Info2CharStopCur[index] & 64) {
                g_Player.x.h.i--;
            }
            if (--obj->x.h.i == info2_scrollLimits[index][0]) {
                obj->substate = 7;
            }
            break;
        case 7:
            g_Info2CharStopCur[index] = 0;
            obj->substate = 0;
            break;
        }
        break;
    case 15:
        if (obj->animSelect != g_Info2CharAnimOffset + 13) {
            obj->animSelect = g_Info2CharAnimOffset + 13;
            obj->anim = info2_objTypesD[obj->subtype].anims[obj->animSelect];
            Anim_ReloadCountdown(obj);
        }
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
    obj->inView = 1;
    ObjList3_Push(obj);
}

/* Initialize the character, run its update and release it. */
void info2_CharTaskC(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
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
        break;
    case 1:
        info2_CharMoveThreeStops(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern STypeAttr info2_objTypesE[];

/* Object init from type table info2_objTypesE (see info2_CharInitTableFDDC4); a non-zero
   unkC sets unkD to 0x80. */
void info2_CharInitTableFDE34(Obj *obj) {
    obj->tpage = info2_objTypesE[obj->subtype].tpage;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesE[obj->subtype].idx];
    obj->renderFlags = 1;
    obj->anim = info2_objTypesE[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->brightness = 0x80;
    obj->clut = 0x7FC8;
    if (obj->workA != 0) {
        obj->brightness = 0;
        obj->clut = 0x7F48;
    } else {
        obj->brightness = 0x80;
        obj->clut = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    if (obj->variant != 0) {
        obj->renderFlags = 0x80;
    }
    obj->state++;
}

/* Like info2_CharSetSelectHighlightA, but also animates once and finishes twice. */
void info2_CharHighlightAndAnim(Obj *obj) {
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
    Anim_Tick(obj);
    obj->inView = 1;
    ObjList3_Push(obj);
    obj->inView = 1;
    ObjList3_Push(obj);
}

/* Object task: 0 = init (info2_CharInitTableFDE34), 1 = visibility by selector,
   animate and draw twice, 2 = advance, 3 = free (Actor_FreeEffect). */
void info2_CharTaskD(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDE34(obj);
        break;
    case 1:
        if (g_PlayerBrightness != 0) {
            if (g_PlayerBrightness == (u8)obj->workA) {
                goto show;
            }
        } else if (obj->workA == 0) {
            goto show;
        }
        obj->brightness = 0;
        goto anim;
    show:
        obj->brightness = 0x80;
    anim:
        Anim_Tick(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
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

/* Thin wrapper around Anim_Tick. */
void info2_AnimTickWrap(void) {
    Anim_Tick();
}

extern SBoxAttr info2_objBoxesE[];
extern volatile u8 g_FlagGotPipe;

/* Set the character's bounds and choose its animation and brightness by mode. */
void info2_CharInitByMode(Obj *obj) {
    u8 state, flags;
    s32 mode;

    obj->boxHalfW = info2_objBoxesE[obj->subtype].box[0];
    obj->boxW = info2_objBoxesE[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesE[obj->subtype].box[2];
    obj->boxH = info2_objBoxesE[obj->subtype].box[3];
    obj->tpage = info2_objBoxesE[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesE[obj->subtype].idx];
    obj->anim = info2_objBoxesE[obj->subtype].anims[0];
    Anim_ReloadCountdown(obj);
    state = obj->state;
    flags = obj->dispatchList;
    mode = obj->workC;
    obj->rot = 0;
    obj->renderFlags = 0;
    state++;
    obj->dispatchList = flags | 0x80;
    obj->state = state;
    switch (mode) {
    case 1:
        obj->anim = info2_objBoxesE[obj->subtype].anims[7];
        Anim_ReloadCountdown(obj);
        obj->renderFlags = 1;
        /* Keep the mode-specific stores in order before checking the progress flag. */
        *(volatile s16 *)&obj->clut = 0x7FC8;
        *(volatile u8 *)&obj->brightness = 127;
        if (g_FlagGotPipe) {
            obj->state = 3;
        }
        break;
    case 0:
        obj->anim = info2_objBoxesE[obj->subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->brightness = 127;
        break;
    default:
        obj->brightness = 0;
        break;
    }
}

/* Object task: 0 = init (info2_CharInitByMode), 1 = animate + update (Anim_Tick),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskE(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitByMode(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u16 info2_propDefaultTpage;
extern s16 info2_propDefaultTexSlot;
extern void **info2_propAnims;

/* Object init: type attributes from the info2_propDefaultTpage entry, animation by the
   low 7 bits of unkC; bit 7 of unkC skips straight to state 3. */
void info2_CharInitTableFDE70(Obj *obj) {
    *(u16 *)((u8 *)obj + 0x1E) = info2_propDefaultTpage;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_propDefaultTexSlot];
    obj->renderFlags = 1;
    obj->dirFlags = 0;
    obj->clut = 0x7FC8;
    obj->anim = info2_propAnims[obj->variant & 0x7F];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x80;
    obj->drawMode = 0xD;
    *(s8 *)&obj->depth = -0xC;
    obj->rot = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (obj->variant & 0x80) {
        obj->state = 3;
    }
}

/* Marks the task (byte 1 = 1) and calls ObjList3_Push. */
void info2_PushObjList3(u8 *task) {
    task[1] = 1;
    ObjList3_Push(task);
}

/* Object task: 0 = init (inlined info2_CharInitTableFDE70), 1 = draw, 2 = advance,
   3 = free (Actor_FreeEffect). */
void info2_CharTaskDraw(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = info2_propDefaultTpage;
        *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_propDefaultTexSlot];
        obj->renderFlags = 1;
        obj->dirFlags = 0;
        obj->clut = 0x7FC8;
        obj->anim = info2_propAnims[obj->variant & 0x7F];
        Anim_ReloadCountdown(obj);
        obj->brightness = 0x80;
        obj->drawMode = 0xD;
        *(s8 *)&obj->depth = -0xC;
        obj->rot = 0;
        obj->dispatchList |= 0x80;
        obj->state++;
        if (obj->variant & 0x80) {
            obj->state = 3;
        }
        break;
    case 1:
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

extern u8 g_Info2CharIntroSeen;

/* Spawns the helper object (kind 2/4 the first time, counted in C311;
   kind 2/5 afterwards, or always once C15B is set). */
s32 info2_SpawnHelperC311(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (g_EvWhatsUnderForest == 0) {
        if (g_Info2CharIntroSeen == 0) {
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(2, 4, &pos);
            g_Info2CharIntroSeen++;
        } else {
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x4F;
        }
    } else {
        obj->parent = Text_CreateDefault(2, 5, &pos);
    }
    return 1;
}

extern u8 g_Info2CharProgressA;

/* Probably: spawn the helper object for variant unkBA (kind 3/0, or 4/n
   with n chosen by variant and progress counter g_Info2CharProgressA); variant 1
   only sets C311 to 1 or 2 by C15B. Returns the number spawned. */
s16 info2_SpawnHelperGroupA(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->workC) {
    case 0:
        obj->parent = Text_CreateDefault(3, 0, &pos);
        count++;
        break;
    case 1:
        /* g_Info2CharIntroSeen, read through the game state. */
        if (((u8 *)&g_GameState)[0x671] == 0) {
            if (g_EvWhatsUnderForest == 0) {
                ((u8 *)&g_GameState)[0x671] = 1;
            } else {
                ((u8 *)&g_GameState)[0x671] = 2;
            }
        }
        break;
    case 2:
        obj->parent = Text_CreateDefault(4, 2, &pos);
        count++;
        break;
    case 3:
        obj->parent = Text_CreateDefault(4, 0, &pos);
        count++;
        break;
    case 4:
        obj->parent = Text_CreateDefault(4, 1, &pos);
        count++;
        break;
    case 5:
        obj->parent = Text_CreateDefault(4, 2, &pos);
        count++;
        break;
    case 6:
        obj->parent = Text_CreateDefault(4, 3, &pos);
        count++;
        break;
    case 7:
        obj->parent = Text_CreateDefault(4, 4, &pos);
        count++;
        break;
    case 8:
        switch (g_Info2CharProgressA) {
        case 0:
            obj->parent = Text_CreateDefault(4, 5, &pos);
            break;
        case 1:
            obj->parent = Text_CreateDefault(4, 0xA, &pos);
            break;
        case 2:
            obj->parent = Text_CreateDefault(4, 0x10, &pos);
            break;
        }
        count++;
        break;
    case 9:
        obj->parent = Text_CreateDefault(4, 6, &pos);
        count++;
        break;
    case 10:
        if (g_Info2CharProgressA == 0) {
            obj->parent = Text_CreateDefault(4, 7, &pos);
        } else {
            obj->parent = Text_CreateDefault(4, 0xB, &pos);
        }
        count++;
        break;
    }
    return count;
}

/* Sets animation unk2E + anim from the object's set. */
void info2_SetDirAnimB(Obj *obj, s16 anim, s16 frame) {
    s16 i = obj->dirFlags + anim;
    obj->anim = info2_npcAnimSetsC[obj->subtype].anims[i];
    Anim_Step(obj, frame);
}

/* Start the interaction and restore control immediately or after the follow-up event. */
void info2_RunInteractionA(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u16 *flags = &g_PlayerDirFlags;
        s16 anim;

        g_Player.state = 1;
        g_Player.substate = 2;
        g_Player.substate2 = 0;
        g_Player.actionId = 3;
        *flags |= 8;
        obj->slopeAngle = obj->dirFlags;
        anim = obj->hitFlag + 7;
        obj->dirFlags = obj->hitFlag - 1;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (!info2_SpawnHelperGroupA(obj)) {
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
            if (!g_EventFlags[*(s16 *)((u8 *)obj + 0xAC)]) {
                Audio_StartUncachedEntry(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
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
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            /* The scalar read stays after the player flag stores. */
            obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    }
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void info2_AnimSubStateB(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        s16 i = obj->dirFlags;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[i];
        Anim_Step(obj, 0);
        obj->substate2++;
    }
    case 1:
        Anim_Tick(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void info2_PatrolVertB(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->limitY - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void info2_PatrolHorizB(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        anim = obj->dirFlags + 4;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->limitX - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            anim = obj->dirFlags + 4;
            obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void info2_PatrolDiagSameB(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->limitY - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void info2_PatrolDiagOppB(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->limitX - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            obj->anim = info2_npcAnimSetsC[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Return immediately. */
void info2_Nop3(void) {
}

/* Return immediately. */
void info2_Nop4(void) {
}

/* Probably: character task by unk5. 0 = act by mode unkB8 (0 = play the
   animation for unk2E, 1 to 4 = info2_PatrolVertB to info2_PatrolDiagOppB) and switch to 1 on contact
   (unk68); 1 = info2_RunInteractionA; 2 = animate. Then show or hide it by g_PlayerBrightness
   and unkB6. */
void info2_CharUpdateB(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->anim = info2_npcAnimSetsC[obj->subtype].anims[(s16)obj->dirFlags];
                Anim_Step(obj, 0);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            info2_PatrolVertB(obj);
            break;
        case 2:
            info2_PatrolHorizB(obj);
            break;
        case 3:
            info2_PatrolDiagSameB(obj);
            break;
        case 4:
            info2_PatrolDiagOppB(obj);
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
        info2_RunInteractionA(obj);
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

extern SBoxAttr info2_objBoxesF[];

/* Object init from box/type table info2_objBoxesF: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void info2_CharInitTableFDEB8(Obj *obj) {
    obj->boxHalfW = info2_objBoxesF[obj->subtype].box[0];
    obj->boxW = info2_objBoxesF[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesF[obj->subtype].box[2];
    obj->boxH = info2_objBoxesF[obj->subtype].box[3];
    obj->tpage = info2_objBoxesF[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesF[obj->subtype].idx];
    obj->anim = info2_objBoxesF[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (info2_CharInitTableFDEB8), 1 = animate + update (info2_CharUpdateB),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskF(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDEB8(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_CharUpdateB(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void info2_SetDirAnimRememberA(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;
    obj->anim = info2_npcAnimSetsD[obj->subtype].anims[(s16)i];
    Anim_Step(obj, frame);
    obj->lastAnimIndex = i;
}

extern u8 g_EvSlot3D;
extern u8 g_EvTreeOfKnowledgeKnows;
extern u8 g_Info2VisitCount;

/* Probably spawns a helper object at this object's position (kind 2/2 if
   C14A is set, kind 2/0 unless C149 is set, in which case it only bumps
   C312 and returns 0). Stores the spawned object as the parent link. */
s32 info2_SpawnParentHelperC312(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (g_EvTreeOfKnowledgeKnows != 0) {
        obj->parent = Text_CreateDefault(2, 2, &pos);
    } else if (g_EvSlot3D != 0) {
        g_Info2VisitCount++;
        return 0;
    } else {
        obj->parent = Text_CreateDefault(2, 0, &pos);
    }
    return 1;
}
