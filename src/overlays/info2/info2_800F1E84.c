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

/* Source file of the info2 overlay whose rodata starts at 0x800E7988 (jtbl_800E7988).
 * The text boundary is provisional: the file starts after info2_CharUpdateB, at or
 * before info2_SelectEvent9Or10Helper. */

extern u8 g_Info2NpcDialogPhase;
extern u8 info2_npcDialogIds[][4];

/* Select the event helper or set the progress flag for events 9 and 10. */
s16 info2_SelectEvent9Or10Helper(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->workC) {
    case 8: {
        /* Keep the flag in v0 across the copy and share a0/a1 across both cases. */
        register s32 progress asm("v0") = g_EvTreeOfKnowledgeKnows;
        SPos message = *(SPos *)&obj->x;
        register s32 type asm("a0") = 2;
        register s32 id asm("a1");

        if (progress) {
            id = 2;
        } else {
            progress = g_EvSlot3D;
            id = 0;
            if (progress) {
                goto bump;
            }
        }
        obj->parent = Text_CreateDefault(type, id, &message);
        count = 1;
        break;
bump:
        g_Info2VisitCount++;
        count = 0;
        break;
    }
    case 9:
    case 10: {
        u8 *flag = &g_Info2SpeakerFlagA;

        if (!*flag) {
            *flag = 1;
        }
        break;
    }
    case 12:
        /* This scalar store precedes the progress flag read. */
        *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(2, 21, &pos);
        if (!g_EvTheCuteWitch) {
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 103;
        }
        count++;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 13:
    case 14:
        obj->parent = Text_CreateDefault(3, info2_npcDialogIds[obj->variant][g_Info2NpcDialogPhase], &pos);
        count++;
        break;
    case 15:
        obj->parent = Text_CreateDefault(2, 21, &pos);
        count++;
        break;
    }
    return count;
}

/* Face the player, wait for the helper to finish and restore the saved direction. */
void info2_TalkFaceAndRestoreB(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u16 *flags = &g_PlayerDirFlags;

        g_Player.state = 1;
        g_Player.substate = 2;
        g_Player.substate2 = 0;
        g_Player.actionId = 3;
        *flags |= 8;
        obj->slopeAngle = obj->dirFlags;
        obj->dirFlags = obj->hitFlag - 1;
        obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 8];
        Anim_Step(obj, 0);
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (!info2_SelectEvent9Or10Helper(obj)) {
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
            /* Reload the restored direction when selecting the animation. */
            *(volatile u16 *)&obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
            obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void info2_PatrolVertC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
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
            obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void info2_PatrolHorizC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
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
            obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void info2_PatrolDiagSameC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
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
            obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void info2_PatrolDiagOppC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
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
            obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags + 4];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Probably: character task by unk5. 0 = act by mode unkB8 (0 = play the
   animation for unk2E, 1 to 4 = info2_PatrolVertC to info2_PatrolDiagOppC) and switch to 1 on contact
   (unk68); 1 = info2_TalkFaceAndRestoreB; 2 = animate. Then show or hide it by g_PlayerBrightness
   and unkB6. */
void info2_CharUpdateC(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->anim = info2_npcAnimSetsD[obj->subtype].anims[obj->dirFlags];
                Anim_Step(obj, 0);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            info2_PatrolVertC(obj);
            break;
        case 2:
            info2_PatrolHorizC(obj);
            break;
        case 3:
            info2_PatrolDiagSameC(obj);
            break;
        case 4:
            info2_PatrolDiagOppC(obj);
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
        info2_TalkFaceAndRestoreB(obj);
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

extern SBoxAttr info2_objBoxesG[];

/* Object init from box/type table info2_objBoxesG; animation by unk2E, started
   at frame 0. */
void info2_CharInitTableFDEF4(Obj *obj) {
    obj->boxHalfW = info2_objBoxesG[obj->subtype].box[0];
    obj->boxW = info2_objBoxesG[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesG[obj->subtype].box[2];
    obj->boxH = info2_objBoxesG[obj->subtype].box[3];
    obj->tpage = info2_objBoxesG[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesG[obj->subtype].idx];
    obj->anim = info2_objBoxesG[obj->subtype].anims[obj->dirFlags];
    Anim_Step(obj, 0);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (info2_CharInitTableFDEF4), 1 = animate + update (info2_CharUpdateC),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskG(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDEF4(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_CharUpdateC(obj);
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
void info2_SetDirAnimRememberB(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;
    obj->anim = info2_npcAnimSetsE[obj->subtype].anims[(s16)i];
    Anim_Step(obj, frame);
    obj->lastAnimIndex = i;
}

extern u8 g_EvSlot63;

/* Spawns the helper object; its kind depends on progress flags C16D-C16F. */
s32 info2_SpawnHelperC16D(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (g_EvSlot61 != 0) {
        if (g_EvSlot61 == 0xFF) {
            obj->parent = Text_CreateDefault(2, 0xA, &pos);
        } else if (g_EvSlot62 == 0) {
            obj->parent = Text_CreateDefault(2, 5, &pos);
        } else if (g_EvSlot63 != 0) {
            obj->parent = Text_CreateDefault(2, 9, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 6, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x63;
        }
    } else {
        obj->parent = Text_CreateDefault(2, 5, &pos);
    }
    return 1;
}

extern u8 g_EvWondersOfBlackWater, g_InvCoconuts;

/* Spawn the type 3 helper or advance the progress flags without starting a message. */
s16 info2_SpawnEffectOrAdvance(Obj *obj) {
    SPos pos;
    u8 progress;
    s16 result;
    /* Keep the three helper arguments in their call registers across the flag tests. */
    register SPos *position __asm__("a2");
    register s32 group __asm__("a0");
    register s32 line __asm__("a1");

    pos = *(SPos *)&obj->x;
    position = &pos;
    if (g_EvSlot61 != 255) {
        group = 3;
        line = 0;
        goto spawn;
    }
    progress = g_EvINeedABomb;
    if (progress == 255) {
        group = 3;
        line = 11;
        goto spawn;
    }
    if (progress == 0) {
        if (g_EvBreakTheRustyDoor) {
            /* Store the helper before reading progress again. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(3, 3, position);
            if (g_EvINeedABomb) {
                return g_EvINeedABomb;
            }
            obj->substate2 = 2;
            *(s16 *)&obj->actionId = 0x69;
            return 1;
        }
        if (!g_Info2SceneFlagC) {
            g_Info2SceneFlagC++;
            return 0;
        }
        group = 3;
        line = 2;
        goto spawn;
    }
    if (progress == 1) {
        g_EvINeedABomb = progress + 1;
        return 0;
    }
    if (g_EvWondersOfBlackWater == 255) {
        group = 3;
        if (g_InvCoconuts) {
            g_Info2SpeakerFlagB = 1;
            return 0;
        }
        line = 8;
spawn:
        obj->parent = Text_CreateDefault(group, line, position);
        /* The separate return path keeps GCC from merging this call with line 5. */
        result = 1;
        goto done;
    }
    group = 3;
    line = 5;
    obj->parent = Text_CreateDefault(group, line, position);
    return 1;
done:
    return result;
}
