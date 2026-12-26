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

/* Source file of the info2 overlay whose rodata starts at 0x800E79E4 (jtbl_800E79E4).
 * The text boundary is provisional: the file starts after info2_CharUpdateC, at or
 * before info2_SpawnHelperGroupB. */

extern u8 g_Info2CharProgressA;
s16 info2_SpawnEffectOrAdvance(Obj *obj);

/* Probably: spawn the helper object for variant unkBA (kind 2 or 5, n
   chosen by progress flags and the stage choice g_Info2CharProgressA); as
   info2_SpawnHelperGroupC. Returns the number spawned. */
s16 info2_SpawnHelperGroupB(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->workC) {
    case 0:
        obj->parent = Text_CreateDefault(2, 10, &pos);
        count++;
        break;
    case 1:
        obj->parent = Text_CreateDefault(2, 7, &pos);
        count++;
        break;
    case 2:
        {
            /* Read the flag into a2 before copying the position. */
            register s32 flag asm("a2") = g_EvSlot61;
            SPos pos2;

            /* Keep the address calculation with each call. */
            do {
                pos2 = *(SPos *)&obj->x;
            } while (0);
            if (flag != 0) {
                if (flag == 0xFF) {
                    obj->parent = Text_CreateDefault(2, 0xA, &pos2);
                } else if (g_EvSlot62 != 0) {
                    if (g_EvSlot63 == 0) {
                        obj->parent = Text_CreateDefault(2, 6, &pos2);
                        obj->substate2 = 2;
                        *(s16 *)((u8 *)obj + 0xAC) = 0x63;
                    } else {
                        obj->parent = Text_CreateDefault(2, 9, &pos2);
                    }
                } else {
                    obj->parent = Text_CreateDefault(2, 5, &pos2);
                }
            } else {
                obj->parent = Text_CreateDefault(2, 5, &pos2);
            }
        }
        count = 1;
        break;
    case 3:
        count = info2_SpawnEffectOrAdvance(obj);
        break;
    case 4:
        break;
    case 5:
        obj->parent = Text_CreateDefault(5, 0, &pos);
        count++;
        break;
    case 6:
        obj->parent = Text_CreateDefault(5, g_Info2CharProgressA == 2 ? 0xF : 1, &pos);
        count++;
        break;
    case 7:
        switch (g_Info2CharProgressA) {
        case 0:
            obj->parent = Text_CreateDefault(5, 2, &pos);
            break;
        case 1:
            obj->parent = Text_CreateDefault(5, 11, &pos);
            break;
        case 2:
            obj->parent = Text_CreateDefault(5, 16, &pos);
            break;
        }
        count++;
        break;
    case 8:
        obj->parent = Text_CreateDefault(5, 3, &pos);
        count++;
        break;
    case 9:
        switch (g_Info2CharProgressA) {
        case 0:
            obj->parent = Text_CreateDefault(5, 4, &pos);
            break;
        case 1:
            obj->parent = Text_CreateDefault(5, 12, &pos);
            break;
        case 2:
            obj->parent = Text_CreateDefault(5, 17, &pos);
            break;
        }
        count++;
        break;
    case 10:
        obj->parent = Text_CreateDefault(5, 5, &pos);
        count++;
        break;
    case 11:
        obj->parent = Text_CreateDefault(5, 6, &pos);
        count++;
        break;
    case 12:
        obj->parent = Text_CreateDefault(5, g_Info2CharProgressA == 2 ? 0x12 : 7, &pos);
        count++;
        break;
    case 13:
        switch (g_Info2CharProgressA) {
        case 0:
            obj->parent = Text_CreateDefault(5, 8, &pos);
            break;
        case 1:
            obj->parent = Text_CreateDefault(5, 13, &pos);
            break;
        case 2:
            obj->parent = Text_CreateDefault(5, 19, &pos);
            break;
        }
        count++;
        break;
    case 14:
        obj->parent = Text_CreateDefault(5, 9, &pos);
        count++;
        break;
    case 15:
        obj->parent = Text_CreateDefault(5, g_Info2CharProgressA != 0 ? 0xE : 0xA, &pos);
        count++;
        break;
    }
    return count;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void info2_AnimSubStateC(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        s16 i = obj->dirFlags;
        obj->anim = info2_npcAnimSetsE[obj->subtype].anims[i];
        Anim_Step(obj, 0);
        obj->lastAnimIndex = i;
        obj->substate2++;
    }
    case 1:
        Anim_Tick(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void info2_PatrolVertD(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        {
            s16 anim = obj->dirFlags + 4;

            obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            {
                s16 anim = obj->dirFlags + 4;

                obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void info2_PatrolHorizD(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        {
            s16 anim = obj->dirFlags + 4;

            obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            {
                s16 anim = obj->dirFlags + 4;

                obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void info2_PatrolDiagSameD(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        {
            s16 anim = obj->dirFlags + 4;

            obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            {
                s16 anim = obj->dirFlags + 4;

                obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void info2_PatrolDiagOppD(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        {
            s16 anim = obj->dirFlags + 4;

            obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            {
                s16 anim = obj->dirFlags + 4;

                obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void info2_Nop5(void) {
}

/* Return immediately. */
void info2_Nop6(void) {
}

/* Talk sequence, as info3 info3_TalkSequence without the position copy:
   take player control and start the facing animation, spawn the helper
   (info2_SpawnHelperGroupB), wait for it to close, play the follow-up cue, then
   restore player control and facing. */
void info2_TalkFaceAndRestoreC(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u16 *playerFlags = &g_PlayerDirFlags;
        s16 anim;

        g_PlayerState = 1;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_PlayerActionId = 3;
        *playerFlags |= 8;
        obj->slopeAngle = obj->dirFlags;
        anim = obj->hitFlag + 7;
        obj->dirFlags = obj->hitFlag - 1;
        obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->lastAnimIndex = anim;
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (info2_SpawnHelperGroupB(obj) == 0) {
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
            if (g_EventFlags[*(s16 *)((u8 *)obj + 0xAC)] == 0) {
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
            /* The pointer read stays after the player flag stores. */
            obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    }
}

/* Moving platform task: mode 0 = animate (unkB8 0) or move along the path
   unkB8 selects, until the map cell contact sets mode 1 (info2_TalkFaceAndRestoreC);
   mode 2 = animate. Bright (0x80) only for the selected character. */
void info2_CharUpdateD(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0: {
                s16 anim = obj->dirFlags;

                obj->anim = info2_npcAnimSetsE[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
                obj->substate2++;
            }
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            info2_PatrolVertD(obj);
            break;
        case 2:
            info2_PatrolHorizD(obj);
            break;
        case 3:
            info2_PatrolDiagSameD(obj);
            break;
        case 4:
            info2_PatrolDiagOppD(obj);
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
        info2_TalkFaceAndRestoreC(obj);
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

extern SBoxAttr info2_objBoxesH[];

/* Object init from box/type table info2_objBoxesH: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void info2_CharInitTableFDF64(Obj *obj) {
    obj->boxHalfW = info2_objBoxesH[obj->subtype].box[0];
    obj->boxW = info2_objBoxesH[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesH[obj->subtype].box[2];
    obj->boxH = info2_objBoxesH[obj->subtype].box[3];
    obj->tpage = info2_objBoxesH[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesH[obj->subtype].idx];
    obj->anim = info2_objBoxesH[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (info2_CharInitTableFDF64), 1 = animate + update (info2_CharUpdateD),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskH(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDF64(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_CharUpdateD(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SBoxAttr info2_objBoxesI[];

/* Object init from box/type table info2_objBoxesI: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void info2_CharInitTableFDFA0(Obj *obj) {
    obj->boxHalfW = info2_objBoxesI[obj->subtype].box[0];
    obj->boxW = info2_objBoxesI[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesI[obj->subtype].box[2];
    obj->boxH = info2_objBoxesI[obj->subtype].box[3];
    obj->tpage = info2_objBoxesI[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesI[obj->subtype].idx];
    obj->anim = info2_objBoxesI[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

void info2_CharInitTableFDFA0(Obj *obj);

/* Object task: 0 = init, 1 = animate (the pad button 0x1000 cycles
   through 8 animation variants), 2 = advance, 3 = free. */
void info2_CharTaskPadCycle(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDFA0(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
#ifdef VERSION_JP
        if (sp_PadPressed & 0x10) {
#else
        if (sp_PadPressed & 0x1000) {
#endif
            obj->animSelect = (obj->animSelect + 1) & 7;
            obj->anim = info2_objBoxesI[obj->subtype].anims[obj->animSelect];
            Anim_ReloadCountdown(obj);
        }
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

/* Changes animation to unk2E + anim unless it is already playing. */
void info2_SetDirAnimIfChangedB(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;

    if ((s16)i != obj->lastAnimIndex) {
        obj->anim = info2_animSets[obj->subtype].anims[(s16)i];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = i;
    }
}

/* Animation sub-state like info2_AnimSubState, using animation sets info2_animSets. */
void info2_AnimSubStateD(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        anim = obj->dirFlags;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_animSets[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
    case 1:
        Anim_Tick(obj);
        break;
    }
}

/* Move vertically and reverse at the Y limits. */
void info2_PatrolVertE(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_animSets[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            if (anim != obj->lastAnimIndex) {
                obj->anim = info2_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse at the X limits. */
void info2_PatrolHorizE(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_animSets[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            if (anim != obj->lastAnimIndex) {
                obj->anim = info2_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the Y limits. */
void info2_PatrolDiagYE(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_animSets[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            if (anim != obj->lastAnimIndex) {
                obj->anim = info2_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the X limits. */
void info2_PatrolDiagXE(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_animSets[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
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
            if (anim != obj->lastAnimIndex) {
                obj->anim = info2_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void info2_Nop7(void) {
}

/* Return immediately. */
void info2_Nop8(void) {
}
