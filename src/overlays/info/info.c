#include "common.h"
#include "gte_macros.h"
#include "info.h"

extern SAnimSet info_animSets[];
extern SAnimSet info_actorAnimSets[];
extern u8 *info_mapCellFlags;


/* Wait for the event, run position triggers and the subtype update, or finish. */
void info_AreaEventUpdate(Obj *obj) {
    u8 state = obj->substate;
    s16 x;

    switch (state) {
    case 0:
        if (g_GameState.gameplayActive) {
            obj->substate = state + 1;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        x = g_PlayerX;
        if (x < -0x70) {
            if ((u32)((u16)g_PlayerY - 0x138) < 0x21) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
        } else if (x >= 0x119 && (u32)((u16)g_PlayerY - 0x100) < 0x77) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        g_InfoObjHandlers[obj->subtype](obj);
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void info_StartStoredAnim(Obj *obj) {
    obj->anim = info_animSets[obj->subtype].anims[obj->animIndex];
    Anim_Step(obj, obj->animStartFrame);
}

/* Start the special animation in substate zero and advance active animations. */
void info_UpdateSpecialAnim(Obj *obj) {
    s16 state = obj->substate;

    if (state >= 6) {
        return;
    }
    if ((u8)state > 0) {
        goto update;
    }
#ifdef VERSION_JP
    /* Preserve the original second state check and shared call tail. */
    if ((s8)state == 0) {
        Obj_DispatchIfVisible(obj);
        goto after;
    }
    return;
update:
    Obj_DispatchIfVisible(obj);
after:
#else
    /* Preserve the original second state check. */
    if ((s8)state != 0) {
        return;
    }
    if (obj->variant == 0x23) {
        Obj_DispatchIfVisibleMargin(obj, 0x6C);
    } else {
    update:
        Obj_DispatchIfVisible(obj);
    }
#endif
    if (obj->inView) {
        Anim_Tick(obj);
    }
}

typedef struct InfoSpriteType {
    u16 layer, palette;
    s16 model, pad;
    void **animations;
} InfoSpriteType;

extern InfoSpriteType info_spriteTypes[];
extern u8 g_EvFlowerForest100;

/* Set up the sprite and update its animation according to its substate. */
void info_SpriteSubstateUpdate(Obj *obj) {
    u8 state = obj->state;
#ifndef VERSION_JP
    s32 selection = 1;
#endif

    switch (state) {
    case 0: {
        s32 frame = obj->animStartFrame;

        obj->tpage = info_spriteTypes[obj->subtype].layer;
        obj->clut = info_spriteTypes[obj->subtype].palette;
        obj->model = sp_TexSlots[info_spriteTypes[obj->subtype].model];
        obj->anim = info_spriteTypes[obj->subtype].animations[obj->animIndex];
        Anim_Step(obj, frame);
        *(volatile s32 *)&obj->rot = 0;
        obj->drawMode = 13;
        obj->renderFlags = 0;
#ifndef VERSION_JP
        if (g_EvFlowerForest100 == 0xFF) {
            s32 variant;
            s32 expected;

            if (g_EvStopTheFight == selection) {
                variant = obj->variant;
                if (variant == 0x1C) {
                    goto palette;
                }
                expected = 0x22;
                goto checkVariant;
            }
            variant = obj->variant;
            if (variant == 0x23) {
                goto palette;
            }
            expected = 0x29;
        checkVariant:
            if (variant == expected) {
            palette:
                obj->clut = 0x7F88;
            }
        }
#endif
        obj->state++;
        break;
    }
    case 1: {
        s32 substate = obj->substate;

        if (substate >= 6) {
            return;
        }
        if ((u8)substate > 0) {
            goto update;
        }
        if (substate != 0) {
            return;
        }
#ifdef VERSION_JP
    update:
        Obj_DispatchIfVisible(obj);
#else
        if (obj->variant == 0x23) {
            Obj_DispatchIfVisibleMargin(obj, 0x6C);
        } else {
        update:
            Obj_DispatchIfVisible(obj);
        }
#endif
        if (obj->inView) {
            Anim_Tick(obj);
        }
        break;
    }
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern u8 g_InfoNpcIdleAnim[];
extern void *g_MapAnimIdleDown;
extern s32 sp_AreaSpriteModels[];
extern u8 g_InfoCarriedItemState, g_HudHealth;
void info_SpawnChild19(Obj *obj, u8 type);
void info_SpawnChild19Sub3(Obj *obj);

/* Probably: player setup, as info3_PlayerInitFromMode in info3. Point g_PlayerWork at
   the state block after the object, reset it, pick the variant from progress
   flags, set the default animation and enter state 1 with substate 0x63
   (state 4, substate 5 when g_PlayerControlMode is 3; raised by 8 when it is 4). */
void info_PlayerInitFromMode(Obj *obj) {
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
#ifdef VERSION_JP
        if (((GameStateView4A *)&g_GameState)->areaEntry != 0) {
            obj->dirFlags = 4;
        }
        if (g_MouseFormActive) {
            obj->subtype = 1;
        }
#else
        if (((GameStateView4A *)&g_GameState)->areaEntry != 0 &&
            ((GameStateView4A *)&g_GameState)->areaEntry != 2) {
            obj->dirFlags = 4;
        }
        if (g_MouseFormActive) {
            obj->subtype = 1;
        }
        if (g_PsychicFishActive) {
            obj->subtype = 2;
        }
#endif
        obj->displayHealth = g_HudHealth;
        obj->health = g_GameState.hudHealth;
        obj->depth = -8;
        obj->model = sp_AreaSpriteModels[0];
        obj->anim = g_MapAnimIdleDown;
        Anim_ReloadCountdown(obj);
        info_SpawnChild19(obj, 1);
        if (g_InfoCarriedItemState == 3) {
            info_SpawnChild19Sub3(obj);
        }
        g_PlayerBrightness = 0;
        obj->state = 1;
        obj->substate = 0x63;
        obj->substate2 = 0;
        switch (g_PlayerControlMode) {
        case 4:
            (*(s16 **)((u8 *)obj + 0x40))[1] += 8;
            obj->y.h.i += 8;
            break;
        case 3:
            (*(s16 **)((u8 *)obj + 0x40))[1] = -0x49;
            obj->dirFlags = 6;
            obj->state = 4;
            obj->substate = 5;
            obj->substate2 = 0;
            obj->substate3 = 0;
            break;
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
void info_PlayerIdleAnimStep(Obj *obj) {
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
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5B;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5B) {
            obj->anim = g_MapAnimTalk[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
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

extern void *g_MapAnimIdleDownSide, *g_MapAnimIdleSide, *g_MapAnimIdleUpSide, *g_MapAnimIdleUp, *g_MapAnimWalkDown,
    *g_MapAnimWalkDownSide, *g_MapAnimWalkSide, *g_MapAnimWalkUpSide, *g_MapAnimWalkUp, *g_MapAnimRunDown,
    *g_MapAnimRunDownSide, *g_MapAnimRunSide, *g_MapAnimRunUpSide, *g_MapAnimRunUp;

/* Set the animation for mode (0 to 2, others like 0) and the facing
   direction dir & 7, then start it. */
void info_SetModeDirAnim(Obj *obj, s16 mode, u16 dir) {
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

/* Set the state-block animation id from unk2E (plus 0x10 while the
   button in sp_BtnConfirm is held) and, when it changed, start the matching
   animation for direction unk2E. */
void info_UpdateDirAnim(Obj *obj) {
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

#ifdef VERSION_JP
extern u16 sp_BtnCancel;
#endif
void info_UpdateDirAnim(Obj *obj);
s32 info_MapResolveSlope(Obj *obj, s32 x, s32 y, s32 angle);

/* Update controller-driven movement and consume the contact state. */
void info_PadMove(Obj *obj) {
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

            info_UpdateDirAnim(obj);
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
            info_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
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
#else
        } else if (sp_PadPressed & sp_BtnConfirm) {
#endif
            obj->actionId = 1;
            obj->dirFlags |= 8;
        }
    }
}

/* Reset movement and apply the pending event to the player. */
void info_PlayerApplyEvent(Obj *obj) {
    /* Keep the pending flag address across calls that process its event. */
    register u8 *event __asm__("s1");
    u8 *id;
    u8 next;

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
#ifdef VERSION_JP
        *(s16 *)((u8 *)obj + 0xD0) = 0;
#else
        obj->invulnTimer = 0;
#endif
        obj->timer2 = 0;
        obj->dirFlags |= 8;
        info_UpdateDirAnim(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        event = &g_ItemUseActive;
        if (event[0] == 0) {
            break;
        }
        /* Advance a fresh pointer for each ID read so GCC uses the saved base. */
        id = event;
        id++;
#ifdef VERSION_JP
        *((u8 *)obj + 0xD2) = *id;
#else
        obj->usedItemId = *id;
#endif
        id = event;
        id++;
        switch (*id) {
        case 15:
            g_EvSomethingsCookin = 5;
            Inventory_Remove(*id, 1);
            event[0] = 0;
            break;
        case 17:
            g_EvWheredTheLightsGo = 4;
            Inventory_Remove(*id, 1);
            event[0] = 0;
            break;
        case 154:
            g_FlagYanLunchBoxActive = 0;
            event[0] = 0;
            break;
        case 9:
            g_MushroomEffect = 0;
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
            event[0] = 0;
            obj->state = 4;
            obj->substate = 4;
            obj->substate2 = 0;
            obj->substate3 = 0;
            id = event;
            id++;
            next = *id;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
            Inventory_Remove(next, 1);
            break;
        case 14:
            obj->active = 4;
            obj->interactFlag = 0;
            obj->actionFlag = 0;
            obj->groundState = 1;
            obj->inView = 1;
            obj->eventFlag = 0;
            obj->active = 4; /* The second state write is present in this path. */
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
        case 155:
        default:
            g_ItemUseActive = 0;
            break;
        }
        break;
    case 2:
        break;
    }
}

/* Animate the upward movement and request the task transition after two timers. */
void info_PlayerAscendTransition(Obj *obj) {
    u8 unused; /* Preserve the original stack frame. */

    switch (obj->substate2) {
    case 0: {
        u8 *playerState;

        obj->active = 4;
        playerState = g_PlayerWork;

        *(s16 *)(playerState + 0x20) = 0;
#ifndef VERSION_JP
        *(s16 *)(playerState + 0x2E) = 0xFF;
        info_UpdateDirAnim(obj);
#endif
        /* Scalar stores preserve initialization order and all three rotation clears. */
        *(s16 *)((u8 *)obj + 0x20) = 30;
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
        obj->rot = 0;
        Seq_PrepareStage(1);
        goto advance;
    }
    case 1:
        if (obj->substate3 && (sp_FrameCount & 3) == 0) {
            Sound_PlayGetChannel(0x16);
        }
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (--obj->timer <= 0) {
            /* The scalar store keeps the timer reset ahead of the flag write. */
            *(s16 *)((u8 *)obj + 0x20) = 0x3C;
            g_GameState.areaTransitionState = 3;
        advance:
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (obj->timer != 0 && --obj->timer <= 0) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Initialize movement, descend to the target Y and restore control on landing. */
void info_PlayerDescendLanding(Obj *obj) {
    u8 *state;
    Obj *effect;
    s16 target;

    switch (obj->substate2) {
    case 0:
        obj->active = 5;
        Stage_LoadEntryCoords((u8 *)obj);
        obj->depth = -12;
        obj->brightness = 1;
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
        info_UpdateDirAnim(obj);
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
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->active = 1;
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


extern u8 g_AreaTransitionState;

/* Set unk2E from the held direction buttons (0 to 7, 8 = none). */
#ifdef VERSION_JP
#define INFO_PAD_UP 0x1000
#define INFO_PAD_RIGHT 0x2000
#define INFO_PAD_DOWN 0x4000
#define INFO_PAD_LEFT 0x8000
#else
#define INFO_PAD_UP 0x10
#define INFO_PAD_RIGHT 0x20
#define INFO_PAD_DOWN 0x40
#define INFO_PAD_LEFT 0x80
#endif
#define INFO_PAD_DIRECTION(obj)                                   \
    {                                                              \
        u16 facing = (obj)->dirFlags & 7;                             \
                                                                   \
        (obj)->dirFlags = facing;                                     \
        if (g_PadHeld[0] & INFO_PAD_UP) {                         \
            if (g_PadHeld[0] & INFO_PAD_RIGHT) {                  \
                (obj)->dirFlags = 1;                                  \
            } else if (g_PadHeld[0] & INFO_PAD_LEFT) {            \
                (obj)->dirFlags = 3;                                  \
            } else {                                               \
                (obj)->dirFlags = 2;                                  \
            }                                                      \
        } else if (g_PadHeld[0] & INFO_PAD_DOWN) {                \
            if (g_PadHeld[0] & INFO_PAD_RIGHT) {                  \
                (obj)->dirFlags = 7;                                  \
            } else if (g_PadHeld[0] & INFO_PAD_LEFT) {            \
                (obj)->dirFlags = 5;                                  \
            } else {                                               \
                (obj)->dirFlags = 6;                                  \
            }                                                      \
        } else if (g_PadHeld[0] & INFO_PAD_LEFT) {                \
            (obj)->dirFlags = 4;                                      \
        } else if (g_PadHeld[0] & INFO_PAD_RIGHT) {               \
            (obj)->dirFlags = 0;                                      \
        } else {                                                   \
            (obj)->dirFlags = facing | 8;                             \
        }                                                          \
    }

/* Player control by unk5: 0 = stand and read the pad, 1 = walk
   (info_PadMove), 2 = stand facing, 0x30 = event start, 0x63 = wait for
   g_AreaTransitionState to clear. As info3 info3_PlayerRectTriggerCheck without the map contact and
   the rectangle test. */
void info_PlayerRectTriggerCheck(Obj *obj) {
    s16 i;
    s16 *rect;

#ifdef VERSION_JP
    *((u8 *)obj + 0xD2) = 0;
#else
    *((u8 *)obj + 0xE2) = 0; /* Obj field 0xE2 is still padding. */
#endif
    switch (obj->substate) {
    case 0:
        g_GameState.lockMode = 1;
        INFO_PAD_DIRECTION(obj);
        if (g_GameplayActive != 0) {
            u8 phase = obj->substate2;

            switch (phase) {
            case 0:
                obj->substate2 = phase + 1;
                /* fall through */
            case 1:
#ifdef VERSION_JP
                info_UpdateDirAnim(obj);
                Anim_Tick(obj);
#else
                if (g_PlayerInteractHit != 0) {
                    info_PlayerIdleAnimStep(obj);
                } else {
                    info_UpdateDirAnim(obj);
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
            } else {
                obj->actionId = 0;
            }
        }
        break;
    case 1:
        g_GameState.lockMode = 1;
        INFO_PAD_DIRECTION(obj);
        info_PadMove(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->dirFlags |= 8;
            info_UpdateDirAnim(obj);
            obj->substate2++;
            break;
#ifndef VERSION_JP
        case 1:
            if (g_PlayerInteractHit != 0) {
                info_PlayerIdleAnimStep(obj);
            } else {
                info_UpdateDirAnim(obj);
                Anim_Tick(obj);
            }
            break;
#endif
        }
        break;
    case 0x30:
        info_PlayerApplyEvent(obj);
        break;
    case 0x63:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info_UpdateDirAnim(obj);
            obj->substate2++;
#ifndef VERSION_JP
            /* fall through */
        case 1:
            if (g_PlayerInteractHit != 0) {
                info_PlayerIdleAnimStep(obj);
            } else {
                info_UpdateDirAnim(obj);
            }
#endif
            break;
        }
        if (g_AreaTransitionState == 0) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            g_GameplayActive = 1;
        }
        break;
    }
}

void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences info_PlayerAscendTransition / info_PlayerDescendLanding, 6 = set unk1. */
void info_PlayerDispatchMode(Obj *obj) {
    switch (obj->substate) {
    case 0:
#ifdef VERSION_JP
        Anim_Tick(obj);
#else
        if (g_PlayerInteractHit != 0) {
            info_PlayerIdleAnimStep(obj);
            break;
        }
        if (obj->active == 5) {
            Anim_Tick(obj);
            break;
        }
        *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
        info_UpdateDirAnim(obj);
#endif
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info_UpdateDirAnim(obj);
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
            info_UpdateDirAnim(obj);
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
            info_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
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
            info_UpdateDirAnim(obj);
            obj->substate2++;
#ifndef VERSION_JP
            /* fall through */
        case 1:
            if (g_PlayerInteractHit != 0) {
                info_PlayerIdleAnimStep(obj);
            } else {
                info_UpdateDirAnim(obj);
            }
#endif
            break;
        }
        break;
    case 4:
        info_PlayerAscendTransition(obj);
        break;
    case 5:
        info_PlayerDescendLanding(obj);
        break;
    case 6:
        obj->inView = 1;
        break;
    case 7:
        break;
    }
}

void Pad_AnalogToButtons(void);
void info_PlayerRectTriggerCheck(Obj *obj);
extern u16 sp_PadPrev;
extern u8 g_RawPadBuf[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range g_PlayerControlMode, run the state (0 = setup,
   1 = info_PlayerRectTriggerCheck, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void info_PlayerTask(Obj *obj) {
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
        info_PlayerInitFromMode(obj);
        break;
    case 1:
        info_PlayerRectTriggerCheck(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 4:
        info_PlayerDispatchMode(obj);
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
} InfoPolyFT4;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u8 w, h;
    u16 uv3;
    u8 x, y;
} InfoSprPart;

#define INFO_ROT_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Project the rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. */
void info_DrawRotatedPortraitParts(Obj *obj) {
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
    InfoPolyFT4 *poly = (InfoPolyFT4 *)0x1F800000;
    s32 otz;
    s32 xy;
    s16 *frame;
    InfoSprPart *part;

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
    part = (InfoSprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    if (((u16 *)(g_PlayerWork + 0x28))[sp_CurBufIdx] != *frameIdx) {
        Portrait_Load((u8 *)obj);
    }

    *angle = (u8)obj->rot;
    *back = (obj->rot + 0x80) & 0xFF;

    do {
        InfoPolyFT4 *dst;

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
            poly->x1 = INFO_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y1 = INFO_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x0 = INFO_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y0 = INFO_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x3 = INFO_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y3 = INFO_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x2 = INFO_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y2 = INFO_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        } else {
            poly->x0 = INFO_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y0 = INFO_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x1 = INFO_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y1 = INFO_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x2 = INFO_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y2 = INFO_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x3 = INFO_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y3 = INFO_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        }
        dst = (InfoPolyFT4 *)sp_NextPrim;
        *dst = *poly;
        Gfx_AddPrimAtOffsetZ(&dst->tag, sp_CurFrameBuffer + 0x10, otz, obj->depth, 0x09000000);
        sp_NextPrim += sizeof(InfoPolyFT4);
        part++;
    } while (--*count != 0);
}

#undef INFO_ROT_PROJECT

/* Project the object's sprite parts via GTE and emit POLY_FT4 primitives. */
void info_DrawSpriteParts(Obj *obj) {
    /* Scratchpad staging addresses match the original local layout. */
    GteSVec *sv = (GteSVec *)0x1F800048;
    InfoPolyFT4 *poly = (InfoPolyFT4 *)0x1F800050;
    s32 *count = (s32 *)0x1F800078;
    s32 *sxy = (s32 *)0x1F80007C;
    u32 *otTmp = (u32 *)0x1F800080;
    s32 *otz = (s32 *)0x1F800084;
    u32 *primLen = (u32 *)0x1F800088;
    u16 *frameIdx = (u16 *)0x1F80008C;
    s16 *frame;
    InfoSprPart *part;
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
    part = (InfoSprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    *primLen = 0x09000000;
    col = obj->brightness;

    do {
        poly->code = 0x2D;
        poly->r0 = col;
        poly->g0 = col;
        poly->b0 = col;
        poly->code &= 0xFC;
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
            poly->tpage = obj->tpage + part->tpage;
            break;
        case 3:
            poly->x0 = (s8)part->x + *sxy;
            poly->y0 = (s8)part->y + (*sxy >> 16);
            poly->x1 = poly->x0 + part->w;
            poly->y1 = poly->y0;
            poly->x2 = poly->x0;
            poly->y2 = poly->y0 + part->h;
            poly->x3 = poly->x1;
            poly->y3 = poly->y2;
            poly->tpage = obj->tpage + part->tpage;
            poly->clut = obj->clut;
            poly->code |= 2;
            if (obj->subtype & 1) {
                poly->r0 = 0x30;
                poly->g0 = 0x30;
                poly->b0 = 0x30;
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
            InfoPolyFT4 *dst = (InfoPolyFT4 *)sp_NextPrim;
            u32 *ot;

            *dst = *poly;
            /* Keep *otz << 2 on the left so GCC preserves the original OT add order. */
            ot = (u32 *)((*otz << 2) + (u32)((u32 *)(sp_CurFrameBuffer + 0x10) + obj->depth));
            *otTmp = *ot;
            *ot = (u32)dst;
            *otTmp |= *primLen;
            dst->tag = *otTmp;
            sp_NextPrim += sizeof(InfoPolyFT4);
        }
        part++;
    } while (--*count != 0);
}

extern u16 info_areaEntries[][6];

#ifdef VERSION_EU
/* EU0 map view adds a third texture page/CLUT pair for the extra PAL strips. */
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
} InfoMapViewEU;
#define INFO_MAP_VIEW ((InfoMapViewEU *)&g_MapView)
#endif

/* Probably: draw the two-part map marker sprite at the object's position
   (shifted 32 up-left once positive), brightness unk6B, each half with its
   own texture page and CLUT from g_MapView. */
void info_MapMarker(Obj *obj) {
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
#else
        for (i = 0; i < 2; i++) {
#endif
            sprite = (OptSprite *)sp_NextPrim;
            sprite->tag.len = 4;
            sprite->code = 0x65;
            entry = info_areaEntries[i];
            sprite->x = entry[0] + x;
            sprite->y = entry[1] + y;
            sprite->u = entry[2];
            sprite->v = entry[3];
            sprite->w = entry[4];
            sprite->h = entry[5];
            sp_NextPrim += sizeof(OptSprite);
            mode = (OptTag *)sp_NextPrim;
#ifdef VERSION_EU
            switch (i) {
            case 0:
                sprite->clut = INFO_MAP_VIEW->clut0;
                SetDrawMode(mode, 0, 0, INFO_MAP_VIEW->tpage0, NULL);
                break;
            case 1:
                sprite->clut = INFO_MAP_VIEW->clut1;
                SetDrawMode(mode, 0, 0, INFO_MAP_VIEW->tpage1, NULL);
                break;
            case 2:
            case 3:
            case 4:
                sprite->clut = INFO_MAP_VIEW->clut2;
                SetDrawMode(mode, 0, 0, INFO_MAP_VIEW->tpage2, NULL);
                break;
            }
#else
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

extern u16 *sp_MapViewHeader;
extern u8 *sp_MapViewClut;
extern u16 LoadClut(void *clut, s32 x, s32 y);

/* Map screen setup (same as info2 info2_MapLoad): map header, 16 KB of cell
   flags, texture pages and CLUT. */
void info_MapLoad(void) {
    u16 *hdr = sp_MapViewHeader;
    u8 **clut;
    u8 *src;
    s32 i;

#ifdef VERSION_EU
    INFO_MAP_VIEW->w = hdr[0];
    INFO_MAP_VIEW->h = hdr[1];
    INFO_MAP_VIEW->w4 = hdr[0] >> 2;
    INFO_MAP_VIEW->h4 = hdr[1] >> 2;
    src = (u8 *)(hdr + 2);
    for (i = 0; i < 0x4000; i++) {
        info_mapCellFlags[i] = *src++;
    }
    clut = &INFO_MAP_VIEW->clutData;
    *clut = sp_MapViewClut;
    INFO_MAP_VIEW->img = sp_MapViewClut + 0x220;
    INFO_MAP_VIEW->tpage0 = GetTPage(1, 0, 0x300, 0);
    INFO_MAP_VIEW->clut0 = LoadClut(*clut + 0x14, 0x80, 0x1FE);
    INFO_MAP_VIEW->tpage1 = GetTPage(1, 0, 0x380, 0);
    INFO_MAP_VIEW->clut1 = GetClut(0x80, 0x1FE);
    INFO_MAP_VIEW->tpage2 = GetTPage(1, 0, 0x40, 0);
    INFO_MAP_VIEW->clut2 = GetClut(0x80, 0x1FE);
#else
    g_MapView.w = hdr[0];
    g_MapView.h = hdr[1];
    g_MapView.w4 = hdr[0] >> 2;
    g_MapView.h4 = hdr[1] >> 2;
    src = (u8 *)(hdr + 2);
    for (i = 0; i < 0x4000; i++) {
        info_mapCellFlags[i] = *src++;
    }
    clut = &g_MapView.clutData;
    *clut = sp_MapViewClut;
    g_MapView.img = sp_MapViewClut + 0x220;
    g_MapView.tpage0 = GetTPage(1, 0, 0x300, 0);
    g_MapView.clut0 = LoadClut(*clut + 0x14, 0x80, 0x1FE);
    g_MapView.tpage1 = GetTPage(1, 0, 0x380, 0);
    g_MapView.clut1 = GetClut(0x80, 0x1FE);
#endif
}
