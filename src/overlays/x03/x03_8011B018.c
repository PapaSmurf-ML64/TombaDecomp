#include "common.h"

/* The swing animation index spans unkAC and unkAD. */
#define SWING_ANIM(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

extern u8 g_X03PuzzleState;
extern void *x03_actorAnimD;

/* Swing around the center angle and count the remaining half swings. */
void x03_SwingCenterAngleCountHalf(Obj *obj) {
    u8 delta;

    switch (obj->substate2) {
    case 0:
        delta = obj->originZ - 64;
        obj->velX = 0x600;
        obj->velY = 7;
        obj->animIndex = obj->dirFlags + 2;
        obj->originY = ((u32)obj->originZ << 8) & 0xFF00;
        obj->drawMode = 2;
        if (delta == 0) {
            obj->substate2 = 2;
        } else if (delta > 128) {
            obj->substate2 = 1;
        } else {
            obj->substate2 = 2;
        }
        SWING_ANIM(obj) = 3;
        obj->anim = x03_actorAnimD;
        Anim_ReloadCountdown(obj);
        return;
    case 1:
        obj->originY = (obj->originY + obj->velX) & 0xFFFF;
        if (obj->originY >= 0xC000) {
            break;
        }
        if (obj->originY > 0x4000) {
            if ((obj->velX -= 128) < 0x300) {
                obj->velX = 0x300;
                obj->substate2 = 3;
            }
        }
        break;
    case 2:
        obj->originY = (obj->originY - obj->velX) & 0xFFFF;
        if (obj->originY < 0x4000 && (obj->velX -= 128) < 0) {
            obj->substate2 = 6;
            obj->velX = 0;
        }
        break;
    case 3:
        obj->originY = (obj->originY + obj->velX) & 0xFFFF;
        if (obj->originY > 0x4000 && (obj->velX -= 128) < 0) {
            obj->velX = 0;
        }
        if (obj->originY > 0x5000) {
            obj->originY = 0x5000;
            obj->substate2++;
            obj->velY--;
            if (obj->subtype & 4) {
                if (obj->subtype & 1) {
                    goto checkSwings;
                }
            }
        }
        break;
    case 4:
        obj->originY = (obj->originY - obj->velX) & 0xFFFF;
        if (obj->originY <= 0x4000) {
            obj->substate2++;
            if (!(obj->subtype & 4) && obj->velY <= 0) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
        } else if ((obj->velX += 128) > 0x600) {
            obj->velX = 0x600;
        }
        break;
    case 5:
        obj->originY = (obj->originY - obj->velX) & 0xFFFF;
        if (obj->originY < 0x4000 && (obj->velX -= 128) < 0) {
            obj->velX = 0;
        }
        if (obj->originY < 0x3000) {
            obj->originY = 0x3000;
            obj->substate2++;
            obj->velY--;
            if (obj->subtype & 4) {
                if (!(obj->subtype & 1)) {
                    goto checkSwings;
                }
            }
        }
        break;
checkSwings:
        if (obj->velY <= 0) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    case 6:
        obj->originY = (obj->originY + obj->velX) & 0xFFFF;
        if (obj->originY < 0x4000) {
            if ((obj->velX += 128) > 0x600) {
                obj->velX = 0x600;
            }
        } else {
            obj->substate2 = 3;
            if (!(obj->subtype & 4) && obj->velY <= 0) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
        }
        break;
    default:
        return;
    }
    obj->originZ = ((u8 *)&obj->originY)[1];
}

extern void *x03_puzzleAnimA;

/* Wind up, swing and launch the player in the chosen direction. */
void x03_WindUpSwingLaunchPlayer(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if (obj->variant & 2) {
            obj->originY = ((obj->variant & 1) << 6) + 32;
        } else {
            obj->originY = (obj->subtype & 1) << 7;
        }
        if (obj->originY > 64) {
            obj->velX = -4;
        } else {
            obj->velX = 4;
        }
        obj->substate2++;
        break;
    case 1:
        obj->originZ = (obj->originZ + obj->velX) & 255;
        if (obj->velX < 0) {
            if (obj->originZ < 16) {
                obj->originZ = 16;
                obj->timer = 30;
                obj->velX = 8;
                obj->substate2++;
            }
        } else if (obj->originZ > 112) {
            obj->originZ = 112;
            obj->timer = 30;
            obj->velX = -8;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            if (obj->originY > 64) {
                obj->substate2 = 3;
            } else {
                obj->substate2 = 4;
            }
        }
        break;
    case 3:
        obj->originZ = (obj->originZ + obj->velX) & 255;
        if (obj->originZ > obj->originY) {
            obj->originZ = obj->originY;
            obj->timer = 8;
            obj->substate2 = 5;
        }
        break;
    case 4:
        obj->originZ += obj->velX;
        if (obj->originZ < obj->originY) {
            obj->originZ = obj->originY;
            obj->timer = 8;
            obj->substate2 = 5;
        }
        break;
    case 5:
        /* Store the launch delay before advancing the swing animation. */
        *(volatile s16 *)&obj->timer = 2;
        obj->substate2++;
        SWING_ANIM(obj) = 4;
        obj->anim = x03_puzzleAnimA;
        Anim_ReloadCountdown(obj);
        break;
    case 6:
        if (!obj->timer) {
            Sound_PlayGetChannel(114);
            player->active = 1;
            player->timer = 18;
            player->groundState = 1;
            player->state = 1;
            player->substate = 52;
            player->substate2 = 1;
            player->xRef->h.i = obj->xRef->h.i;
            player->y.h.i = obj->y.h.i;
            if (obj->variant & 2) {
                player->dirFlags = obj->variant & 1;
                player->velY2 = -512;
                player->y.h.i -= 48;
                if (obj->variant & 1) {
                    player->xRef->h.i -= 48;
                    player->velX2 = -1024;
                } else {
                    player->xRef->h.i += 48;
                    player->velX2 = 1024;
                }
            } else {
                player->dirFlags = obj->subtype & 1;
                player->velY2 = 0;
                if (obj->subtype & 1) {
                    player->xRef->h.i -= 56;
                    player->velX2 = -1024;
                } else {
                    player->xRef->h.i += 56;
                    player->velX2 = 1024;
                }
            }
            obj->substate2++;
        } else {
            obj->timer--;
        }
        /* fall through */
    case 7:
        if (Anim_Tick(obj)) {
            obj->animIndex = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x03_targetAnimA;
extern s16 g_TargetAimX, g_TargetAimY;

/* Move the player toward the paired object or a fixed destination. */
void x03_MovePlayerTowardPairedObj(Obj *obj) {
    Obj *target = obj->parent;
    Obj *player = &g_Player;
    s32 dx, dy, dz;
    s16 *x;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->velX = 2048;
        if (obj->variant & 4) {
            obj->substate2 = 2;
        } else {
            /* Keep the angle and Y changes ahead of the animation load. */
            target->substate = 7;
            *(volatile s32 *)&target->originZ = 64;
            target->substate2 = 0;
            target->drawMode = 0;
            *(volatile s16 *)&target->y.h.i = target->y.h.i + 48;
            SWING_ANIM(target) = 6;
            target->anim = x03_targetAnimA;
            Anim_ReloadCountdown(target);
        }
        break;
    case 1:
        obj->slopeAngle = Math_Atan2(target->xRef->h.i - g_PlayerXRef[1], target->y.h.i - g_PlayerY) & 255;
        dy = (obj->velX * g_SinTable256[obj->slopeAngle]) >> 12;
        dx = (obj->velX * g_CosTable256[obj->slopeAngle]) >> 12;
        dz = target->xRef2->h.i - g_PlayerZRef[1];
        if (dz) {
            if (dz > 0) {
                if ((g_PlayerZRef[1] += 4) > target->xRef2->h.i) {
                    g_Player.xRef2->h.i = target->xRef2->h.i;
                }
            } else if ((g_PlayerZRef[1] -= 4) < target->xRef2->h.i) {
                g_Player.xRef2->h.i = target->xRef2->h.i;
            }
        }
        player->xRef->w += dx * 256;
        player->y.w += dy * 256;
        dx = player->xRef->h.i - target->xRef->h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        obj->velX = 1024;
        dx = player->y.h.i - target->y.h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        target->substate2 = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        player->xRef->h.i = target->xRef->h.i;
        player->y.h.i = target->y.h.i;
        player->xRef2->h.i = target->xRef2->h.i;
        obj->drawMode = 2;
        obj->y.h.i -= 48;
        break;
    case 2:
        x = &g_TargetAimX;
        obj->slopeAngle = Math_Atan2(*x - g_PlayerXRef[1], g_TargetAimY - g_PlayerY) & 255;
        dy = (obj->velX * g_SinTable256[obj->slopeAngle]) >> 12;
        dx = (obj->velX * g_CosTable256[obj->slopeAngle]) >> 12;
        g_Player.xRef->w += dx * 256;
        g_Player.y.w += dy * 256;
        dx = g_PlayerXRef[1] - *x + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Reduce speed before checking the vertical distance. */
        *(volatile s16 *)&obj->velX = 1024;
        dx = g_PlayerY - g_TargetAimY + 16;
        if ((u16)dx > 32) {
            break;
        }
        g_InputLocked = 0;
        g_EventLocked = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        g_X03PuzzleState = 1;
        g_Player.xRef->h.i = 2963;
        g_Player.y.h.i = -1156;
        obj->drawMode = 2;
        obj->y.h.i -= 48;
        break;
    }
}

/* Bring the player to the swing and resume swinging after the catch. */
void x03_BringPlayerSwingResumeSwinging(Obj *obj) {
    Obj *player = &g_Player;
    s32 dx, dy;
    s32 y;

    switch (obj->substate2) {
    case 0:
        if (g_X03PuzzleState == 2) {
            obj->velX = 2048;
            g_InputLocked = 1;
            g_EventLocked = 1;
            player->active = 5;
            g_PlayerState = 5;
            g_PlayerInView = 0;
            g_PlayerSubstate = 64;
            obj->substate2++;
        }
        break;
    case 1:
        /* Finish both movement products before fetching the X pointer in v0
           for the range test. GCC otherwise reorders the Y update. */
        do {
            obj->slopeAngle = Math_Atan2(obj->xRef->h.i - g_PlayerXRef[1], obj->y.h.i - g_PlayerY) & 255;
            dx = (obj->velX * g_CosTable256[obj->slopeAngle]) >> 12;
            dy = (obj->velX * g_SinTable256[obj->slopeAngle]) >> 12;
            *(s32 *)g_PlayerXRef += dx * 256;
            y = g_PlayerY32 + dy * 256;
        } while (0);
        {
            Fix32 *target;
            register s16 *x __asm__("v0");
            do {
                x = g_PlayerXRef;
                g_PlayerY32 = y;
            } while (0);
            target = obj->xRef;
            dx = x[1] - target->h.i + 16;
        }
        if ((u16)dx > 32) {
            break;
        }
        /* Slow down before testing the vertical distance. */
        *(volatile s16 *)&obj->velX = 1024;
        dx = g_PlayerY - obj->y.h.i + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Separate the state and position stores. Binding the source to v0
           keeps each swing axis load ahead of the player's axis load. */
        do {
            g_InputLocked = 0;
            g_EventLocked = 0;
            player->active = 2;
        } while (0);
        do {
            register Fix32 *src __asm__("v0") = obj->xRef;
            g_PlayerXRef[1] = src->h.i;
            g_PlayerY = obj->y.h.i;
        } while (0);
        {
            register Fix32 *src __asm__("v0") = obj->xRef2;
            g_PlayerZRef[1] = src->h.i;
        }
        obj->substate2++;
        break;
    case 2:
        if (Anim_Tick(obj)) {
            g_X03PuzzleState = 0;
            obj->substate = 3;
            obj->substate2 = 0;
            SWING_ANIM(obj) = 3;
            /* Finish the lift before fetching the animation. */
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
            obj->anim = x03_actorAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

extern void *x03_puzzleAnimB;
void x03_IdleFacePlayerEntersRange(Obj *obj);
void x03_TrackPlayerStartPullingOn(Obj *obj);
void x03_PullPlayerInMoveForward(Obj *obj);

/* Dispatch the swing states and turn the sprite to follow the swing. */
void x03_DispatchSwingStatesTurnSprite(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_IdleFacePlayerEntersRange(obj);
        break;
    case 1:
        x03_TrackPlayerStartPullingOn(obj);
        break;
    case 2:
        x03_PullPlayerInMoveForward(obj);
        break;
    case 3:
        x03_SwingCenterAngleCountHalf(obj);
        break;
    case 4:
        x03_WindUpSwingLaunchPlayer(obj);
        break;
    case 5:
        switch (obj->substate2) {
        case 0:
            /* Preserve store order while switching to animation 5. */
            *(volatile s16 *)&obj->timer = 15;
            *(volatile s32 *)&obj->originZ = 64;
            SWING_ANIM(obj) = 5;
            *(volatile s16 *)&obj->animIndex = 0;
            obj->drawMode = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            obj->substate2++;
            obj->anim = x03_puzzleAnimB;
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            if (obj->timer) {
                obj->timer--;
            } else if (Anim_Tick(obj)) {
                obj->substate2++;
                g_PlayerY++;
            }
            break;
        case 2:
            obj->substate2 = 0;
            obj->substate++;
            break;
        }
        break;
    case 6:
        x03_MovePlayerTowardPairedObj(obj);
        break;
    }
    if (obj->animIndex & 2) {
        if (obj->animIndex & 1) {
            obj->rot = (obj->originZ + 128) & 255;
        } else {
            obj->rot = obj->originZ;
        }
    } else if ((u8)(obj->originZ - 64) < 128) {
        obj->dirFlags = 1;
        obj->rot = (obj->originZ + 128) & 255;
    } else {
        obj->dirFlags = 0;
        obj->rot = obj->originZ;
    }
}

/* Dispatch the receiving swing and resume swinging after the catch. */
void x03_DispatchReceivingSwingResumeSwinging(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_IdleFacePlayerEntersRange(obj);
        break;
    case 1:
        x03_TrackPlayerStartPullingOn(obj);
        break;
    case 2:
        x03_PullPlayerInMoveForward(obj);
        break;
    case 3:
        x03_SwingCenterAngleCountHalf(obj);
        break;
    case 4:
        x03_WindUpSwingLaunchPlayer(obj);
        break;
    case 7:
        switch (obj->substate2) {
        case 0:
            break;
        case 1:
            if (Anim_Tick(obj)) {
                g_PlayerY--;
                obj->substate = 3;
                obj->substate2 = 0;
                SWING_ANIM(obj) = 3;
                /* Finish the lift before loading the new script. */
                *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
                obj->anim = x03_actorAnimD;
                Anim_ReloadCountdown(obj);
            }
            break;
        }
        break;
    case 8:
        x03_BringPlayerSwingResumeSwinging(obj);
        break;
    }
    if (obj->animIndex & 2) {
        if (obj->animIndex & 1) {
            obj->rot = (obj->originZ + 128) & 255;
        } else {
            obj->rot = obj->originZ;
        }
    } else if ((u8)(obj->originZ - 64) < 128) {
        obj->dirFlags = 1;
        obj->rot = (obj->originZ + 128) & 255;
    } else {
        obj->dirFlags = 0;
        obj->rot = obj->originZ;
    }
}

/* Set up the swing and its child, then dispatch by the swing direction flag. */
void x03_SetUpSwingChildDispatch(Obj *obj) {
    Obj *child;
    s32 side;
    volatile Obj *init;
    Fix32 *x;
    u16 y;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->slopeAngle = 0;
        obj->ceilingHitSide = 0;
        obj->eventFlag = 0;
        obj->tpage = 14;
        obj->model = sp_ExtraSpriteModels[1];
        obj->depth = -12;
        obj->renderFlags = 1;
        obj->clut = 0x7C90;
        if (obj->subtype & 1) {
            obj->originZ = 128;
        } else {
            obj->originZ = 0;
        }
        /* Read the starting coordinates on either side of the state change. */
        init = obj;
        y = init->y.h.i;
        init->state = obj->state + 1;
        x = init->xRef;
        init->rotX = 0;
        init->rotY = 0;
        init->rot = 0;
        init->hitFlag = 0;
        init->animIndex = 0;
        obj->originX = x->h.i;
        obj->animSelect = y;
        child = Actor_AllocEffect();
        if (child) {
            child->active = 2;
            child->type = OBJ_EFFECT_X03_PARENT_ROCK;
            child->drawMode = 2;
            child->rotX = 0;
            child->rotY = 0;
            child->rot = 0;
            child->x.h.i = obj->x.h.i;
            child->y.h.i = obj->y.h.i + 40;
            child->z.h.i = obj->z.h.i;
            child->originX = obj->xRef->h.i * 65536;
            child->originY = child->y.h.i * 65536;
            child->parent = obj;
        }
        if ((obj->variant & 8) && g_X03PuzzleState) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            /* Set the angle and Y position before starting the catch. */
            obj->substate = 8;
            *(volatile s32 *)&obj->originZ = 64;
            obj->substate2 = 0;
            obj->drawMode = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            SWING_ANIM(obj) = 6;
            obj->anim = x03_targetAnimA;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        side = obj->subtype & 4;
        switch (side != 0) {
        case 0:
            x03_DispatchSwingStatesTurnSprite(obj);
            break;
        case 1:
            x03_DispatchReceivingSwingResumeSwinging(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 x03_frameRemapTable[];
extern void *x03_frameAnims[];

/* Pick a frame from the parent angle and rock the parent about its starting position. */
void x03_PickFrameParentAngleRock(Obj *obj) {
    Obj *parent;
    s32 frame;
    s32 x;
    s32 start;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 14;
        obj->model = sp_ExtraSpriteModels[1];
        obj->depth = -9;
        obj->renderFlags = 1;
        obj->clut = 0x7C90;
        obj->velX = 4;
        obj->dirFlags = 0;
        break;
    case 1:
        parent = obj->parent;
        if (SWING_ANIM(parent) >= 5) {
            break;
        }
        obj->inView = parent->inView;
        if (!obj->inView) {
            break;
        }
        obj->substate2 = 0;
        frame = *(u8 *)&parent->originZ;
        frame = x03_frameRemapTable[frame >> 3];
        SWING_ANIM(obj) = frame;
        obj->anim = x03_frameAnims[frame];
        Anim_ReloadCountdown(obj);
        switch (obj->substate) {
        case 0:
            obj->velX = 64;
            obj->substate++;
            break;
        case 1:
            if ((obj->velX += 4) == 128) {
                obj->substate++;
            }
            break;
        case 2:
            if ((obj->velX -= 4) == 0) {
                obj->substate--;
            }
            break;
        }
        obj->rot = (4 - (obj->velX >> 4)) & 255;
        if (SWING_ANIM(parent) != 2) {
            obj->velY2 = g_SinTable256[(obj->rot + 64) & 255] * 4;
            x = g_CosTable256[(obj->rot + 64) & 255];
            x *= 4;
            start = obj->originX;
            obj->velX2 = x;
            x = (s16)x;
            x *= 256;
            start += x;
            parent->xRef->w = start;
            parent->y.w = obj->originY + obj->velY2 * 256;
        }
        ObjList3_Push(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#undef SWING_ANIM

/* Check player overlap while the event is active and the player can interact. */
s32 x03_CheckPlayerOverlapEventPlayer(Obj *obj) {
    if (!g_GameplayActive) {
        return 0;
    }
    if ((g_InputLocked | g_ItemUseActive) != 0 || g_Player.active == 2) {
        return 0;
    }
    if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((g_PlayerXRef[1] - obj->xRef->h.i) + (obj->boxHalfW + g_PlayerBoxHalfW)) <= obj->boxW + g_PlayerBoxW) {
        return (u16)((g_PlayerY - obj->y.h.i) + (g_PlayerBoxHalfH + obj->boxHalfH)) <= g_PlayerBoxH + obj->boxH;
    }
    return 0;
}

extern u8 g_HudHidden, g_EvilPigGateX03;

/* Run the timed transition and activate two linked objects at full scale. */
void x03_RunTimedTransActivateTwo(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_FadeMode = 3;
        g_CamTargetOffset = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->xRef)->w;
        y = *(volatile s32 *)&obj->y.w;
        sp_CamTargetY = y;
        sp_CamTargetX = x;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->animIndex += 128;
        if (obj->animIndex > 4096) {
            child = obj->child;
            obj->animIndex = 4096;
            obj->timer = 30;
            obj->active = 1;
            obj->substate2++;
            child->scriptControl = 1;
            child = child->child;
            child->scriptControl = 1;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            g_FadeMode = 6;
            g_EvilPigGateX03 = 1;
        }
        break;
    }
}

/* Hold the player on contact, grow the object and start the stage transition. */
void x03_HoldPlayerOnContactGrow(Obj *obj) {
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        if (obj->inView && x03_CheckPlayerOverlapEventPlayer(obj)) {
            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            /* Keep both position reads after the transition flag writes. */
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            sp_CamTargetY = y;
            obj->timer = 10;
            sp_CamTargetX = x;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            g_Player.active = 5;
            g_Player.state = 5;
            g_HudHidden = 0;
            g_Player.inView = 0;
            g_Player.substate = 64;
            obj->timer = 20;
            obj->substate2++;
            g_NextStage = 14;
            g_NextArea = 6;
            g_NextEntry = 0;
        }
        break;
    case 2:
        if (obj->timer == 0) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer--;
        }
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
            obj->substate2++;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        if (g_GameState.areaTransitionState == 1) {
            /* Set the task state before writing the six transition flags. */
            volatile STask *task = sp_CurThread;

            task->exitRequest = 7;
            task->step = 0;
            g_BgColorR0 = 0xFF;
            g_BgColorG0 = 0xFF;
            g_BgColorB0 = 0xFF;
            g_BgColorR1 = 0xFF;
            g_BgColorG1 = 0xFF;
            g_BgColorB1 = 0xFF;
        }
        break;
    }
}

extern u8 g_InvPinkEvilPigBag;
extern u16 x03_clutImage[];
extern s16 x03_variantInitValues[];

/* Initialize the transition objects and update either the parent or a scaled child. */
void x03_InitTransObjsUpdateParent(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    s32 initial, scale, x, y;

    switch (obj->state) {
    case 0:
        if (!g_InvPinkEvilPigBag || (g_EvilPigsDefeated & 8)) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x03_clutImage);
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 24;
            obj->boxH = 50;
        } else {
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 14;
            obj->boxH = 54;
        }
        obj->rotX = 0;
        initial = x03_variantInitValues[obj->variant];
        /* Keep both writes before the progress flag read. */
        *(volatile s32 *)&obj->rot = 0;
        *(volatile s32 *)&obj->rotY = initial;
        if (!g_EvilPigGateX03) {
            obj->substate = 0;
            scale = 2048;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            scale = 4096;
        }
        obj->animIndex = scale;
        obj->animStartFrame = scale;
        obj->limitX = scale;
        break;
    case 1:
        if (obj->variant) {
            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            /* Reload the stored scale for both position offsets. */
            *(volatile s16 *)&obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            x = ((Fix32 *)&obj->originX)->h.i * obj->animIndex;
            y = ((Fix32 *)&obj->originY)->h.i * obj->animIndex;
            obj->xRef->w = parent->xRef->w + (x * 16);
            obj->y.w = parent->y.w + (y * 16);
            obj->inView = 1;
            ObjList4_Push(obj);
            switch (obj->substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate++;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    if ((obj->rotY -= 32) < -1592) {
                        obj->rotY = -1592;
                        obj->substate++;
                    }
                } else if ((obj->rotY += 32) > 1592) {
                    obj->rotY = 1592;
                    obj->substate++;
                }
                break;
            case 2:
                obj->active = 1;
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0:
                {
                    s32 inRange;
                    {
                        if (!g_GameplayActive) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        if ((u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        inRange = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                    }
                rangeChecked:
                    if (inRange) {
                        obj->substate++;
                    }
                }
                break;
            case 1:
                x03_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x03_HoldPlayerOnContactGrow(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Return immediately. */
void x03_Nop(void) {
}

extern Obj *g_LinkedObj;
extern u8 g_EvWhereDidIComeFrom;

/* Select the object's starting state from the current area and progress. */
void x03_SelectObjsStartingStateArea(Obj *obj) {
    s32 area = g_GameState.area;
    u8 *trigger;

    g_LinkedObj = NULL;
    if ((area == 1 || area == 5) && g_AreaEntry == 1) {
        obj->state = 5;
        obj->substate = 9;
    }
    area = g_GameState.area;
    if ((area == 0 || area == 4) && g_EvWhereDidIComeFrom != 0xFF && g_AreaEntry == 4) {
        g_GameplayActive = 1;
#ifdef VERSION_JP
        *(s32 *)((u8 *)obj + 0x60) = 1;
        obj->active = 1;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
#else
        g_PlayerControlMode = 0;
        obj->active = 1;
        obj->state = 1;
        obj->substate = 2;
        obj->substate2 = 3;
        obj->substate3 = 0;
#endif
    }
    trigger = &g_X03PuzzleState;
    if (*trigger == 1) {
        obj->active = 5;
        obj->state = 5;
        obj->substate = 0x40;
        obj->inView = 0;
        g_GameplayActive = 1;
        *trigger = 2;
    }
}
