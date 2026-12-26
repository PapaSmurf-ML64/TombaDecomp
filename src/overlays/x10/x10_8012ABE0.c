#include "common.h"

extern u8 g_EvThePumpRocks, g_X10EventPhaseB;

/* Save the palette and alternate it with the next four rows twelve times. */
void x10_PaletteFlash(Obj *obj) {
    TileRect rect;

    switch (obj->brightness) {
    case 0:
        if (g_EvThePumpRocks == 0xFF) {
            rect.x = 288;
            rect.y = 480;
            rect.w = 16;
            rect.h = 4;
            MoveImage(&rect, 288, 488);
            obj->animSelect = 0;
            obj->brightness++;
        }
        break;
    case 1:
        rect.x = 288;
        rect.y = 484;
        rect.w = 16;
        rect.h = 4;
        MoveImage(&rect, 288, 480);
        if (obj->animSelect >= 12) {
            obj->brightness = 5;
        } else {
            obj->brightness++;
        }
        break;
    case 2:
        if (!(sp_FrameCount & 7)) {
            obj->brightness++;
        }
        break;
    case 3:
        rect.x = 288;
        rect.y = 488;
        rect.w = 16;
        rect.h = 4;
        MoveImage(&rect, 288, 480);
        obj->animSelect++;
        obj->brightness++;
        break;
    case 4:
        if (!(sp_FrameCount & 7)) {
            obj->brightness = 1;
        }
        break;
    case 5:
        break;
    }
}

extern void *x10_effectAnimB, *x10_effectAnimC, *x10_effectAnimE, *x10_effectAnimF, *x10_effectAnim;

/* Run dialogues 4 through 7 and move out and back between messages. */
void x10_DialogueSequence(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 3;
        obj->anim = x10_effectAnimE;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 4, &obj->x);
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 32;
            obj->dirFlags = 0;
            obj->substate2++;
        }
        break;
    case 2:
        switch (obj->substate3) {
        case 0:
            Anim_Tick(obj);
            obj->x.h.i++;
            obj->y.w -= 0x8000;
            if (--obj->timer == -1) {
                *(s16 *)&obj->actionId = 1;
                obj->substate3++;
                obj->anim = x10_effectAnimB;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate3 = 0;
                obj->substate2++;
            }
            break;
        }
        break;
    case 3:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 5, &obj->x);
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            /* Set the timer and direction before changing animation. */
            *(volatile s16 *)&obj->timer = 32;
            *(volatile u16 *)&obj->dirFlags = 1;
            *(s16 *)&obj->actionId = 5;
            obj->substate2++;
            obj->anim = x10_effectAnim;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 5:
        switch (obj->substate3) {
        case 0:
            Anim_Tick(obj);
            obj->x.h.i--;
            obj->y.w += 0xA000;
            if (--obj->timer == -1) {
                obj->substate3++;
            }
            break;
        case 1:
            obj->substate3 = 0;
            *(s16 *)&obj->actionId = 2;
            obj->substate2++;
            obj->anim = x10_effectAnimC;
            Anim_ReloadCountdown(obj);
            break;
        }
        break;
    case 6:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 6, &obj->x);
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 8:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 7, &obj->x);
        break;
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
            Audio_StartUncachedEntry(63, 0, 1);
        }
        break;
    case 10:
        obj->substate = 0;
        obj->substate2 = 0;
        g_X10EventPhaseB = 1;
        break;
    }
}

/* Run dialogue 7. */
void x10_RunDialog7(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 5;
        obj->anim = x10_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 7, &obj->x);
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run dialogues 8 through 10 and record the second stage of the event. */
void x10_RunDialogs810Record(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 5;
        obj->anim = x10_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 8, &obj->x);
        break;
    case 3:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 9, &obj->x);
        break;
    case 1:
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 2:
    case 5:
        obj->substate2++;
        break;
    case 6:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 10, &obj->x);
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            Audio_StartUncachedEntry(62, 0, 1);
        }
        break;
    case 8:
        obj->substate = 0;
        obj->substate2 = 0;
        g_X10EventPhaseB = 2;
        break;
    }
}

/* Run dialogue 10. */
void x10_RunDialog10(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 5;
        obj->anim = x10_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 10, &obj->x);
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Move between dialogues 38 through 40, then mark the third event stage. */
void x10_MoveDialogs3840Mark(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 5;
        obj->anim = x10_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 38, &obj->x);
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 32;
            obj->dirFlags = 0;
            obj->substate2++;
        }
        break;
    case 2:
        switch (obj->substate3) {
        case 0:
            Anim_Tick(obj);
            obj->x.h.i++;
            obj->y.w -= 0x8000;
            if (--obj->timer == -1) {
                obj->timer = 32;
                goto playTurn;
            }
            break;
        case 1:
            Anim_Tick(obj);
            if (--obj->timer == -1) {
                /* Keep the timer and direction stores before the animation lookup. */
                do {
                    obj->timer = 32;
                    *(s16 *)&obj->actionId = 5;
                    obj->substate3++;
                    obj->dirFlags = 1 - obj->dirFlags;
                } while (0);
                obj->anim = x10_effectAnim;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 2:
            Anim_Tick(obj);
            obj->x.h.i--;
            obj->y.w += 0xA000;
            if (--obj->timer == -1) {
playTurn:
                *(s16 *)&obj->actionId = 1;
                obj->substate3++;
                obj->anim = x10_effectAnimB;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 3:
            if (Anim_Tick(obj)) {
                *(s16 *)&obj->actionId = 5;
                obj->anim = x10_effectAnim;
                Anim_ReloadCountdown(obj);
                obj->substate3 = 0;
                obj->substate2++;
            }
            break;
        }
        break;
    case 3:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 39, &obj->x);
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 5:
        obj->substate2++;
        obj->parent = Text_CreateDefault(2, 40, &obj->x);
        break;
    case 6:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
            Audio_InvalidateAndRestart(62, 1);
        }
        break;
    case 7:
        obj->substate = 0;
        obj->substate2 = 0;
        g_X10EventPhaseB = 3;
        break;
    }
}

/* Run dialogue 40. */
void x10_RunDialog40(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        Obj_SetFacingByX(obj);
        g_PlayerState = 5;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(s16 *)&obj->actionId = 5;
        obj->anim = x10_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(2, 40, &obj->x);
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Apply the player's horizontal velocity and select the next dialogue sequence. */
void x10_ApplyPlayersHorizVelSelect(Obj *obj) {
    u8 unused[16]; /* Preserve the original stack frame. */
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2++;
        /* Set the timer before looking up the animation. */
        *(volatile s16 *)&obj->timer = 30;
        *(s16 *)&obj->actionId = 4;
        obj->anim = x10_effectAnimF;
        Anim_ReloadCountdown(obj);
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            g_PlayerState = 6;
            g_PlayerSubstate = 5;
            g_PlayerSubstate2 = 0;
            g_PlayerMoveSpeed = 0;
            g_Player.velX = 0;
            g_Player.velY = 0;
            if (g_PlayerDirFlags & 1) {
                g_Player.velX2 = 192;
            } else {
                g_Player.velX2 = -192;
            }
            g_PlayerHitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->state = 1;
        obj->substate2 = 0;
        if (g_EvThePumpRocks != 0xFF) {
            if (!g_X10EventPhaseB) {
                obj->substate = 1;
            } else {
                obj->substate = 2;
            }
        } else if (!g_EvTreeOfKnowledgeKnows) {
            obj->substate = 3;
        } else if (g_EvTreeOfKnowledgeKnows == 0xFF) {
            obj->substate = 6;
        } else {
            if (!g_EvFiveGoldenItems) {
                obj->substate = 4;
            } else {
                obj->substate = 5;
            }
        }
        break;
    }
}

/* Animate the floating object, update its palette and dispatch dialogue sequences. */
void x10_AnimFloatingObjUpdatePal(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->brightness = 0;
        if (g_EvThePumpRocks == 0xFF) {
            {
                TileRect rect;

                rect.x = 288;
                rect.y = 484;
                rect.w = 16;
                rect.h = 4;
                MoveImage(&rect, 288, 480);
            }
            obj->brightness = 5;
        }
        obj->boxHalfW = 4;
        obj->boxW = 8;
        obj->boxHalfH = 6;
        obj->boxH = 12;
        obj->depth = -6;
        obj->tpage = 3;
        obj->dirFlags = 0;
        obj->renderFlags = 0;
        *(s16 *)&obj->actionId = 2;
        obj->state++;
        /* Load the animation after updating state and before the layer. */
        do {
            obj->anim = x10_effectAnimC;
        } while (0);
        obj->model = sp_CommonSpriteModel;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        x10_PaletteFlash(obj);
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        switch (obj->substate) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->active = 5;
                /* Set the oscillation parameters before starting the animation. */
                *(volatile s16 *)&obj->velY = 256;
                *(volatile s32 *)&obj->rotY = 0;
                *(s16 *)&obj->actionId = 5;
                obj->anim = x10_effectAnim;
                Anim_ReloadCountdown(obj);
                obj->substate2++;
                break;
            case 1:
                Anim_Tick(obj);
                obj->y.w += g_SinTable[obj->rotY] * obj->velY >> 4;
                obj->rotY = (obj->rotY + 2) & 0xFF;
                break;
            }
            break;
        case 1:
            x10_DialogueSequence(obj);
            break;
        case 2:
            x10_RunDialog7(obj);
            break;
        case 3:
            x10_RunDialogs810Record(obj);
            break;
        case 4:
            x10_RunDialog10(obj);
            break;
        case 5:
            x10_MoveDialogs3840Mark(obj);
            break;
        case 6:
            x10_RunDialog40(obj);
            break;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        x10_ApplyPlayersHorizVelSelect(obj);
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x10_effectAnimD;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void x10_StartContactSeqWaitChild(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
    case 1:
        if (obj->onFlaggedCell == 0) {
            break;
        }
        obj->substate2++;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 2, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x10_effectAnimD;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            u8 next;
            void *animation;

            obj->parent->state = 3;
            g_PlayerState = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 31;
            next = obj->substate2;
            animation = x10_effectAnimD;
            obj->anim = animation;
            obj->substate2 = next + 1;
        }
        break;
    case 3:
        obj->brightness = Rand() & 1;
        obj->substate2 = 0;
        break;
    }
}

extern void *x10_effectAnimG;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void x10_StartContactSeqWaitChild2(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
    case 1:
        if (obj->onFlaggedCell == 0) {
            break;
        }
        obj->substate2++;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 3, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x10_effectAnimD;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            u8 next;
            void *animation;

            obj->parent->state = 3;
            g_PlayerState = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 30;
            next = obj->substate2;
            animation = x10_effectAnimG;
            obj->anim = animation;
            obj->substate2 = next + 1;
        }
        break;
    case 3:
        obj->brightness = Rand() & 1;
        obj->substate2 = 0;
        break;
    }
}

extern void *x10_actorAnims[];

/* Initialize the contact object and run one of its two random sequences. */
void x10_InitContactObjRunOne(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->brightness = Rand() & 1;
        obj->active = 3;
        obj->boxHalfW = 10;
        obj->boxW = 20;
        obj->boxHalfH = 32;
        obj->boxH = 58;
        obj->tpage = 1;
        *(s16 *)&obj->actionId = 30;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[2];
        obj->anim = x10_actorAnims[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_DispatchIfVisible(obj);
        switch (obj->brightness) {
        case 0:
            x10_StartContactSeqWaitChild(obj);
            break;
        case 1:
            x10_StartContactSeqWaitChild2(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 x10_effectOffsets[];

/* Spawn up to eight objects relative to the camera and wait before releasing the controller. */
void x10_SpawnUpEightObjsRel(Obj *obj) {
    /* Read X through a field so GCC reloads it after writing the child position. */
    struct CameraX { s16 x; } *camera;
    u8 state = obj->state;
    s32 i;
    s16 *offset;
    Obj *child;

    switch (state) {
    case 0:
        if (g_GameplayActive) {
            obj->state = state + 1;
        }
        break;
    case 1:
        if (g_GameState.paused == 1) {
            obj->state = state + 1;
            obj->clut = 60;
        }
        break;
    case 2:
        if (--obj->clut == 0) {
            offset = x10_effectOffsets;
            for (i = 0; i < 8; i++) {
                child = Actor_AllocEnemy();
                if (child) {
                    child->type = OBJ_ENEMY_X10_FOUR_VARIANT;
                    child->active = 2;
                    child->variant = i;
                    child->subtype = 3;
                    child->drawMode = 2;
                    child->rot = 0;
                    camera = (struct CameraX *)&sp_CameraX;
                    child->x.h.i = camera->x + offset[0];
                    child->y.h.i = sp_CameraY + offset[1];
                    child->z.h.i = sp_CameraZ + offset[2];
                    child->animIndex = sp_CameraX + offset[0] / 2;
                    offset += 4;
                }
            }
            obj->clut = 300;
            obj->state++;
        }
        break;
    case 3:
        if (--obj->clut == -1) {
            g_GameState.paused = 2;
            ObjPool10_Free((s32 *)obj);
        }
        break;
    }
}

/* Run the update for subtype 0 in area 0. */
void x10_RunUpdateSubtype0In(Obj *obj) {
    if (obj->subtype == 0 && g_Area == 0) {
        x10_SpawnUpEightObjsRel(obj);
    }
}

extern s16 x10_randClutTable[];
void common_SpawnType1FCounted(s32, s32, s32, s32, s32);

/* Periodically spawn an object near the camera until the event count reaches thirty. */
void x10_PeriodicallySpawnObjNearCam(Obj *obj) {
    s32 limit, count;
    s16 *cameraX;

    switch (obj->state) {
    case 0:
        obj->clut = 240;
        obj->state++;
        break;
    case 1:
        if (g_InputLocked == 1) {
            break;
        }
        cameraX = &sp_CameraX;
        if (*cameraX > 3210 || sp_CameraY < -89) {
            break;
        }
        if (--obj->clut == -1) {
            /* Reset the timer before reading the two event counts. */
            do {
                obj->clut = x10_randClutTable[Rand() & 3];
            } while (0);
            count = g_LeafButterflyDelivered;
            if (g_InvLeafButterfly + count < 30) {
                limit = 5 - g_LeafButterflyHintCount;
                if (limit > 0 && g_GameState.spawnCount < limit && !(Rand() & 3)) {
                    common_SpawnType1FCounted((s32)obj, 0, *cameraX, (s16)(sp_CameraY + 20), sp_CameraZ);
                }
            } else {
                obj->state++;
            }
        }
        break;
    case 2:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern SpawnRecord *x10_spawnListA;

/* Spawn both kinds of event objects from the list and link type 0x32 to the parent. */
void x10_SpawnKindsEventObjsList(Obj *obj) {
    s16 i;
    Obj *child;
    SpawnRecord *entry, *list;

    if (!g_EvHideAndGoSeek) {
        obj->state = 3;
        return;
    }
    if (g_X10AreaFlagA) {
        obj->state = 3;
        return;
    }
    list = x10_spawnListA;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the type bit after checking the sentinel. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            child = Actor_AllocProp();
            if (child) {
                child->type = OBJ_PROP_UNUSED_1A;
                child->active = 1;
                child->drawMode = 16;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            }
        } else {
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 1;
                child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                child->drawMode = 0;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->animSelect = entry->variant;
                child->workB = entry->workB;
                child->workC = entry->workC;
                child->animIndex = entry->animIndex;
                child->animStartFrame = entry->animStartFrame;
                child->limitX = entry->limitX;
                child->limitY = entry->limitY;
                child->onFlaggedCell = 0;
                child->parent = obj;
            }
        }
    }
}

/* Return immediately. */
void x10_Nop2(void) {
}

/* Set the object state to 3. */
void x10_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Initialize and advance the object, or close and release it. */
void x10_InitAdvanceObjCloseRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_SpawnKindsEventObjsList(obj);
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

/* Return immediately. */
void x10_Nop3(void) {
}


/* Move the player left, then drop and return control. */
void x10_MovePlayerLeftDropReturn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_Player.y.h.i >= -255 && g_PlayerXRef[1] < 203) {
            g_PlayerDepth = 8;
            g_InputLocked = 1;
            g_Player.y.h.i = -232;
            common_SetHudAnimAndLatch(&g_Player, 30, 0);
            g_PlayerState = 5;
            g_PlayerRotZ = 0;
            g_PlayerSubstate = 101;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 1:
        *(s32 *)g_PlayerXRef -= 0x20000;
        if (g_PlayerXRef[1] < 150) {
            g_PlayerVelY2 = 0;
            obj->substate2++;
        }
        break;
    case 2:
        *(s32 *)g_PlayerXRef -= 0x20000;
        g_Player.y.w += g_PlayerVelY2 * 256;
        g_PlayerVelY2 += 64;
        g_PlayerRotZ++;
        if (g_PlayerY >= -99) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_InputLocked = 0;
        break;
    }
}

/* Set the object state to 3. */
void x10_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Advance, run, close, or release the event object. */
void x10_AdvanceRunCloseReleaseEvent(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        break;
    case 1:
        x10_MovePlayerLeftDropReturn(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
