#include "common.h"
#include "gte_macros.h"

extern s16 x09_eventPosX[], x09_eventPosY[], x09_eventPosZ[];
extern void *x09_eventVariantAnimsA[];

/* Carry the player left on a bobbing platform and release them into a jump. */
void x09_CarryPlayerLeftOnBobbing(Obj *obj) {
    Obj *player = &g_Player;
    s32 index;
    s16 x;

    switch (obj->state) {
    case 0:
        if (!g_EvICantSwim) {
            obj->state = 3;
            break;
        }
        if (g_PlayerX < 640) {
            obj->state = 2;
            break;
        }
        /* Store the facing before reading the player position. */
        *(volatile u16 *)&obj->dirFlags = 1;
        if (g_PlayerXRef[1] > 720) {
            index = 1;
            obj->substate = 0;
            obj->state++;
        } else {
            index = 0;
            obj->substate = 4;
            obj->state++;
        }
        obj->x.w = x09_eventPosX[index * 4] * 65536;
        obj->y.w = x09_eventPosY[index * 4] * 65536;
        obj->z.w = x09_eventPosZ[index * 4] * 65536;
        obj->eventFlag = 0;
        if (!obj->subtype) {
            obj->boxHalfW = 32;
            obj->boxW = 64;
            obj->boxHalfH = 4;
            obj->boxH = 16;
            obj->depth = -10;
        } else {
            obj->active = 2;
            obj->depth = 10;
        }
        obj->tpage = 1;
        obj->renderFlags = 0;
        obj->hitFlag = 0;
        obj->anim = x09_eventVariantAnimsA[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->subtype) {
            Obj *parent = obj->parent;

            obj->x.h.i = parent->x.h.i;
            /* Finish the parent position copy before checking player X. */
            *(volatile s16 *)&obj->y.h.i = parent->y.h.i;
            if (g_PlayerX < 238) {
                obj->state++;
            }
            break;
        }
        {
            /* Addition keeps the sample in v0 and the doubled displacement in a0.
               The single pass delays the position read until both are ready. */
            register s32 dy asm("a0");

            do {
                register s32 sample asm("v0");

                obj->eventFlag += 2;
                sample = g_SinTable[obj->eventFlag];
                dy = sample + sample;
            } while (0);
            obj->y.w += dy;
        }
        switch (obj->substate) {
        case 0:
            if (player->x.h.i < 940 && player->hitFlag) {
                player->state = 5;
                player->substate = 0;
                player->substate2 = 0;
                obj->velX2 = -128;
                x = player->x.h.i;
                obj->timer2 = 60;
                obj->animSelect = x - obj->x.h.i;
                obj->substate++;
            }
            break;
        case 1:
            if (--obj->timer2 == 0) {
                obj->substate++;
            }
            break;
        case 2:
            player->x.w += obj->velX2 * 256;
            obj->x.h.i = player->x.h.i - obj->animSelect;
            player->y.h.i = obj->y.h.i - 16;
            if (player->x.h.i < 730) {
                obj->timer = 30;
                obj->substate++;
                obj->y.h.i += 8;
            }
            break;
        case 3:
            player->x.w += obj->velX2 * 256;
            obj->x.h.i = player->x.h.i - obj->animSelect;
            player->y.h.i = obj->y.h.i - 16;
            if (obj->x.h.i < 450) {
                player->dirFlags = 1;
                g_PlayerWork[9] = 5;
                player->groundState = 1;
                player->velX2 = -576;
                player->state = 6;
                player->hitFlag = 0;
                player->moveSpeed = 0;
                player->velX = 0;
                player->velY = 0;
                player->velY2 = 0;
                player->substate = 4;
                player->substate2 = 0;
                obj->substate++;
            }
            break;
        case 4:
            if (player->hitFlag) {
                player->moveSpeed = 0;
                player->state = 1;
                player->substate = 0;
                player->substate2 = 0;
                g_InputLocked = 0;
                obj->substate++;
            }
            break;
        case 5:
            if (g_PlayerControlMode != 3 && player->x.h.i > 382) {
                player->x.h.i = 382;
            }
            if (player->x.h.i < 238) {
                obj->state++;
            }
            break;
        }
        break;
    case 2:
        if (g_PlayerControlMode != 3 && g_PlayerX > 382) {
            g_PlayerX = 382;
        }
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Spawn six event parts in a row, then release them when the trigger clears. */
void x09_SpawnSixEventPartsIn(Obj *obj) {
    Obj **parts = (Obj **)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) {
            /* Keep the active value in s1 across all six allocations. */
            register s32 active asm("s1") = 1;
            s32 secondSlot;

            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = active;
                    part->x.w = 1864 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[0] = part;
            }
            secondSlot = 5;
            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = secondSlot;
                    part->x.w = 1880 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[1] = part;
            }
            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = 0;
                    part->x.w = 1896 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[2] = part;
            }
            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = 0;
                    part->x.w = 1912 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[3] = part;
            }
            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = 0;
                    part->x.w = 1928 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[4] = part;
            }
            {
                Obj *part = Actor_AllocEffect();

                if (part) {
                    part->active = active;
                    part->type = OBJ_EFFECT_BLINK_SPRITE;
                    part->variant = 0;
                    part->x.w = 1944 << 16;
                    part->y.w = -480 * 65536;
                    part->z.w = 2980 << 16;
                }
                parts[5] = part;
            }
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->hitFlag == 1) {
            if (g_PlayerAreaFlag == 1) break;
            /* This path releases the parts twice and advances two substates. */
            {
                Obj **parts = (Obj **)&obj->animSelect;

                parts[0]->state = 2;
                parts[1]->state = 2;
                parts[2]->state = 2;
                parts[3]->state = 2;
                parts[4]->state = 2;
                parts[5]->state = 2;
                obj->timer2 = 30;
                obj->substate2++;
            }
        }
        {
            Obj **parts = (Obj **)&obj->animSelect;

            parts[0]->state = 2;
            parts[1]->state = 2;
            parts[2]->state = 2;
            parts[3]->state = 2;
            parts[4]->state = 2;
            parts[5]->state = 2;
            obj->timer2 = 30;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer2 == -1) {
            obj->substate2++;
        }
        /* fall through */
    case 3:
        if (obj->hitFlag != 1 || g_PlayerAreaFlag != 1) {
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_EvTheApBox;

#ifndef VERSION_JP
/* Wait for the trigger, play or stop the event music by play time, then lock player control for a while. */
void x09_EventMusic(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) {
            obj->substate++;
        }
        break;
    case 1:
        if ((u32)g_AdventurePoints <= 0x249EF) {
            if (g_EvTheApBox == 0) {
                Audio_StartUncachedEntry(0x10, 0, 0);
                obj->substate++;
            } else {
                obj->substate--;
            }
        } else if (g_EvTheApBox != 0xFF) {
            Audio_InvalidateAndRestart(0x10, 0);
            obj->substate++;
        } else {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    case 2:
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_HudHidden = 1;
        obj->timer = 360;
        obj->substate++;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 4:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_HudHidden = 0;
        obj->substate = 1;
        break;
    }
}
#endif

/* Rotate, rise or wait until the selected motion reaches its endpoint. */
void x09_RotRiseWaitMotionReaches(Obj *obj) {
    switch (obj->variant) {
    case 0:
        obj->rotX = (obj->rotX + 32) & 0xFFF;
        if (obj->rotX >= 0x400) obj->substate++;
        break;
    case 1:
        obj->rotX = (obj->rotX - 32) & 0xFFF;
        if (obj->rotX <= 0xC00) obj->substate++;
        break;
    case 2:
        obj->y.w += 0x8000;
        obj->rotX += 8;
        if (--obj->timer == -1) obj->substate++;
        break;
    case 3:
        if (--obj->timer == -1) obj->substate++;
        break;
    case 4:
        obj->rot = (obj->rot + 32) & 0xFFF;
        if (obj->rot >= 0x400) obj->substate++;
        break;
    case 5:
        obj->rot = (obj->rot - 32) & 0xFFF;
        if (obj->rot <= 0xC00) obj->substate++;
        break;
    }
}

extern u8 g_InvOrdinaryMushroom;
extern u8 x09_eventSpawnParam[];
/* Event controller: set up unless done, run the event steps (or follow the parent), spawn and wake six parts, then rotate. */
void x09_EventController(Obj *obj) {
    SPos pos;
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_InvOrdinaryMushroom) {
            obj->state = 3;
            break;
        }
        obj->state = state + 1;
        obj->drawMode = 19;
        obj->animIndex = 0xC00;
        obj->animStartFrame = 0xC00;
        obj->limitX = 0xC00;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->hitFlag = 0;
        obj->timer = 32;
        if (obj->variant == 0) {
            obj->boxHalfW = 18;
            obj->boxW = 36;
            obj->boxHalfH = 36;
            obj->boxH = 36;
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 0) {
            x09_SpawnSixEventPartsIn(obj);
#ifdef VERSION_JP
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) {
                    obj->substate++;
                }
                break;
            case 1:
                if ((u32)g_AdventurePoints <= 0x249EF) {
                    Audio_StartUncachedEntry(0x10, 0, 1);
                    obj->substate--;
                } else {
                    Audio_InvalidateAndRestart(0x10, 1);
                    obj->state = 2;
                    obj->substate = 0;
                }
                break;
            }
#else
            x09_EventMusic(obj);
#endif
            obj->hitFlag = 0;
        } else {
            obj->state = obj->parent->state;
            obj->substate = obj->parent->substate;
            obj->substate2 = obj->parent->substate2;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->variant == 0) {
                pos.x = obj->xRef->h.i;
                pos.y = obj->y.h.i - 0x20;
                pos.z = obj->xRef2->h.i;
                Obj_SpawnClass4Kind9(x09_eventSpawnParam, (s16 *)&pos, 0, -0x400, (u8 *)obj);
                (*(Obj **)((u8 *)obj + 0xB4))->state = 2;
                (*(Obj **)((u8 *)obj + 0xB8))->state = 2;
                (*(Obj **)((u8 *)obj + 0xBC))->state = 2;
                (*(Obj **)((u8 *)obj + 0xC0))->state = 2;
                (*(Obj **)((u8 *)obj + 0xC4))->state = 2;
                (*(Obj **)((u8 *)obj + 0xC8))->state = 2;
            }
            obj->substate++;
            break;
        case 1:
            x09_RotRiseWaitMotionReaches(obj);
            break;
        case 2:
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}


/* Check player overlap while the event is active and the player can interact. */
s32 x09_CheckPlayerOverlapEventPlayer(Obj *obj) {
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

extern u8 g_HudHidden, g_EvilPigGateX09;

/* Run the timed transition and activate two linked objects at full scale. */
void x09_RunTimedTransActivateTwo(Obj *obj) {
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
            g_EvilPigGateX09 = 1;
        }
        break;
    }
}

/* Start the stage 14 area 5 transition when the player touches the object. */
void x09_StartStage14Area5(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->inView && x09_CheckPlayerOverlapEventPlayer(obj)) {
            s32 x;
            s32 y;

            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            /* Keep the position reads after the event setup. */
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            sp_CamTargetY = y;
            obj->timer = 10;
            sp_CamTargetX = x;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            u8 next;

            g_Player.active = 5;
            g_Player.state = 5;
            g_HudHidden = 0;
            g_Player.inView = 0;
            g_Player.substate = 64;
            next = obj->substate2;
            obj->timer = 20;
            obj->substate2 = next + 1;
            g_NextStage = 14;
            g_NextArea = 5;
            g_NextEntry = 0;
        }
        break;
    case 2: {
        s16 timer = obj->timer;
        s16 scale;
        s16 secondScale;

        if (timer == 0) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer = timer - 1;
        }
        if ((obj->animIndex += 128) > 0x4000) {
            u8 next = obj->substate2;

            obj->animIndex = 0x4000;
            obj->substate2 = next + 1;
        }
        scale = obj->animIndex;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        obj->limitX = secondScale;
        break;
    }
    case 3: {
        s16 scale;
        s16 secondScale;

        if ((obj->animIndex += 128) > 0x4000) {
            obj->animIndex = 0x4000;
        }
        scale = obj->animIndex;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        *(volatile s16 *)&obj->limitX = secondScale;
        if (g_GameState.areaTransitionState == 1) {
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
}

extern u8 g_InvNavyEvilPigBag;
extern u16 x09_clutImageB[];
extern s16 x09_variantRotY[];

/* Animate the linked parts and dispatch the main object's transition. */
void x09_AnimLinkedPartsDispatchMain(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    u8 state = obj->state;
    s16 scale;
    s32 dx, dy;

    switch (state) {
    case 0:
        if (!g_InvNavyEvilPigBag || (g_EvilPigsDefeated & 0x20)) {
            obj->state = 3;
            break;
        }
        obj->state = state + 1;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 508;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x09_clutImageB);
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
        /* Scalar stores keep the progress flag load after all three writes. */
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s32 *)((u8 *)obj + 0x88) = x09_variantRotY[obj->variant];
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (!g_EvilPigGateX09) {
            obj->substate = 0;
            scale = 0x800;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            scale = 0x1000;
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
            obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            dx = (obj->originX >> 16) * obj->animIndex * 16;
            dy = (obj->originY >> 16) * obj->animIndex * 16;
            obj->xRef->w = parent->xRef->w + dx;
            obj->y.w = parent->y.w + dy;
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
                    if ((obj->rotY -= 32) < -0x638) {
                        *(s32 *)((u8 *)obj + 0x88) = -0x638;
                        obj->substate++;
                    }
                } else if ((obj->rotY += 32) > 0x638) {
                    *(s32 *)((u8 *)obj + 0x88) = 0x638;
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
            case 0: {
                s32 visible;

                if (!g_GameplayActive) {
                    visible = 0;
                } else if ((u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (visible) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x09_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x09_StartStage14Area5(obj);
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

extern void *x09_eventVariantAnimsC[];

/* Submit the sprite directly or scroll it relative to the camera. */
void x09_SubmitSpriteDirectlyScrollRel(Obj *obj) {
    s16 x, y;

    switch (obj->state) {
    case 0:
        obj->tpage = 9;
#ifdef VERSION_EU
        obj->y.h.i += 384;
#endif
        obj->renderFlags = 0;
        obj->anim = x09_eventVariantAnimsC[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 0;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->z.h.i = 0;
        obj->originZ = 0x980;
        obj->state++;
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            obj->inView = 1;
            ObjList6_Push(obj);
            break;
        case 1:
            x = obj->originX - sp_ViewLeft;
            if (x < -256) {
                x = (x & 0xFFFu) >> 3;
            } else {
                x >>= 3;
            }
            if (x < 352) {
                /* Keep the X store ahead of the vertical scroll load. */
                *(s16 *)((u8 *)obj + 0x12) = x;
                y = obj->originY - sp_ViewBottom;
                if (y < obj->originZ) {
                    y = obj->originZ;
                }
                y &= 0xFFF;
                y = (u16)y >> 4;
                obj->y.h.i = y;
                obj->inView = 1;
                ObjList6_Push(obj);
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

void Prop_SpawnSubtypeOverlayWithProg(s32 kind, s16 x, s16 y, s16 z);

/* Clear the event flag and trigger the positional effect when enabled. */
void x09_ClearEventFlagTriggerPositional(Obj *obj) {
    u8 enabled = g_TearJarEquipped;

#ifndef VERSION_JP
    g_BucketEquipped = 0;
#endif
    if (enabled != 0) {
        Prop_SpawnSubtypeOverlayWithProg(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

extern Obj *g_HeldObj;

/* Clear motion, update the linked object's rotation, and enter substate 3. */
void x09_ClearMotionUpdateLinkedObjs(Obj *obj) {
    obj->hitFlag = 0;
    obj->actionId = 3;
    obj->groundState = 0;
    obj->velX2 = 0;
    obj->velY2 = 0;
    obj->velX = 0;
    obj->velY = 0;
    obj->moveSpeed = 0;
    common_WrapTurnByteAngle(obj);
    g_HeldObj->rot = (0x100 - (u32)obj->rot) & 0xFF;
    obj->substate2 = 3;
}

/* Move the linked object with the carrier and release it after the animation. */
void x09_MoveLinkedObjCarrierRelease(Obj *obj) {
    Obj *other;
    Obj *spawn;

    switch (obj->substate3) {
    case 0:
        g_HeldObj->rot = obj->rotY - 192;
        common_CarryCurrentObjMove(obj);
        common_CheckButtonHudAnimF(obj);
        break;
    case 1:
        common_SetFacingFromPad(obj);
        other = g_HeldObj;
        other->xRef->h.i = obj->xRef->h.i;
        other->y.h.i = obj->y.h.i + other->boxHalfH;
        other->rot = obj->rotY - 192;
        common_ApplyGroupJumpGravity(obj);
        Obj_ApplyVelY2(obj);
        Anim_Tick(obj);
        if (obj->hitFlag || Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 64)) ||
            (sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump) ||
            Coll_ProbeGroundThreePoints(obj, 4, 0)) {
            obj->groundState = 0;
            obj->actionId = 0;
            obj->velY2 = 0;
            obj->substate3 = 2;
        }
        break;
    case 2:
        common_SetHudAnimIfChanged(obj, 15);
        if (Anim_Tick(obj)) {
            Sound_Play(34, 35);
            spawn = PoolEC_Alloc();
            if (spawn) {
                s32 x;
                Fix32 *pos;

                spawn->active = 1;
                spawn->type = 4;
                spawn->subtype = 6;
                spawn->variant = g_HeldObj->variant;
                spawn->dirFlags |= 2;
                spawn->x.h.i = obj->x.h.i;
                spawn->y.h.i = obj->y.h.i;
                spawn->z.h.i = obj->z.h.i;
                pos = spawn->xRef;
                x = pos->h.i;
                pos->h.i = (obj->dirFlags & 1) ? x - 16 : x + 16;
            }
            obj->velY2 = 0;
            obj->substate3 = 3;
        } else {
            common_HoldCurrentObjOnCircle(obj);
        }
        break;
    case 3:
        g_HeldObj->state = 3;
        common_SetHudAnimIfChanged(obj, 29);
        obj->rot = 512;
        obj->moveSpeed = 256;
        obj->groundState = 2;
        obj->actionId = 1;
        obj->velY2 = 0;
        obj->substate3 = 4;
        break;
    case 4:
        common_TurnToFacingAndCheckGrab(obj);
        break;
    }
}

extern Obj *g_LinkedObj;

/* Move the rotation center, position the sprite and update its phase. */
void x09_MoveRotCenterPosSprite(Obj *obj, s32 unused, s32 angle) {
    Obj *center = g_LinkedObj;
    s32 phase;
    u16 flags;
    u8 *state;
    s32 initial;

    obj->originX += center->velX2;
    flags = obj->dirFlags;
    obj->originY += center->velY2;
    if (flags & 1) {
        phase = (0x1BF - angle) & 0xFF;
        obj->xRef->h.i = Math_CosScale2(phase, g_PlayerWork[1]) + obj->originX;
        obj->y.h.i = Math_SinTableScale(phase, g_PlayerWork[1]) + obj->originY;
        obj->rotX = 0;
        obj->rot = 256 - (u8)angle;
    } else {
        phase = (angle + 0xC0) & 0xFF;
        obj->xRef->h.i = Math_CosScale2(phase, g_PlayerWork[1]) + obj->originX;
        obj->y.h.i = Math_SinTableScale(phase, g_PlayerWork[1]) + obj->originY;
        obj->rotX = 0;
        obj->rot = (u8)angle;
    }
    state = g_PlayerWork;
    initial = *(s16 *)(state + 14);
    if (state[8]) {
        phase = initial - *(s16 *)(state + 2);
    } else {
        phase = initial + *(s16 *)(state + 2);
    }
    *(s16 *)(state + 14) = phase;
}

#ifdef VERSION_JP
#define X09_PAD_UP     0x1000
#define X09_PAD_DOWN   0x4000
#define X09_PAD_UPDOWN 0x5000
#else
#define X09_PAD_UP     0x10
#define X09_PAD_DOWN   0x40
#define X09_PAD_UPDOWN 0x50
#endif

extern u8 g_PlayerClimbAnim[];
void common_ResetMotionPickReleaseAnim(Obj *obj);
s16 x09_SelectCollStreamPassMode(void *, s32, s32, s32);

/* Rotate around the carrier and respond to input during and after the turn. */
void x09_RotCarrierRespondInputTurn(Obj *obj) {
    u8 *state;
    s16 angle;
    s32 pos;
    u8 unused[8]; /* Keep the original stack frame size. */
    Fix32 *xp;
    /* Deliberately unset in case 1. The original passes the incoming low half
       of s2 to x09_MoveRotCenterPosSprite, which ignores its second argument. */
    s16 frame;
    volatile u16 *pad; /* Read the current buttons again at each check. */

    switch (obj->substate2) {
    case 0:
        state = g_PlayerWork;
        *(s16 *)&obj->workA = -0x420;
        *(s16 *)(state + 2) = 16;
        *(s16 *)(state + 14) = 0;
        obj->moveSpeed = 2;
        state[8] = 0;
        g_PlayerWork[9] = 0;
        *(s16 *)(g_PlayerWork + 12) = 0;
        *(u16 *)(g_PlayerWork + 40) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 42) = 0xFFFF;
        obj->throwAngle = 1;
        obj->velX = 0;
        obj->velY = 0;
        obj->slopeAngle = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        common_HandControlAndClear(obj);
        obj->throwAngle = 0;
        obj->anim = g_PlayerClimbAnim;
        Anim_Step(obj, 0);
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i - 4;
        Sound_Play2(4, 0x7F);
        obj->substate2++;
        /* fall through */
    case 1:
        common_AdvanceSwingQuadrant(obj);
        if (!*(s16 *)&obj->workA && *(s16 *)(g_PlayerWork + 14) > 0) {
            obj->moveSpeed--;
            common_SetHudFieldsTable4578(obj);
        }
        angle = (s16)obj->workA >> 4;
        *(u16 *)(g_PlayerWork + 46) = 0xFFFF;
        g_PlayerWork[1] = 18;
        x09_MoveRotCenterPosSprite(obj, frame, angle);
        if (obj->moveSpeed < 2) {
            obj->substate2++;
        }
        break;
    case 2:
        common_AdvanceSwingQuadrant(obj);
        if (!*(s16 *)&obj->workA) {
            if (*(s16 *)(g_PlayerWork + 14) > 0) {
                obj->moveSpeed--;
                common_SetHudFieldsTable4578(obj);
            } else {
                g_PlayerWork[9] = 1;
            }
        }
        common_SetHudAnimIfChanged(obj, 7);
        Anim_Tick(obj);
        angle = (s16)obj->workA >> 4;
        /* Extract the low byte before the signed shift. A mask gives a logical shift. */
        frame = (s32)((u32)angle << 24 >> 24) >> 2;
        x09_MoveRotCenterPosSprite(obj, frame, angle);
        if (!obj->moveSpeed) {
            obj->rot = 0;
            xp = obj->xRef;
            pos = obj->animIndex;
            xp->h.i = (obj->dirFlags & 1) ? pos - 8 : pos + 8;
            obj->y.h.i = obj->animStartFrame + 12;
            obj->substate2++;
        }
        if (g_PlayerWork[9]) {
            x09_MoveRotCenterPosSprite(obj, frame, angle);
            pad = g_PadHeld;
            if (*pad & sp_BtnJump) {
                g_PlayerWork[9] = 0;
                obj->substate = 0x27;
                obj->substate2 = 0;
            }
            if (*pad & X09_PAD_UP) {
                g_PlayerWork[9] = 0;
                {
                    s16 x, y;
                    Fix32 *xp = obj->xRef;
                    s32 pos;
                    /* Keep the second X read in v1 across the probe. */
                    register s32 next asm("v1");
                    Obj *carrier;

                    pos = xp->h.i;
                    xp->h.i = (obj->dirFlags & 1) ? pos - 4 : pos + 4;
                    next = obj->xRef->h.i;
                    x = (obj->dirFlags & 1) ? next - 4 : next + 4;
                    y = obj->y.h.i - 16;
                    carrier = g_LinkedObj;
                    x -= carrier->xRef->h.i - carrier->boxHalfW;
                    y -= carrier->y.h.i + (carrier->boxH - carrier->boxHalfH);
                    if ((u16)x < carrier->boxW) {
                        x09_SelectCollStreamPassMode(obj, x, y, carrier->subtype);
                    }
                }
                obj->substate = 0x27;
                obj->substate2 = 0;
            }
            if (g_PadHeld[0] & X09_PAD_DOWN) {
                {
                    s16 x, y;
                    Fix32 *xp = obj->xRef;
                    s32 pos;
                    /* Keep the second X read in v1 across the probe. */
                    register s32 next asm("v1");
                    Obj *carrier;

                    pos = xp->h.i;
                    xp->h.i = (obj->dirFlags & 1) ? pos - 4 : pos + 4;
                    next = obj->xRef->h.i;
                    x = (obj->dirFlags & 1) ? next - 8 : next + 8;
                    y = obj->y.h.i - 16;
                    carrier = g_LinkedObj;
                    x -= carrier->xRef->h.i - carrier->boxHalfW;
                    y -= carrier->y.h.i + (carrier->boxH - carrier->boxHalfH);
                    if ((u16)x < carrier->boxW) {
                        x09_SelectCollStreamPassMode(obj, x, y, carrier->subtype);
                    }
                }
                g_PlayerWork[9] = 0;
                obj->contactState = 6;
                obj->substate = 13;
                obj->substate2 = 0;
                obj->y.h.i += 9;
            }
        }
        break;
    case 3:
        obj->xRef->h.i += g_LinkedObj->velX2;
        obj->y.h.i += g_LinkedObj->velY2;
        Anim_Tick(obj);
        pad = g_PadHeld;
        if (*pad & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            obj->substate = 0x27;
            obj->substate2 = 0;
        }
        if (*pad & X09_PAD_UP) {
            g_PlayerWork[9] = 0;
            obj->substate = 0x27;
            obj->substate2 = 0;
        }
        if (*pad & X09_PAD_DOWN) {
            obj->y.h.i += 9;
            {
                s16 x, y;
                Fix32 *xp = obj->xRef;
                s32 pos;
                /* Keep the second X read in v1 across the probe. */
                register s32 next asm("v1");
                Obj *carrier;

                pos = xp->h.i;
                xp->h.i = (obj->dirFlags & 1) ? pos - 4 : pos + 4;
                next = obj->xRef->h.i;
                x = (obj->dirFlags & 1) ? next - 8 : next + 8;
                y = obj->y.h.i - 16;
                carrier = g_LinkedObj;
                x -= carrier->xRef->h.i - carrier->boxHalfW;
                y -= carrier->y.h.i + (carrier->boxH - carrier->boxHalfH);
                if ((u16)x < carrier->boxW) {
                    x09_SelectCollStreamPassMode(obj, x, y, carrier->subtype);
                }
            }
            g_PlayerWork[9] = 0;
            obj->contactState = 6;
            obj->substate = 0x25;
            obj->substate2 = 0;
        }
        break;
    }
    common_ResetMotionPickReleaseAnim(obj);
}


/* Ride along with the carrier object: on entry reset the ride state, then leave on button presses. */
void x09_RideCarrierObjOnEntry(Obj *obj) {
    u8 *state;
    u8 *again;

    obj->xRef->h.i += g_LinkedObj->velX2;
    obj->y.h.i += g_LinkedObj->velY2;
    switch (obj->substate2) {
    case 0:
        state = g_PlayerWork;
        obj->workA = 0;
        state[8] = 0;
        /* The original reloads the pointer after the byte store. */
        again = g_PlayerWork;
        *(s16 *)(state + 14) = 0;
        *(s16 *)(state + 2) = 0;
        again[9] = 0;
        *(s16 *)(g_PlayerWork + 12) = 0;
        *(u16 *)(g_PlayerWork + 40) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 42) = 0xFFFF;
        obj->velX = 0;
        obj->velY = 0;
        obj->slopeAngle = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        /* The original rewrites x unchanged here. */
        obj->xRef->h.i = obj->xRef->h.i;
        obj->y.h.i += 4;
        common_HandControlAndClear(obj);
        Sound_Play2(4, 0x7F);
        common_SetHudAnimIfChanged(obj, 7);
        obj->substate2++;
    case 1:
        Anim_Tick(obj);
        if (sp_PadPressed & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            obj->state = 1;
            obj->substate = 0x27;
            obj->substate2 = 0;
            obj->y.h.i += 16;
        }
        if (sp_PadPressed & X09_PAD_UP) {
            g_PlayerWork[9] = 0;
            obj->state = 1;
            obj->substate = 0x27;
            obj->substate2 = 0;
            obj->y.h.i += 16;
        }
        if (sp_PadPressed & X09_PAD_DOWN) {
            g_PlayerWork[9] = 0;
            obj->contactState = 6;
            obj->substate = 0x25;
            obj->substate2 = 0;
            obj->y.h.i += 9;
        }
        break;
    }
    common_ResetMotionPickReleaseAnim(obj);
}

extern u8 g_PlayerJumpAnim[];

/* Play the cue, select the animation, and advance the substate. */
void x09_PlayCueSelectAnimAdvance(Obj *obj) {
    s32 index;
    u8 state;
    u8 rotation;

    Sound_Play2(0x1C, 0x7F);
    obj->groundState = 0;
    obj->anim = g_PlayerJumpAnim;
    Anim_Step(obj, 4);
    index = obj->slopeAngle;
    state = obj->substate2;
    obj->throwAngle = 0;
    obj->rotY = 0;
    rotation = common_slopeRotTable[index];
    obj->substate2 = state + 1;
    obj->rot = rotation;
}

s16 x09_SelectCollStreamRunProbe(void *, s32, s32, s32);
s16 x09_SelectCollStreamRunProbe2(void *, s32, s32, s32);

/* Jump off the carrier and check for contact on the return arc. */
void x09_JumpOffCarrierCheckContact(Obj *obj) {
    Obj *other;
    Fix32 *xp;
    s16 x, y;

    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        common_SetHudAnimIfChanged(obj, 9);
        obj->workA = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        obj->moveSpeed = 0;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
#ifdef VERSION_JP
        if (*(u16 *)obj->anim == 0x87) {
#else
        if (*(u16 *)obj->anim == 0x61) {
#endif
            obj->velX2 = obj->dirFlags & 1 ? -448 : 448;
            obj->velY2 = -704;
            obj->rotY = 256;
            obj->substate2 = 2;
        } else {
            Obj *carrier = g_LinkedObj;
            obj->xRef->h.i = carrier->velX2 + obj->originX;
            obj->y.h.i = carrier->velY2 + (((s16 *)obj->anim)[2] + obj->originY);
        }
        break;
    case 2:
        if (obj->dirFlags & 1) {
            obj->rotY += 16;
            if (obj->rotY > 368) {
                obj->rotY = 368;
            }
        } else {
            obj->rotY -= 16;
            if (obj->rotY < 176) {
                obj->rotY = 176;
            }
        }
        obj->rot = *(u8 *)&obj->rotY;
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 128;
        if (obj->velY2 > 0) {
            obj->velX2 = obj->dirFlags & 1 ? -256 : 256;
            obj->groundState = 2;
            obj->contactState = 0;
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (obj->dirFlags & 1) {
            obj->rotY += 32;
            if (obj->rotY <= 352) {
                goto move;
            }
            goto turn;
        } else {
            obj->rotY -= 32;
            if (obj->rotY < 160) {
            turn:
                obj->anim = g_PlayerJumpAnim;
                Anim_Step(obj, 3);
                obj->rotY = 256;
                obj->timer = 12;
                obj->substate2++;
            }
        }
    move:
        xp = obj->xRef;
        obj->rot = *(u8 *)&obj->rotY;
        xp->w += obj->velX2 * 256;
        other = g_LinkedObj;
        {
            /* Keep the signed step in v0. Separate the loads so the X pointer
             * reload precedes scaling and the speed is read again before storing Y. */
            register s32 dy asm("v0");
            s32 pos;
            u16 speed;
            do {
                dy = obj->velY2;
            } while (0);
            do {
                pos = obj->y.w;
                xp = *(Fix32 *volatile *)&obj->xRef;
            } while (0);
            dy *= 256;
            pos += dy;
            do {
                speed = *(volatile u16 *)&obj->velY2;
            } while (0);
            obj->y.w = pos;
            obj->velY2 = speed + 128;
        }
        {
            /* Keep the width in v1 while loading the carrier X coordinate. */
            register u16 width asm("v1") = other->boxHalfW;
            x = xp->h.i - (other->xRef->h.i - width);
        }
        y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
        if ((u16)x < other->boxW && (obj->hitFlag || x09_SelectCollStreamRunProbe2(obj, x, y, other->subtype))) {
            common_StartAnimDB0Sub5(obj);
        }
        break;
    case 4:
        if (obj->dirFlags & 1) {
            obj->rotY += 16;
            if (obj->rotY > 304) {
                obj->rotY = 304;
            }
        } else {
            obj->rotY -= 16;
            if (obj->rotY < 208) {
                obj->rotY = 208;
            }
        }
        obj->rot = *(u8 *)&obj->rotY;
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 128;
        if (obj->velY2 > 1664) {
            obj->velY2 = 1664;
        }
        other = g_LinkedObj;
        x = obj->xRef->h.i - (other->xRef->h.i - other->boxHalfW);
        y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
        if ((u16)x < other->boxW) {
            if (obj->hitFlag || x09_SelectCollStreamRunProbe2(obj, x, y, other->subtype)) {
                s32 index;
                u8 state;
                u8 rotation;

                Sound_Play2(0x1C, 0x7F);
                obj->groundState = 0;
                obj->anim = g_PlayerJumpAnim;
                Anim_Step(obj, 4);
                index = obj->slopeAngle;
                state = obj->substate2;
                obj->throwAngle = 0;
                obj->rotY = 0;
                rotation = common_slopeRotTable[index];
                obj->substate2 = state + 1;
                obj->rot = rotation;
            } else if (--obj->timer <= 0) {
                obj->actionId = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
            }
        }
        break;
    case 5:
        obj->xRef->h.i += g_LinkedObj->velX2;
        obj->y.h.i += g_LinkedObj->velY2;
        if (Anim_Tick(obj)) {
            obj->depth = -8;
            *(s16 *)(g_PlayerWork + 2) = 0;
            obj->contactState = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->throwAngle = 0;
            obj->anim = g_PlayerIdleAnim;
            Anim_ReloadCountdown(obj);
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Move along the carrier, probing above, below and ahead for contact. */
void x09_MoveCarrierProbingAheadContact(Obj *obj) {
    Obj *other;
    s16 px, x, y, hits, py;

    obj->xRef->h.i += g_LinkedObj->velX2;
    obj->y.h.i += g_LinkedObj->velY2;
    switch (obj->substate2) {
    case 0:
        common_SetHudAnimIfChanged(obj, 10);
        obj->rot = 0;
        obj->workA = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        obj->moveSpeed = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->throwAngle = 1;
        obj->substate2++;
    case 1:
        hits = 0;
        if (!(g_PadHeld[0] & X09_PAD_UPDOWN)) {
            common_SetHudAnimIfChanged(obj, 10);
        } else if (g_PadHeld[0] & X09_PAD_UP) {
            common_SetHudAnimIfChanged(obj, 11);
            /* The two upward probes sample the same X and reload Y. */
            px = obj->xRef->h.i + (obj->dirFlags & 1 ? -8 : 8);
            py = obj->y.h.i;
            other = g_LinkedObj;
            x = px - (other->xRef->h.i - other->boxHalfW);
            y = other->y.h.i + (other->boxH - other->boxHalfH);
            if ((u16)x < other->boxW) {
                hits += x09_SelectCollStreamRunProbe(obj, x, (s16)((s16)(py - 21) - y), other->subtype);
            }
            other = g_LinkedObj;
            x = px - (other->xRef->h.i - other->boxHalfW);
            y = other->y.h.i + (other->boxH - other->boxHalfH);
            if ((u16)x < other->boxW) {
                hits += x09_SelectCollStreamRunProbe(obj, x, (s16)((s16)(obj->y.h.i - 21) - y), other->subtype);
            }
            if (!hits) obj->y.w -= 0x18000;
            if (!(sp_FrameCount & 15)) Sound_Play(0x1D, 0);
        } else if (g_PadHeld[0] & X09_PAD_DOWN) {
            common_SetHudAnimIfChanged(obj, 12);
            if (!(sp_FrameCount & 15)) Sound_Play(0x1D, 0);
            obj->y.w += 0x28000;
            if (obj->hitFlag) {
                obj->rot = common_slopeRotTable[obj->slopeAngle];
                obj->throwAngle = 0;
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                break;
            }
            px = obj->xRef->h.i + (obj->dirFlags & 1 ? 8 : -8);
            y = obj->y.h.i + 16;
            other = g_LinkedObj;
            x = px - (other->xRef->h.i - other->boxHalfW);
            y -= other->y.h.i + (other->boxH - other->boxHalfH);
            if ((u16)x < other->boxW && (obj->hitFlag || x09_SelectCollStreamRunProbe2(obj, x, y, other->subtype))) {
                obj->rot = common_slopeRotTable[obj->slopeAngle];
                obj->throwAngle = 0;
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        obj->xRef->h.i = obj->xRef->h.i + (obj->dirFlags & 1 ? -2 : 2);
        px = obj->xRef->h.i + (obj->dirFlags & 1 ? -8 : 8);
        y = obj->y.h.i - 16;
        other = g_LinkedObj;
        x = px - (other->xRef->h.i - other->boxHalfW);
        y -= other->y.h.i + (other->boxH - other->boxHalfH);
        if ((u16)x < other->boxW) {
            switch (x09_SelectCollStreamPassMode(obj, x, y, other->subtype)) {
            case 0:
                g_PlayerWork[8] = 1;
                obj->xRef->h.i = obj->xRef->h.i + (obj->dirFlags & 1 ? 4 : -4);
                obj->velX2 = 0;
                obj->velY2 = 0;
                obj->moveSpeed = 0;
                obj->velX = 0;
                obj->velY = 0;
                obj->actionId = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
                obj->throwAngle = 0;
                break;
            case 2:
                obj->contactState = 5;
                obj->substate = 0x26;
                obj->substate2 = 0;
                break;
            }
        }
        break;
    }
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        obj->groundState = 1;
        obj->contactState = 0;
        obj->throwAngle = 0;
        /* Keep the X store before the options check. */
        *(volatile s16 *)&obj->xRef->h.i = obj->xRef->h.i + (obj->dirFlags & 1 ? 16 : -16);
        if (g_AbilityFlags & 0x40) {
            if (g_PadHeld[0] & sp_BtnConfirm) obj->eventFlag = 1;
        }
        obj->substate = 2;
        obj->substate2 = 0;
    }
    if (obj->hitFlag) {
        Sound_Play2(0x1C, 0x7F);
        g_PlayerWork[8] = 0;
        obj->eventFlag = 0;
        obj->actionId = 0;
        obj->groundState = 0;
        obj->contactState = 0;
        obj->throwAngle = 0;
        obj->rot = common_slopeRotTable[obj->slopeAngle];
        obj->substate = 3;
        obj->substate2 = 1;
    } else if (Coll_ProbeGroundThreePoints(obj, 0, 0)) {
        Sound_Play2(0x1C, 0x7F);
        g_PlayerWork[8] = 0;
        obj->eventFlag = 0;
        obj->actionId = 0;
        obj->groundState = 0;
        obj->contactState = 0;
        obj->throwAngle = 0;
        obj->rot = common_slopeRotTable[obj->slopeAngle];
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

s16 x09_SelectCollStreamRunProbe3(void *, s32, s32, s32);

/* Find an active type-0x1C object whose collision probe succeeds. */
s32 x09_FindParentLinkedActor(Obj *obj) {
    Obj **list = (Obj **)sp_ObjList4Saved;
    Obj *other;
    s16 x, y;

    sp_ScanCount = sp_ObjList4SavedCount;
    if (!sp_ScanCount) goto done;
next:
    other = *list++;
    sp_ScanCount--;
    /* Test the type byte separately from the active flag. */
    if (!(other->active & 1) || *((u8 *)other + 2) != 0x1C) goto skip;
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) goto skip;
    x = obj->xRef->h.i - other->xRef->h.i +
        (obj->boxHalfW + other->boxHalfW);
    if ((u16)x >= other->boxW + obj->boxW) goto skip;
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->boxHalfH + obj->boxHalfH)) >= other->boxH + obj->boxH) goto skip;
    x = obj->xRef->h.i - (other->xRef->h.i - other->boxHalfW);
    if ((u16)x >= other->boxW) goto skip;
    y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
    if (x09_SelectCollStreamRunProbe3(obj, x, y, other->subtype)) return 1;
skip:
    if (sp_ScanCount) goto next;
done:
    return 0;
}

extern u8 g_DeathFruitCount[], g_X09DeathFruitFlags[];
extern void *x09_eventAnimA, *x09_eventAnimK;

/* Spin while falling, play the impact animation and mark the slot as used. */
void x09_SpinFallingPlayImpactAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->tpage = 9;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x09_eventAnimA;
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        obj->active = 2;
        obj->actionFlag = 0;
        obj->health = 0;
        obj->moveTable = g_MoveTableBounceL;
        obj->drawMode = 2;
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 20) & 0xFF;
        } else {
            obj->rot = (obj->rot - 20) & 0xFF;
        }
        obj->y.w += 5 << 16;
        if (x09_FindParentLinkedActor(obj) || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
            obj->active = 2;
            obj->actionFlag = 0;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        if (!Obj_DispatchIfVisible(obj)) {
            obj->state = 2;
            obj->substate = 1;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->fixedDepth = 1;
                obj->rot = 0;
                obj->depth = 4;
                obj->actionFlag = 0;
                obj->y.h.i -= 10;
                Sound_PlayGetChannel(7);
                common_SpawnStageScoreDisplay(500, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                obj->anim = x09_eventAnimK;
                Anim_ReloadCountdown(obj);
                obj->substate2++;
                break;
            case 1:
                if (Anim_Tick(obj)) {
                    obj->substate2 = 0;
                    obj->substate++;
                }
                break;
            }
            if (!Obj_DispatchIfVisible(obj)) {
                obj->substate++;
            }
            break;
        case 1:
            Text_AllocObject(g_DeathFruitCount[0] + 41, 2);
            g_DeathFruitCount[0]++;
            g_X09DeathFruitFlags[obj->variant] = 1;
            obj->state++;
            break;
        }
        break;
    case 3:
        PoolEC_Free(obj);
        break;
    }
}

extern u8 g_InvBluePowder, g_ItemHandlerIds[];
extern void (*g_ItemCollectHandlers[])(Obj *);

/* Initialize or release the item and dispatch its subtype-specific action. */
void x09_InitReleaseItemDispatchSubtype(Obj *obj) {
    switch (obj->state) {
    case 0:
#ifdef VERSION_JP
        if (g_InvBluePowder != 0) {
#else
        if (g_InvBluePowder != 0 || g_MouseFormActive != 0) {
#endif
            obj->state = 3;
        } else {
            Item_InitFromDesc(obj);
            obj->active = 2;
            obj->state++;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj) != 0) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

typedef struct {
    u32 tag, color;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X09Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X09Part;

/* Shift each product before adding it to the projected origin. */
#define X09_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* The first X projection keeps the first product in t1 and the second in v1. */
#define X09_TOP_X(dst, x, dx, dy, back) { \
    register s32 coefficient asm("v0") = g_CosTable256[back]; \
    register s32 first asm("t1") = -(dx) * coefficient; \
    register s32 second asm("v1"); \
    coefficient = g_CosTable256[((back) + 192) & 255]; \
    second = -(dy); \
    second *= coefficient; \
    coefficient = first >> 12; \
    (dst) = (x) + coefficient + (second >> 12); \
}

/* Reverse those registers and narrow the partial sum for the next four coordinates. */
#define X09_PROJECT_PAIR(dst, origin, table, dx, dy, angle, turn) { \
    register s32 coefficient asm("v0") = (table)[angle]; \
    register s32 first asm("v1") = (dx) * coefficient; \
    register s16 partial asm("v0"); \
    register s32 second asm("t1"); \
    coefficient = (table)[((angle) + (turn)) & 255]; \
    second = (dy) * coefficient; \
    partial = (origin) + (first >> 12); \
    first = second >> 12; \
    (dst) = partial + first; \
}

/* Draw the rotated sprite, mirroring the parts by facing. */
void x09_DrawSpriteParts(Obj *obj) {
    X09Quad *quad;
    X09Part *part;
    /* Keep the frame in a1 and reload its base for the part offset. */
    register s16 *frame asm("a1");
    s32 screen;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    s32 failed;

    if (!obj->anim) {
        return;
    }
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X09Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        /* Load both offsets as bytes before extending their signs. */
        dx = (s8)*(u8 *)&part->x;
        dy = (s8)*(u8 *)&part->y;
        quad = (X09Quad *)sp_NextPrim;
        width = part->width;
        height = part->height;
        if (obj->dirFlags & 1) {
            X09_TOP_X(quad->x0, x, dx, dy, back);
            X09_PROJECT_PAIR(quad->y0, y, g_SinTable, -dx, -dy, back, 192);
            X09_PROJECT_PAIR(quad->x1, x, g_CosTable256, dx + width, -dy, angle, 64);
            X09_PROJECT_PAIR(quad->y1, y, g_SinTable, dx + width, -dy, angle, 64);
            X09_PROJECT_PAIR(quad->x2, x, g_CosTable256, -dx, dy + height, back, 64);
            quad->y2 = X09_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x3 = X09_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y3 = X09_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        } else {
            dx = -(dx + width);
            X09_TOP_X(quad->x1, x, dx, dy, back);
            X09_PROJECT_PAIR(quad->y1, y, g_SinTable, -dx, -dy, back, 192);
            X09_PROJECT_PAIR(quad->x0, x, g_CosTable256, dx + width, -dy, angle, 64);
            X09_PROJECT_PAIR(quad->y0, y, g_SinTable, dx + width, -dy, angle, 64);
            X09_PROJECT_PAIR(quad->x3, x, g_CosTable256, -dx, dy + height, back, 64);
            quad->y3 = X09_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x2 = X09_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y2 = X09_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            /* Keep the default command in v1 while testing the transparency flag. */
            register s32 command asm("v1") = 0x2D;

            ((u8 *)quad)[7] = command;
            if (obj->renderFlags >> 7) {
                ((u8 *)quad)[7] = 0x2F;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&quad->uv0)[1] = obj->clut;
            }
            ((u8 *)quad)[7] &= ~1;
            ((u8 *)quad)[4] = obj->auxWork32;
            ((u8 *)quad)[5] = *(s32 *)obj->pad60;
            ((u8 *)quad)[6] = obj->scale;
            if (obj->fixedDepth) {
                failed = Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            } else {
                failed = Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            }
            if (!failed) {
                sp_NextPrim += sizeof(*quad);
            }
        }
        part++;
    } while (--sp_RenderTemp);
}

#undef X09_TOP_X
#undef X09_PROJECT_PAIR
#undef X09_PROJECT

typedef struct {
    s16 x, y, z;
    u16 uv;
} X09Vert;

#ifdef VERSION_JP
typedef struct {
    u32 rgb;
    u32 uv0;
    u32 uv1;
    u16 uv2, pad;
    X09Vert v0, v1, v2;
} X09SrcFT3;
#else
typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb;
    X09Vert v0, v1, v2;
} X09SrcFT3;
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u16 x2, y2;
    u8 u2, v2;
    u16 pad;
} X09PolyFT3;

/* Project and submit a group of flat-textured triangles to the ordering table. */
u8 *x09_ProjectSubmitGroupFlatTex(void *model, void *ot) {
    u32 count = *(u32 *)model;
    u32 *otEntry;

    model = (u8 *)model + 4;
    if (count != 0) {
        u32 tagLen = 0x07000000;
#ifdef VERSION_JP
        u8 *rgbPtr = (u8 *)model;
#endif

        do {
            X09PolyFT3 *poly;

            gte_ldv3c(&((X09SrcFT3 *)model)->v0);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&sp_ProjXY);
            if (sp_ProjXY <= 0) {
                goto next;
            }
            gte_avsz3();
            gte_stotz_m(otEntry);
            poly = (X09PolyFT3 *)sp_NextPrim;
            gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
            if (poly->y0 > 240 && poly->y1 > 240 && poly->y2 > 240) {
                goto next;
            }
            if (poly->x0 > 320 && poly->x1 > 320 && poly->x2 > 320) {
                goto next;
            }
#ifdef VERSION_JP
            *(u32 *)&poly->r0 = *(u32 *)rgbPtr;
            *(u32 *)&poly->u0 = ((X09SrcFT3 *)rgbPtr)->uv0;
            *(u32 *)&poly->u1 = ((X09SrcFT3 *)rgbPtr)->uv1;
            {
                u16 uv2 = ((X09SrcFT3 *)rgbPtr)->uv2;
                poly->code = 0x24;
                *(u16 *)&poly->u2 = uv2;
            }
            poly->r0 = (poly->r0 > ((s32)otEntry >> 2)) ? poly->r0 - ((s32)otEntry >> 2) : 8;
            poly->g0 = (poly->g0 > ((s32)otEntry >> 2)) ? poly->g0 - ((s32)otEntry >> 2) : 8;
            poly->b0 = (poly->b0 > ((s32)otEntry >> 2)) ? poly->b0 - ((s32)otEntry >> 2) : 8;
#else
            *(u32 *)&poly->r0 = ((X09SrcFT3 *)model)->rgb;
            poly->clut = ((X09SrcFT3 *)model)->clut;
            poly->tpage = ((X09SrcFT3 *)model)->tpage;
            *(u16 *)&poly->u0 = ((X09SrcFT3 *)model)->v0.uv;
            *(u16 *)&poly->u1 = ((X09SrcFT3 *)model)->v1.uv;
            *(u16 *)&poly->u2 = ((X09SrcFT3 *)model)->v2.uv;
#endif
            otEntry = (u32 *)(((s32)otEntry << 2) + (u32)ot);
            if ((u32)((u8 *)otEntry - sp_CurFrameBuffer) < 0xCA0) {
                u32 prev = *otEntry;

                *otEntry = (u32)poly;
                poly->tag = prev | tagLen;
                sp_NextPrim += sizeof(*poly);
            }
        next:
            model = (u8 *)model + sizeof(X09SrcFT3);
#ifdef VERSION_JP
            rgbPtr += sizeof(X09SrcFT3);
#endif
        } while (--count != 0);
    }
    return (u8 *)model;
}

#ifdef VERSION_JP
typedef struct {
    u32 rgb;
    u32 uv0;
    u32 uv1;
    u16 uv2, pad2;
    u16 uv3, pad3;
    X09Vert v0, v1, v2, v3;
} X09SrcFT4;
#else
typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb;
    X09Vert v0, v1, v2, v3;
} X09SrcFT4;
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} X09PolyFT4;

#ifdef VERSION_JP
typedef struct {
    u32 rgb0;
    u32 uv0;
    u32 rgb1;
    u32 uv1;
    u32 rgb2;
    u16 uv2, pad2;
    X09Vert v0, v1, v2;
} X09SrcGT3;
#else
typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    X09Vert v0, v1, v2;
} X09SrcGT3;
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, pad1;
    u16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, pad2;
    u16 x2, y2;
    u8 u2, v2;
    u16 pad3;
} X09PolyGT3;

#ifdef VERSION_JP
typedef struct {
    u32 rgb0;
    u32 uv0;
    u32 rgb1;
    u32 uv1;
    u32 rgb2;
    u16 uv2, pad2;
    u32 rgb3;
    u16 uv3, pad3;
    X09Vert v0, v1, v2, v3;
} X09SrcGT4;
#else
typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u32 rgb3;
    X09Vert v0, v1, v2, v3;
} X09SrcGT4;
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, pad1;
    u16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, pad2;
    u16 x2, y2;
    u8 u2, v2;
    u16 pad3;
    u8 r3, g3, b3, pad4;
    u16 x3, y3;
    u8 u3, v3;
    u16 pad5;
} X09PolyGT4;

/* Project and submit a group of flat-textured quads to the ordering table. */
u8 *x09_ProjectSubmitGroupFlatTex2(void *model, void *ot) {
    u32 count = *(u32 *)model;
    u32 *otEntry;

    model = (u8 *)model + 4;
    if (count != 0) {
        u32 tagLen = 0x09000000;
#ifdef VERSION_JP
        u8 *rgbPtr = (u8 *)model;
#endif

        do {
            X09PolyFT4 *poly;
            u8 *fb;
            u32 diff;

            gte_ldv3c(&((X09SrcFT4 *)model)->v0);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&sp_ProjXY);
            if (sp_ProjXY <= 0) {
                goto next;
            }
            poly = (X09PolyFT4 *)sp_NextPrim;
            gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
            gte_ldv0(&((X09SrcFT4 *)model)->v3);
            gte_rtps();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY & 0x7F810000) {
                goto next;
            }
            gte_avsz4();
            gte_stotz_m(otEntry);
            gte_stsxy(&poly->x3);
            if (poly->y0 > 240 && poly->y1 > 240 && poly->y2 > 240 && poly->y3 > 240) {
                goto next;
            }
            if (poly->x0 > 320 && poly->x1 > 320 && poly->x2 > 320 && poly->x3 > 320) {
                goto next;
            }
#ifdef VERSION_JP
            *(u32 *)&poly->r0 = *(u32 *)rgbPtr;
            *(u32 *)&poly->u0 = ((X09SrcFT4 *)rgbPtr)->uv0;
            *(u32 *)&poly->u1 = ((X09SrcFT4 *)rgbPtr)->uv1;
            *(u16 *)&poly->u2 = ((X09SrcFT4 *)rgbPtr)->uv2;
            {
                u16 uv3 = ((X09SrcFT4 *)rgbPtr)->uv3;
                poly->code = 0x2C;
                *(u16 *)&poly->u3 = uv3;
            }
            poly->r0 = (poly->r0 > ((s32)otEntry >> 2)) ? poly->r0 - ((s32)otEntry >> 2) : 8;
            poly->g0 = (poly->g0 > ((s32)otEntry >> 2)) ? poly->g0 - ((s32)otEntry >> 2) : 8;
            poly->b0 = (poly->b0 > ((s32)otEntry >> 2)) ? poly->b0 - ((s32)otEntry >> 2) : 8;
#else
            *(u32 *)&poly->r0 = ((X09SrcFT4 *)model)->rgb;
            poly->clut = ((X09SrcFT4 *)model)->clut;
            poly->tpage = ((X09SrcFT4 *)model)->tpage;
            *(u16 *)&poly->u0 = ((X09SrcFT4 *)model)->v0.uv;
            *(u16 *)&poly->u1 = ((X09SrcFT4 *)model)->v1.uv;
            *(u16 *)&poly->u2 = ((X09SrcFT4 *)model)->v2.uv;
            *(u16 *)&poly->u3 = ((X09SrcFT4 *)model)->v3.uv;
#endif
            otEntry = (u32 *)(((s32)otEntry << 2) + (u32)ot);
            fb = sp_CurFrameBuffer;
            diff = (u8 *)otEntry - fb;
            if (diff < 4) {
                otEntry = (u32 *)(fb + 0x10);
            } else if (diff >= 0xCA0) {
                goto next;
            }
            {
                u32 prev = *otEntry;

                *otEntry = (u32)poly;
                poly->tag = prev | tagLen;
                sp_NextPrim += sizeof(*poly);
            }
        next:
            model = (u8 *)model + sizeof(X09SrcFT4);
#ifdef VERSION_JP
            rgbPtr += sizeof(X09SrcFT4);
#endif
        } while (--count != 0);
    }
    return (u8 *)model;
}

/* Project and submit a group of Gouraud-textured triangles to the ordering table. */
u8 *x09_ProjectSubmitGroupGouraudTex(void *model, void *ot) {
    u32 count = *(u32 *)model;
    u32 *otEntry;

    model = (u8 *)model + 4;
    if (count != 0) {
        u32 tagLen = 0x09000000;
#ifdef VERSION_JP
        u8 *rgbPtr = (u8 *)model;
#endif

        do {
            X09PolyGT3 *poly;
            u8 *fb;
            u32 diff;

            gte_ldv3c(&((X09SrcGT3 *)model)->v0);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&sp_ProjXY);
            if (sp_ProjXY <= 0) {
                goto next;
            }
            gte_avsz3();
            gte_stotz_m(otEntry);
            poly = (X09PolyGT3 *)sp_NextPrim;
            gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
            if (poly->y0 > 240 && poly->y1 > 240 && poly->y2 > 240) {
                goto next;
            }
            if (poly->x0 > 320 && poly->x1 > 320 && poly->x2 > 320) {
                goto next;
            }
#ifdef VERSION_JP
            *(u32 *)&poly->r0 = *(u32 *)rgbPtr;
            *(u32 *)&poly->r1 = ((X09SrcGT3 *)rgbPtr)->rgb1;
            *(u32 *)&poly->r2 = ((X09SrcGT3 *)rgbPtr)->rgb2;
            *(u32 *)&poly->u0 = ((X09SrcGT3 *)rgbPtr)->uv0;
            *(u32 *)&poly->u1 = ((X09SrcGT3 *)rgbPtr)->uv1;
            {
                u16 uv2 = ((X09SrcGT3 *)rgbPtr)->uv2;
                poly->code = 0x34;
                *(u16 *)&poly->u2 = uv2;
            }
#else
            *(u32 *)&poly->r0 = ((X09SrcGT3 *)model)->rgb0;
            *(u32 *)&poly->r1 = ((X09SrcGT3 *)model)->rgb1;
            *(u32 *)&poly->r2 = ((X09SrcGT3 *)model)->rgb2;
            poly->clut = ((X09SrcGT3 *)model)->clut;
            poly->tpage = ((X09SrcGT3 *)model)->tpage;
            *(u16 *)&poly->u0 = ((X09SrcGT3 *)model)->v0.uv;
            *(u16 *)&poly->u1 = ((X09SrcGT3 *)model)->v1.uv;
            *(u16 *)&poly->u2 = ((X09SrcGT3 *)model)->v2.uv;
            poly->code = 0x34;
#endif
            otEntry = (u32 *)(((s32)otEntry << 2) + (u32)ot);
            fb = sp_CurFrameBuffer;
            diff = (u8 *)otEntry - fb;
            if (diff < 4) {
                otEntry = (u32 *)(fb + 0x10);
            } else if (diff >= 0xCA0) {
                goto next;
            }
            {
                u32 prev = *otEntry;

                *otEntry = (u32)poly;
                poly->tag = prev | tagLen;
                sp_NextPrim += sizeof(*poly);
            }
        next:
            model = (u8 *)model + sizeof(X09SrcGT3);
#ifdef VERSION_JP
            rgbPtr += sizeof(X09SrcGT3);
#endif
        } while (--count != 0);
    }
    return (u8 *)model;
}

/* Project and submit a group of Gouraud-textured quads to the ordering table. */
u8 *x09_ProjectSubmitGroupGouraudTex2(void *model, void *ot) {
    u32 count = *(u32 *)model;
    u32 *otEntry;

    model = (u8 *)model + 4;
    if (count != 0) {
        u32 tagLen = 0x0C000000;
#ifdef VERSION_JP
        u8 *rgbPtr = (u8 *)model;
#endif

        do {
            X09PolyGT4 *poly;
            u8 *fb;
            u32 diff;

            gte_ldv3c(&((X09SrcGT4 *)model)->v0);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&sp_ProjXY);
            if (sp_ProjXY <= 0) {
                goto next;
            }
            poly = (X09PolyGT4 *)sp_NextPrim;
            gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
            gte_ldv0(&((X09SrcGT4 *)model)->v3);
            gte_rtps();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY & 0x7F810000) {
                goto next;
            }
            gte_avsz4();
            gte_stotz_m(otEntry);
            gte_stsxy(&poly->x3);
            if (poly->y0 > 240 && poly->y1 > 240 && poly->y2 > 240 && poly->y3 > 240) {
                goto next;
            }
            if (poly->x0 > 320 && poly->x1 > 320 && poly->x2 > 320 && poly->x3 > 320) {
                goto next;
            }
#ifdef VERSION_JP
            *(u32 *)&poly->r0 = *(u32 *)rgbPtr;
            *(u32 *)&poly->r1 = ((X09SrcGT4 *)rgbPtr)->rgb1;
            *(u32 *)&poly->r2 = ((X09SrcGT4 *)rgbPtr)->rgb2;
            *(u32 *)&poly->r3 = ((X09SrcGT4 *)rgbPtr)->rgb3;
            *(u32 *)&poly->u0 = ((X09SrcGT4 *)rgbPtr)->uv0;
            *(u32 *)&poly->u1 = ((X09SrcGT4 *)rgbPtr)->uv1;
            *(u16 *)&poly->u2 = ((X09SrcGT4 *)rgbPtr)->uv2;
            {
                u16 uv3 = ((X09SrcGT4 *)rgbPtr)->uv3;
                poly->code = 0x3C;
                *(u16 *)&poly->u3 = uv3;
            }
#else
            *(u32 *)&poly->r0 = ((X09SrcGT4 *)model)->rgb0;
            *(u32 *)&poly->r1 = ((X09SrcGT4 *)model)->rgb1;
            *(u32 *)&poly->r2 = ((X09SrcGT4 *)model)->rgb2;
            *(u32 *)&poly->r3 = ((X09SrcGT4 *)model)->rgb3;
            poly->clut = ((X09SrcGT4 *)model)->clut;
            poly->tpage = ((X09SrcGT4 *)model)->tpage;
            *(u16 *)&poly->u0 = ((X09SrcGT4 *)model)->v0.uv;
            *(u16 *)&poly->u1 = ((X09SrcGT4 *)model)->v1.uv;
            *(u16 *)&poly->u2 = ((X09SrcGT4 *)model)->v2.uv;
            *(u16 *)&poly->u3 = ((X09SrcGT4 *)model)->v3.uv;
            poly->code = 0x3C;
#endif
            otEntry = (u32 *)(((s32)otEntry << 2) + (u32)ot);
            fb = sp_CurFrameBuffer;
            diff = (u8 *)otEntry - fb;
            if (diff < 4) {
                otEntry = (u32 *)(fb + 0x10);
            } else if (diff >= 0xCA0) {
                goto next;
            }
            {
                u32 prev = *otEntry;

                *otEntry = (u32)poly;
                poly->tag = prev | tagLen;
                sp_NextPrim += sizeof(*poly);
            }
        next:
            model = (u8 *)model + sizeof(X09SrcGT4);
#ifdef VERSION_JP
            rgbPtr += sizeof(X09SrcGT4);
#endif
        } while (--count != 0);
    }
    return (u8 *)model;
}

#ifdef VERSION_JP
u8 *Gte_SubmitLitPolyF3Jp(void *, void *);
u8 *Gte_SubmitLitPolyF4Jp(void *, void *);
u8 *Gte_SubmitLitPolyG3Jp(void *, void *);
u8 *Gte_SubmitLitPolyG4Jp(void *, void *);
#else
u8 *Gte_SubmitLitPolyF3(void *, void *, void *);
u8 *Gte_SubmitLitPolyF4(void *, void *, void *);
u8 *Gte_SubmitLitPolyG3(void *, void *, void *);
#endif

/* Submit each primitive group from the model to the ordering table. */
void x09_SubmitModelPrims(void *model, void *ot) {
    u8 *group = x09_ProjectSubmitGroupFlatTex(model, ot);

    group = x09_ProjectSubmitGroupFlatTex2(group, ot);
    group = x09_ProjectSubmitGroupGouraudTex(group, ot);
    group = x09_ProjectSubmitGroupGouraudTex2(group, ot);
#ifdef VERSION_JP
    group = Gte_SubmitLitPolyF3Jp(group, ot);
    group = Gte_SubmitLitPolyF4Jp(group, ot);
    group = Gte_SubmitLitPolyG3Jp(group, ot);
    Gte_SubmitLitPolyG4Jp(group, ot);
#else
    group = Gte_SubmitLitPolyF3(group, group + 4, ot);
    group = Gte_SubmitLitPolyF4(group, group + 4, ot);
    group = Gte_SubmitLitPolyG3(group, group + 4, ot);
    Gte_SubmitLitPolyG4(group, group + 4, ot);
#endif
}

extern u8 g_X04ToX09Trigger;

/* Set the first object's reaction fields on overlap with a subtype-zero object. */
void x09_SetFirstObjsReactFields(Obj *obj, Obj *other) {
    if (other->subtype != 0) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->xRef->h.i - other->xRef->h.i) >= 33) {
        return;
    }
    if ((u16)(obj->boxHalfH + (obj->y.h.i - other->y.h.i + 32)) <= obj->boxH + 64 &&
        g_X04ToX09Trigger == 1) {
        ((u8 *)obj)[0xA8] = 8;
        ((u8 *)obj)[0xA0] = 1;
    }
}

extern u8 g_EvDeathFruitJuice;

/* Link the objects and trigger the contact effect when the progress flag permits. */
void x09_LinkObjsTriggerContactEffect(Obj *obj, Obj *other) {
    s16 hit = Contact_SeparateMinAxis(obj, other);
    u8 progress;

    if (hit == 0) {
        return;
    }
    progress = g_EvDeathFruitJuice;
    if (progress != 1 || hit >= 3 || obj->actionId != progress) {
        return;
    }
    other->active = 2;
    other->state = 2;
    other->substate = 0;
    other->substate2 = 0;
    other->hitFlag = 0;
    other->depth = obj->depth + 1;
#ifdef VERSION_JP
    *(Obj **)((u8 *)obj + 0xD4) = other;
#else
    *(Obj **)((u8 *)obj + 0xE4) = other;
#endif
    obj->actionId = 2;
    Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

s16 x09_SelectCollStreamProbeMode(Obj *, s16, s16, s32, u8);

/* Probe both sides of an overlapping platform and follow its horizontal motion. */
void x09_ProbeSidesOverlapPlatFollow(Obj *obj, Obj *other) {
    s16 first, second, y;
    s16 front, back;
    s16 mask;
    s16 check;

    if (obj->contactState) return;
    first = obj->xRef2->h.i - other->xRef2->h.i + 45;
    if ((u16)first > 90) return;
    second = obj->xRef->h.i - other->xRef->h.i + (obj->boxHalfW + other->boxHalfW);
    if ((u16)second >= other->boxW + obj->boxW) return;
    y = obj->y.h.i - other->y.h.i + (other->boxHalfH + obj->boxHalfH);
    if ((u16)y >= other->boxH + obj->boxH) return;

    if (obj->groundState) {
        if (obj->velX2 >= 0) {
            front = 8;
            back = -8;
        } else {
            front = -8;
            back = 8;
        }
    } else if (obj->velX >= 0) {
        front = 8;
        back = -8;
    } else {
        front = -8;
        back = 8;
    }
    first = obj->xRef->h.i + front - (other->xRef->h.i - other->boxHalfW);
    mask = (u16)first < other->boxW;
    second = obj->xRef->h.i + back - (other->xRef->h.i - other->boxHalfW);
    if ((u16)second < other->boxW) mask |= 2;
    y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
    check = !obj->throwAngle;
    switch (mask) {
    case 0:
        break;
    case 1:
#ifdef VERSION_JP
        if (x09_SelectCollStreamRunProbe2(obj, first, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        } else if (x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        }
        if (check && x09_SelectCollStreamProbeMode(obj, first, y + 8, 0, other->subtype)) {
            obj->ceilingHitSide = 2;
        }
#else
        if (check && x09_SelectCollStreamProbeMode(obj, first, y + 8, 0, other->subtype)) {
            obj->ceilingHitSide = 2;
        }
        if (x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        } else if (x09_SelectCollStreamRunProbe2(obj, first, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        }
#endif
        break;
    case 2:
#ifdef VERSION_JP
        if (x09_SelectCollStreamRunProbe2(obj, second, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        } else if (x09_SelectCollStreamRunProbe(obj, second, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        }
        if (check && x09_SelectCollStreamProbeMode(obj, second, y + 8, 1, other->subtype)) {
            obj->ceilingHitSide = 3;
        }
#else
        if (check && x09_SelectCollStreamProbeMode(obj, second, y + 8, 1, other->subtype)) {
            obj->ceilingHitSide = 3;
        }
        if (x09_SelectCollStreamRunProbe(obj, second, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        } else if (x09_SelectCollStreamRunProbe2(obj, second, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        }
#endif
        break;
    case 3:
#ifdef VERSION_JP
        if (x09_SelectCollStreamRunProbe2(obj, first, (s16)(y + obj->boxHalfH), other->subtype) ||
            x09_SelectCollStreamRunProbe2(obj, second, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        } else if (x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype) ||
                   x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        }
        if (check) {
            if (x09_SelectCollStreamProbeMode(obj, first, y + 8, 0, other->subtype)) {
                obj->ceilingHitSide = 2;
            } else if (x09_SelectCollStreamProbeMode(obj, second, y + 8, 1, other->subtype)) {
                obj->ceilingHitSide = 3;
            }
        }
#else
        if (check) {
            if (x09_SelectCollStreamProbeMode(obj, first, y + 8, 0, other->subtype)) {
                obj->ceilingHitSide = 2;
            } else if (x09_SelectCollStreamProbeMode(obj, second, y + 8, 1, other->subtype)) {
                obj->ceilingHitSide = 3;
            }
        }
        /* Both ceiling probes use the first column. */
        if (x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype) ||
            x09_SelectCollStreamRunProbe(obj, first, (s16)(y - 12), other->subtype)) {
            if (obj->velY2 < 0) obj->velY2 = 0;
            sp_ScanCount = 0;
        } else if (x09_SelectCollStreamRunProbe2(obj, first, (s16)(y + obj->boxHalfH), other->subtype) ||
                   x09_SelectCollStreamRunProbe2(obj, second, (s16)(y + obj->boxHalfH), other->subtype)) {
            Coll_ApplyGroundSlope(obj);
            obj->xRef->h.i += other->velX2;
            sp_ScanCount = 0;
            obj->velY2 = 0;
        }
#endif
        break;
    }
}

/* Probe the overlapping object and mark contact for ground attribute bit 1. */
void x09_ProbeOverlapObjMarkContact(Obj *obj, Obj *other) {
    s16 x, y;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) return;
    x = obj->xRef->h.i - other->xRef->h.i + (obj->boxHalfW + other->boxHalfW);
    if ((u16)x >= other->boxW + obj->boxW) return;
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->boxHalfH + obj->boxHalfH)) >= other->boxH + obj->boxH) return;
    x = obj->xRef->h.i - (other->xRef->h.i - other->boxHalfW);
    if ((u16)x >= other->boxW) return;
    y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
    if (x09_SelectCollStreamRunProbe3(obj, x, y, other->subtype)) {
        if ((!Contact_ApplyResponseA((u8 *)obj, (u8 *)other) || obj->type == 9) &&
            (sp_GroundAttr & 2)) {
            obj->hitFlag = 1;
            g_PlayerAttachObj = 0;
        }
        sp_ScanCount = 0;
    }
}

s32 Contact_TestBoxOverlapC(u8 *, u8 *);

/* Select a contact response and spawn the type-0x1C effect when needed. */
void x09_SelectContactRespSpawnType(Obj *obj, Obj *other) {
    s32 result;
    Obj *effect;
    u16 facing;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        other->limitY = obj->dirFlags & 1;
        result = Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (!(other->active & 2)) {
                    other->active = 3;
                    other->state = 2;
                    other->substate = 0;
                    other->substate2 = 0;
                }
            } else if (other->animSelect != 3) {
                if (obj->type == 1) {
                    if (obj->subtype == 4 && (obj->renderFlags | other->renderFlags)) {
                        effect = Actor_AllocEnemy();
                        if (effect) {
                            effect->active = 1;
                            effect->type = OBJ_ENEMY_X09_PARENT_LINKED;
                            effect->subtype = 4;
                            effect->variant = 4;
                            effect->x.h.i = other->x.h.i;
                            effect->y.h.i = other->y.h.i;
                            effect->z.h.i = other->z.h.i;
                        }
                    }
                }
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                facing = obj->dirFlags;
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
                other->dirFlags = ~facing & 1;
            }
        }
        sp_ScanCount = 0;
    }
}

s32 Contact_ApplyResponseB(Obj *obj, Obj *other);

/* Apply the contact reaction and restore the player on a marked hit. */
void x09_ApplyContactReactRestorePlayer(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        if (Contact_ApplyResponseB(obj, other)) {
            if (!(other->active & 2)) {
                u16 facing;

                other->active = 6;
                facing = obj->dirFlags;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                other->dirFlags = facing & 1;
            }
            if (other->scriptControl == 2) {
                g_Player.active = 1;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
            }
            other->scriptControl = 0;
        }
        sp_ScanCount = 0;
    }
}

/* Set the contact side, attach the other object or start a reaction. */
void x09_SetContactSideAttachObj(Obj *obj, Obj *other) {
    s16 hit;

    if (other->scriptControl) {
        hit = Contact_SeparateMinAxis(obj, other);
        if (!hit) {
            return;
        }
        other->hitFlag = 0;
#ifndef VERSION_JP
        if (sp_ContactBlocked) {
            return;
        }
#endif
        if ((obj->active & 2) || (other->active & 2) || other->active == 7) {
            if (hit == 1) {
                if (obj->xRef->h.i > other->xRef->h.i) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 1;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -1;
                }
            }
        } else if (hit == 1) {
            if (obj->actionId == 1) {
                obj->actionId = 0;
            }
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
    } else {
        /* Keep the full probe result in a1 before sign-extending the low halfword. */
        register s32 result asm("a1") = Contact_ClassifyWithMargin(obj, other);

        hit = result;
        if (hit == -1) {
            return;
        }
        switch (obj->actionId) {
        case 1:
            if (hit < 3) {
                other->active = 4;
                other->state = 2;
                other->substate = 1;
                other->substate2 = 0;
                other->dirFlags = obj->dirFlags & 1;
#ifdef VERSION_JP
                *(Obj **)((u8 *)obj + 0xD4) = other;
#else
                *(Obj **)obj->padE4 = other;
#endif
                obj->actionId = 2;
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                break;
            }
            /* fall through */
        case 0:
        case 3:
            if (other->active & 2) {
                if (hit == 1) {
                    if (obj->xRef->h.i > other->xRef->h.i) {
                        obj->groundAttr = 8;
                        obj->slopeAngle = 1;
                    } else {
                        obj->groundAttr = 9;
                        obj->slopeAngle = -1;
                    }
                }
#ifdef VERSION_JP
            } else if (!(obj->active & 2)) {
#else
            } else if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                obj->active = 2;
                obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
            break;
        case 2:
            if (other->active != 3) {
                other->active = 3;
                other->limitY = obj->xRef->h.i > other->xRef->h.i;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
            }
            break;
        }
    }
}

/* Select a contact response from the mode and the side of the hit. */
void x09_SelectContactRespModeSide(Obj *obj, Obj *other) {
    /* Keep the full result in a1 before testing the low halfword. */
    register s32 result asm("a1");
    s16 hit;
    u8 mode;

    if (obj->contactState) {
        return;
    }
    result = Coll_ClassifyBox(obj, other);
    hit = result;
    if (hit == -1) {
        return;
    }
    mode = obj->actionId;
    switch (mode) {
    case 1:
        if (hit == 3) {
            other->active = 2;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->scriptControl = 0;
#ifdef VERSION_JP
            *(Obj **)((u8 *)obj + 0xD4) = other;
#else
            *(Obj **)obj->padE4 = other;
#endif
            obj->actionId = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !sp_ContactBlocked && !(obj->active & 2)) {
#endif
            if (hit == 2 && other->scriptControl == 1) {
                if (obj->actionId == 1) {
                    obj->actionId = 0;
                }
                other->active = 4;
                other->scriptControl = 2;
                obj->active = 2;
                obj->state = 2;
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            } else if (!obj->groundState || hit != (obj->dirFlags & 1)) {
                obj->active = 2;
                obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3 && other->scriptControl != mode) {
            other->active = 3;
            other->scriptControl = 0;
            other->state = 2;
            other->dirFlags = obj->xRef->h.i > other->xRef->h.i;
            other->substate = 0;
            other->substate2 = 0;
        }
        break;
    }
    sp_ScanCount = 0;
}

/* Select the contact reaction and clear the scratchpad contact flag. */
void x09_SelectContactReactClearScratchpad(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ResolveHorizOrTop(obj, other);

    if (hit != 0) {
        u8 mode = obj->actionId;

        if (mode == 1 && hit == mode) {
            if (other->active == 5) {
                s32 x = obj->xRef->h.i;
                s32 otherX = other->xRef->h.i;

                if (otherX < x) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 1;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -1;
                }
            } else {
                other->active = 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                other->hitFlag = 0;
#ifdef VERSION_JP
                *(Obj **)((u8 *)obj + 0xD4) = other;
#else
                *(Obj **)obj->padE4 = other;
#endif
                obj->actionId = 2;
            }
        }
        sp_ScanCount = 0;
    }
}

/* On contact, reset the object and record the other participant. */
void x09_OnContactResetObjRecord(Obj *obj, Obj *other) {
    if ((s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        obj->contactState = 4;
        obj->workB = sp_ContactOffset;
        obj->workC = 0;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        other->eventFlag = 1;
        sp_ContactObj = other;
    }
}

/* Probe ahead of the object and move toward the contact point. */
void x09_ProbeAheadObjMoveToward(Obj *obj, Obj *other) {
    s16 x, y, hit;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) return;
    x = (obj->dirFlags & 1) ? -16 : 16;
    x += obj->xRef->h.i;
    if ((u16)(x - other->xRef->h.i + other->boxHalfW) >= other->boxW) return;
#ifdef VERSION_JP
    y = *(s16 *)((u8 *)obj + 0xDA);
#else
    y = *(s16 *)((u8 *)obj + 0xEA);
#endif
    if ((u16)(y - other->y.h.i + other->boxHalfH) > other->boxH) return;
    x -= other->xRef->h.i - other->boxHalfW;
    y -= other->y.h.i + (other->boxH - other->boxHalfH);
    hit = x09_SelectCollStreamPassMode(obj, x, y, other->subtype);
    if (hit) {
        obj->contactState = hit == 2 ? 5 : 6;
        if (obj->dirFlags & 1) {
            obj->xRef->h.i -= 12;
        } else {
            obj->xRef->h.i += 12;
        }
        sp_ScanCount = 0;
        sp_ContactObj = other;
    }
}

u16 *Coll_FindStripForX(s16, u8);
s16 Coll_ResolveSlopedSideA(void *, s32, s32, s32);

/* Select the collision stream and probe using the supplied mode and flag. */
s16 x09_SelectCollStreamProbeMode(Obj *obj, s16 x, s16 y, s32 flag, u8 mode) {
    sp_CollRecords = Coll_FindStripForX(x, mode);
    return (s16)Coll_ResolveSlopedSideA(obj, x, y, (s16)((mode << 8) | (flag & 1)));
}

s16 Coll_SnapToCeiling(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 x09_SelectCollStreamRunProbe(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    sp_CollRecords = Coll_FindStripForX(column, (u8)mode);
    return Coll_SnapToCeiling(obj, column, (s16)y);
}

s16 Coll_ResolveSlopedSideB(void *, s32, s32, s32);

/* Select the collision stream and pass its mode to the probe. */
s16 x09_SelectCollStreamPassMode(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    sp_CollRecords = Coll_FindStripForX(column, (u8)mode);
    /* The explicit mask keeps GCC from sharing the first call's byte conversion. */
    return Coll_ResolveSlopedSideB(obj, column, (s16)y, mode & 0xFF);
}

s16 Coll_SnapToGround(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 x09_SelectCollStreamRunProbe2(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    sp_CollRecords = Coll_FindStripForX(column, (u8)mode);
    return Coll_SnapToGround(obj, column, (s16)y);
}

s16 Coll_CacheMatchingRecord(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 x09_SelectCollStreamRunProbe3(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    sp_CollRecords = Coll_FindStripForX(column, (u8)mode);
    return Coll_CacheMatchingRecord(obj, column, (s16)y);
}

/* Carry the object by the platform displacement after a successful probe. */
void x09_CarryObjPlatDisplacementSuccessful(Obj *obj, Obj *other) {
    s16 x, y;

    if (obj->active == 7 || (obj->groundState & 1)) return;
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) return;
    if ((u16)(obj->xRef->h.i - other->xRef->h.i + other->boxHalfW) >= other->boxW) return;
    if ((u16)(obj->y.h.i - other->y.h.i + other->boxHalfH) >= other->boxH) return;
    x = obj->xRef->h.i - (other->xRef->h.i - other->boxHalfW);
    y = obj->y.h.i - (other->y.h.i + (other->boxH - other->boxHalfH));
    y += obj->boxH;
    y -= obj->boxHalfH;
    if (x09_SelectCollStreamRunProbe2(obj, x, y, other->subtype)) {
        obj->hitFlag = 1;
        obj->xRef->h.i += other->velX2;
        obj->y.h.i += other->velY2;
        obj->y.h.frac = 0;
        sp_ScanCount = 0;
    }
}

/* Move both objects into reaction step 5 when a type-0x21 object overlaps its peer. */
void x09_MoveObjsReactStep5(Obj *obj, Obj *other) {
    if (obj->type != 0x21 || obj == other || other->active == 2 ||
        obj->active == 2 || obj->displayHealth == 0) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    if ((u16)(obj->xRef->h.i - other->xRef->h.i +
              (other->boxHalfW + (obj->boxW - obj->boxHalfW))) > other->boxW + obj->boxW) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->boxHalfH + (obj->boxH - obj->boxHalfH))) > obj->boxH + other->boxH) {
        return;
    }
    other->active = 2;
    other->state = 2;
    other->substate = 5;
    other->substate2 = 0;
    obj->active = 2;
    obj->state = 2;
    obj->substate = 5;
    obj->substate2 = 0;
    sp_ScanCount = 0;
}

extern s32 Contact_SeparateMinAxisStateful(Obj *obj, Obj *other);

/* Run the object-pair check except for objects of type 0x1C. */
void x09_RunObjPairCheckExcept(Obj *obj, Obj *other) {
    if (obj->type != 0x1C) {
        Contact_SeparateMinAxisStateful(obj, other);
    }
}

/* Test the facing-side limit and snap to it for small overshoots. */
s32 x09_TestFacingSideLimitSnap(Obj *obj) {
    s16 *bounds = (s16 *)&obj->animSelect;

    if ((obj->subtype & 0x7F) == 0) {
        Obj *parent = obj->parent;

        if (obj->dirFlags & 1) {
            bounds[4] = parent->x.h.i - parent->boxHalfW + 20;
        } else {
            bounds[5] = parent->x.h.i + (parent->boxW - parent->boxHalfW) - 20;
        }
    }
    if (obj->dirFlags & 1) {
        if (obj->x.h.i < bounds[4]) {
            if ((s16)(bounds[4] - obj->x.h.i) < 5) {
                obj->xRef->h.i = bounds[4];
            }
            return 1;
        }
    } else if (obj->x.h.i > bounds[5]) {
        if ((s16)(obj->x.h.i - bounds[5]) < 5) {
            obj->xRef->h.i = bounds[5];
        }
        return 1;
    }
    return 0;
}

extern void *x09_eventAnimsA[], *x09_eventAnimsC[], *x09_eventAnimsE[];

/* Place the object at its saved offset, rise and change animation after 48 pixels. */
void x09_PlaceObjOffsetRiseChange(Obj *obj) {
    Obj *parent;

    switch (obj->substate2) {
    case 0:
        obj->active = 7;
        obj->scriptControl = 1;
        obj->animSelect = 3;
        obj->timer2 = 1;
        obj->animStartFrame = 0;
        obj->velY = 0;
        *(s16 *)&obj->actionId = 16;
        obj->substate2++;
        obj->anim = x09_eventAnimsC[0];
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        Obj_PlaySoundIfVisible((u8 *)obj, 152);
#else
        if (Obj_IsVisible(obj)) {
            Sound_PlayGetChannel(152);
        }
#endif
        if (!(obj->subtype & 0x7F)) {
            parent = obj->parent;
            obj->xRef->h.i = obj->workA + parent->xRef->h.i;
            obj->y.h.i = obj->workB + parent->y.h.i;
            obj->xRef2->h.i = obj->workC + parent->xRef2->h.i;
        } else {
            obj->xRef->h.i = obj->workA;
            obj->y.h.i = obj->workB;
            obj->xRef2->h.i = obj->workC;
        }
        break;
    case 1:
        if ((sp_FrameCount + sp_LoopIdx) & 3) {
            Obj_DispatchIfVisible(obj);
        }
        Anim_Tick(obj);
        obj->velY += 32;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->animStartFrame += obj->velY;
        if (obj->animStartFrame > 0x3000) {
            obj->timer2 = 0;
        }
        obj->y.w -= obj->velY * 256;
        if (!obj->timer2) {
            *(s16 *)&obj->actionId = 17;
            obj->substate2++;
            obj->anim = x09_eventAnimsE[0];
            Anim_ReloadCountdown(obj);
        }
        if (((sp_FrameCount + sp_LoopIdx) & 15) == 0 &&
#ifdef VERSION_EU
            g_CamBoundMaxY + 160 < obj->y.h.i) {
#else
            g_CamBoundMaxY + 152 < obj->y.h.i) {
#endif
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            obj->animSelect = 3;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->substate++;
            obj->anim = x09_eventAnimsA[0];
            Anim_ReloadCountdown(obj);
        }
        if ((sp_FrameCount + sp_LoopIdx) & 3) {
            Obj_DispatchIfVisible(obj);
        }
        break;
    }
}

/* Start the movement script and apply its Y step if the path is clear. */
void x09_StartMoveScriptApplyY(Obj *obj) {
    s32 stepHit;
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->active = 1;
        obj->scriptControl = 1;
        obj->timer = 60;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_eventAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->inView) obj->substate2++;
        break;
    case 2:
        if (obj->inView) {
            obj->substate2 = 0;
            obj->substate++;
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else {
                stepHit = 0;
            }
            if (!stepHit) Obj_MoveYByFacingTable(obj);
        }
        break;
    }
}

extern u8 x09_randChanceTable[];
extern void *x09_eventAnimsB[], *x09_eventAnimsD[];

/* Wait for the camera or a subtype timer, checking for a fall while active. */
void x09_WaitCamSubtypeTimerChecking(Obj *obj) {
    s32 stepHit;
    s16 *kind = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->scriptControl = 1;
        if (*kind != 3) {
            *kind = 3;
            *(s16 *)&obj->actionId = 18;
            obj->substate2++;
            obj->anim = x09_eventAnimsB[0];
            Anim_ReloadCountdown(obj);
        } else {
            obj->substate2 = 2;
        }
        break;
    case 1:
        if (Anim_Tick(obj)) obj->substate2++;
        break;
    case 2:
        if (!obj->inView) return;
        if (obj->subtype & 0x80) {
            obj->substate2++;
            if (!x09_randChanceTable[Rand() & 7]) {
                obj->timer = 300;
            } else {
                obj->timer = 480;
            }
        } else {
            /* Keep the object X pointer in v1 so the camera X loads into v0. */
            register Fix32 *x __asm__("v1") = obj->xRef;
            s32 near;

            if ((u16)(sp_CameraX - x->h.i + 100) > 240) {
                near = 0;
            } else {
                near = (u16)(sp_CameraY - obj->y.h.i + 80) <= 200;
            }
            if (near) {
                if (!x09_randChanceTable[Rand() & 7]) {
                    obj->timer = 60;
                } else {
                    obj->timer = 120;
                }
                obj->substate2++;
            }
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
    if (obj->inView) {
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (!stepHit) Obj_MoveYByFacingTable(obj);
    }
}

/* Select a type, play its animation and periodic sound, then start its timed action. */
void x09_SelectTypePlayAnimPeriodic(Obj *obj) {
    s32 stepHit;
    s16 *kind = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        if (*kind != 3) {
            obj->scriptControl = 1;
            obj->substate2++;
            *kind = 3;
            *(s16 *)&obj->actionId = 18;
            obj->anim = x09_eventAnimsB[0];
            Anim_ReloadCountdown(obj);
        } else {
            obj->substate2 = 2;
        }
        break;
    case 2:
        Obj_SetFacingByX(obj);
        *(s16 *)&obj->actionId = 2;
        obj->substate2++;
        obj->anim = x09_eventAnimsD[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
    case 3:
        if (Anim_Tick(obj)) obj->substate2++;
        break;
    case 4:
        if (obj->subtype & 0x80) {
            *kind = 0;
            *(s16 *)&obj->actionId = 15;
            obj->scriptControl = 0;
        } else {
            switch (g_MushroomEffect) {
            case 0:
                *kind = 0;
                *(s16 *)&obj->actionId = 15;
                obj->scriptControl = 0;
                break;
            case 1:
                *kind = 1;
                if (obj->inView) Sound_PlayGetChannel(149);
                *(s16 *)&obj->actionId = 14;
                obj->scriptControl = 0;
                break;
            case 2:
                *kind = 2;
                if (obj->inView) Sound_PlayGetChannel(150);
                *(s16 *)&obj->actionId = 13;
                obj->scriptControl = 0;
                break;
            }
        }
        Obj_SetFacingByX(obj);
        obj->timer = 120;
        obj->substate2++;
        obj->anim = x09_eventAnimsA[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 5:
        Anim_Tick(obj);
        if (--obj->timer == -1) obj->substate2++;
        if (*kind == 1) {
            if (obj->inView) {
                if (((sp_FrameCount + sp_LoopIdx) & (32 * 2 - 1)) == 0) {
                    if (Rand() & 1) Sound_PlayGetChannel(149);
                } else if (((sp_FrameCount + sp_LoopIdx) & (32 - 1)) == 0) {
                    Sound_PlayGetChannel(149);
                }
            }
        } else if (*kind == 2) {
            if (obj->inView) {
                if (((sp_FrameCount + sp_LoopIdx) & (64 * 2 - 1)) == 0) {
                    if (Rand() & 1) Sound_PlayGetChannel(150);
                } else if (((sp_FrameCount + sp_LoopIdx) & (64 - 1)) == 0) {
                    Sound_PlayGetChannel(150);
                }
            }
        }
        break;
    case 6:
        Obj_SetFacingByX(obj);
        if (obj->subtype & 0x80) {
            if (!x09_randChanceTable[Rand() & 7]) {
                obj->timer = 60;
            } else {
                obj->timer = 120;
            }
        } else {
            obj->timer = 180;
        }
        obj->substate = *kind + 4;
        obj->substate2 = 0;
        break;
    }
    if (obj->inView) {
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (!stepHit) Obj_MoveYByFacingTable(obj);
    }
}

extern u8 x09_randChanceTableB[];

/* Pick the next timed action based on camera range and the progress flag. */
void x09_PickNextTimedActionOn(Obj *obj) {
    s16 kind = obj->animSelect;
    s32 mismatch;
    s32 inRange;
    Fix32 *x;

    if (kind == 3) {
        mismatch = 0;
    } else {
        mismatch = kind != g_MushroomEffect;
    }
    if (mismatch) {
        obj->substate = 3;
        goto reset;
    }
    if (obj->timer != 0) {
        return;
    }
    x = obj->xRef;
    obj->timer = 180;
    if (!((u16)(*(u16 *)0x1F80016A - (u16)x->h.i + 100) < 241)) {
        inRange = 0;
    } else {
        inRange = (u16)(*(u16 *)0x1F80016E - (u16)obj->y.h.i + 80) < 201;
    }
    if (inRange) {
        if (x09_randChanceTableB[Rand() & 7] != 0) {
            return;
        }
        obj->substate = 7;
    } else {
        if (x09_randChanceTableB[Rand() & 7] != 0) {
            return;
        }
        obj->substate = 2;
    }
reset:
    obj->substate2 = 0;
}

extern void *x09_eventAnimF;

/* Jump forward, check for side and ground contact, then choose the next action. */
void x09_JumpForwardCheckSideGround(Obj *obj) {
    s32 stepHit;

    switch (obj->substate2) {
    case 0:
        if (obj->subtype & 0x80) {
            *(s16 *)&obj->actionId = 15;
            obj->substate2 = 4;
        } else {
            obj->moveTable = g_MoveTableBounceD;
            obj->groundState = 1;
            obj->velY = -512;
            *(s16 *)&obj->actionId = 4;
            obj->substate2++;
            Obj_PlaySoundIfVisible((u8 *)obj, 153);
        }
        obj->anim = x09_eventAnimsA[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_MoveXByFacingTable(obj);
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
            }
        }
        x09_TestFacingSideLimitSnap(obj);
        Anim_Tick(obj);
        obj->velY += 56;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
            }
        }
        x09_TestFacingSideLimitSnap(obj);
        Anim_Tick(obj);
        obj->velY += 56;
        if (obj->velY > 1536) obj->velY = 1536;
        obj->y.w += obj->velY * 256;
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (stepHit) {
            Obj_SetFacingByX(obj);
            obj->groundState = 0;
            *(s16 *)&obj->actionId = 6;
            obj->substate2++;
            obj->anim = x09_eventAnimF;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (obj->inView) {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else {
                stepHit = 0;
            }
            if (!stepHit) Obj_MoveYByFacingTable(obj);
        }
        if (Anim_Tick(obj)) obj->substate2 = 0;
        x09_PickNextTimedActionOn(obj);
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->inView) {
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else {
                stepHit = 0;
            }
            if (!stepHit) Obj_MoveYByFacingTable(obj);
        }
        x09_PickNextTimedActionOn(obj);
        break;
    }
    if (obj->timer) obj->timer--;
}

extern u8 g_MoveTableBounceJ[];
extern void *x09_eventAnimG, *x09_eventAnimC, *x09_eventAnimD, *x09_eventAnimI;

/* Jump toward the target, drop when crossing it, and pick a new action after landing. */
void x09_JumpTowardTargetDropCrossing(Obj *obj) {
    s32 before;
    s32 stepHit;
    /* Keep the state in v0 across the animation index store. */
    register u8 state asm("v0");

    switch (obj->substate2) {
    case 0:
        do {
            obj->moveTable = g_MoveTableBounceJ;
            obj->groundState = 1;
            obj->velY = -1792;
        } while (0);
        do {
            state = obj->substate2;
            *(s16 *)&obj->actionId = 7;
        } while (0);
        obj->substate2 = state + 1;
        obj->anim = x09_eventAnimG;
        Anim_ReloadCountdown(obj);
        if (obj->inView) Sound_PlayGetChannel(149);
        break;
    case 1:
        Obj_MoveXByFacingTable(obj);
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
            }
        }
        x09_TestFacingSideLimitSnap(obj);
        Anim_Tick(obj);
        obj->velY += 48;
        obj->y.w += obj->velY * 256;
        if (obj->velY > -640) {
            if (obj->dirFlags) {
                if (obj->xRef->h.i <= sp_CameraX) {
                    obj->substate2 = 3;
                    break;
                }
            } else if (sp_CameraX <= obj->xRef->h.i) {
                obj->substate2 = 3;
                break;
            }
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            *(s16 *)&obj->actionId = 9;
            obj->substate2++;
            obj->anim = x09_eventAnimC;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
            }
        }
        x09_TestFacingSideLimitSnap(obj);
        Anim_Tick(obj);
        obj->velY += 48;
        if (obj->velY > 1536) obj->velY = 1536;
        obj->y.w += obj->velY * 256;
        if (obj->velY < 640) {
            if (obj->dirFlags) {
                before = obj->xRef->h.i > sp_CameraX;
            } else {
                before = sp_CameraX > obj->xRef->h.i;
            }
            if (!before) {
                obj->substate2 = 3;
                break;
            }
        }
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (stepHit) {
            obj->substate2 = 5;
            obj->groundState = 0;
            *(s16 *)&obj->actionId = 10;
            obj->anim = x09_eventAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        obj->groundState = 2;
        *(volatile s16 *)&obj->velY = 0;
        obj->hitFlag = 0;
        *(s16 *)&obj->actionId = 9;
        obj->substate2++;
        obj->anim = x09_eventAnimC;
        Anim_ReloadCountdown(obj);
        /* fall through */
    case 4:
        Anim_Tick(obj);
        obj->velY += 48;
        if (obj->velY > 1536) obj->velY = 1536;
        obj->y.w += obj->velY * 256;
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (stepHit) {
            obj->substate2 = 5;
            obj->groundState = 0;
            *(s16 *)&obj->actionId = 10;
            obj->anim = x09_eventAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->substate2++;
            if (obj->inView) Sound_PlayGetChannel(149);
            *(s16 *)&obj->actionId = 14;
            obj->anim = x09_eventAnimI;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 6:
        if (Anim_Tick(obj)) {
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            x09_PickNextTimedActionOn(obj);
        }
        break;
    }
    if (obj->inView) {
        if (((sp_FrameCount + sp_LoopIdx) & (32 * 2 - 1)) == 0) {
            if (Rand() & 1) Sound_PlayGetChannel(149);
        } else if (((sp_FrameCount + sp_LoopIdx) & (32 - 1)) == 0) {
            Sound_PlayGetChannel(149);
        }
    }
    if (obj->timer) obj->timer--;
}

extern void *x09_eventAnimB;

/* Walk, pause after turning, and pick another action when the timer expires. */
void x09_WalkPauseTurningPickAction(Obj *obj) {
    s16 kind;
    s32 changed;
    s32 sideHit;
    s16 facing;
    /* Keep the state in v0 across the animation index store. */
    register u8 state asm("v0");

    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        do {
            obj->timer2 = 200;
            obj->moveTable = g_MoveTableBounceG;
        } while (0);
        do {
            state = obj->substate2;
            *(s16 *)&obj->actionId = 3;
        } while (0);
        obj->substate2 = state + 1;
        obj->anim = x09_eventAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        if (!(g_Player.active & 2)) {
            Obj_MoveByFacingTable(obj);
        }
#ifndef VERSION_JP
        else {
            Obj_MoveYByFacingTable(obj);
        }
#endif
        x09_TestFacingSideLimitSnap(obj);
        facing = obj->dirFlags;
        Obj_SetFacingByX(obj);
        if (facing != obj->dirFlags) {
            obj->velX = 30;
            obj->substate2 = 2;
        }
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                sideHit = 1;
            } else {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                sideHit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing) != 0;
            }
        }
        if (sideHit) obj->substate2 = 2;
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        if (!obj->timer2) {
            obj->timer2 = 200;
            obj->substate2 = 3;
        } else {
            obj->timer2--;
        }
        kind = obj->animSelect;
        if (kind == 3) {
            changed = 0;
        } else {
            changed = kind != g_MushroomEffect;
        }
        if (changed) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    case 2:
        if (--obj->velX == -1) obj->substate2 = 1;
        Anim_Tick(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        kind = obj->animSelect;
        if (kind == 3) {
            changed = 0;
        } else {
            changed = kind != g_MushroomEffect;
        }
        if (changed) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    case 3:
        obj->substate2 = 0;
        x09_PickNextTimedActionOn(obj);
        break;
    case 4:
        Obj_SetFacingByX(obj);
        do {
            obj->substate2 = 1;
            obj->moveTable = g_MoveTableBounceH;
        } while (0);
        *(s16 *)&obj->actionId = 3;
        obj->anim = x09_eventAnimB;
        Anim_ReloadCountdown(obj);
        if (obj->inView) Sound_PlayGetChannel(150);
        break;
    }
    if (obj->inView) {
        if (((sp_FrameCount + sp_LoopIdx) & (64 * 2 - 1)) == 0) {
            if (Rand() & 1) Sound_PlayGetChannel(150);
        } else if (((sp_FrameCount + sp_LoopIdx) & (64 - 1)) == 0) {
            Sound_PlayGetChannel(150);
        }
    }
    if (obj->timer) obj->timer--;
}


/* Play the animation and wait 120 ticks before changing modes. */
void x09_PlayAnimWait120Ticks(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->animSelect = 3;
        obj->scriptControl = 1;
        obj->moveTable = g_MoveTableBounceB;
        *(s16 *)&obj->actionId = 18;
        obj->substate2++;
        obj->anim = x09_eventAnimsB[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Anim_Tick(obj)) {
            obj->timer = 120;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    }
    if (obj->inView) {
        s32 hit;

        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            hit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            hit = 1;
        } else {
            hit = 0;
        }
        if (!hit) Obj_MoveYByFacingTable(obj);
    }
}

extern u8 g_MoveTableBounceA[];

/* Jump backward, slide after landing and resume the selected action. */
void x09_JumpBackwardSlideLandingResume(Obj *obj) {
    s32 stepHit;
    s16 slide;
    s16 *kind = (s16 *)&obj->animSelect;
    u8 state;
    u16 facing;
    s32 one;

    switch (obj->substate2) {
    case 0:
        if (obj->scriptControl) {
            obj->substate = 3;
            break;
        }
        /* Keep the state read ahead of the facing read. */
        do {
            state = obj->substate2;
            facing = obj->limitY;
        } while (0);
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceA;
        obj->groundState = 1;
        do {
            /* Prepare the constant with the rotation reset, before advancing the state. */
            one = 1;
            obj->rot = 0;
        } while (0);
        state++;
        obj->dirFlags = one - facing;
        obj->substate2 = state;
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s16 facing = obj->limitY;
            s16 offset = (facing & 1) ? -16 : 16;

            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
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
        obj->y.w += obj->velY * 256;
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s16 facing = obj->limitY;
            s16 offset = (facing & 1) ? -16 : 16;

            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
        }
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (stepHit) {
            obj->groundState = 0;
            obj->velX = 384;
            obj->substate2++;
        }
        break;
    case 3:
        {
            s16 facing = obj->limitY;
            s16 offset = (facing & 1) ? -16 : 16;

            slide = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing);
        }
        if (slide) {
            obj->velX = 0;
        }
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        if (obj->limitY & 1) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        obj->velX -= 32;
        if (obj->velX < 0) {
            obj->velX = 0;
            obj->groundState = 0;
            if (obj->subtype & 0x80) {
                obj->scriptControl = 1;
                *kind = 3;
                *(s16 *)&obj->actionId = 18;
                obj->substate2++;
                obj->anim = x09_eventAnimsB[0];
                Anim_ReloadCountdown(obj);
            } else if (*kind == 2) {
                obj->active = 1;
                obj->state = 1;
                obj->substate = 6;
                obj->substate2 = 4;
            } else {
                obj->active = 1;
                obj->state = 1;
                obj->substate = *kind + 4;
                obj->substate2 = 0;
            }
        }
        break;
    case 4:
        if (Anim_Tick(obj)) {
            obj->active = 1;
            obj->state = 1;
            obj->substate = 2;
            obj->substate2 = 0;
        }
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        break;
    }
}

extern void *x09_eventAnimJ, *x09_eventAnimH;

/* Set the player state after a short delay, then walk or fall according to contact. */
void x09_SetPlayerStateShortDelay(Obj *obj) {
    s32 sideHit;
    s32 stepHit;
    s16 *kind = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->velY = 0;
        if (*kind == 2) {
            do {
                obj->substate2 = 4;
                obj->timer = 5;
                obj->velY = -512;
                obj->groundState = 1;
                obj->moveTable = g_MoveTableBounceG;
                obj->hitFlag = 0;
                *(s16 *)&obj->actionId = 19;
            } while (0);
            obj->anim = x09_eventAnimJ;
            Anim_ReloadCountdown(obj);
            if (obj->inView) Sound_PlayGetChannel(150);
        } else {
            obj->timer = 5;
            obj->boxHalfH = 4;
            obj->boxH = 20;
startFall:
            *(s16 *)&obj->actionId = 11;
            obj->substate2++;
            obj->anim = x09_eventAnimH;
            Anim_ReloadCountdown(obj);
updateGround:
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else {
                stepHit = 0;
            }
            if (!stepHit) {
                obj->velY += 64;
                if (obj->velY > 1536) obj->velY = 1536;
                obj->y.w += obj->velY * 256;
            } else {
                obj->groundState = 0;
                obj->velY = 128;
            }
        }
        break;
    case 1:
        if (--obj->timer == 0) {
            g_PlayerSubstate2 = 2;
            g_PlayerActionId = 3;
            goto startFall;
        }
        goto updateGround;
        break;
    case 2:
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (!stepHit) {
            obj->velY += 64;
            if (obj->velY > 1536) obj->velY = 1536;
            obj->y.w += obj->velY * 256;
        } else {
            obj->groundState = 0;
            obj->velY = 128;
        }
        break;
    case 3:
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == 0) {
            g_PlayerSubstate2 = 2;
            g_PlayerActionId = 3;
            obj->substate2++;
        }
        /* fall through */
    case 5:
        obj->velY += 32;
        if (obj->velY > 1024) obj->velY = 1024;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                stepHit = 1;
            } else {
                stepHit = 0;
            }
            if (stepHit) {
                obj->groundState = 0;
                obj->velY = 0;
                obj->substate2++;
            }
        }
        break;
    case 6:
        Anim_Tick(obj);
        {
            u8 flags = obj->wallFlags;
            s16 facing;
            s16 offset;

            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                sideHit = 1;
            } else {
                facing = obj->dirFlags;
                offset = (facing & 1) ? -16 : 16;
                sideHit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing) != 0;
            }
        }
        if (sideHit) obj->dirFlags = (obj->dirFlags + 1) & 1;
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            stepHit = 1;
        } else {
            stepHit = 0;
        }
        if (stepHit) {
            obj->groundState = 0;
            obj->velY = 0;
            Obj_MoveXByFacingTable(obj);
            obj->y.h.i += 2;
        } else {
            obj->velY += 64;
            if (obj->velY > 1536) obj->velY = 1536;
            obj->y.w += obj->velY * 256;
        }
        if (obj->inView) {
            if (((sp_FrameCount + sp_LoopIdx) & (64 * 2 - 1)) == 0) {
                if (Rand() & 1) Sound_PlayGetChannel(150);
            } else if (((sp_FrameCount + sp_LoopIdx) & (64 - 1)) == 0) {
                Sound_PlayGetChannel(150);
            }
        }
        break;
    case 7:
        break;
    }
}

/* Accelerate vertically up to the speed limit and spin by facing direction. */
void x09_AccelUpSpeedLimitSpin(Obj *obj) {
    s32 type = obj->substate2;

    switch (type) {
    case 0:
        type = 2;
        obj->active = type;
        obj->drawMode = type;
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->rot = 0;
        obj->rotY = 0;
        obj->rotX = 0;
        *(s16 *)&obj->actionId = 0;
        obj->dirFlags &= 1;
        obj->substate2++;
        obj->anim = x09_eventAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) obj->velY = 1024;
        obj->y.w += obj->velY << 8;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 0xFF;
    } else {
        obj->rot = (obj->rot - 20) & 0xFF;
    }
}

extern void *x09_eventAnimE;

/* Dispatch movement and hit reactions, then respawn at the saved position. */
void x09_DispatchMoveHitReactsRespawn(Obj *obj) {
    s16 *saved = (s16 *)&obj->animSelect;
    Obj *parent;
    s32 type;
    s32 jitter, model;
    u16 base;
    u8 step;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->drawMode = 0;
            obj->rot = 0;
            if (!(obj->subtype & 0x7F)) {
                saved[1] = obj->originX;
                saved[2] = obj->originY;
                saved[3] = obj->originZ;
            } else {
                saved[1] = obj->xRef->h.i;
                saved[2] = obj->y.h.i;
                saved[3] = obj->xRef2->h.i;
            }
            obj->wallFlags = 0;
            model = sp_AuxSpriteModel2;
            step = obj->substate;
            obj->tpage = 2;
            obj->boxHalfW = 12;
            obj->boxW = 24;
            obj->boxHalfH = 16;
            obj->renderFlags = 0;
            obj->boxH = 32;
            obj->model = model;
            obj->substate = step + 1;
            break;
        case 1:
            if (obj->subtype & 0x80) obj->renderFlags = 1;
            else obj->renderFlags = 0;
            obj->clut = 0x7B52;
            obj->scriptControl = 1;
            obj->depth = -9;
            obj->anim = 0;
            obj->substate = 0;
            obj->state++;
            if (!(obj->subtype & 0x7F)) {
                obj->active = 7;
            } else {
                saved[4] = obj->x.h.i - 64;
                saved[5] = obj->x.h.i + 64;
            }
            break;
        }
        break;
    case 1:
        if (g_GameState.depthLayerCur == 33 && g_GameplayActive == 1) break;
        if (g_EventLocked && obj->substate != 8) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (obj->substate) Obj_DispatchIfVisible(obj);
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                x09_PlaceObjOffsetRiseChange(obj);
                break;
            case 1:
                x09_StartMoveScriptApplyY(obj);
                break;
            case 2:
                x09_WaitCamSubtypeTimerChecking(obj);
                goto periodic;
            case 3:
                x09_SelectTypePlayAnimPeriodic(obj);
                goto periodic;
            case 4:
                x09_JumpForwardCheckSideGround(obj);
                goto periodic;
            case 5:
                x09_JumpTowardTargetDropCrossing(obj);
                goto periodic;
            case 6:
                x09_WalkPauseTurningPickAction(obj);
                goto periodic;
            case 7:
                x09_PlayAnimWait120Ticks(obj);
                goto periodic;
            case 8:
                type = obj->substate2;
                switch (type) {
                case 0:
#ifndef VERSION_JP
                    obj->active = 2;
#endif
                    obj->animSelect = 3;
                    obj->scriptControl = 1;
                    *(s16 *)&obj->actionId = 18;
                    obj->substate2++;
                    obj->anim = x09_eventAnimsB[0];
                    Anim_ReloadCountdown(obj);
                    break;
                case 1:
                    if (Anim_Tick(obj)) {
                        obj->timer = 120;
                        obj->substate2++;
                    }
                    break;
                case 2:
                    if (sp_FrameCount & 3) obj->renderFlags = 1;
                    else obj->renderFlags = 0;
                    if (--obj->timer == 0) {
#ifndef VERSION_JP
                        obj->active = 1;
#endif
                        obj->renderFlags = 1;
                        obj->substate = 3;
                        obj->substate2 = 0;
                    }
                    break;
                }
                goto periodic;
            }
        } else if (!obj->pad9F[0]) {
            obj->lastAnimIndex = obj->xRef->h.i;
            obj->pad9F[0] = 15;
        } else {
            jitter = Rand() & 3;
            base = obj->lastAnimIndex - 2;
            obj->xRef->h.i = base + jitter;
            if (!--obj->pad9F[0]) {
                obj->contactState = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            x09_JumpBackwardSlideLandingResume(obj);
            if (!Obj_DispatchIfVisible(obj)) {
periodic:
                if (!((sp_FrameCount + sp_LoopIdx) & 7)) Obj_CullOffscreen(obj);
            }
            break;
        case 1:
            x09_SetPlayerStateShortDelay(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x09_AccelUpSpeedLimitSpin(obj);
            if (!Obj_DispatchIfVisible(obj)) obj->state = 3;
            break;
        case 3:
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                *(s16 *)&obj->actionId = 1;
                obj->anim = x09_eventAnimE;
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                if (Anim_Tick(obj)) {
                    obj->active = 1;
                    obj->state = 1;
                    obj->groundState = 0;
                    obj->substate = 3;
                    obj->substate2 = 0;
                }
                break;
            }
            Obj_DispatchIfVisible(obj);
            break;
        }
        obj->wallFlags = 0;
        break;
    case 3:
        obj->renderFlags = 0;
        obj->subtype &= 0x7F;
        obj->timer = 900 + ((Rand() & 7) << 4);
        obj->active = 7;
        obj->rot = 0;
        obj->depth = -9;
        obj->fixedDepth = 0;
        obj->state++;
        break;
    case 4:
        if (g_EventLocked) break;
        if (--obj->timer == -1) {
            obj->groundState = 0;
            obj->boxHalfH = 16;
            obj->boxH = 32;
            obj->drawMode = 0;
            obj->scriptControl = 1;
            obj->fixedDepth = 0;
            obj->depth = -9;
            obj->state = 0;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
            *(s16 *)&obj->actionId = 16;
            obj->anim = x09_eventAnimsC[0];
            Anim_ReloadCountdown(obj);
            if (!(obj->subtype & 0x7F)) {
                parent = obj->parent;
                obj->xRef->h.i = saved[1] + parent->xRef->h.i;
                obj->y.h.i = saved[2] + parent->y.h.i;
                obj->xRef2->h.i = saved[3] + parent->xRef2->h.i;
            } else {
                obj->xRef->h.i = saved[1];
                obj->y.h.i = saved[2];
                obj->xRef2->h.i = saved[3];
            }
        }
        break;
    }
}

/* Advance the animation while substate 6 is zero. */
void x09_AdvanceAnimSubstate6Zero(Obj *obj) {
    if (obj->substate2 == 0) {
        Anim_Tick(obj);
    }
}


/* Mark the item, advance the event counter and spin while falling. */
void x09_MarkItemAdvanceEventCounter(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->velY = -1024;
        obj->rot = 0;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate2++;
        obj->dirFlags &= 1;
        obj->anim = x09_eventAnimA;
        Anim_ReloadCountdown(obj);
        Text_AllocObject(g_DeathFruitCount[0] + 41, 2);
        g_DeathFruitCount[0]++;
        g_X09DeathFruitFlags[obj->variant] = 1;
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) obj->velY = 1024;
        obj->y.w += obj->velY << 8;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 0xFF;
    } else {
        obj->rot = (obj->rot - 20) & 0xFF;
    }
}

#ifdef VERSION_JP
/* Advance the animation and hide the item during event 33 when substate 6 is zero. */
void x09_AdvanceAnimHideItemEventJp(Obj *obj) {
    if (obj->substate2 == 0) {
        Anim_Tick(obj);
        if (g_GameState.depthLayerCur == 33 && g_GameplayActive == 1) {
            obj->inView = 0;
        }
    }
}
#endif

extern u8 g_InvWeedKiller;

/* Initialize an uncollected item, animate it, then spin and release it. */
void x09_InitUncollectedItemAnimSpin(Obj *obj) {
    s32 state = obj->state;

    switch (state) {
    case 0:
        /* Finish the initial bounds before checking the display flag. */
        do {
            obj->active = 1;
            obj->boxHalfW = 16;
            obj->boxW = 32;
            obj->boxHalfH = 8;
            obj->boxH = 16;
            obj->tpage = 9;
            obj->renderFlags = 0;
            obj->drawMode = 0;
        } while (0);
        if (!g_InvWeedKiller) {
            obj->renderFlags = 0x80;
            obj->active = 2;
            obj->brightness = 79;
            obj->drawMode = 13;
        }
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x09_eventAnimA;
        obj->depth = -9;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        Anim_ReloadCountdown(obj);
        obj->state++;
        if (g_X09DeathFruitFlags[obj->variant]) {
            obj->state = 3;
        }
        if (g_EvDeathFruitJuice == 255) {
            obj->state = 3;
        }
        break;
    case 1:
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
            if (obj->substate2 == 0) {
                Anim_Tick(obj);
                if (g_GameState.depthLayerCur == 33 && g_GameplayActive == 1) {
                    obj->inView = 0;
                }
            }
        }
#else
        if (g_GameState.depthLayerCur == 33 && g_GameplayActive == 1) {
            break;
        }
        Anim_Tick(obj);
        Obj_DispatchIfVisible(obj);
#endif
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch ((s32)obj->substate) {
        case 0:
        case 1:
            if (obj->substate2 == 0) {
                Anim_Tick(obj);
            }
            break;
        case 2:
            x09_MarkItemAdvanceEventCounter(obj);
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x09_eventVariantAnimsB[];
void x09_ApplyParentMatrix(Obj *);
void x09_LowerObjWaitRaiseReset(Obj *);

/* Track the parent, pass the selected type to linked objects, then reset or remove. */
void x09_TrackParentPassTypeLinked(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (obj->subtype == 4) {
            obj->eventFlag = 2;
            obj->boxHalfW = 12;
            obj->boxW = 24;
            obj->boxHalfH = 14;
            obj->boxH = 28;
        } else {
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 10;
            obj->boxH = 20;
            obj->eventFlag = obj->dirFlags;
            obj->auxWork32 = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->scale = obj->z.h.i;
        }
        obj->depth = -2;
        obj->substate = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->dirFlags = 0;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->tpage = 9;
        obj->state++;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x09_eventVariantAnimsB[obj->variant];
        if (obj->eventFlag != 1) {
            obj->originX = obj->x.w;
            obj->originY = obj->y.w;
            obj->originZ = obj->z.w;
        }
        break;
    case 1:
        if (g_GameState.depthLayerCur == 32 || g_GameplayActive != 1) {
            if (obj->eventFlag == 1) x09_ApplyParentMatrix(obj);
            Obj_DispatchIfVisible(obj);
        }
        break;
    case 2:
        if (obj->subtype == 4) {
            switch ((s32)obj->substate) {
            case 0:
            case 1:
                Obj_DispatchIfVisible(obj);
                break;
            case 2:
                Obj_DispatchIfVisible(obj);
                g_PlayerSubtype = 1;
                Audio_InvalidateAndRestart(189, 0);
                obj->state = 3;
                break;
            }
        } else {
            switch (obj->substate) {
            case 0:
                Obj_DispatchIfVisible(obj);
                if (obj->eventFlag == 1) x09_ApplyParentMatrix(obj);
                break;
            case 1:
                Obj_DispatchIfVisible(obj);
                if (obj->subtype != 3) {
                    if (obj->eventFlag == 1) {
                        obj->parent->scriptControl = obj->subtype;
                    } else {
                        obj->parent->scriptControl = obj->subtype;
                        if (obj->child) obj->child->scriptControl = obj->subtype;
                    }
                }
                break;
            case 2:
                Obj_DispatchIfVisible(obj);
                if (obj->subtype != 3) {
                    g_MushroomEffect = obj->subtype;
                    if (obj->eventFlag == 1) obj->parent->scriptControl = obj->subtype;
                }
                obj->substate = 3;
                obj->substate2 = 0;
                break;
            case 3:
                if (obj->subtype == 3) {
                    Inventory_Add(9, 1, 1);
                    obj->state = 3;
                } else if (g_GameState.depthLayerCur != 33) {
                    x09_LowerObjWaitRaiseReset(obj);
                }
                break;
            }
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Lower the object, wait, then raise it and reset its active state. */
void x09_LowerObjWaitRaiseReset(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->eventFlag == 1) {
            obj->originY += 28 << 16;
            x09_ApplyParentMatrix(obj);
        } else {
            obj->x.w = obj->originX;
            obj->y.w = obj->originY + (28 << 16);
            obj->z.w = obj->originZ;
        }
        obj->timer = 1200;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->active = 5;
            obj->timer = 56;
            obj->substate2++;
            if (obj->eventFlag == 1) {
                x09_ApplyParentMatrix(obj);
            }
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (obj->eventFlag == 1) {
            obj->originY -= 0x8000;
            x09_ApplyParentMatrix(obj);
        } else {
            obj->y.w -= 0x8000;
        }
        if (--obj->timer == -1) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->active = 1;
        }
        break;
    }
}

extern void *x09_effectAnim;

/* Aim above the nearer screen edge, then fly toward it and check for contact. */
void x09_AimNearerScreenEdgeFly(Obj *obj) {
    SVec2 start;
    SVec2 target;
    s32 passed;
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;
    s16 landed;
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        if (!obj->inView) {
            obj->substate2 = state + 1;
            start.x = obj->xRef->h.i;
            start.y = obj->y.h.i;
            if (obj->xRef->h.i < sp_ViewLeft + 160) {
                target.x = sp_ViewLeft + 32;
                obj->dirFlags = 0;
            } else {
                target.x = sp_ViewLeft + 288;
                obj->dirFlags = 1;
            }
            target.y = sp_ViewBottom - 200;
            obj->rotY = Math_AngleBetween(start, target);
            *(volatile s16 *)&obj->animIndex = target.x;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
        } else {
            obj->substate2 = 2;
            Anim_Tick(obj);
        }
        break;
    case 1:
        if (obj->inView) {
            if (!(obj->dirFlags & 1)) {
                passed = obj->animIndex > obj->xRef->h.i;
            } else {
                passed = obj->xRef->h.i > obj->animIndex;
            }
            if (!passed) {
                obj->substate2 = state + 1;
            }
            do {
                obj->velX = 1;
                *(s16 *)&obj->actionId = 0;
            } while (0);
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
        } else {
            if (!(obj->dirFlags & 1)) {
                passed = obj->animIndex > obj->xRef->h.i;
            } else {
                passed = obj->xRef->h.i > obj->animIndex;
            }
            if (passed) {
                obj->substate2 = 0;
            }
            obj->velX = 12;
        }
        obj->xRef->w += (g_CosTable256[*(u8 *)&obj->rotY] * obj->velX) << 4;
        obj->y.w += (g_SinTable[*(u8 *)&obj->rotY] * obj->velX) << 4;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 48, facing);
        }
        landed = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 48);
        if (hit && landed) {
            obj->y.h.i -= 2;
        }
        break;
    case 2:
        if (!obj->subtype) {
            obj->substate = 1;
        } else {
            obj->substate = 5;
        }
        obj->substate2 = 0;
        break;
    }
}
