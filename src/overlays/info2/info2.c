#include "common.h"
#include "gte_macros.h"
#ifdef VERSION_EU
/* EU0 SMapView adds a third texture page/CLUT pair before w/h/clutData. */
#define g_MapView D_800A39D0_us_decl
#include "info.h"
#undef g_MapView
typedef struct {
    u16 tpage0;
    u16 clut0;
    u16 tpage1;
    u16 clut1;
    u16 tpage2;
    u16 clut2;
    u16 w;
    u16 h;
    u16 w4;
    u16 h4;
    u8 *clutData;
    u8 *img;
} Info2MapViewEU;
extern Info2MapViewEU g_MapView;
#else
#include "info.h"
#endif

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
/* 12-byte per-type attribute entry: unk1E value, scratchpad table index,
   animation table. */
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

extern void (*g_InfoObjHandlers[])(Obj *obj);

/* Dispatch the next update and test the three player trigger windows. */
void info2_AreaTrigger0(Obj *obj) {
    u8 state = obj->substate;
    s16 x, y;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        y = g_PlayerY;
        if (y >= 0x273) {
            if ((u32)((u16)g_PlayerX - 0x106) < 0x4B) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
        } else {
            x = g_PlayerX;
            if (x < -0x73) {
                if ((u16)(y - 0x1B9) < 0x1D) {
                    Event_TryStart((u8 *)obj, 1, 1);
                }
            } else if ((u16)(x - 0x117) < 0x39) {
                if ((u16)(y - 0x1A7) < 9) {
                    Event_TryStart((u8 *)obj, 1, 2);
                }
            }
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}


/* Object sub-state machine: 0 = wait for the game-state flag, 1 = track the
   player's height (Event_TryStart) and run the per-type handler, 2 = done. */
void info2_AreaTrigger1(Obj *obj) {
    u8 state = obj->substate;
    s16 y;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        y = g_PlayerY;
        if (y >= 0x1E9) {
            Event_TryStart((u8 *)obj, 1, 0);
        } else if (y < 0x50) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Like info2_AreaTrigger4 with different player x/y trigger windows. */
void info2_AreaTrigger2(Obj *obj) {
    u8 state = obj->substate;
    s16 x;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        x = g_PlayerX;
        if (x >= 0x22C) {
            if (g_PlayerY >= 0x169 && g_PlayerY < 0x1CD) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
        } else if (g_PlayerY < 0x4F) {
            if (x >= 0xC7 && x < 0x108) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Run the event when the player enters one of the three trigger windows. */
void info2_AreaTrigger3(Obj *obj) {
    u8 state = obj->substate;
    s16 x;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        x = g_PlayerX;
        if (x < -116) {
            if ((u32)((u16)g_PlayerY - 520) < 10) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
        } else if (x >= 148) {
            if (g_PlayerY < 74) {
                Event_TryStart((u8 *)obj, 1, 2);
            }
        } else if ((u16)(x - 107) < 8) {
            if ((u32)((u16)g_PlayerY - 319) < 2) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}


/* Like info2_AreaTrigger1, but the player-height triggers also need the player
   x inside a window. */
void info2_AreaTrigger4(Obj *obj) {
    u8 state = obj->substate;
    s16 y;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        y = g_PlayerY;
        if (y >= 0x23B) {
            if (g_PlayerX >= 0xA7 && g_PlayerX < 0x118) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
        } else if (y < 0x50) {
            if (g_PlayerX >= 0xB0 && g_PlayerX < 0x110) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Select dialogue by area and player position, then run the NPC update. */
void info2_AreaNpcSelect(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1: {
        s16 x;

        switch (g_GameState.area) {
        case 0:
            x = g_PlayerX;
            if (x < -0x70) {
                if ((u32)((u16)g_PlayerY - 0x138) < 0x21) {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
            } else if (x >= 0x119) {
                if ((u32)((u16)g_PlayerY - 0x100) < 0x77) {
                    Event_TryStart((u8 *)obj, 1, 1);
                }
            }
            break;
        case 2:
            if (g_PlayerY >= 0x1C8 && (u32)((u16)g_PlayerX - 0x2A) < 0x10) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    }
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Sets an object's animation from animation set `set`, entry `anim`, then
   starts it at frame `frame`. */
void info2_SetObjAnimFromSet(Obj *obj, s16 set, s16 anim, s16 frame) {
    obj->anim = info2_npcAnimSetsA[set].anims[anim];
    Anim_Step(obj, frame);
}

/* Probably an object init step: copies per-type attributes (unk1E, a
   scratchpad table entry, animation 0x20 of its set) and advances state. */
void info2_InitObjFromTypeTable(Obj *obj) {
    obj->tpage = info2_npcTpages[obj->subtype].unk0;
    *(u32 *)((u8 *)obj + 0x3C) = sp_TexSlots[info2_npcTexSlots[obj->subtype].unk0];
    obj->anim = info2_npcAnimSetsA[obj->subtype].anims[0x20];
    Anim_ReloadCountdown(obj);
    obj->state++;
}

/* Child-object update: animate and follow the parent (unk90) position,
   keeping its own y while g_PlayerControlMode == 3; inherit byte 1 from the parent
   or the player. */
void info2_ChildSyncState(Obj *obj) {
    Obj *p;

    Obj_DispatchIfVisible(obj);
    p = obj->parent;
    obj->x = p->x;
    if (g_GameState.lockMode != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->dispatchList == 0) {
        obj->inView = g_Player.inView;
    } else {
        obj->inView = p->inView;
    }
    obj->depth = 0x10;
}


/* Initialize the subtype-zero child and follow its parent while active. */
void info2_ChildFollowParent(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (obj->subtype == 0) {
            obj->tpage = info2_npcTpages[0].unk0;
            obj->model = sp_TexSlots[info2_npcTexSlots[obj->subtype].unk0];
            obj->anim = info2_npcAnimSetsA[obj->subtype].anims[0x20];
            Anim_ReloadCountdown(obj);
            obj->state++;
        }
        break;
    case 1:
        if (obj->subtype == 0) {
            Obj *parent;

            Obj_DispatchIfVisible(obj);
            parent = obj->parent;
            obj->x.w = parent->x.w;
            if (g_GameState.lockMode != 3) {
                obj->y.w = parent->y.w;
            }
            obj->z.w = parent->z.w;
            if (parent->dispatchList == 0) {
                obj->inView = g_PlayerInView;
            } else {
                obj->inView = parent->inView;
            }
            obj->depth = 16;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn a type-0x3A child at the parent position and one layer above it. */
void info2_SpawnChild3A(Obj *obj) {
    Obj *child = Actor_AllocEffect();
    u8 layer;

    if (child != NULL) {
        child->active = 1;
        child->type = OBJ_EFFECT_INFO2_CHILD_FOLLOW;
        child->x = obj->x;
        child->y = obj->y;
        child->z = obj->z;
        child->subtype = 0;
        child->tpage = info2_npcTpages[0].unk0;
        child->renderFlags = 0x80;
        child->drawMode = 0;
        layer = obj->depth;
        child->depthLayer = 1;
        child->depth = layer + 1;
        child->parent = obj;
        child->state = 0;
        child->substate = 0;
        child->substate2 = 0;
    }
}

extern void *g_MapAnimIdleDown;
extern void *g_MapAnimIdleDownSide, *g_MapAnimIdleSide, *g_MapAnimIdleUpSide, *g_MapAnimIdleUp, *g_MapAnimWalkDown,
    *g_MapAnimWalkDownSide, *g_MapAnimWalkSide, *g_MapAnimWalkUpSide, *g_MapAnimWalkUp, *g_MapAnimRunDown,
    *g_MapAnimRunDownSide, *g_MapAnimRunSide, *g_MapAnimRunUpSide, *g_MapAnimRunUp;

/* Set the animation for mode (0 to 2, others like 0) and the facing
   direction dir & 7, then start it. */
void info2_SetModeDirAnim(Obj *obj, s16 mode, u16 dir) {
    switch (mode) {
    case 0:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 1:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 3:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 5:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 7:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
        break;
    case 1:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 1:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimWalkDown;
            break;
        case 3:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 5:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimWalkUp;
            break;
        case 7:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        }
        break;
    case 2:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimRunSide;
            break;
        case 1:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimRunDown;
            break;
        case 3:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimRunSide;
            break;
        case 5:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimRunUp;
            break;
        case 7:
            obj->anim = g_MapAnimRunUpSide;
            break;
        }
        break;
    default:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 1:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 3:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 5:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 7:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
        break;
    }
    Anim_ReloadCountdown(obj);
}

extern u8 g_InfoNpcIdleAnim[];
extern s32 sp_AreaSpriteModels[];
extern u8 g_HudHealth;

/* Probably: player setup, as info info_PlayerInitFromMode. The facing set for stages
   5, 8 and 0x13 by g_AreaEntry is overwritten by facing 6; the player then
   enters state 1, substate 0x63 (state 4, substate 5 when g_PlayerControlMode is
   3). */
void info2_PlayerInitFromMode(Obj *obj) {
    u8 *state;
    u8 *p;
    u8 unused[8]; /* Preserve the original stack frame. */

#ifdef VERSION_JP
    g_PlayerWork = (u8 *)obj + 0xE8;
#else
    g_PlayerWork = (u8 *)obj + 0xF8;
#endif
    if (obj->substate == 0) {
        obj->anim = g_InfoNpcIdleAnim;
        Anim_ReloadCountdown(obj);
        state = g_PlayerWork;
#ifndef VERSION_EU
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
#endif
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 0;
        ((ObjViewC2 *)&g_Player)->pantsType = g_EquippedPants;
        g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        ((ObjViewC2 *)&g_Player)->clut2 = g_PantsClutTable[g_EquippedPants][0];
        p = g_PlayerWork;
        *(u16 *)(p + 0x28) = 0xFFFF;
        *(u16 *)(p + 0x2A) = 0xFFFF;
        *(u16 *)(p + 0x2E) = 0xFFFF;
        p[0] = 0;
        obj->inView = 1;
        obj->drawMode = 1;
        obj->actionFlag = 0;
        *(s16 *)((u8 *)obj + 0xB0) = 0;
        *(s16 *)((u8 *)obj + 0x80) = 0;
        *(s16 *)((u8 *)obj + 0x82) = 0;
        *(s16 *)((u8 *)obj + 0xB2) = 0;
        obj->brightness = 1;
        obj->wallFlags = 0;
        if (g_MouseFormActive) {
            obj->subtype = 1;
        }
#ifndef VERSION_JP
        if (g_PsychicFishActive) {
            obj->subtype = 2;
        }
#endif
        if (((GameStateView4A *)&g_GameState)->areaEntry != 0) {
            obj->dirFlags = 4;
        }
        obj->displayHealth = g_HudHealth;
        obj->health = g_GameState.hudHealth;
        obj->depth = -8;
        obj->model = sp_AreaSpriteModels[0];
        obj->anim = g_MapAnimIdleDown;
        Anim_ReloadCountdown(obj);
        info2_SpawnChild3A(obj);
        g_PlayerBrightness = 0;
        switch (g_Stage) {
        case 5:
            switch (((GameStateView4A *)&g_GameState)->areaEntry) {
            case 0:
                obj->dirFlags = 6;
            case 1:
                obj->dirFlags = 6;
            case 2:
                obj->dirFlags = 6;
                break;
            }
            break;
        case 8:
            switch (((GameStateView4A *)&g_GameState)->areaEntry) {
            case 0:
                obj->dirFlags = 2;
            case 1:
                obj->dirFlags = 6;
                break;
            }
            break;
        case 0x13:
            switch (((GameStateView4A *)&g_GameState)->areaEntry) {
            case 0:
                obj->dirFlags = 6;
            case 1:
                obj->dirFlags = 6;
                break;
            }
            break;
        }
        obj->state = 1;
        obj->substate = 0x63;
        obj->substate2 = 0;
        *(u16 *)((u8 *)obj + 0x2E) = 6; /* keeps the g_PlayerControlMode load after it */
        if (g_PlayerControlMode == 3) {
            obj->state = 4;
            obj->substate = 5;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
    }
}

#ifndef VERSION_JP
s32 rand(void);
extern void *g_MapAnimFidget[];
extern void *g_MapAnimTalk[];
extern void *g_MapAnimCheer[];

/* Idle animation by g_PlayerInteractHit: pick a facing column from unk2E, then start
   animation 0x5A (randomly), 0x5B or 0x5C when it is not already playing,
   and advance the animation. */
void info2_PlayerIdleAnimStep(Obj *obj) {
    s16 column;

    /* One assignment per case: the extra references give column the
       first callee-saved register. */
    switch (obj->dirFlags & 7) {
    case 0:
        column = 1;
        break;
    case 1:
        column = 1;
        break;
    case 2:
        column = 0;
        break;
    case 3:
        column = 1;
        break;
    case 4:
        column = 1;
        break;
    case 5:
        column = 1;
        break;
    case 6:
        column = 2;
        break;
    case 7:
        column = 1;
        break;
    }
    switch (g_PlayerInteractHit) {
    case 1:
    case 5:
        if ((rand() & 0x3F) == 0) {
            *(u16 *)(g_PlayerWork + 0x2C) = 0x5A;
            if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5A) {
                obj->anim = g_MapAnimFidget[column];
                Anim_ReloadCountdown(obj);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
        }
        if (Anim_Tick(obj)) {
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFF;
        }
        break;
    case 2:
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5B;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5B) {
            obj->anim = g_MapAnimTalk[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(obj);
        break;
    case 3:
        /* Unlike case 2 this sets the animation without starting it and
           copies the old id back over the new one. */
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5B;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5B) {
            obj->anim = g_MapAnimTalk[column];
            *(u16 *)(g_PlayerWork + 0x2C) = *(u16 *)(g_PlayerWork + 0x2E);
        }
        Anim_Tick(obj);
        break;
    case 4:
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5C;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5C) {
            obj->anim = g_MapAnimCheer[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(obj);
        break;
    }
}
#endif

/* Set the state-block animation id from unk2E (plus 0x10 while the
   button in sp_BtnConfirm is held) and, when it changed, start the matching
   animation for direction unk2E. */
void info2_UpdateDirAnim(Obj *obj) {
    if (g_PadHeld[0] & sp_BtnConfirm) {
        u16 id;

        id = obj->dirFlags + 0x10;
        *(u16 *)(g_PlayerWork + 0x2C) = id;
        if (id == *(u16 *)(g_PlayerWork + 0x2E)) {
            return;
        }
        switch (obj->dirFlags) {
        case 0:
            obj->anim = g_MapAnimRunSide;
            break;
        case 1:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimRunDown;
            break;
        case 3:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimRunSide;
            break;
        case 5:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimRunUp;
            break;
        case 7:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 8:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 9:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 10:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 11:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 12:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 13:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 14:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 15:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
    } else {
        u16 id;

        id = obj->dirFlags;
        *(u16 *)(g_PlayerWork + 0x2C) = id;
        if (id == *(u16 *)(g_PlayerWork + 0x2E)) {
            return;
        }
        switch (obj->dirFlags) {
        case 0:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 1:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimWalkDown;
            break;
        case 3:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 5:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimWalkUp;
            break;
        case 7:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 8:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 9:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 10:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 11:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 12:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 13:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 14:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 15:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
    }
    Anim_ReloadCountdown(obj);
    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
}

/* As info2_SetModeDirAnim, but only when the state-block animation id (0x2C)
   differs from the current one (0x2E): store dir + (mode << 3) as the new id,
   set and start the animation, then make it current. */
void info2_SetAnimAndActivate(Obj *obj, s16 mode, u16 dir) {
    if (*(u16 *)(g_PlayerWork + 0x2C) != *(u16 *)(g_PlayerWork + 0x2E)) {
        *(u16 *)(g_PlayerWork + 0x2C) = dir + (mode << 3);
        switch (mode) {
        case 0:
            switch (dir & 7) {
            case 0:
                obj->anim = g_MapAnimIdleSide;
                break;
            case 1:
                obj->anim = g_MapAnimIdleDownSide;
                break;
            case 2:
                obj->anim = g_MapAnimIdleDown;
                break;
            case 3:
                obj->anim = g_MapAnimIdleDownSide;
                break;
            case 4:
                obj->anim = g_MapAnimIdleSide;
                break;
            case 5:
                obj->anim = g_MapAnimIdleUpSide;
                break;
            case 6:
                obj->anim = g_MapAnimIdleUp;
                break;
            case 7:
                obj->anim = g_MapAnimIdleUpSide;
                break;
            }
            break;
        case 1:
            switch (dir & 7) {
            case 0:
                obj->anim = g_MapAnimWalkSide;
                break;
            case 1:
                obj->anim = g_MapAnimWalkDownSide;
                break;
            case 2:
                obj->anim = g_MapAnimWalkDown;
                break;
            case 3:
                obj->anim = g_MapAnimWalkDownSide;
                break;
            case 4:
                obj->anim = g_MapAnimWalkSide;
                break;
            case 5:
                obj->anim = g_MapAnimWalkUpSide;
                break;
            case 6:
                obj->anim = g_MapAnimWalkUp;
                break;
            case 7:
                obj->anim = g_MapAnimWalkUpSide;
                break;
            }
            break;
        case 2:
            switch (dir & 7) {
            case 0:
                obj->anim = g_MapAnimRunSide;
                break;
            case 1:
                obj->anim = g_MapAnimRunDownSide;
                break;
            case 2:
                obj->anim = g_MapAnimRunDown;
                break;
            case 3:
                obj->anim = g_MapAnimRunDownSide;
                break;
            case 4:
                obj->anim = g_MapAnimRunSide;
                break;
            case 5:
                obj->anim = g_MapAnimRunUpSide;
                break;
            case 6:
                obj->anim = g_MapAnimRunUp;
                break;
            case 7:
                obj->anim = g_MapAnimRunUpSide;
                break;
            }
            break;
        default:
            switch (dir & 7) {
            case 0:
                obj->anim = g_MapAnimIdleSide;
                break;
            case 1:
                obj->anim = g_MapAnimIdleDownSide;
                break;
            case 2:
                obj->anim = g_MapAnimIdleDown;
                break;
            case 3:
                obj->anim = g_MapAnimIdleDownSide;
                break;
            case 4:
                obj->anim = g_MapAnimIdleSide;
                break;
            case 5:
                obj->anim = g_MapAnimIdleUpSide;
                break;
            case 6:
                obj->anim = g_MapAnimIdleUp;
                break;
            case 7:
                obj->anim = g_MapAnimIdleUpSide;
                break;
            }
            break;
        }
        Anim_ReloadCountdown(obj);
        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
    }
}


#ifndef VERSION_JP
/* Probably sets the 8-way direction code in unk2E from pad input (keeps
   bits 0-2 as the previous facing) while unkAC < 2. */
void info2_DirFromPad(Obj *obj) {
    volatile u16 *pad;
    u16 f;

    if (*((u8 *)obj + 0xAC) < 2) {
        pad = g_PadHeld;
        f = obj->dirFlags & 7;
        obj->dirFlags = f;
        if (*pad & 0x10) {
            if (*pad & 0x20) {
                obj->dirFlags = 1;
            } else if (*pad & 0x80) {
                obj->dirFlags = 3;
            } else {
                obj->dirFlags = 2;
            }
        } else if (*pad & 0x40) {
            if (*pad & 0x20) {
                obj->dirFlags = 7;
            } else if (*pad & 0x80) {
                obj->dirFlags = 5;
            } else {
                obj->dirFlags = 6;
            }
        } else if (*pad & 0x80) {
            obj->dirFlags = 4;
        } else if (*pad & 0x20) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = f | 8;
        }
    }
}
#endif

#ifdef VERSION_JP
extern u16 sp_BtnCancel;
#endif
void info2_UpdateDirAnim(Obj *obj);
s32 info2_MapResolveSlope(Obj *obj, s32 x, s32 y, s32 angle);

/* Update controller-driven movement and consume the contact state. */
void info2_PadMove(Obj *obj) {
    if (g_GameplayActive != 0) {
        u8 phase = obj->substate2;

        obj->actionId = 0;
        switch (phase) {
        case 0:
            obj->substate2 = phase + 1;
            /* fall through */
        case 1: {
            u16 direction;
            s32 speed;

            info2_UpdateDirAnim(obj);
            Anim_Tick(obj);
            direction = obj->dirFlags;
            if (direction & 8) {
                obj->moveSpeed = 0;
                obj->workA = 0;
            } else {
                obj->workA = (direction & 7) << 5;
                speed = g_PadHeld[0] & sp_BtnConfirm;
                if (speed == 0) {
                    speed = 0x180;
                } else {
                    speed = 0x280;
                }
                obj->moveSpeed = speed;
            }
            Obj_SetVelocityFromAngle(obj, (s16)obj->workA, obj->moveSpeed);
            Obj_ApplyVelocity(obj);
            info2_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
            if (obj->dirFlags & 8) {
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        }
        if (obj->actionId >= 2) {
            obj->actionId = 0;
            obj->substate = 2;
            obj->substate2 = 0;
#ifdef VERSION_JP
        } else if (sp_PadPressed & sp_BtnCancel) {
            obj->actionId = 1;
            obj->dirFlags |= 8;
        } else {
            obj->actionId = 0;
        }
#else
        } else if (sp_PadPressed & sp_BtnConfirm) {
            obj->actionId = 1;
            obj->dirFlags |= 8;
        }
#endif
    }
}

extern u8 g_EvSomethingsCookin, g_EvWheredTheLightsGo;
extern u8 g_BaccusRoadNpcState, g_EvCantStopCrying, g_EvPeachFlowerGas;
extern u8 g_Info2AreaFlagA, g_Info2AreaTriggerB, g_Info2AreaTriggerC;

/* Event start, as info3 info3_PlayerApplyEvent: 0 = reset movement and face the
   current direction, 1 = idle; while g_ItemUseActive is set, run the action for
   event g_ActiveItemId. Events 9, 30, 31 and 35 here also check where the
   player stands (stage 5, or stage 0x13 area 2) and set progress flags. */
void info2_PlayerCheckStageFlags(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->interactFlag = 0;
        obj->actionFlag = 0;
        obj->eventFlag = 0;
        obj->groundState = 0;
        obj->moveSpeed = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        g_PlayerWork[8] = 0;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        obj->rot = 0;
        OBJ_INVULN_TIMER(obj) = 0;
        obj->timer2 = 0;
        obj->dirFlags |= 8;
        info2_UpdateDirAnim(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        if (g_ItemUseActive == 0) {
            break;
        }
        switch (g_ActiveItemId) {
        case 15:
            g_EvSomethingsCookin = 5;
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        case 154:
            g_FlagYanLunchBoxActive = 0;
            g_ItemUseActive = 0;
            break;
        case 17:
            g_EvWheredTheLightsGo = 4;
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        case 9: {
            s16 hit = 0;

#ifdef VERSION_JP
            if (g_EvCantStopCrying != 0xFF && g_Stage == 5 &&
                (u16)(obj->xRef->h.i - 0x90) < 0x30) {
#else
            if (g_BaccusRoadNpcState >= 2 && g_EvCantStopCrying != 0xFF && g_Stage == 5 &&
                (u16)(obj->xRef->h.i - 0x90) < 0x30) {
#endif
                if ((u16)(obj->y.h.i - 0xB6) < 0x14) {
                    hit = 1;
                    g_Info2AreaFlagA = 1;
                }
            }
            if (!hit) {
                g_MushroomEffect = 0;
            }
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        }
        case 30:
        case 31:
            if (*(s32 *)&g_Stage == 0x20013 &&
                (u16)(obj->xRef->h.i - 6) < 0x30 &&
                (u16)(obj->y.h.i - 0xE9) < 0x60) {
                g_Info2AreaTriggerC = 1;
                g_ItemUseActive = 0;
            }
            break;
        case 35:
            if (g_EvPeachFlowerGas != 0xFF && g_Stage == 5 &&
                (u16)(obj->xRef->h.i - 0x90) < 0x30 &&
                (u16)(obj->y.h.i - 0xB6) < 0x14) {
                g_Info2AreaTriggerB = 1;
            }
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        case 5:
        case 124:
        case 151:
        case 152:
            g_ItemUseActive = 0;
            obj->state = 4;
            obj->substate = 4;
            obj->substate2 = 0;
            obj->substate3 = 1;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
            break;
        case 7:
            g_ItemUseActive = 0;
            obj->state = 4;
            obj->substate = 4;
            obj->substate2 = 0;
            obj->substate3 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
            Inventory_Remove(g_ActiveItemId, 1);
            break;
        case 14:
            obj->active = 4;
            obj->interactFlag = 0;
            obj->actionFlag = 0;
            obj->groundState = 1;
            obj->inView = 1;
            obj->eventFlag = 0;
            obj->active = 4;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            *(s16 *)(g_PlayerWork + 0x20) = 0;
            obj->timer = 0x1E;
            /* Pointer-cast stores stay ahead of the flag writes. */
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0x22) = 0;
            g_PlayerControlMode = 3;
            g_InputLocked = 1;
            g_EventLocked = 1;
            obj->substate = 0x30;
            obj->rot = 0;
            obj->state = 1;
            obj->substate2 = 2;
            obj->substate3 = 0;
            break;
        case 3:
        case 10:
        case 16:
        case 18:
        case 150:
            g_ItemUseActive = 0;
            break;
        default:
            g_ItemUseActive = 0;
            break;
        }
        break;
    }
}

extern u8 g_AreaTransitionState;

/* Advance the timed scene and request the task transition. */
void info2_PlayerAscendTransition(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 *playerState;

        obj->active = 4;
        playerState = g_PlayerWork;
        *(s16 *)(playerState + 0x20) = 0;
#ifndef VERSION_JP
        *(s16 *)(playerState + 0x2E) = 0xFF;
        info2_UpdateDirAnim(obj);
#endif
        /* Scalar accesses preserve the initialization store order. */
        *(s16 *)((u8 *)obj + 0x20) = 0x14;
        /* Retain all three rotation clears from the original. */
        *(volatile s32 *)&obj->rot = 0;
#ifdef VERSION_JP
        *(s16 *)((u8 *)obj + 0xD0) = 0;
#else
        *(s16 *)((u8 *)obj + 0xE0) = 0;
#endif
        *(s16 *)((u8 *)obj + 0x22) = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(s16 *)((u8 *)obj + 0x7C) = 0;
        *(s16 *)((u8 *)obj + 0x7E) = 0;
        g_PlayerControlMode = 3;
#ifdef VERSION_JP
        obj->rot = 0;
        Seq_PrepareStage(1);
#else
        *(volatile s32 *)&obj->rot = 0;
        if (*(u32 *)&g_Stage != *(u32 *)&g_NextStage) {
            Seq_PrepareStage(1);
        }
#endif
        goto advance;
    }
    case 1:
#ifndef VERSION_JP
        if (obj->substate3 && (sp_FrameCount & 3) == 0) {
            Sound_PlayGetChannel(0x16);
        }
#endif
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 8;
        if (--obj->timer <= 0) {
            g_AreaTransitionState = 3;
        advance:
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        /* Keep the velocity reload and both stores before the flag check. */
        *(s32 *)((u8 *)obj + 0x14) += obj->velY2 * 0x100;
        *(s16 *)((u8 *)obj + 0x7E) -= 8;
        if (g_AreaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Initialize movement, descend to the target Y and restore control on landing. */
void info2_PlayerDescendLanding(Obj *obj) {
    u8 *state;
    Obj *effect;
    s16 target;

    switch (obj->substate2) {
    case 0:
        obj->active = 4;
        Stage_LoadEntryCoords((u8 *)obj);
        obj->depth = -12;
        /* The pointer and the two animation values use v0 in succession.
           Distinct widths keep GCC from merging the two initializers. */
        {
            register u8 *prev __asm__("v0") = g_PlayerWork;
            obj->rot = 0;
            prev[8] = 0;
            state = g_PlayerWork;
            *(u16 *)(prev + 0x20) = 0;
        }
        *(u16 *)(state + 0x2E) = 0xFFFF;
        *(u16 *)(state + 0x28) = 0xFFFF;
        *(u16 *)(state + 0x2A) = 0xFFFF;
        obj->interactFlag = 0;
        obj->actionFlag = 0;
        obj->groundState = 2;
        obj->actionId = 0;
        obj->eventFlag = 0;
        obj->moveSpeed = 0;
        obj->velX2 = 0;
        obj->velY2 = 0x1000;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        obj->inView = 1;
        state = g_PlayerWork;
        {
            register u16 facing __asm__("v0") = 14;
            obj->dirFlags = facing;
        }
        {
            register s32 animation __asm__("v0") = 14;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->rot = 0;
            obj->timer2 = 0;
            *(u16 *)(state + 0x2C) = animation;
        }
        info2_UpdateDirAnim(obj);
        g_EventLocked = 1;
        g_InputLocked = 1;
        obj->substate2++;
        if (g_TransitionEventFlag) {
            effect = Actor_AllocEnemy();
            if (effect) {
                effect->active = 2;
                effect->type = OBJ_ENEMY_TRANSITION_ROUTER;
                effect->subtype = 1;
            }
            obj->substate2 = 3;
        }
        break;
    case 1:
        Anim_Tick(obj);
        g_PlayerWork[8] = 1;
        obj->contactState = 0;
        obj->slopeAngle = 0;
        obj->workA = 0;
        obj->velY2 -= 0x3000;
        if (obj->velY2 < 0x200) {
            obj->velY2 = 0x200;
        }
        Obj_ApplyVelY2(obj);
#ifdef VERSION_JP
        target = *(s16 *)((u8 *)obj + 0xE2);
#else
        target = *(s16 *)((u8 *)obj + 0xF2);
#endif
        if (obj->y.h.i >= target) {
            obj->y.h.i = target;
            Sound_Play2(0x1C, 0x7F);
            obj->substate2++;
        }
        break;
    case 2:
        obj->active = 1;
#ifndef VERSION_JP
        obj->depth = -8;
#endif
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        g_GameplayActive = 1;
        g_PlayerControlMode = 0;
        g_EventLocked = 0;
        g_InputLocked = 0;
        break;
    }
}

typedef struct {
    s16 left, top, right, bottom;
} ContactRect;

extern ContactRect *info2_contactRects[];

#ifdef VERSION_JP
#define INFO2_PAD_DIRECTION(obj)                                  \
    {                                                              \
        u16 facing = (obj)->dirFlags & 7;                             \
                                                                   \
        (obj)->dirFlags = facing;                                     \
        if (g_PadHeld[0] & 0x1000) {                              \
            if (g_PadHeld[0] & 0x2000) {                          \
                (obj)->dirFlags = 1;                                  \
            } else if (g_PadHeld[0] & 0x8000) {                   \
                (obj)->dirFlags = 3;                                  \
            } else {                                               \
                (obj)->dirFlags = 2;                                  \
            }                                                      \
        } else if (g_PadHeld[0] & 0x4000) {                       \
            if (g_PadHeld[0] & 0x2000) {                          \
                (obj)->dirFlags = 7;                                  \
            } else if (g_PadHeld[0] & 0x8000) {                   \
                (obj)->dirFlags = 5;                                  \
            } else {                                               \
                (obj)->dirFlags = 6;                                  \
            }                                                      \
        } else if (g_PadHeld[0] & 0x8000) {                       \
            (obj)->dirFlags = 4;                                      \
        } else if (g_PadHeld[0] & 0x2000) {                       \
            (obj)->dirFlags = 0;                                      \
        } else {                                                   \
            (obj)->dirFlags = facing | 8;                             \
        }                                                          \
    }
#endif

/* Update player movement and select the first contact rectangle containing the player. */
void info2_PlayerRectTriggerCheck(Obj *obj) {
    s32 area = 0;
    ContactRect *base, *rect;
    s16 i;
    s16 x, *y;
    u16 delta;
    s16 size;

    OBJ_USED_ITEM_ID(obj) = 0;
    switch (obj->substate) {
    case 0:
#ifdef VERSION_JP
        g_GameState.lockMode = 1;
        INFO2_PAD_DIRECTION(obj);
#else
        g_PlayerControlMode = 1;
        info2_DirFromPad(obj);
#endif
        if (g_GameplayActive) {
            u8 step = obj->substate2;

            obj->actionId = 0;
            switch (step) {
            case 0:
                obj->substate2 = step + 1;
                /* fall through */
            case 1:
#ifdef VERSION_JP
                info2_UpdateDirAnim(obj);
                Anim_Tick(obj);
#else
                if (g_PlayerInteractHit) {
                    info2_PlayerIdleAnimStep(obj);
                } else {
                    info2_UpdateDirAnim(obj);
                    Anim_Tick(obj);
                }
#endif
                if (!(obj->dirFlags & 8)) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
                break;
            }
            if (obj->actionId >= 2) {
                obj->actionId = 0;
                obj->substate = 2;
                obj->substate2 = 0;
#ifdef VERSION_JP
            } else if (sp_PadPressed & sp_BtnCancel) {
#else
            } else if (sp_PadPressed & sp_BtnConfirm) {
#endif
                obj->actionId = 1;
                obj->dirFlags |= 8;
            }
        }
        break;
    case 1:
#ifdef VERSION_JP
        g_GameState.lockMode = 1;
        INFO2_PAD_DIRECTION(obj);
#else
        g_PlayerControlMode = 1;
        info2_DirFromPad(obj);
#endif
        info2_PadMove(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->dirFlags |= 8;
            info2_UpdateDirAnim(obj);
            obj->substate2++;
            break;
#ifndef VERSION_JP
        case 1:
            if (g_PlayerInteractHit) {
                info2_PlayerIdleAnimStep(obj);
            } else {
                info2_UpdateDirAnim(obj);
                Anim_Tick(obj);
            }
            break;
#endif
        }
        break;
    case 0x30:
        info2_PlayerCheckStageFlags(obj);
        break;
    case 99:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info2_UpdateDirAnim(obj);
            obj->substate2++;
#ifndef VERSION_JP
            /* fall through */
        case 1:
            if (g_PlayerInteractHit) {
                info2_PlayerIdleAnimStep(obj);
            } else {
                info2_UpdateDirAnim(obj);
            }
#endif
            break;
        }
        if (!g_AreaTransitionState) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            g_GameplayActive = 1;
        }
        break;
    }
    info2_MapCellFlag(obj, obj->xRef->h.i, obj->y.h.i);
    if (obj->onFlaggedCell) {
        switch (g_Stage) {
        case 5:
            area = 0;
            break;
        case 11:
            area = 1;
            break;
        case 16:
            area = 2;
            break;
        case 17:
            area = 3;
            break;
        case 19:
            area = 4;
            break;
        }
        rect = info2_contactRects[area];
        i = 0;
        if (rect->left == 255) {
            return;
        }
        y = &g_PlayerY;
        base = rect;
        x = g_PlayerXRef[1];
        /* A goto loop keeps the small frame. Unsigned deltas reject points below each minimum. */
    check:
        delta = x - rect->left;
        size = rect->right - rect->left;
        if (delta <= size) {
            delta = *y - rect->top;
            size = rect->bottom - rect->top;
            if (delta <= size) {
                goto found;
            }
        }
        rect = &base[++i];
        if (rect->left == 255) {
            return;
        }
        goto check;
    found:
        obj->brightness = i + 1;
    } else {
        obj->brightness = 0;
    }
}

void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences info2_PlayerAscendTransition / info2_PlayerDescendLanding, 6 = set unk1. */
void info2_PlayerDispatchMode(Obj *obj) {
    switch (obj->substate) {
    case 0:
#ifdef VERSION_JP
        Anim_Tick(obj);
#else
        if (g_PlayerInteractHit != 0) {
            info2_PlayerIdleAnimStep(obj);
            break;
        }
        if (obj->active == 5) {
            Anim_Tick(obj);
            break;
        }
        *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
        info2_UpdateDirAnim(obj);
#endif
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info2_UpdateDirAnim(obj);
            obj->contactState = 1;
            obj->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(obj);
            if (--obj->timer <= 0) {
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags &= 7;
            info2_UpdateDirAnim(obj);
            obj->contactState = 1;
            obj->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(obj);
            {
                u16 dir = obj->dirFlags;

                obj->workA = (dir & 7) << 5;
                Obj_SetVelocityFromAngle2(obj, (dir & 7) << 5, obj->moveSpeed);
            }
            Obj_ApplyVelocity(obj);
            info2_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
            if (--obj->timer <= 0) {
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 3:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info2_UpdateDirAnim(obj);
            obj->substate2++;
#ifndef VERSION_JP
            /* fall through */
        case 1:
            if (g_PlayerInteractHit != 0) {
                info2_PlayerIdleAnimStep(obj);
            } else {
                info2_UpdateDirAnim(obj);
            }
#endif
            break;
        }
        break;
    case 4:
        info2_PlayerAscendTransition(obj);
        break;
    case 5:
        info2_PlayerDescendLanding(obj);
        break;
    case 6:
        obj->inView = 1;
        break;
    case 7:
        break;
    }
}

void Pad_AnalogToButtons(void);
extern u16 sp_PadPrev;
extern u8 g_RawPadBuf[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range g_PlayerControlMode, run the state (0 = setup,
   1 = info2_PlayerRectTriggerCheck, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void info2_PlayerTask(Obj *obj) {
#ifndef VERSION_JP
    u16 pad[4];
    u16 pressed, released;

    /* Keep the short copy as a call when GCC recognizes memcpy. */
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy(pad, (u16 *)g_PadHeld, 8);
    }
    pressed = sp_PadPressed;
    released = sp_PadPrev;
#endif
    if (obj->subtype == 1) {
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
    }
    if (obj->subtype == 2) {
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
    }
    {
        s8 *mode = &g_PlayerControlMode;

        if (*mode >= 5) {
            *mode = 0;
        } else if (*mode < 3) {
            *mode = 0;
        }
    }
#ifndef VERSION_JP
    if (g_RawPadBuf[0] == 0 && g_DualShockPads == 7) {
        Pad_AnalogToButtons();
    }
#endif
    switch (obj->state) {
    case 0:
        info2_PlayerInitFromMode(obj);
        break;
    case 1:
        info2_PlayerRectTriggerCheck(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 4:
        info2_PlayerDispatchMode(obj);
        break;
    case 3:
        break;
    }
    /* Pointer reads keep each load after the previous camera store. */
    sp_CameraX = (*(s16 **)((u8 *)obj + 0x40))[1];
    sp_CameraY = *(s16 *)((u8 *)obj + 0x16);
    sp_CameraZ = (*(s16 **)((u8 *)obj + 0x44))[1];
#ifndef VERSION_JP
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy((u16 *)g_PadHeld, pad, 8);
    }
    sp_PadPressed = pressed;
    sp_PadPrev = released;
#endif
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} Info2PolyFT4;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u8 w, h;
    u16 uv3;
    u8 x, y;
} Info2SprPart;

#define INFO2_ROT_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Project the rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. */
void info2_DrawRotatedPortraitParts(Obj *obj) {
    /* Scratchpad staging addresses match the original local layout. */
    GteSVec *sv = (GteSVec *)0x1F800028;
    s32 *sxy = (s32 *)0x1F800030;
    s16 *px = (s16 *)0x1F80003C;
    s16 *py = (s16 *)0x1F80003E;
    s16 *pZero = (s16 *)0x1F800040;
    s16 *screenX = (s16 *)0x1F800042;
    s16 *screenY = (s16 *)0x1F800044;
    u16 *frameIdx = (u16 *)0x1F800046;
    u16 *angle = (u16 *)0x1F800048;
    u16 *back = (u16 *)0x1F80004A;
    u16 *count = (u16 *)0x1F80004C;
    Info2PolyFT4 *poly = (Info2PolyFT4 *)0x1F800000;
    s32 otz;
    s32 xy;
    s16 *frame;
    Info2SprPart *part;

    gte_SetRotMatrix(&sp_ViewCam.mat);
    gte_SetTransMatrix(&sp_ViewCam.mat);
    sv->x = obj->x.h.i;
    sv->y = obj->y.h.i;
    sv->z = obj->z.h.i;
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(&otz);

    xy = *sxy;
    *screenX = xy;
    *screenY = xy >> 16;

    *frameIdx = *(u16 *)obj->anim;
    frame = (s16 *)obj->model + (*frameIdx * 2);
    /* Volatile read reloads obj->unk3C for the part pointer calculation. */
    part = (Info2SprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    if (((u16 *)(g_PlayerWork + 0x28))[sp_CurBufIdx] != *frameIdx) {
        Portrait_Load((u8 *)obj);
    }

    *angle = (u8)obj->rot;
    *back = (obj->rot + 0x80) & 0xFF;

    do {
        Info2PolyFT4 *dst;

        *px = (s8)part->x;
        *py = (s8)part->y;
        poly->code = 0x2D;
        poly->u0 = part->u0 + (sp_CurBufIdx << 6) + 4;
        poly->v0 = part->v0 + 4;
        poly->u1 = poly->u0 + part->w;
        poly->v1 = poly->v0;
        poly->u2 = poly->u0;
        poly->v2 = poly->v0 + part->h;
        poly->u3 = poly->u0 + part->w;
        poly->v3 = poly->v0 + part->h;
        *pZero = 0;
        *(s16 *)(g_PlayerWork + 0x18) = *screenX;
        *(s16 *)(g_PlayerWork + 0x1A) = *screenY;
        poly->tpage = obj->tpage;
        if (*count & 2) {
            poly->clut = obj->clut;
        } else {
            poly->clut = obj->clut2;
        }
        if ((obj->dirFlags & 7) >= 3 && (obj->dirFlags & 7) <= 5) {
            *px = -(*px + part->w);
            poly->x1 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y1 = INFO2_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x0 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y0 = INFO2_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x3 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y3 = INFO2_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x2 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y2 = INFO2_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        } else {
            poly->x0 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y0 = INFO2_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x1 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y1 = INFO2_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x2 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y2 = INFO2_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x3 = INFO2_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y3 = INFO2_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        }
        dst = (Info2PolyFT4 *)sp_NextPrim;
        *dst = *poly;
        Gfx_AddPrimAtOffsetZ(&dst->tag, sp_CurFrameBuffer + 0x10, otz, obj->depth, 0x09000000);
        sp_NextPrim += sizeof(Info2PolyFT4);
        part++;
    } while (--*count != 0);
}

#undef INFO2_ROT_PROJECT

typedef struct {
    u16 stage;
} Info2Stage;

/* Project the object's sprite parts via GTE and emit POLY_FT4 primitives. */
void info2_DrawSpriteParts(Obj *obj) {
    /* Scratchpad staging addresses match the original local layout. */
    GteSVec *sv = (GteSVec *)0x1F800048;
    Info2PolyFT4 *poly = (Info2PolyFT4 *)0x1F800050;
    s32 *count = (s32 *)0x1F800078;
    s32 *sxy = (s32 *)0x1F80007C;
    u32 *otTmp = (u32 *)0x1F800080;
    s32 *otz = (s32 *)0x1F800084;
    u32 *primLen = (u32 *)0x1F800088;
    u16 *frameIdx = (u16 *)0x1F80008C;
    s16 *frame;
    Info2SprPart *part;
    /* Keep dst in t3 so GCC allocates the part+6 loop IV in t2 as in retail. */
    register Info2PolyFT4 *dst __asm__("t3");
    u8 col;

    if (obj->brightness == 0) {
        return;
    }

    gte_SetRotMatrix(&sp_ViewCam.mat);
    gte_SetTransMatrix(&sp_ViewCam.mat);
    sv->x = obj->x.h.i;
    sv->y = obj->y.h.i;
    sv->z = obj->z.h.i;
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(otz);

    *frameIdx = *(u16 *)obj->anim;
    frame = (s16 *)obj->model + (*frameIdx * 2);
    /* Volatile read reloads obj->unk3C for the part pointer calculation. */
    part = (Info2SprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    *primLen = 0x09000000;
    col = obj->brightness;

    do {
        poly->code = 0x2E;
        poly->r0 = col;
        poly->g0 = col;
        poly->b0 = col;
        *(u32 *)&poly->u0 = *(u32 *)&part->u0;
        *(u32 *)&poly->u1 = *(u32 *)&part->uv1;
        *(u16 *)&poly->u2 = part->uv2;
        *(u16 *)&poly->u3 = part->uv3;

        switch (obj->dispatchList & 0x7F) {
        case 2:
        case 9:
            if (obj->dirFlags == 2) {
                poly->x0 = (s8)part->x + *sxy;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 + part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            } else {
                poly->x0 = *sxy - (s8)part->x;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 - part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            }
            poly->y2 = poly->y0 + part->h;
            poly->x3 = poly->x1;
            poly->y3 = poly->y2;
            if (((Info2Stage *)&g_Stage)->stage == 0x13 && obj->subtype == 6) {
                poly->code &= ~2;
            }
            poly->tpage = obj->tpage + part->tpage;
            if (obj->renderFlags != 0) {
                poly->clut = obj->clut;
            }
            break;
        case 3:
            if (((Info2Stage *)&g_Stage)->stage == 0x12 && (obj->dirFlags & 1)) {
                poly->x0 = *sxy - (s8)part->x;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 - part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            } else {
                poly->x0 = (s8)part->x + *sxy;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 + part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            }
            poly->y2 = poly->y0 + part->h;
            poly->x3 = poly->x1;
            poly->y3 = poly->y2;
            poly->tpage = obj->tpage + part->tpage;
            poly->clut = obj->clut;
            if (((Info2Stage *)&g_Stage)->stage == 0x13) {
                if (obj->variant != 0) {
                    poly->r0 = 0x10;
                    poly->g0 = 0x10;
                    poly->b0 = 0x10;
                    poly->code |= 2;
                    poly->code &= ~1;
                } else {
                    poly->code &= ~2;
                }
            }
            break;
        }

#ifdef VERSION_EU
        if (((u16)poly->y0 <= 256 || (u16)poly->y1 <= 256 ||
             (u16)poly->y2 <= 256 || (u16)poly->y3 <= 256) &&
#else
        if (((u16)poly->y0 <= 240 || (u16)poly->y1 <= 240 ||
             (u16)poly->y2 <= 240 || (u16)poly->y3 <= 240) &&
#endif
            ((u16)poly->x0 <= 320 || (u16)poly->x1 <= 320 ||
             (u16)poly->x2 <= 320 || (u16)poly->x3 <= 320)) {
            u32 *ot;

            dst = (Info2PolyFT4 *)sp_NextPrim;

            *dst = *poly;
            /* Keep *otz << 2 on the left so GCC preserves the original OT add order. */
            ot = (u32 *)((*otz << 2) + (u32)((u32 *)(sp_CurFrameBuffer + 0x10) + obj->depth));
            *otTmp = *ot;
            *ot = (u32)dst;
            *otTmp |= *primLen;
            dst->tag = *otTmp;
            sp_NextPrim += sizeof(Info2PolyFT4);
        }
        part++;
    } while (--*count != 0);
}

extern u16 info2_mapSprites[][6];

/* Probably: draw the two-part map marker sprite at the object's position
   (shifted 32 up-left once positive), brightness unk6B, each half with its
   own texture page and CLUT from g_MapView. */
void info2_MapMarker(Obj *obj) {
    s16 x;
    s16 y;
    s16 i;
    OptTag *mode;
    OptSprite *sprite;
    u16 *entry;

    x = (*(s16 **)((u8 *)obj + 0x40))[1];
    if (x > 0) {
        x -= 0x20;
    }
    y = obj->y.h.i;
    if (y > 0) {
        y -= 0x20;
    }
    if (obj->brightness != 0) {
        mode = (OptTag *)sp_NextPrim;
        SetDrawMode(mode, 0, 0, 0, NULL);
        mode->addr = ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr;
        ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr = (u32)mode;
        sp_NextPrim += 12;
#ifdef VERSION_EU
        for (i = 0; i < 5; i++) {
            u8 vOff = 0;

            if (i >= 2 && g_Stage == 5) {
                vOff = 0x80;
            }
            sprite = (OptSprite *)sp_NextPrim;
            sprite->tag.len = 4;
            sprite->code = 0x65;
            entry = info2_mapSprites[i];
            sprite->x = entry[0] + x;
            sprite->y = entry[1] + y;
            sprite->u = entry[2];
            sprite->v = vOff + *(u8 *)&entry[3];
            sprite->w = entry[4];
            sprite->h = entry[5];
            sp_NextPrim += sizeof(OptSprite);
            mode = (OptTag *)sp_NextPrim;
            switch (i) {
            case 0:
                sprite->clut = g_MapView.clut0;
                SetDrawMode(mode, 0, 0, g_MapView.tpage0, NULL);
                break;
            case 1:
                sprite->clut = g_MapView.clut1;
                SetDrawMode(mode, 0, 0, g_MapView.tpage1, NULL);
                break;
            case 2:
            case 3:
            case 4:
                sprite->clut = g_MapView.clut2;
                SetDrawMode(mode, 0, 0, g_MapView.tpage2, NULL);
                break;
            }
#else
        for (i = 0; i < 2; i++) {
            sprite = (OptSprite *)sp_NextPrim;
            sprite->tag.len = 4;
            sprite->code = 0x65;
            entry = info2_mapSprites[i];
            sprite->x = entry[0] + x;
            sprite->y = entry[1] + y;
            sprite->u = entry[2];
            sprite->v = entry[3];
            sprite->w = entry[4];
            sprite->h = entry[5];
            sp_NextPrim += sizeof(OptSprite);
            mode = (OptTag *)sp_NextPrim;
            if (i == 0) {
                sprite->clut = g_MapView.clut0;
                SetDrawMode(mode, 0, 0, g_MapView.tpage0, NULL);
            } else {
                sprite->clut = g_MapView.clut1;
                SetDrawMode(mode, 0, 0, g_MapView.tpage1, NULL);
            }
#endif
            sprite->b = sprite->g = sprite->r = obj->brightness << 7;
            sprite->tag.addr = ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr;
            ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr = (u32)sprite;
            mode->addr = ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr;
            ((OptTag *)sp_CurFrameBuffer)[obj->depth + 0x324].addr = (u32)mode;
            sp_NextPrim += 12;
        }
    }
}

extern u8 *info2_mapCellFlags; /* map cell flags */
extern u16 *sp_MapViewHeader;
extern u8 *sp_MapViewClut;
extern u16 LoadClut(void *clut, s32 x, s32 y);

/* Map screen setup: reads the map header (width, height) and 16 KB of cell
   flags from the loaded file, then sets up texture pages and the CLUT. */
void info2_MapLoad(void) {
    u16 *hdr = sp_MapViewHeader;
    u8 **clut;
    u8 *src;
    s32 i;

    g_MapView.w = hdr[0];
    g_MapView.h = hdr[1];
    g_MapView.w4 = hdr[0] >> 2;
    g_MapView.h4 = hdr[1] >> 2;
    src = (u8 *)(hdr + 2);
    for (i = 0; i < 0x4000; i++) {
        info2_mapCellFlags[i] = *src++;
    }
    clut = &g_MapView.clutData;
    *clut = sp_MapViewClut;
    g_MapView.img = sp_MapViewClut + 0x220;
    g_MapView.tpage0 = GetTPage(1, 0, 0x300, 0);
    g_MapView.clut0 = LoadClut(*clut + 0x14, 0x80, 0x1FE);
    g_MapView.tpage1 = GetTPage(1, 0, 0x380, 0);
    g_MapView.clut1 = GetClut(0x80, 0x1FE);
#ifdef VERSION_EU
    {
        u16 *stage = &g_Stage;

        if (*stage == 5) {
            g_MapView.tpage2 = GetTPage(1, 0, 0x40, 0x100);
            g_MapView.clut2 = GetClut(0x80, 0x1FE);
        } else if (*(u32 *)stage == 0x20013) {
            g_MapView.tpage2 = GetTPage(1, 0, 0x40, 0);
            g_MapView.clut2 = GetClut(0x80, 0x1FE);
        } else {
            g_MapView.tpage2 = GetTPage(1, 0, 0, 0x100);
            g_MapView.clut2 = GetClut(0x80, 0x1FE);
        }
    }
#endif
}
