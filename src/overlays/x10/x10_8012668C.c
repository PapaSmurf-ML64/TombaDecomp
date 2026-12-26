#include "common.h"

extern void *x10_actorAnims[];
extern u8 x10_triggerRects[][4];
/* Scalar views preserve the load order for animations 4, 5 and 35. */
extern u8 x10_boxAHalfW, x10_boxAW, x10_boxAHalfH, x10_boxAH;
extern u8 x10_boxBLeft, x10_boxBWidth, x10_boxBTop, x10_boxBHeight;
extern u8 x10_boxCHalfW, x10_boxCW, x10_boxCHalfH, x10_boxCH;

/* This overlay stores a halfword animation index across Obj.unkAC and the following byte. */
typedef struct {
    u8 pad[0xAC];
    s16 index;
} X10Anim;

/* The event object uses a pointer at 0xA8 for its animation table. */
typedef struct {
    u8 pad[0xA8];
    void **animations;
} X10Event;

void x10_OscPlayersHeightMoveMode(Obj *, s32);

/* Run the two jumps, update the player position and start dialogues 19 through 21. */
void x10_RunTwoJumpsUpdatePlayer(Obj *obj) {
    s16 *playerX;

    switch (obj->substate2) {
    case 0:
        obj->depth = 2;
        obj->anim = ((X10Event *)obj)->animations[0];
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        if (sp_CameraX > 3200 && sp_CameraY >= -39) {
            obj->depth = -7;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.active = 5;
            g_PlayerState = 5;
            g_PlayerSubstate = 100;
            g_PlayerSubstate2 = 0;
            common_SetHudAnimAndLatch(&g_Player, 30, 0);
            g_PlayerY = -30;
            obj->originY = -30 * 65536;
            obj->timer = 60;
            obj->substate2++;
            Sound_PlayGetChannel(14);
        }
        break;
    case 2:
#ifndef VERSION_JP
        if (*(u16 *)g_PlayerAnim == 61) {
            Pad_StartVibration(0, 0, 255, 4);
        }
#endif
        if (--obj->timer == -1) {
            s32 speed;
            s32 target;
            /* Save the phase in v1, then reuse it for the vertical delta. */
            register s32 phase asm("v1");
            register s32 delta asm("v1");

            target = sp_CameraX32;
            phase = obj->substate2;
            speed = (target - obj->xRef->w) >> 15;
            obj->velX = speed;
            /* A field read keeps the camera Y load after the X speed store. */
            target = ((Fix32 *)&sp_CameraY32)->w;
            obj->substate2 = phase + 1;
            delta = target - obj->y.w;
            speed = delta >> 15;
            obj->velY = speed;
            obj->velY2 = -768;
            obj->timer = 128;
            obj->depth = -9;
            Obj_SetFacingByX(obj);
            obj->anim = ((X10Event *)obj)->animations[7];
            Anim_ReloadCountdown(obj);
        } else if (obj->timer < 30) {
            x10_OscPlayersHeightMoveMode(obj, 1);
        }
        break;
    case 3:
        x10_OscPlayersHeightMoveMode(obj, 1);
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->velY2 += 16;
        obj->y.w += obj->velY2 << 8;
        if (obj->velY2 > 0) {
            obj->substate2++;
            obj->anim = ((X10Event *)obj)->animations[8];
            Anim_ReloadCountdown(obj);
        }
        obj->timer--;
        break;
    case 4:
        x10_OscPlayersHeightMoveMode(obj, 1);
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        if (obj->velY2 < 768) {
            obj->velY2 += 16;
            obj->y.w += obj->velY2 << 8;
        }
        if (obj->timer <= 0) {
            obj->substate2++;
            /* Write X before reading camera Y. */
            *(s16 *)((u8 *)obj + 0x12) = sp_CameraX + 8;
            obj->y.h.i = sp_CameraY;
            obj->timer = 8;
        } else {
            obj->timer--;
        }
        break;
    case 5:
        x10_OscPlayersHeightMoveMode(obj, 1);
        if (--obj->timer == -1) {
            s32 targetY;
            /* Reuse v0 for the first phase increment and the launch values.
             * The second increment stays separate from the horizontal shift. */
            register s32 phase asm("v0");
            s32 delta;
            Fix32 *position;
            s32 startX;
            register s32 value asm("v0");
            s32 next;

            targetY = -120 * 65536;
            phase = obj->substate2;
            delta = obj->y.w;
            position = obj->xRef;
            phase++;
            delta = targetY - delta;
            obj->substate2 = phase;
            startX = position->w;
            value = delta >> 15;
            obj->velY = value;
            value = -1280;
            obj->velY2 = value;
            value = 128;
            obj->timer = value;
            value = 1;
            obj->dirFlags = value;
            value = 3150 * 65536;
            next = obj->substate2;
            value -= startX;
            next++;
            value >>= 15;
            obj->velX = value;
            obj->substate2 = next;
            obj->anim = ((X10Event *)obj)->animations[7];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 6:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->velY2 += 24;
        obj->y.w += obj->velY2 << 8;
        g_Player.x.h.i = obj->x.h.i - 8;
        g_Player.y.h.i = obj->y.h.i;
        if (obj->velY2 > 0) {
            obj->substate2++;
            obj->anim = ((X10Event *)obj)->animations[8];
            Anim_ReloadCountdown(obj);
        }
        obj->timer--;
        break;
    case 7:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->velY2 += 24;
        obj->y.w += obj->velY2 << 8;
        g_Player.x.h.i = obj->x.h.i - 8;
        g_Player.y.h.i = obj->y.h.i;
        if (obj->velY2 > 1024) {
            obj->substate2++;
        }
        break;
    case 8:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY2 << 8;
        playerX = &g_PlayerX;
        *playerX = obj->x.h.i - 8;
        g_Player.y.h.i = obj->y.h.i;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->substate2++;
            obj->anim = ((X10Event *)obj)->animations[9];
            Anim_ReloadCountdown(obj);
            obj->timer = 10;
            g_PlayerDirFlags = 0;
            *playerX -= 4;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        break;
    case 9:
        if (--obj->timer == -1) {
            s16 *x = &g_PlayerX;
            *x -= 4;
            obj->substate2++;
            Obj_SetFacingByX(obj);
            obj->anim = ((X10Event *)obj)->animations[4];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 10:
        if (Anim_Tick(obj)) {
            s16 *x = &g_PlayerX;
            *x -= 2;
            obj->depth = -7;
            obj->substate2++;
        }
        break;
    case 11:
        obj->anim = ((X10Event *)obj)->animations[5];
        Anim_ReloadCountdown(obj);
        {
            s16 *x = &g_PlayerX;
            *x -= 2;
        }
        Obj_SetFacingByX(obj);
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 19, &obj->x);
        break;
    case 12:
    case 14:
    case 18:
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 13:
        obj->parent = Text_CreateDefault(2, 20, &obj->x);
        obj->substate2++;
        break;
    case 15:
        Audio_StartUncachedEntry(64, 0, 0);
        obj->timer = 360;
        obj->substate2++;
        break;
    case 17:
        obj->parent = Text_CreateDefault(2, 21, &obj->x);
        obj->substate2++;
        break;
    case 19:
        Inventory_Add(159, 1, 1);
        obj->timer = 80;
        obj->substate2++;
        break;
    case 16:
    case 20:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 21:
        g_X10CameraEventPhase = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_Player.active = 1;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate++;
        obj->substate2 = 0;
        break;
    }
}

/* Handle contact and dialogue triggers, then release the player when the dialogue ends. */
void x10_HandleContactDialogTriggersRelease(Obj *obj) {
    u8 *trigger;
    Obj *dialogue;

    switch (obj->substate2) {
    case 0:
        obj->onFlaggedCell = 0;
        obj->substate2++;
        obj->anim = ((X10Event *)obj)->animations[4];
        Anim_ReloadCountdown(obj);
        if (g_X10CameraEventPhase >= 2) {
            obj->substate = 2;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->parent = Text_CreateDefault(2, 20, &obj->x);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = ((X10Event *)obj)->animations[5];
            Anim_ReloadCountdown(obj);
        } else {
            trigger = &g_ItemUseActive;
            if (*trigger) {
                if (g_ActiveItemId == 3) {
                    *trigger = 0;
                    obj->substate2++;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                    Obj_SetFacingByX(obj);
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_PlayerDirFlags = 1 - obj->dirFlags;
                    obj->parent = Text_CreateDefault(2, 22, &obj->x);
                    obj->anim = ((X10Event *)obj)->animations[5];
                    Anim_ReloadCountdown(obj);
                } else if (g_ActiveItemId == 139) {
                    *trigger = 0;
                    Inventory_Remove(139, 1);
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                    obj->substate = 2;
                    obj->substate2 = 3;
                    g_X10CameraEventPhase = 2;
                }
            }
        }
        break;
    case 2:
        Anim_Tick(obj);
        dialogue = obj->parent;
        if (dialogue->state == 2) {
            dialogue->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2 = 0;
        }
        break;
    }
    if (sp_CameraX > 3210) {
        g_PlayerX = 3210;
    }
}

/* Start dialogue on contact or set a timer between dialogues 23 and 24. */
void x10_StartDialogOnContactSet(Obj *obj) {
    u8 *trigger;
    Obj *dialogue;

    switch (obj->substate2) {
    case 0:
        obj->onFlaggedCell = 0;
        obj->substate2++;
        obj->anim = ((X10Event *)obj)->animations[4];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            Obj_SetFacingByX(obj);
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_PlayerDirFlags = 1 - obj->dirFlags;
            obj->parent = Text_CreateDefault(2, 24, &obj->x);
            obj->anim = ((X10Event *)obj)->animations[5];
            Anim_ReloadCountdown(obj);
            g_X10CameraEventPhase = 3;
        } else {
            trigger = &g_ItemUseActive;
            if (*trigger && g_ActiveItemId == 3) {
                *trigger = 0;
                obj->substate2++;
                g_InputLocked = 1;
                g_EventLocked = 1;
                Obj_SetFacingByX(obj);
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerDirFlags = 1 - obj->dirFlags;
                obj->parent = Text_CreateDefault(2, 22, &obj->x);
                obj->anim = ((X10Event *)obj)->animations[5];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 2:
        Anim_Tick(obj);
        dialogue = obj->parent;
        if (dialogue->state == 2) {
            dialogue->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2 = 0;
        }
        break;
    case 3:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_PlayerDirFlags = 1 - obj->dirFlags;
        obj->parent = Text_CreateDefault(2, 23, &obj->x);
        obj->anim = ((X10Event *)obj)->animations[5];
        Anim_ReloadCountdown(obj);
        break;
    case 4:
        Anim_Tick(obj);
        dialogue = obj->parent;
        if (dialogue->state == 2) {
            dialogue->state = 3;
            obj->substate2++;
        }
        break;
    case 5:
        Audio_InvalidateAndRestart(64, 0);
        obj->timer = 360;
        obj->substate2++;
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->parent = Text_CreateDefault(2, 24, &obj->x);
            obj->anim = ((X10Event *)obj)->animations[5];
            Anim_ReloadCountdown(obj);
            g_X10CameraEventPhase = 3;
            obj->substate2 = 2;
        }
        break;
    }
}

extern u8 g_FlagInitState;
extern s16 x10_eventTextIds[];
/* Move the player through the dialogue sequence and request a stage transition. */
void x10_MovePlayerDialogSeqRequest(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->anim = ((X10Event *)obj)->animations[0];
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        sp_CamPosY = -300;
        /* fall through */
    case 1:
        if (sp_CameraY >= -233) {
#ifdef VERSION_JP
            g_InputLocked = 1;
#endif
            g_EventLocked = 1;
            g_Player.active = 5;
            g_PlayerState = 5;
            g_PlayerSubstate = 100;
            g_PlayerSubstate2 = 0;
            common_SetHudAnimAndLatch(&g_Player, 30, 0);
            g_PlayerY = -210;
            obj->originY = -210 * 65536;
#ifndef VERSION_JP
            obj->eventFlag = 0;
#endif
            obj->timer = 60;
            obj->substate2++;
            g_X10CameraEventPhase = 4;
        }
        break;
    case 2:
        x10_OscPlayersHeightMoveMode(obj, 1);
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 3:
        x10_OscPlayersHeightMoveMode(obj, 1);
        obj->anim = ((X10Event *)obj)->animations[5];
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 25, &obj->x);
        break;
    case 4:
        x10_OscPlayersHeightMoveMode(obj, 1);
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 5:
        x10_OscPlayersHeightMoveMode(obj, 1);
        common_SetHudAnimAndLatch(&g_Player, 71, 0);
#ifdef VERSION_JP
        g_Player.y.h.i -= 18;
#else
        obj->eventFlag = 0;
        g_Player.y.h.i = -226;
#endif
        g_PlayerDirFlags = 0;
        obj->originY = g_Player.y.w;
        obj->originX = g_Player.xRef->h.i;
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 26, &obj->x);
        break;
    case 6:
#ifdef VERSION_JP
        x10_OscPlayersHeightMoveMode(obj, 2);
#else
        x10_OscPlayersHeightMoveMode(obj, 4);
#endif
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 7:
#ifdef VERSION_JP
        x10_OscPlayersHeightMoveMode(obj, 4);
#else
        x10_OscPlayersHeightMoveMode(obj, 2);
#endif
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, x10_eventTextIds[g_FlagInitState], &obj->x);
        break;
    case 8:
#ifdef VERSION_JP
        x10_OscPlayersHeightMoveMode(obj, 4);
#else
        x10_OscPlayersHeightMoveMode(obj, 2);
#endif
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 9:
        x10_OscPlayersHeightMoveMode(obj, 3);
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 35, &obj->x);
        break;
    case 10:
        x10_OscPlayersHeightMoveMode(obj, 3);
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 11:
        x10_OscPlayersHeightMoveMode(obj, 2);
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 36, &obj->x);
        break;
    case 12:
        x10_OscPlayersHeightMoveMode(obj, 2);
        {
            Obj *dialogue;

            Anim_Tick(obj);
            dialogue = obj->parent;
            if (dialogue->state == 2) {
                dialogue->state = 3;
                obj->substate2++;
            }
        }
        break;
    case 13:
        x10_OscPlayersHeightMoveMode(obj, 3);
        {
            u32 *flags = &g_AbilityFlags;
            *flags |= 8;
        }
        Audio_InvalidateAndRestart(8, 0);
        obj->timer = 360;
        obj->substate2++;
        break;
    case 14:
        x10_OscPlayersHeightMoveMode(obj, 3);
        if (--obj->timer == -1) {
            g_NextStage = 10;
            g_NextEntry = 3;
            g_NextArea = 0;
            g_GameState.areaTransitionState = 3;
            g_CameraTransitionFlag = 0;
            obj->substate2++;
        }
        break;
    case 15:
#ifdef VERSION_JP
        x10_OscPlayersHeightMoveMode(obj, 2);
#else
        x10_OscPlayersHeightMoveMode(obj, 4);
#endif
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

extern void *x10_eventAnims[];

/* Initialize the event object and dispatch its four phases. */
void x10_InitEventObjDispatchFour(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_EvICantSwim == 255 || g_X10CameraEventPhase == 4) {
            obj->state = 3;
            break;
        }
        /* Keep the initialization stores ahead of the event flag reload. */
        do {
            obj->active = 2;
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 16;
            /* Raw halfword accesses keep both stores before the scratchpad load. */
            *(s16 *)((u8 *)obj + 0x72) = 32;
            *(s16 *)((u8 *)obj + 0x2E) = 1;
            obj->model = *(s32 *)0x1F8002E0;
            obj->tpage = 11;
            obj->renderFlags = 0;
            obj->scriptControl = 0;
            obj->drawMode = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            ((X10Event *)obj)->animations = x10_eventAnims;
            obj->eventFlag = 0;
            obj->state++;
        } while (0);
        if (g_X10CameraEventPhase) {
            if (!g_Area) {
                obj->substate = 1;
                obj->x.h.i = 3172;
                obj->y.h.i = -109;
                obj->dirFlags = 1;
                obj->depth = -7;
            } else {
                obj->substate = 3;
#ifndef VERSION_JP
                g_InputLocked = 1;
#endif
            }
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x10_RunTwoJumpsUpdatePlayer(obj);
            break;
        case 1:
            x10_HandleContactDialogTriggersRelease(obj);
            break;
        case 2:
            x10_StartDialogOnContactSet(obj);
            break;
        case 3:
            x10_MovePlayerDialogSeqRequest(obj);
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Jump toward the target, then bounce in place with periodic sounds. */
void x10_JumpTowardTargetBounceIn(Obj *obj) {
    s32 onGround;
    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        obj->substate2++;
        /* Scalar velocity stores keep the scratchpad reads in axis order. */
        *(s16 *)((u8 *)obj + 0x80) = ((obj->animIndex << 16) - obj->xRef->w) >> 15;
        *(s16 *)((u8 *)obj + 0x82) = (*(s32 *)0x1F80016C - obj->y.w) >> 15;
        *(s16 *)((u8 *)obj + 0x7C) = (*(s32 *)0x1F800170 - obj->xRef2->w) >> 15;
        *(s16 *)((u8 *)obj + 0x7E) = -1536;
        if (obj->xRef2->h.i == *(s16 *)0x1F800172) {
            if (sp_LoopIdx & 1) {
                s16 left = x10_triggerRects[11][0];
                s16 width = x10_triggerRects[11][1];
                s16 top = x10_triggerRects[11][2];
                s16 height = x10_triggerRects[11][3];

                ((X10Anim *)obj)->index = 11;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[11];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[17][0];
                s16 width = x10_triggerRects[17][1];
                s16 top = x10_triggerRects[17][2];
                s16 height = x10_triggerRects[17][3];

                ((X10Anim *)obj)->index = 17;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[17];
                Anim_ReloadCountdown(obj);
            }
        } else if (obj->xRef2->h.i > *(s16 *)0x1F800172) {
            s16 left = x10_triggerRects[13][0];
            s16 width = x10_triggerRects[13][1];
            s16 top = x10_triggerRects[13][2];
            s16 height = x10_triggerRects[13][3];

            ((X10Anim *)obj)->index = 13;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[13];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[9][0];
            s16 width = x10_triggerRects[9][1];
            s16 top = x10_triggerRects[9][2];
            s16 height = x10_triggerRects[9][3];

            ((X10Anim *)obj)->index = 9;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[9];
            Anim_ReloadCountdown(obj);
        }
        /* fall through */
    case 1:
        if (Anim_Tick(obj)) {
            obj->timer = 112;
            obj->substate2++;
            if (obj->inView && (sp_LoopIdx & 3)) {
                Sound_PlayGetChannel(164);
            }
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->xRef2->w += obj->velX2 << 8;
        obj->velY2 += 32;
        obj->y.w += obj->velY2 << 8;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        obj->timer--;
        break;
    case 3:
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->xRef2->w += obj->velX2 << 8;
        if (obj->velY2 < 1536) {
            obj->velY2 += 32;
            obj->y.w += obj->velY2 << 8;
        }
        if (obj->timer <= 0) {
            obj->y.w += obj->velY2 << 8;
            {
                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                    onGround = 1;
                } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                    obj->hitFlag = 0;
                    onGround = 1;
                } else {
                    onGround = 0;
                }
            }
            if (onGround) {
                obj->substate2++;
            }
        } else {
            obj->timer--;
        }
        break;
    case 4:
        Obj_SetFacingByX(obj);
        obj->substate2++;
        obj->velY = -1024;
        obj->originY = obj->y.h.i;
        switch (sp_LoopIdx & 3) {
        case 0:
            ((X10Anim *)obj)->index = 19;
            break;
        case 1:
            ((X10Anim *)obj)->index = 38;
            break;
        case 2:
            ((X10Anim *)obj)->index = 26;
            break;
        case 3:
            ((X10Anim *)obj)->index = 21;
            break;
        }
        {
            s16 animation = ((X10Anim *)obj)->index;
            u8 *bounds = x10_triggerRects[animation];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            ((X10Anim *)obj)->index = animation;
            obj->anim = x10_actorAnims[animation];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 5:
        Anim_Tick(obj);
        obj->velY += 48;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0 && obj->y.h.i > obj->originY) {
            /* Commit the height before reloading the animation index. */
            do {
                obj->y.h.i = obj->originY;
            } while (0);
            obj->velY = -1024;
            if (((X10Anim *)obj)->index == 38) {
                /* GCC otherwise reuses the comparison value instead of reloading 38 in v0. */
                register s16 index __asm__("$2") = 38;
                s16 left = x10_triggerRects[38][0];
                s16 width = x10_triggerRects[38][1];
                s16 top = x10_triggerRects[38][2];
                s16 height = x10_triggerRects[38][3];

                ((X10Anim *)obj)->index = index;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[38];
                Anim_ReloadCountdown(obj);
            }
        }
        if (!((sp_FrameCount + sp_LoopIdx) & 31)) {
            switch (obj->variant & 3) {
            case 0:
                Sound_PlayGetChannel(168);
                break;
            case 1:
                Sound_PlayGetChannel(169);
                break;
            case 2:
                Sound_PlayGetChannel(170);
                break;
            case 3:
                Sound_PlayGetChannel(171);
                break;
            }
        }
        break;
    }
}

/* Raise the sprite and check for a nearby target every fourth tick. */
void x10_RaiseSpriteCheckTargetFourth(Obj *obj) {
    s32 inRange;
    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        obj->timer = 8;
        obj->substate2++;
        if (obj->animSelect) {
            s16 left = x10_triggerRects[29][0];
            s16 width = x10_triggerRects[29][1];
            s16 top = x10_triggerRects[29][2];
            s16 height = x10_triggerRects[29][3];

            ((X10Anim *)obj)->index = 29;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[29];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[19][0];
            s16 width = x10_triggerRects[19][1];
            s16 top = x10_triggerRects[19][2];
            s16 height = x10_triggerRects[19][3];

            ((X10Anim *)obj)->index = 19;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[19];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        obj->y.h.i -= 2;
        if (--obj->timer == 0) {
            obj->active = 1;
            obj->y.h.i += 8;
            if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
            }
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (!((sp_FrameCount + sp_LoopIdx) & 3)) {
            Obj_SetFacingByX(obj);
            {
                u16 offset;
                s32 width = 192;

                offset = sp_CameraZ - obj->xRef2->h.i + 45;
                if (offset > 90) {
                    inRange = 0;
                } else {
                    offset = sp_CameraX - obj->xRef->h.i + 96;
                    if (offset > width) {
                        inRange = 0;
                    } else {
                        offset = sp_CameraY - obj->y.h.i + 96;
                        inRange = offset <= width;
                    }
                }
            }
            if (inRange) {
                obj->substate++;
                obj->substate2 = 0;
            }
        }
        break;
    case 3:
        Obj_SetFacingByX(obj);
        obj->substate2 = 2;
        if (obj->animSelect) {
            s16 left = x10_triggerRects[29][0];
            s16 width = x10_triggerRects[29][1];
            s16 top = x10_triggerRects[29][2];
            s16 height = x10_triggerRects[29][3];

            ((X10Anim *)obj)->index = 29;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[29];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[19][0];
            s16 width = x10_triggerRects[19][1];
            s16 top = x10_triggerRects[19][2];
            s16 height = x10_triggerRects[19][3];

            ((X10Anim *)obj)->index = 19;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[19];
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

/* Raise the sprite for eight frames and test for contact before advancing. */
void x10_RaiseSpriteEightFramesTest(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        obj->timer = 8;
        obj->substate2++;
        if (obj->animSelect) {
            s16 left = x10_triggerRects[29][0];
            s16 width = x10_triggerRects[29][1];
            s16 top = x10_triggerRects[29][2];
            s16 height = x10_triggerRects[29][3];

            ((X10Anim *)obj)->index = 29;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[29];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[19][0];
            s16 width = x10_triggerRects[19][1];
            s16 top = x10_triggerRects[19][2];
            s16 height = x10_triggerRects[19][3];

            ((X10Anim *)obj)->index = 19;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[19];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        obj->y.h.i -= 2;
        if (--obj->timer == 0) {
            obj->active = 1;
            obj->y.h.i += 8;
            if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
            }
            obj->substate++;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 x10_randTimerShort[], x10_randTimerLong[];

/* Alternate pauses and sideways steps until a nearby target starts the next phase. */
void x10_AltPausesSidewaysStepsTarget(Obj *obj) {
    s32 inRange;
    switch (obj->substate2) {
    case 0:
        obj->eventFlag = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        obj->limitY = obj->dirFlags;
        obj->timer = x10_randTimerShort[Rand() & 7];
        if (obj->animSelect) {
            s16 left = x10_triggerRects[1][0];
            s16 width = x10_triggerRects[1][1];
            s16 top = x10_triggerRects[1][2];
            s16 height = x10_triggerRects[1][3];

            ((X10Anim *)obj)->index = 1;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[1];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[22][0];
            s16 width = x10_triggerRects[22][1];
            s16 top = x10_triggerRects[22][2];
            s16 height = x10_triggerRects[22][3];

            ((X10Anim *)obj)->index = 22;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[22];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Obj_SetFacingByX(obj);
        if (--obj->timer == -1) {
            obj->timer = 120;
            if (Rand() & 1) {
                if (obj->animSelect) {
                    s16 left = x10_triggerRects[1][0];
                    s16 width = x10_triggerRects[1][1];
                    s16 top = x10_triggerRects[1][2];
                    s16 height = x10_triggerRects[1][3];

                    ((X10Anim *)obj)->index = 1;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[1];
                    Anim_ReloadCountdown(obj);
                } else {
                    s16 left = x10_triggerRects[0][0];
                    s16 width = x10_triggerRects[0][1];
                    s16 top = x10_triggerRects[0][2];
                    s16 height = x10_triggerRects[0][3];

                    ((X10Anim *)obj)->index = 0;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[0];
                    Anim_ReloadCountdown(obj);
                }
                obj->substate2 = 3;
            } else {
                obj->limitY = 1 - obj->dirFlags;
                if (obj->animSelect) {
                    s16 left = x10_triggerRects[37][0];
                    s16 width = x10_triggerRects[37][1];
                    s16 top = x10_triggerRects[37][2];
                    s16 height = x10_triggerRects[37][3];

                    ((X10Anim *)obj)->index = 37;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[37];
                    Anim_ReloadCountdown(obj);
                } else {
                    s16 left = x10_triggerRects[36][0];
                    s16 width = x10_triggerRects[36][1];
                    s16 top = x10_triggerRects[36][2];
                    s16 height = x10_triggerRects[36][3];

                    ((X10Anim *)obj)->index = 36;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[36];
                    Anim_ReloadCountdown(obj);
                }
                obj->substate2 = 4;
            }
        }
        break;
    case 3:
        Obj_SetFacingByX(obj);
        Anim_Tick(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= 32768;
        } else {
            obj->xRef->w += 32768;
            if (obj->xRef->h.i > 2920) {
                obj->xRef->h.i = 2920;
            }
        }
        if (--obj->timer == -1) {
            obj->substate2 = 1;
        } else {
            s32 blocked;

            if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
                blocked = 1;
            } else {
                s16 direction = obj->dirFlags;
                s16 distance = 16;

                if (direction & 1) {
                    distance = -16;
                }
                blocked = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, direction) != 0;
            }
            if (blocked) {
                obj->substate2 = 1;
            }
        }
        break;
    case 4:
        Obj_SetFacingByX(obj);
        obj->limitY = 1 - obj->dirFlags;
        Anim_Tick(obj);
        if (obj->limitY) {
            obj->xRef->w -= 32768;
        } else {
            obj->xRef->w += 32768;
            if (obj->xRef->h.i > 2920) {
                obj->xRef->h.i = 2920;
            }
        }
        if (--obj->timer == -1) {
            obj->substate2 = 1;
        } else {
            s16 direction = obj->limitY;
            s16 distance = 16;

            if (direction & 1) {
                distance = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, direction)) {
                obj->substate2 = 1;
            }
        }
        break;
    }
    obj->y.h.i += 2;
    if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
        obj->hitFlag = 0;
    }
    if (!obj->eventFlag) {
        if (!((sp_FrameCount + sp_LoopIdx) & 3)) {
            u16 offset;
            s32 width;
            s32 height;
            /* Narrow the X offset in v0 and compare in v1 so the
               width can reuse v0. */
            register s32 horizontal asm("v1");
            register u16 x asm("v0");

            offset = sp_CameraZ - obj->xRef2->h.i + 45;
            if (offset > 90) {
                inRange = 0;
            } else {
                x = sp_CameraX - obj->xRef->h.i + 72;
                horizontal = x;
                width = 144;
                if (horizontal > width) {
                    inRange = 0;
                } else {
                    offset = sp_CameraY - obj->y.h.i + 128;
                    height = 256;
                    inRange = offset <= height;
                }
            }
            if (inRange) {
                obj->eventFlag = 1;
                obj->timer2 = x10_randTimerLong[Rand() & 15];
            }
        }
    } else if (--obj->timer2 == -1) {
        obj->substate++;
        obj->substate2 = 0;
    }
}

extern u8 x10_randChanceTableA[];

/* Jump in place and choose a new delay or return to walking after landing. */
void x10_JumpInPlaceChooseDelay(Obj *obj) {
    s32 inRange;
    s32 onGround;
    Obj_SetFacingByX(obj);
    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->substate2++;
        if (obj->animSelect) {
            s16 left = x10_triggerRects[15][0];
            s16 width = x10_triggerRects[15][1];
            s16 top = x10_triggerRects[15][2];
            s16 height = x10_triggerRects[15][3];

            ((X10Anim *)obj)->index = 15;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[15];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[11][0];
            s16 width = x10_triggerRects[11][1];
            s16 top = x10_triggerRects[11][2];
            s16 height = x10_triggerRects[11][3];

            ((X10Anim *)obj)->index = 11;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[11];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        if (Anim_Tick(obj)) {
            if (obj->inView) {
                Sound_PlayGetChannel(164);
            }
            obj->groundState = 1;
            obj->velY = -1024;
            obj->substate2++;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[16][0];
                s16 width = x10_triggerRects[16][1];
                s16 top = x10_triggerRects[16][2];
                s16 height = x10_triggerRects[16][3];

                ((X10Anim *)obj)->index = 16;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[16];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[12][0];
                s16 width = x10_triggerRects[12][1];
                s16 top = x10_triggerRects[12][2];
                s16 height = x10_triggerRects[12][3];

                ((X10Anim *)obj)->index = 12;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[12];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 2:
        obj->velY += 32;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 3:
        obj->velY += 32;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                onGround = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
                onGround = 1;
            } else {
                onGround = 0;
            }
        }
        if (onGround) {
            obj->groundState = 0;
            obj->substate2++;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[15][0];
                s16 width = x10_triggerRects[15][1];
                s16 top = x10_triggerRects[15][2];
                s16 height = x10_triggerRects[15][3];

                ((X10Anim *)obj)->index = 15;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[15];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[11][0];
                s16 width = x10_triggerRects[11][1];
                s16 top = x10_triggerRects[11][2];
                s16 height = x10_triggerRects[11][3];

                ((X10Anim *)obj)->index = 11;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[11];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 4:
        if (Anim_Tick(obj)) {
            u16 offset;
            s32 width;
            s32 height;
            /* Narrow the X offset in v0 and compare in v1 so the
               width can reuse v0. */
            register s32 horizontal asm("v1");
            register u16 x asm("v0");

            offset = sp_CameraZ - obj->xRef2->h.i + 45;
            if (offset > 90) {
                inRange = 0;
            } else {
                x = sp_CameraX - obj->xRef->h.i + 72;
                horizontal = x;
                width = 144;
                if (horizontal > width) {
                    inRange = 0;
                } else {
                    offset = sp_CameraY - obj->y.h.i + 128;
                    height = 256;
                    inRange = offset <= height;
                }
            }
            if (!inRange) {
                obj->substate = 1;
                obj->substate2 = 0;
            } else if (Rand() & 1) {
                obj->timer = x10_randTimerLong[Rand() & 15];
                if (!obj->timer) {
                    if (obj->inView) {
                        Sound_PlayGetChannel(164);
                    }
                    obj->groundState = 1;
                    obj->substate2 = 2;
                    obj->velY = -1024;
                    if (obj->animSelect) {
                        s16 left = x10_triggerRects[16][0];
                        s16 width = x10_triggerRects[16][1];
                        s16 top = x10_triggerRects[16][2];
                        s16 height = x10_triggerRects[16][3];

                        ((X10Anim *)obj)->index = 16;
                        obj->boxHalfW = left;
                        obj->boxW = width;
                        obj->boxHalfH = top;
                        obj->boxH = height;
                        obj->anim = x10_actorAnims[16];
                        Anim_ReloadCountdown(obj);
                    } else {
                        s16 left = x10_triggerRects[12][0];
                        s16 width = x10_triggerRects[12][1];
                        s16 top = x10_triggerRects[12][2];
                        s16 height = x10_triggerRects[12][3];

                        ((X10Anim *)obj)->index = 12;
                        obj->boxHalfW = left;
                        obj->boxW = width;
                        obj->boxHalfH = top;
                        obj->boxH = height;
                        obj->anim = x10_actorAnims[12];
                        Anim_ReloadCountdown(obj);
                    }
                } else {
                    obj->substate2 = 5;
                    if (obj->animSelect) {
                        s16 left = x10_triggerRects[1][0];
                        s16 width = x10_triggerRects[1][1];
                        s16 top = x10_triggerRects[1][2];
                        s16 height = x10_triggerRects[1][3];

                        ((X10Anim *)obj)->index = 1;
                        obj->boxHalfW = left;
                        obj->boxW = width;
                        obj->boxHalfH = top;
                        obj->boxH = height;
                        obj->anim = x10_actorAnims[1];
                        Anim_ReloadCountdown(obj);
                    } else {
                        s16 left = x10_triggerRects[22][0];
                        s16 width = x10_triggerRects[22][1];
                        s16 top = x10_triggerRects[22][2];
                        s16 height = x10_triggerRects[22][3];

                        ((X10Anim *)obj)->index = 22;
                        obj->boxHalfW = left;
                        obj->boxW = width;
                        obj->boxHalfH = top;
                        obj->boxH = height;
                        obj->anim = x10_actorAnims[22];
                        Anim_ReloadCountdown(obj);
                    }
                }
            } else {
                obj->timer = x10_randTimerShort[Rand() & 7];
                obj->substate2 = 6;
                if (obj->animSelect) {
                    s16 left = x10_triggerRects[1][0];
                    s16 width = x10_triggerRects[1][1];
                    s16 top = x10_triggerRects[1][2];
                    s16 height = x10_triggerRects[1][3];

                    ((X10Anim *)obj)->index = 1;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[1];
                    Anim_ReloadCountdown(obj);
                } else {
                    s16 left = x10_triggerRects[22][0];
                    s16 width = x10_triggerRects[22][1];
                    s16 top = x10_triggerRects[22][2];
                    s16 height = x10_triggerRects[22][3];

                    ((X10Anim *)obj)->index = 22;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[22];
                    Anim_ReloadCountdown(obj);
                }
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->groundState = 0;
            obj->substate2 = 1;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[15][0];
                s16 width = x10_triggerRects[15][1];
                s16 top = x10_triggerRects[15][2];
                s16 height = x10_triggerRects[15][3];

                ((X10Anim *)obj)->index = 15;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[15];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[11][0];
                s16 width = x10_triggerRects[11][1];
                s16 top = x10_triggerRects[11][2];
                s16 height = x10_triggerRects[11][3];

                ((X10Anim *)obj)->index = 11;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[11];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            u16 offset;
            s32 width;
            s32 height;
            /* Narrow the X offset in v0 and compare in v1 so the
               width can reuse v0. */
            register s32 horizontal asm("v1");
            register u16 x asm("v0");

            offset = sp_CameraZ - obj->xRef2->h.i + 45;
            if (offset > 90) {
                inRange = 0;
            } else {
                x = sp_CameraX - obj->xRef->h.i + 72;
                horizontal = x;
                width = 144;
                if (horizontal > width) {
                    inRange = 0;
                } else {
                    offset = sp_CameraY - obj->y.h.i + 128;
                    height = 256;
                    inRange = offset <= height;
                }
            }
            if (!inRange || x10_randChanceTableA[Rand() & 7] == 1) {
                obj->substate = 1;
                obj->substate2 = 0;
            } else {
                obj->groundState = 0;
                obj->substate2 = 1;
                if (obj->animSelect) {
                    s16 left = x10_triggerRects[15][0];
                    s16 width = x10_triggerRects[15][1];
                    s16 top = x10_triggerRects[15][2];
                    s16 height = x10_triggerRects[15][3];

                    ((X10Anim *)obj)->index = 15;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[15];
                    Anim_ReloadCountdown(obj);
                } else {
                    s16 left = x10_triggerRects[11][0];
                    s16 width = x10_triggerRects[11][1];
                    s16 top = x10_triggerRects[11][2];
                    s16 height = x10_triggerRects[11][3];

                    ((X10Anim *)obj)->index = 11;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[11];
                    Anim_ReloadCountdown(obj);
                }
            }
        }
        break;
    }
}

extern u8 x10_randChanceTableB[];

/* Choose a high or low jump after landing and check the target range after a low jump. */
void x10_ChooseHighLowJumpLanding(Obj *obj) {
    s32 inRange;
    s32 onGround;
    Obj_SetFacingByX(obj);
    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->substate2++;
        if (obj->animSelect) {
            s16 left = x10_triggerRects[15][0];
            s16 width = x10_triggerRects[15][1];
            s16 top = x10_triggerRects[15][2];
            s16 height = x10_triggerRects[15][3];

            ((X10Anim *)obj)->index = 15;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[15];
            Anim_ReloadCountdown(obj);
        } else {
            s16 left = x10_triggerRects[11][0];
            s16 width = x10_triggerRects[11][1];
            s16 top = x10_triggerRects[11][2];
            s16 height = x10_triggerRects[11][3];

            ((X10Anim *)obj)->index = 11;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[11];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        if (Anim_Tick(obj)) {
            if (obj->inView) {
                Sound_PlayGetChannel(164);
            }
            obj->groundState = 1;
            obj->velY = -2304;
            obj->substate2++;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[16][0];
                s16 width = x10_triggerRects[16][1];
                s16 top = x10_triggerRects[16][2];
                s16 height = x10_triggerRects[16][3];

                ((X10Anim *)obj)->index = 16;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[16];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[12][0];
                s16 width = x10_triggerRects[12][1];
                s16 top = x10_triggerRects[12][2];
                s16 height = x10_triggerRects[12][3];

                ((X10Anim *)obj)->index = 12;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[12];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 2:
        obj->velY += 80;
        obj->y.w += obj->velY << 8;
        if (obj->velY > -256) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->velY += 16;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 4:
        obj->velY += 16;
        if (obj->velY > 256) {
            obj->substate2++;
        }
        obj->y.w += obj->velY << 8;
        {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                onGround = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
                onGround = 1;
            } else {
                onGround = 0;
            }
        }
        if (onGround) {
            obj->groundState = 0;
            obj->substate2 = 6;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[15][0];
                s16 width = x10_triggerRects[15][1];
                s16 top = x10_triggerRects[15][2];
                s16 height = x10_triggerRects[15][3];

                ((X10Anim *)obj)->index = 15;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[15];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[11][0];
                s16 width = x10_triggerRects[11][1];
                s16 top = x10_triggerRects[11][2];
                s16 height = x10_triggerRects[11][3];

                ((X10Anim *)obj)->index = 11;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[11];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 5:
        obj->velY += 80;
        if (obj->velY > 2304) {
            obj->velY = 2304;
        }
        obj->y.w += obj->velY << 8;
        {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                onGround = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
                onGround = 1;
            } else {
                onGround = 0;
            }
        }
        if (onGround) {
            obj->groundState = 0;
            obj->substate2++;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[15][0];
                s16 width = x10_triggerRects[15][1];
                s16 top = x10_triggerRects[15][2];
                s16 height = x10_triggerRects[15][3];

                ((X10Anim *)obj)->index = 15;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[15];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[11][0];
                s16 width = x10_triggerRects[11][1];
                s16 top = x10_triggerRects[11][2];
                s16 height = x10_triggerRects[11][3];

                ((X10Anim *)obj)->index = 11;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[11];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 6:
        if (Anim_Tick(obj)) {
            if (x10_randChanceTableB[Rand() & 7]) {
                obj->velY = -2304;
                obj->substate2 = 2;
            } else {
                obj->velY = -640;
                obj->substate2++;
            }
            if (obj->inView) {
                Sound_PlayGetChannel(164);
            }
            obj->groundState = 1;
            if (obj->animSelect) {
                s16 left = x10_triggerRects[16][0];
                s16 width = x10_triggerRects[16][1];
                s16 top = x10_triggerRects[16][2];
                s16 height = x10_triggerRects[16][3];

                ((X10Anim *)obj)->index = 16;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[16];
                Anim_ReloadCountdown(obj);
            } else {
                s16 left = x10_triggerRects[12][0];
                s16 width = x10_triggerRects[12][1];
                s16 top = x10_triggerRects[12][2];
                s16 height = x10_triggerRects[12][3];

                ((X10Anim *)obj)->index = 12;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[12];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 7:
        obj->velY += 64;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 8:
        obj->velY += 64;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY << 8;
        {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                onGround = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
                onGround = 1;
            } else {
                onGround = 0;
            }
        }
        if (onGround) {
            u16 offset;
            s32 width = 192;

            offset = sp_CameraZ - obj->xRef2->h.i + 45;
            if (offset > 90) {
                inRange = 0;
            } else {
                offset = sp_CameraX - obj->xRef->h.i + 96;
                if (offset > width) {
                    inRange = 0;
                } else {
                    offset = sp_CameraY - obj->y.h.i + 96;
                    inRange = offset <= width;
                }
            }
            if (!inRange) {
                obj->groundState = 0;
                obj->substate = 0;
                obj->substate2 = 3;
            } else {
                obj->groundState = 0;
                obj->substate2 = 1;
                if (obj->animSelect) {
                    s16 left = x10_triggerRects[15][0];
                    s16 width = x10_triggerRects[15][1];
                    s16 top = x10_triggerRects[15][2];
                    s16 height = x10_triggerRects[15][3];

                    ((X10Anim *)obj)->index = 15;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[15];
                    Anim_ReloadCountdown(obj);
                } else {
                    s16 left = x10_triggerRects[11][0];
                    s16 width = x10_triggerRects[11][1];
                    s16 top = x10_triggerRects[11][2];
                    s16 height = x10_triggerRects[11][3];

                    ((X10Anim *)obj)->index = 11;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[11];
                    Anim_ReloadCountdown(obj);
                }
            }
        }
        break;
    }
}

/* Launch the object, slow its slide after landing and restore its active state. */
void x10_LaunchObjSlowSlideLanding(Obj *obj) {
    s16 frontHit;
    s32 onGround;
    switch (obj->substate2) {
    case 0:
        if (obj->subtype == 2) {
            obj->subtype = 1;
            obj->animSelect = 1;
            obj->health = 0;
        }
        Sound_PlayGetChannel(166);
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceB;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        obj->groundState = 1;
        obj->substate2++;
        {
            s16 left = x10_triggerRects[6][0];
            s16 width = x10_triggerRects[6][1];
            s16 top = x10_triggerRects[6][2];
            s16 height = x10_triggerRects[6][3];

            ((X10Anim *)obj)->index = 6;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            obj->anim = x10_actorAnims[6];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s16 distance = 16;

            if (obj->limitY & 1) {
                distance = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, obj->limitY);
        }
        obj->velY += 64;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->hitFlag = 0;
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->velY += 64;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s16 distance = 16;

            if (obj->limitY & 1) {
                distance = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, obj->limitY);
        }
        {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                onGround = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
                onGround = 1;
            } else {
                onGround = 0;
            }
        }
        if (onGround) {
            obj->groundState = 0;
            obj->velX = 384;
            obj->substate2++;
        }
        break;
    case 3:
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
            obj->hitFlag = 0;
        }
        if (obj->limitY & 1) {
            obj->xRef->w -= obj->velX << 8;
        } else {
            obj->xRef->w += obj->velX << 8;
        }
        {
            s16 distance = 16;

            if (obj->limitY & 1) {
                distance = -16;
            }
            frontHit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, obj->limitY);
        }
        if (frontHit) {
            obj->velX = 0;
        }
        obj->velX -= 32;
        if (obj->velX < 0) {
            obj->velX = 0;
            obj->timer = 240;
            obj->substate2++;
            {
                s16 left = x10_triggerRects[7][0];
                s16 width = x10_triggerRects[7][1];
                s16 top = x10_triggerRects[7][2];
                s16 height = x10_triggerRects[7][3];

                ((X10Anim *)obj)->index = 7;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[7];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
            {
                s16 left = x10_triggerRects[8][0];
                s16 width = x10_triggerRects[8][1];
                s16 top = x10_triggerRects[8][2];
                s16 height = x10_triggerRects[8][3];

                ((X10Anim *)obj)->index = 8;
                obj->boxHalfW = left;
                obj->boxW = width;
                obj->boxHalfH = top;
                obj->boxH = height;
                obj->anim = x10_actorAnims[8];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->onFlaggedCell = 0;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Launch the object, accelerate it downward and spin it according to its facing. */
void x10_LaunchObjAccelDownwardSpin(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->rot = 0;
        ((X10Anim *)obj)->index = 4;
        obj->substate2++;
        obj->dirFlags &= 1;
        obj->boxHalfW = x10_boxAHalfW;
        obj->boxW = x10_boxAW;
        obj->boxHalfH = x10_boxAHalfH;
        obj->boxH = x10_boxAH;
        obj->anim = x10_actorAnims[4];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 255;
    } else {
        obj->rot = (obj->rot - 20) & 255;
    }
}

extern u16 x10_variantTimers[];

typedef struct {
    u16 variant;
    s16 x, y, z;
    u16 type;
} X10Spawn;

/* Dispatch four object variants, handle contact and restore the spawn after a delay. */
void x10_DispatchFourObjVariantsHandle(Obj *obj) {
    s32 visible;
    X10Spawn *spawn = (X10Spawn *)((u8 *)obj + 0xB4);

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->active = 2;
            obj->substate++;
            spawn->variant = 0;
            spawn->x = obj->x.h.i;
            spawn->y = obj->y.h.i;
            spawn->z = obj->z.h.i;
            spawn->type = obj->subtype;
            /* Keep the initialization stores ahead of the model and animation loads.
             * Scalar accesses preserve the order of the rotation and mode stores. */
            do {
                obj->health = 3;
                obj->boxHalfW = 10;
                obj->boxW = 20;
                obj->boxHalfH = 32;
                obj->boxH = 58;
                obj->displayHealth = 0;
                obj->onFlaggedCell = 0;
                obj->contactState = 0;
                *(s32 *)((u8 *)obj + 0x8C) = 0;
                obj->eventFlag = 0;
                *(s16 *)((u8 *)obj + 0x1E) = 1;
                obj->renderFlags = 0;
            } while (0);
            {
                s32 model = sp_CommonSpriteModel;
                void *anim = x10_actorAnims[0];

                obj->model = model;
                obj->anim = anim;
            }
            break;
        case 1:
            switch (obj->subtype) {
            case 0:
            case 1:
            case 2:
                switch (obj->substate2) {
                case 0:
                    if (!((sp_FrameCount + sp_LoopIdx) & 3)) {
#ifdef VERSION_JP
                        {
                            if ((u16)(obj->x.h.i - sp_ViewLeft + 160) > 640) {
                                visible = 0;
                            } else {
                                visible = (u16)(sp_ViewBottom - obj->y.h.i + 112) <= 448;
                            }
                        }
#else
                        {
                            if ((u16)(obj->x.h.i - sp_ViewLeft + 224) > 768) {
                                visible = 0;
                            } else {
                                visible = (u16)(sp_ViewBottom - obj->y.h.i + 120) <= 480;
                            }
                        }
#endif
                        if (visible) {
                            obj->substate2++;
                        }
                    }
                    break;
                case 1:
                    obj->substate = 0;
                    obj->substate2 = 0;
                    obj->anim = NULL;
                    obj->animSelect = 0;
                    obj->health = 3;
                    obj->state++;
                    break;
                }
                break;
            case 3:
                switch (obj->substate2) {
                case 0:
                    obj->active = 2;
                    obj->timer = x10_variantTimers[obj->variant & 7];
                    obj->substate2++;
                    /* fall through */
                case 1:
                    if (--obj->timer == -1) {
                        obj->substate = 0;
                        obj->substate2 = 0;
                        obj->state++;
                    }
                    break;
                }
                break;
            }
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!(obj->onFlaggedCell | obj->contactState)) {
            switch (obj->subtype) {
            case 0:
                switch (obj->substate) {
                case 0:
                    x10_RaiseSpriteCheckTargetFourth(obj);
                    break;
                case 1:
                    x10_ChooseHighLowJumpLanding(obj);
                    break;
                }
                break;
            case 1:
                switch (obj->substate) {
                case 0:
                    x10_RaiseSpriteEightFramesTest(obj);
                    break;
                case 1:
                    x10_AltPausesSidewaysStepsTarget(obj);
                    break;
                case 2:
                    x10_JumpInPlaceChooseDelay(obj);
                    break;
                }
                break;
            case 2:
                switch (obj->substate) {
                case 0:
                    obj->active = 1;
                    obj->groundState = 0;
                    Obj_SetFacingByX(obj);
                    obj->boxHalfW = 10;
                    obj->boxW = 20;
                    obj->boxHalfH = 12;
                    obj->boxH = 38;
                    ((X10Anim *)obj)->index = 27;
                    obj->substate++;
                    obj->anim = x10_actorAnims[27];
                    Anim_ReloadCountdown(obj);
                    break;
                case 1:
                    if (obj->inView) {
                        Anim_Tick(obj);
                        if (!((sp_FrameCount + sp_LoopIdx) & 31)) {
                            Sound_PlayGetChannel(173);
                        }
                    }
                    break;
                }
                break;
            case 3:
                x10_JumpTowardTargetBounceIn(obj);
                break;
            }
#ifdef VERSION_JP
            {
                if ((u16)(obj->x.h.i - sp_ViewLeft + 160) > 640) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - obj->y.h.i + 112) <= 448;
                }
            }
#else
            {
                if ((u16)(obj->x.h.i - sp_ViewLeft + 224) > 768) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - obj->y.h.i + 120) <= 480;
                }
            }
#endif
            if (!visible) {
                obj->state = 3;
            }
        } else if (obj->contactState) {
            /* The byte at 0x9F counts down the horizontal shake. */
            if (!obj->pad9F[0]) {
                obj->lastAnimIndex = obj->xRef->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = Rand() & 3;
                s32 x = obj->lastAnimIndex - 2;

                obj->xRef->h.i = x + jitter;
                if (--obj->pad9F[0] == 0) {
                    obj->contactState = 0;
                    obj->xRef->h.i = obj->lastAnimIndex;
                }
            }
        } else if (!obj->animSelect && !obj->health) {
            {
                Obj *child;
                s16 index;

                obj->onFlaggedCell = 0;
                obj->animSelect = 1;
                child = Actor_AllocEffect();
                if (child) {
                    child->active = 2;
                    child->type = OBJ_EFFECT_X10_FALLING_LEAVES;
                    child->dirFlags = obj->limitY;
                    if (obj->dirFlags) {
                        child->x.h.i = obj->x.h.i - 13;
                    } else {
                        child->x.h.i = obj->x.h.i + 13;
                    }
                    child->y.h.i = obj->y.h.i - 2;
                    child->z.h.i = obj->z.h.i;
                }
                switch (((X10Anim *)obj)->index) {
                case 11:
                    index = 15;
                    break;
                case 12:
                    index = 16;
                    break;
                case 19:
                    index = 29;
                    break;
                case 0:
                case 22:
                    index = 1;
                    break;
                case 36:
                    index = 37;
                    break;
                default:
                    index = -1;
                    break;
                }
                if (index >= 0) {
                    s16 animation = index;
                    u8 *bounds = x10_triggerRects[animation];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    ((X10Anim *)obj)->index = animation;
                    obj->anim = x10_actorAnims[animation];
                    Anim_ReloadCountdown(obj);
                }
            }
        } else if (!obj->displayHealth) {
            s32 x = obj->xRef->h.i;
            s16 direction = obj->limitY;
            s32 index = ((X10Anim *)obj)->index;
            s16 left = x10_boxBLeft;
            s16 width = x10_boxBWidth;
            s16 top = x10_boxBTop;
            s16 height = x10_boxBHeight;

            obj->displayHealth = 15;
            obj->dirFlags = 1 - direction;
            obj->originY = index;
            obj->boxHalfW = left;
            obj->boxW = width;
            obj->boxHalfH = top;
            obj->boxH = height;
            ((X10Anim *)obj)->index = 5;
            obj->originX = x;
            obj->anim = x10_actorAnims[5];
            Anim_ReloadCountdown(obj);
        } else {
            Anim_Tick(obj);
            if (obj->limitY) {
                obj->originX--;
            } else {
                obj->originX++;
            }
            {
                s32 jitter = Rand() & 3;
                s32 x = obj->originX - 2;

                obj->xRef->h.i = x + jitter;
            }
            {
                s16 distance = 16;

                if (obj->limitY & 1) {
                    distance = -16;
                }
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + distance, obj->y.h.i, obj->limitY);
            }
            obj->y.h.i += 2;
            if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 26)) {
                obj->hitFlag = 0;
            }
            if (--obj->displayHealth == 0) {
                obj->onFlaggedCell = 0;
                {
                    s16 animation = obj->originY;
                    u8 *bounds = x10_triggerRects[animation];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    ((X10Anim *)obj)->index = animation;
                    obj->anim = x10_actorAnims[animation];
                    Anim_ReloadCountdown(obj);
                }
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x10_LaunchObjSlowSlideLanding(obj);
#ifdef VERSION_JP
            {
                if ((u16)(obj->x.h.i - sp_ViewLeft + 160) > 640) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - obj->y.h.i + 112) <= 448;
                }
            }
#else
            {
                if ((u16)(obj->x.h.i - sp_ViewLeft + 224) > 768) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - obj->y.h.i + 120) <= 480;
                }
            }
#endif
            if (!visible) {
                obj->state = 3;
            }
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                Sound_PlayGetChannel(167);
                obj->groundState = 0;
                obj->substate2++;
                {
                    s16 left = x10_triggerRects[3][0];
                    s16 width = x10_triggerRects[3][1];
                    s16 top = x10_triggerRects[3][2];
                    s16 height = x10_triggerRects[3][3];

                    ((X10Anim *)obj)->index = 3;
                    obj->boxHalfW = left;
                    obj->boxW = width;
                    obj->boxHalfH = top;
                    obj->boxH = height;
                    obj->anim = x10_actorAnims[3];
                    Anim_ReloadCountdown(obj);
                }
                obj->boxHalfH = 12;
                obj->boxH = 38;
                break;
            case 1:
                break;
            case 2:
                obj->substate2++;
                break;
            }
            break;
        case 2:
            x10_LaunchObjAccelDownwardSpin(obj);
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        obj->timer = 240;
        obj->fixedDepth = 0;
        obj->depth = -9;
        obj->rot = 0;
        obj->onFlaggedCell = 0;
        obj->contactState = 0;
        obj->state++;
        break;
    case 4:
        if (!obj->timer) {
            if (!((sp_FrameCount + sp_LoopIdx) & 15) && !Obj_IsVisible(obj)) {
                spawn->variant = 0;
                obj->health = 3;
                obj->subtype = spawn->type;
                obj->displayHealth = 0;
                obj->onFlaggedCell = 0;
                obj->contactState = 0;
                obj->x.h.i = spawn->x;
                obj->y.h.i = spawn->y;
                obj->z.h.i = spawn->z;
                obj->state = 0;
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        } else {
            obj->timer--;
        }
        break;
    }
}

/* Initialize a falling sprite and spin it until it leaves the active area. */
void x10_InitFallingSpriteSpinLeaves(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 1;
        obj->renderFlags = 0;
        obj->drawMode = 2;
        /* A scalar store keeps GCC from hoisting the model and bounds loads. */
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        ((X10Anim *)obj)->index = 35;
        obj->model = sp_CommonSpriteModel;
        obj->boxHalfW = x10_boxCHalfW;
        obj->boxW = x10_boxCW;
        obj->boxHalfH = x10_boxCHalfH;
        obj->boxH = x10_boxCH;
        obj->anim = x10_actorAnims[35];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                obj->fixedDepth = 1;
                obj->depth = 4;
                obj->velY = -1024;
                obj->moveTable = g_MoveTableBounceC;
                obj->substate++;
                break;
            case 1:
                Obj_MoveXByFacingTable(obj);
                obj->velY += 64;
                if (obj->velY > 1024) {
                    obj->velY = 1024;
                }
                obj->y.w += obj->velY << 8;
                break;
            }
            if (obj->dirFlags & 1) {
                obj->rot = (obj->rot + 20) & 255;
            } else {
                obj->rot = (obj->rot - 20) & 255;
            }
        } else {
            obj->state = 3;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
