#include "common.h"
#include "info.h"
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
void info2_PushOutOfCell(Obj *obj, s16 x, s16 y, s16 flags);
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
extern s16 *g_PlayerAnim;
extern s16 info2_areaBounds[][4];
extern Obj **sp_ObjList2;

/* Third source file of the info2 overlay: its rodata starts a new object at
 * 0x800E782C (jtbl_800E782C). The text boundary is provisional: the file
 * starts after info2_MapCopyLayer, at or before info2_MapResolveSlope. Later jump tables
 * suggest more objects further on. */

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 info2_MapResolveSlope(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->active & 4;
    if (flag) {
        return flag;
    }
    row = (py - 0x28) >> 3;
#ifdef VERSION_EU
    width = (u16 *)((u8 *)&g_MapView + 0xC);
#else
    width = &g_MapView.w;
#endif
    {
        s16 index = (((s16)x + 0x80) >> 3) + row * *width;
        initial = info2_mapCellFlags[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register s32 sample __asm__("v0");

        info2_PushOutOfCell(obj, x, y, angle);
        py = sp_ProjZ;
        sample = sp_ProjXY;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample = info2_mapCellFlags[(s16)(((sample + 0x80) >> 3) + ((py - 0x28) >> 3) * *width)] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}


/* Sets unk68 if the map cell at (x, y) has flag 0x80 (8-pixel cells,
   g_MapView.w cells per row). */
void info2_MapCellFlag(Obj *obj, s16 x, s16 y) {
    if (!(obj->active & 4)) {
#ifdef VERSION_EU
        s32 row = ((y - 0x30) >> 3) * *(u16 *)((u8 *)&g_MapView + 0xC);
#else
        s32 row = ((y - 0x30) >> 3) * g_MapView.w;
#endif
        obj->onFlaggedCell = 0;
        if (info2_mapCellFlags[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->onFlaggedCell = 1;
        }
    }
}

extern s16 info2_npcRewardTable[][4], info2_npcVariantMap[];
extern void *info2_npcWalkAnims[];

/* Start the animation and process the object’s progress trigger. */
void info2_NpcProgressTrigger(Obj *obj) {
    s32 ready;

    switch (obj->substate2) {
    case 0:
        obj->anim = info2_npcWalkAnims[info2_npcRewardTable[obj->subtype][0]];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->onFlaggedCell) {
            switch (info2_npcVariantMap[obj->variant]) {
            case 0:
                ready = g_Inv100YearOldKey != 0;
                break;
            case 1:
                ready = g_Inv1000YearOldKey != 0;
                break;
            case 2:
                ready = g_Inv10000YearOldKey != 0;
                break;
            case 3:
                ready = g_InvMillionYearOldKey != 0;
                break;
            default:
                Text_AllocObject(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                g_InfoType25Disabled[obj->variant] = 2;
                Inventory_Add(info2_npcRewardTable[obj->subtype][1], 1, 1);
                obj->substate = 2;
                obj->substate2 = 0;
            }
        }
        obj->onFlaggedCell = 0;
        break;
    }
}

extern SAnimSet32 info2_npcAnimSets32[];

/* Object update: animate, run sub-state 0 (info2_NpcProgressTrigger) or 2 (switch to
   the type's animation once), then show it (unk6B = 0x80) only when it
   matches the player's current selector g_PlayerBrightness. */
void info2_NpcCheckSelector(Obj *obj) {
    s32 c;

    Obj_DispatchIfVisible(obj);
    c = obj->variant * 2;
    switch (obj->substate) {
    case 0:
        info2_NpcProgressTrigger(obj);
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = info2_npcAnimSets32[*(s16 *)((u8 *)info2_npcVariantMap + c)].anims;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    }
    if (g_PlayerBrightness != 0) {
        if (g_PlayerBrightness == (u8)obj->workA) {
            goto show;
        }
    } else if (obj->workA == 0) {
        goto show;
    }
    obj->brightness = 0;
    return;
show:
    obj->brightness = 0x80;
}

/* Initialize the interaction from saved progress and update its animation. */
void info2_NpcInitFromProgress(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u32 model;
        s32 variant;

        obj->tpage = 15;
        model = sp_StageModels[0];
        variant = obj->variant;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 13;
        obj->renderFlags = 0;
        obj->boxH = 29;
        obj->depth = 0;
        obj->model = model;
        obj->anim = info2_npcWalkAnims[info2_npcVariantMap[variant] * 8];
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        obj->substate = g_InfoType25Disabled[obj->variant];
        obj->substate2 = 0;
        break;
    }
    case 1:
        info2_NpcCheckSelector(obj);
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = info2_npcWalkAnims[info2_npcVariantMap[obj->variant] * 8];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 info2_npcTextGroups[][4], info2_npcTextIds[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void info2_NpcDialogueUpdate(Obj *obj) {
    s16 unused[4];  /* Retain the eight bytes of local stack space. */
    s32 state = obj->substate2;

    obj->inView = g_PlayerBrightness == 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->onFlaggedCell) {
            s32 mode = g_PlayerHitFlag;

            if (mode == 2 && (g_PlayerDirFlags & 7) == mode) {
                /* Store the dialogue pointer before locking control. */
                *(Obj *volatile *)&obj->parent = Text_CreateAtPos(info2_npcTextGroups[obj->subtype][0],
                                                             info2_npcTextIds[obj->subtype][0], 160, 140);
                g_PlayerControlMode = 2;
                g_EventLocked = 1;
                g_InputLocked = 1;
                g_Player.state = 4;
                sp_FadeLevel = 0;
                g_Player.padBF[1] = 0;
                g_PlayerSubstate = 6;
                g_PlayerSubstate2 = 0;
                obj->substate2++;
                started = 1;
            }
            if (started == 0) {
                obj->substate2 = 2;
            }
        }
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        break;
    }
    case 1: {
        Obj *text = obj->parent;
        u8 textState = text->state;

        if (textState >= 2) {
            text->state = textState + 1;
            obj->substate2++;
        }
        break;
    }
    case 2:
        g_EventLocked = 0;
        g_InputLocked = 0;
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        g_Player.state = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        sp_FadeLevel = 0;
        g_Player.padBF[1] = 0;
        obj->substate2 = 0;
        break;
    }
    if (g_PlayerBrightness) {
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
}

extern s16 info2_npcAnimIds[][4];
extern void *g_InfoNpcAnimTable[];

/* Object task: 0 = init (collision box 4/8/8/32, animation from the global
   table via info2_npcAnimIds), 1 = animate + update (info2_NpcDialogueUpdate), 2 = advance,
   3 = free. */
void info2_ObjTask(Obj *obj) {
    u8 state = obj->state;
    u32 t;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = 0x15;
        t = sp_CommonEffectModel;
        obj->boxHalfW = 4;
        obj->boxW = 8;
        obj->boxHalfH = 8;
        obj->boxH = 0x20;
        obj->renderFlags = 0;
        obj->depth = -0xB;
        obj->model = t;
        obj->anim = g_InfoNpcAnimTable[info2_npcAnimIds[obj->subtype][0]];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_NpcDialogueUpdate(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Sets the animation from the object's own set (by unk3), entry `anim`. */
void info2_SetOwnAnim(Obj *obj, u16 anim, s16 frame) {
    obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

/* Changes animation to unk2E + anim unless it is already playing. */
void info2_SetDirAnimIfChangedA(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;

    if ((s16)i != obj->lastAnimIndex) {
        obj->anim = info2_npcAnimSetsB[obj->subtype].anims[(s16)i];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = i;
    }
}

/* Animation sub-state: on entry switch to animation unk2E of set unk3 if it
   changed, then keep animating. */
void info2_AnimSubState(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        anim = obj->dirFlags;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
void info2_PatrolVertA(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
                obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse at the X limits. */
void info2_PatrolHorizA(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
                obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the Y limits. */
void info2_PatrolDiagYA(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
                obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the X limits. */
void info2_PatrolDiagXA(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
                obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void info2_Nop1(void) {
}

/* Return immediately. */
void info2_Nop2(void) {
}

extern u8 g_MonsterHuntTalkedA, g_MonsterHuntTalkedB, g_Info2NpcTalkedB, g_Info2NpcTalkCount, g_Info2NpcTalkedC;
extern u8 g_Info2SceneFlagB, g_Info2MacroDialogPhase;

/* Separate expansions keep the two switch targets and defer taking the address of pos. */
#define CYCLE_LINE(obj, pos) { \
    if (g_EvDrinkForGrownups == 255) { \
        obj->parent = Text_CreateDefault(1, 4, &pos); \
    } else { \
        switch (g_Info2MacroDialogPhase) { \
        case 0: \
            obj->parent = Text_CreateDefault(1, 1, &pos); \
            g_Info2MacroDialogPhase = 1; \
            break; \
        case 1: \
            obj->parent = Text_CreateDefault(1, 2, &pos); \
            g_Info2MacroDialogPhase = 2; \
            break; \
        case 2: \
            obj->parent = Text_CreateDefault(1, 3, &pos); \
            g_Info2MacroDialogPhase = 0; \
            *(s16 *)&obj->actionId = 0x2C; \
            obj->substate2 = 2; \
            break; \
        } \
    } \
}

/* Select the interaction by variant and progress. Return whether the caller should continue. */
s16 info2_SelectVariantInteraction(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)&obj->actionId = 0;
    switch (obj->workC) {
    case 0:
        /* Store the direction before reading the progress flag. */
        *(volatile u16 *)&obj->dirFlags = obj->hitFlag - 1;
        if (g_EvMonsterHunt != 255) {
            if (!g_MonsterHuntTalkedA) {
                obj->parent = Text_CreateDefault(2, 1, &pos);
                g_MonsterHuntTalkedA = 1;
            } else {
                obj->parent = Text_CreateDefault(2, 3, &pos);
            }
        } else if (g_EvDeathFruitJuice != 255) {
            g_DeathFruitTalked = 1;
        } else if (g_Info2QuestStageA == 2) {
            g_Info2QuestTriggerA = 1;
        }
        count++;
        break;
    case 1:
        if (g_EvMonsterHunt != 255) {
            if (!g_MonsterHuntTalkedB) {
                obj->parent = Text_CreateDefault(2, 2, &pos);
                g_MonsterHuntTalkedB = 1;
            } else {
                obj->parent = Text_CreateDefault(2, 3, &pos);
            }
        } else if (g_EvDeathFruitJuice != 255) {
            g_DeathFruitTalked = 1;
        } else {
            g_Info2QuestTriggerA = 1;
        }
        count++;
        break;
    case 2:
        g_Info2NpcTalkedA = 1;
        count++;
        break;
    case 3:
        g_Info2NpcTalkedD = 1;
        break;
    case 4:
        g_Info2NpcTalkedC = 1;
        break;
    case 5:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 84, &pos);
        } else if (g_EvDrinkForGrownups == 255) {
            obj->parent = Text_CreateDefault(2, 74, &pos);
        } else if (g_BaccusRoadNpcState >= 2) {
            obj->parent = Text_CreateDefault(2, 63, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 56, &pos);
        }
        count++;
        break;
    case 6:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 85, &pos);
        } else if (g_EvBreakTheMagicEgg == 255) {
            obj->parent = Text_CreateDefault(2, 80, &pos);
        } else if (g_EvDrinkForGrownups == 255) {
            obj->parent = Text_CreateDefault(2, 75, &pos);
        } else if (g_BaccusRoadNpcState >= 2) {
            obj->parent = Text_CreateDefault(2, 64, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 57, &pos);
        }
        count++;
        break;
    case 7:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 86, &pos);
        } else if (g_EvDrinkForGrownups == 255) {
            obj->parent = Text_CreateDefault(2, 76, &pos);
        } else if (g_BaccusRoadNpcState >= 2) {
            obj->parent = Text_CreateDefault(2, 65, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 58, &pos);
        }
        count++;
        break;
    case 8:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 87, &pos);
        } else if (g_EvBreakTheMagicEgg == 255) {
            obj->parent = Text_CreateDefault(2, 81, &pos);
        } else if (g_EvDrinkForGrownups == 255) {
            obj->parent = Text_CreateDefault(2, 77, &pos);
        } else if (g_BaccusRoadNpcState >= 2) {
            obj->parent = Text_CreateDefault(2, 66, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 59, &pos);
        }
        count++;
        break;
    case 9:
        CYCLE_LINE(obj, pos);
        count++;
        break;
    case 10:
        CYCLE_LINE(obj, pos);
        count++;
        break;
    case 11:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 0x5C, &pos);
            count++;
        } else if (g_EvWheresBabyMouse == 255 && g_EvDrinkForGrownups == 255) {
            g_Info2SceneFlagB = 1;
            if (!g_Info2SceneFlagA) {
                g_Info2SceneFlagA++;
            }
        } else {
            g_Info2NpcTalkedB = 1;
        }
        break;
    case 12:
        obj->parent = Text_CreateDefault(2, 0x3E, &pos);
        count++;
        break;
    case 13:
        obj->parent = Text_CreateDefault(2, 0x24, &pos);
        count++;
        break;
    case 14:
        obj->parent = Text_CreateDefault(2, 0x25, &pos);
        count++;
        g_EvWheresBabyMouse = 2;
        obj->substate2 = 2;
        break;
    case 15:
        obj->parent = Text_CreateDefault(2, 0x26, &pos);
        count++;
        break;
    case 16:
        /* Volatile link stores keep the helper assignment before the counter load. */
        if (g_EvCantStopCrying == 255) {
            obj->parent = Text_CreateDefault(2, 0x20, &pos);
            count++;
        } else {
            switch (g_Info2NpcTalkCount) {
            case 0:
                *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 0x1C, &pos);
                g_Info2NpcTalkCount++;
                count++;
                break;
            case 1:
                *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 0x1D, &pos);
                g_Info2NpcTalkCount++;
                count++;
                *(s16 *)&obj->actionId = 0x2B;
                obj->substate2 = 2;
                break;
            case 2:
                obj->parent = Text_CreateDefault(2, 0x1E, &pos);
                count++;
                break;
            }
        }
        break;
    case 17:
        if (g_EvBreakTheMagicEgg == 255) {
            obj->parent = Text_CreateDefault(2, 0x53, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x44, &pos);
        }
        count++;
        break;
    case 18:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 0x5A, &pos);
            count++;
        } else {
            obj->parent = Text_CreateDefault(2, 0x45, &pos);
            count++;
            *(s16 *)&obj->actionId = 11;
            obj->substate2 = 2;
        }
        break;
    case 20:
        obj->substate2 = 6;
        count++;
        break;
    case 21:
        obj->substate2 = 8;
        count++;
        break;
    case 22:
        if (g_EvilPigsDefeated & 0x10) {
            obj->parent = Text_CreateDefault(2, 0x5B, &pos);
        } else if (g_EvDrinkForGrownups == 255) {
            obj->parent = Text_CreateDefault(2, 0x4F, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x46, &pos);
        }
        count++;
        break;
    }
    return count;
}

#undef CYCLE_LINE

extern u8 g_EvRedFortuneTeller, g_Info2SevenFriendsFlag;

/* Face the player, handle follow-up messages and restore the saved direction. */
void info2_TalkFaceAndRestoreA(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0: {
        u16 *flags = &g_PlayerDirFlags;
        s16 anim;
        /* Keep state 2 in s3 across the animation call so the lock pointer uses s4. */
        register s32 state __asm__("s3") = 2;
        u8 *lock;

        g_PlayerState = 1;
        g_PlayerSubstate = state;
        g_PlayerSubstate2 = 0;
        g_PlayerActionId = 3;
        lock = &g_InputLocked;
        *lock = 1;
        *flags |= 8;
        obj->slopeAngle = obj->dirFlags;
        obj->dirFlags = obj->hitFlag - 1;
        anim = obj->dirFlags + 8;
        if (anim != obj->lastAnimIndex) {
            obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->onFlaggedCell = state;
        obj->substate2++;
        if (!info2_SelectVariantInteraction(obj)) {
            g_EventLocked = 0;
            *lock = 0;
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
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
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
            if (obj->workC == 14) {
                obj->substate2 = 4;
            }
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
            g_EventLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
        finish:
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = obj->slopeAngle;
        }
        break;
    case 4:
        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->parent = Text_CreateDefault(2, 0x61, &pos);
        Effect_SpawnOverlaySprite(0);
        obj->substate2++;
        break;
    case 6:
        pos = *(SPos *)&obj->x;
        if (g_EvRedFortuneTeller < 2) {
            obj->parent = Text_CreateDefault(2, 0x22, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x23, &pos);
        }
        obj->substate2++;
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            u8 *progress = &g_EvRedFortuneTeller;

            obj->parent->state = 3;
            obj->timer = 2;
            obj->substate2 = 3;
            switch (*progress) {
            case 0:
                Audio_StartUncachedEntry(0x2C, 1, 1);
                obj->timer = 200;
                break;
            case 1:
                *progress = 2;
                break;
            case 2:
                Audio_InvalidateAndRestart(0x2C, 1);
                obj->timer = 200;
                break;
            }
        }
        break;
    case 8: {
        u8 *progress;

        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->parent = Text_CreateDefault(2, 0x63, &pos);
        progress = &g_Info2SevenFriendsFlag;
        if (!*progress) {
            *progress = 1;
            g_Info2DialogClearCount++;
        }
        Text_AllocObject(g_Info2DialogClearCount + 0x32, 2);
        obj->substate2++;
        break;
    }
    case 5:
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 2;
            obj->substate2 = 3;
        }
        break;
    }
}

/* Probably: character task by unk5, as info2_CharUpdateD: in mode 0 the
   animation for unk2E is only restarted when it differs from unkD2. */
void info2_CharUpdateA(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0: {
                s16 anim = obj->dirFlags;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = info2_npcAnimSetsB[obj->subtype].anims[anim];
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
            info2_PatrolVertA(obj);
            break;
        case 2:
            info2_PatrolHorizA(obj);
            break;
        case 3:
            info2_PatrolDiagYA(obj);
            break;
        case 4:
            info2_PatrolDiagXA(obj);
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
        info2_TalkFaceAndRestoreA(obj);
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

extern SBoxAttr info2_objBoxesA[];

/* Object init from box/type table info2_objBoxesA; hidden while unkB6 is set. */
void info2_CharInitTableFDD7C(Obj *obj) {
    obj->boxHalfW = info2_objBoxesA[obj->subtype].box[0];
    obj->boxW = info2_objBoxesA[obj->subtype].box[1];
    obj->boxHalfH = info2_objBoxesA[obj->subtype].box[2];
    obj->boxH = info2_objBoxesA[obj->subtype].box[3];
    obj->tpage = info2_objBoxesA[obj->subtype].tpage;
    obj->model = sp_TexSlots[info2_objBoxesA[obj->subtype].idx];
    obj->anim = info2_objBoxesA[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->renderFlags = 0;
    if (obj->workA != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (info2_CharInitTableFDD7C), 1 = animate + update (info2_CharUpdateA),
   2 = advance, 3 = free (Actor_FreeEnemy). */
void info2_CharTaskA(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info2_CharInitTableFDD7C(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info2_CharUpdateA(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern STypeAttr info2_objTypesB[];

/* Object init from type table info2_objTypesB: animation by unkB4; hidden (unk6B = 0)
   when unkB6 is set. */
void info2_CharInitTableFDDC4(Obj *obj) {
    obj->tpage = info2_objTypesB[obj->subtype].tpage;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesB[obj->subtype].idx];
    obj->renderFlags = 1;
    obj->anim = info2_objTypesB[obj->subtype].anims[obj->animSelect];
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
void info2_CharSetSelectHighlightA(Obj *obj) {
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
void info2_CharTaskSelectA(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->tpage = info2_objTypesB[obj->subtype].tpage;
        *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_objTypesB[obj->subtype].idx];
        obj->renderFlags = 1;
        obj->anim = info2_objTypesB[obj->subtype].anims[obj->animSelect];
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

extern STypeAttr info2_objTypesC[];

/* Initialize the character from info2_objTypesC. */
void info2_CharInitTableFDDD0(Obj *obj) {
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
}
