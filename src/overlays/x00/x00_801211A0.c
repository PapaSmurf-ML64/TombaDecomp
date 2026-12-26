#include "common.h"

#ifndef VERSION_JP
/* Check the score threshold and hold the event flags during the wait. */
void x00_CheckScoreThreshHoldEvent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) obj->substate++;
        break;
    case 1:
        if ((u32)g_AdventurePoints < 100000) {
            if (!g_EventFlags[16]) {
                Audio_StartUncachedEntry(16, 0, 0);
                obj->substate++;
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_HudHidden = 1;
            } else {
                obj->substate--;
            }
        } else if (g_EventFlags[16] != 255) {
            Audio_InvalidateAndRestart(16, 0);
            obj->substate++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
        } else {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    case 2:
        obj->timer = 300;
        obj->substate++;
        break;
    case 3:
        if (--obj->timer == -1) obj->substate++;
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

/* Advance the rotation or timer phase for the current variant. */
void x00_AdvanceRotTimerPhaseVariant(Obj *obj) {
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

extern u8 x00_spawnClass4Param[];
void x00_SpawnSixPartsZTrigger(Obj *obj);

/* Synchronize the linked parts and start all six motion sequences. */
void x00_SyncLinkedPartsStartSix(Obj *obj) {
    Fix32 pos[3];

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotY = 0xC00;
        obj->drawMode = 19;
        obj->animIndex = 0xC00;
        obj->animStartFrame = 0xC00;
        obj->limitX = 0xC00;
        obj->rotX = 0;
        obj->rot = 0;
        obj->hitFlag = 0;
        obj->timer = 32;
        if (!obj->variant) {
#ifdef VERSION_JP
            obj->boxHalfW = 18;
            obj->boxW = 36;
            obj->boxHalfH = 36;
            obj->boxH = 36;
#else
            obj->boxHalfW = 14;
            obj->boxW = 28;
            obj->boxHalfH = 36;
            obj->boxH = 36;
#endif
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->variant) {
            x00_SpawnSixPartsZTrigger(obj);
#ifdef VERSION_JP
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) obj->substate++;
                break;
            case 1:
                if ((u32)g_AdventurePoints < 100000) {
                    Audio_StartUncachedEntry(16, 0, 0);
                    obj->substate--;
                } else {
                    Audio_InvalidateAndRestart(16, 0);
                    obj->state = 2;
                    obj->substate = 0;
                }
                break;
            }
#else
            x00_CheckScoreThreshHoldEvent(obj);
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
            if (!obj->variant) {
                Obj **parts = (Obj **)&obj->animSelect;

                pos[0].h.i = obj->xRef->h.i;
                pos[1].h.i = obj->y.h.i - 32;
                pos[2].h.i = obj->xRef2->h.i;
                Obj_SpawnClass4Kind9(x00_spawnClass4Param, (s16 *)pos, 0, -1024, (u8 *)obj);
                parts[0]->state = 2;
                parts[1]->state = 2;
                parts[2]->state = 2;
                parts[3]->state = 2;
                parts[4]->state = 2;
                parts[5]->state = 2;
            }
            obj->substate++;
            break;
        case 1:
            x00_AdvanceRotTimerPhaseVariant(obj);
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

extern Frame8 *x00_propSubtypeAnims[];

/* Save the initial position and draw with camera-relative parallax. */
void x00_SaveInitPosDrawCam(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->tpage = 11;
        obj->renderFlags = 0;
        obj->anim = x00_propSubtypeAnims[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 3;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        if (sp_ViewLeft < 1818) {
            s16 x = (s16)(obj->originX - sp_ViewLeft) >> 3;
#ifdef VERSION_EU
            s16 y = (s16)(obj->originY - sp_ViewBottom) >> 1;
#else
            s16 y = (s16)(obj->originY - sp_ViewY[0]) >> 1;
#endif

            /* Scalar stores keep the camera offset after both coordinates. */
            *(s16 *)((u8 *)obj + 0x12) = x;
            *(s16 *)((u8 *)obj + 0x16) = y;
            *(s16 *)((u8 *)obj + 0x1A) = 0;
            *(s16 *)((u8 *)obj + 0x16) -= (g_CamPitchOffset >> 8) * 4;
            obj->inView = 1;
            ObjList6_Push(obj);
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

extern Frame8 *x00_propAnimJ;

/* Draw the near layer and cycle its palette back and forth every 15 frames. */
void x00_DrawNearLayerCyclePal(Obj *obj) {
    s16 x, y;
    u16 row;

    switch (obj->state) {
    case 0:
        obj->tpage = 8;
        *(s16 *)((u8 *)obj + 8) = GetClut(192, 487);
        obj->renderFlags = 1;
        obj->anim = x00_propAnimJ;
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 2;
        obj->timer = 15;
        obj->timer2 = 0;
        obj->state++;
        obj->substate = 0;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        break;
    case 1:
#ifndef VERSION_JP
        if (sp_ViewLeft >= 861) break;
#endif
        /* Scalar coordinate stores keep the subsequent camera offsets in order. */
        x = (s16)(obj->originX - sp_ViewLeft) >> 1;
#ifdef VERSION_EU
        y = (s16)(obj->originY - sp_ViewBottom) >> 1;
#else
        y = (s16)(obj->originY - sp_ViewY[0]) >> 1;
#endif
        *(s16 *)((u8 *)obj + 0x12) = x;
        *(s16 *)((u8 *)obj + 0x16) = y;
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        *(s16 *)((u8 *)obj + 0x16) -= (g_CamPitchOffset >> 8) * 4;
        obj->x.h.i -= g_CamScrollMode >> 10;
        row = obj->clut & 0x7FC0;
        switch (obj->substate) {
        case 0:
            if (!obj->timer) {
                if (obj->timer2 == 6) {
                    row -= 64;
                    obj->timer2--;
                    obj->substate++;
                } else {
                    row += 64;
                    obj->timer2++;
                }
                obj->timer = 15;
            }
            break;
        case 1:
            if (!obj->timer) {
                if (!obj->timer2) {
                    row += 64;
                    obj->timer2++;
                    obj->substate--;
                } else {
                    row -= 64;
                    obj->timer2--;
                }
                obj->timer = 15;
            }
            break;
        }
        obj->clut &= 0x803F;
        obj->clut |= row;
        obj->timer--;
        obj->inView = 1;
        ObjList6_Push(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern Frame8 *x00_propVariantAnims[];

/* Draw the distant layer, wrapping variant zero at the left edge. */
void x00_DrawFarLayerWrappingVariant(Obj *obj) {
    s16 x;

    switch (obj->state) {
    case 0:
        obj->tpage = 12;
        obj->renderFlags = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->anim = x00_propVariantAnims[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 0;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        if (sp_ViewLeft < 1817) break;
        if (obj->variant) {
            x = (s16)(obj->originX - sp_ViewLeft) >> 3;
        } else {
            x = obj->originX - sp_ViewLeft;
            if (x < -512) x = (x & 0xFFF) >> 3;
            else x >>= 3;
            if (x >= 384) break;
        }
        obj->x.h.i = x;
        obj->y.h.i = ((obj->originY - sp_ViewBottom) & 0xFFFu) >> 4;
        obj->z.h.i = 0;
        obj->inView = 1;
        ObjList6_Push(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

void x00_SpawnOrbitGroup(s16 x, s16 y, s16 z, u8 subtype);
void x00_SpawnFollowingLaunchEnemy(s32 x, s32 y, s32 z);

/* Set area-specific priority and spawn the enabled objects. */
void x00_SetAreaSpecificPrioritySpawn(Obj *obj) {
    if (g_GameState.area == 4) obj->depth = 8;
    if (g_GameState.area == 5) obj->depth = -5;
    if (g_AbilityFlags & 2) x00_SpawnFollowingLaunchEnemy(obj->x.h.i, obj->y.h.i, obj->z.h.i);
    if (g_EvClearTheFog != 255) x00_SpawnOrbitGroup(0, 0, 0, 6);
    if (!g_AreaEnteredFlag) {
        obj->state = 5;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
    }
    g_LinkedObj = NULL;
}

/* Set the timer when the area and progress conditions hold. */
void x00_SetTimerAreaProgConds(Obj *obj) {
    if (g_Area == 3 && g_EvWiseMan100 == 0xFF && g_AreaEntry == 0) {
        obj->timer = 0x8C;
    }
}


#ifndef VERSION_JP
/* Play the object effect and trigger the effect at its position. */
void common_AttachAndPlayAnimJp(Obj *obj) {
    common_SetHudAnimIfChanged(obj, 0xD);
    Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Approach the linked object and stop at its position on contact. */
void common_ApproachLinkedStopJp(Obj *obj) {
    s16 aligned;

    if (obj->substate2 != 1) return;
    common_AdjustHorizAirSpeed(obj);
    obj->xRef->w += obj->velX2 * 256;
    obj->velY2 += 8;
    if (obj->velY2 > 0x680) obj->velY2 = 0x680;
    if (obj->velY2 < -0x680) obj->velY2 = -0x680;
    Obj_ApplyVelY2(obj);
    aligned = 0;
    obj->y.h.i += 8;
    if (obj->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
        obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        aligned = 1;
    }
    if (obj->velX2 < 0) {
        obj->xRef->h.i -= 8;
        if (obj->xRef->h.i <= g_HeldObj->xRef->h.i) {
            obj->xRef->h.i = g_HeldObj->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else {
        obj->xRef->h.i += 8;
        if (obj->xRef->h.i >= g_HeldObj->xRef->h.i) {
            obj->xRef->h.i = g_HeldObj->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    }
    if (Coll_ProbeGroundThreePoints(obj, 270, 1)) {
        common_SetHudAnimIfChanged(obj, 13);
        obj->actionId = 3;
        obj->groundState = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->xRef->h.i = g_HeldObj->xRef->h.i;
        obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        obj->substate2 = 2;
    }
}
#endif

/* Launch the object, slow its horizontal movement on contact and reset after animation. */
void x00_LaunchObjSlowHorizMove(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX2 = (obj->dirFlags & 1) ? -512 : 512;
        obj->timer = 20;
        obj->velY2 = -768;
        obj->substate2++;
        /* fall through */
    case 1:
        common_SetHudAnimIfChanged(obj, 0x37);
        Sound_Play(0x23, 0x24);
        Sound_PlayGetChannel(0x1F);
        common_ReleaseAndResetAction(obj);
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (obj->velY2 > 0) {
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (obj->velY2 > 0x680) {
            obj->velY2 = 0x680;
        }
        if (obj->hitFlag || Coll_ProbeGroundThreePoints(obj, 0, 0)) {
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 = 0x680;
        if (obj->dirFlags & 1) {
            obj->velX2 += 16;
            if (obj->velX2 > 0) {
                *(s16 *)(g_PlayerWork + 0x2E) = 255;
                common_StartAnimAtFrame(obj, 0x37, 2);
                obj->substate2 = 5;
            }
        } else {
            obj->velX2 -= 16;
            if (obj->velX2 < 0) {
                *(s16 *)(g_PlayerWork + 0x2E) = 255;
                common_StartAnimAtFrame(obj, 0x37, 2);
                obj->substate2 = 5;
            }
        }
        if (obj->hitFlag) {
            obj->y.h.i += 2;
            obj->velY2 = 0;
        }
        if (Coll_ProbeGroundThreePoints(obj, 0, 0)) {
            obj->velY2 = 0;
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->groundState = 0;
            g_PlayerWork[8] = 0;
            obj->active = 1;
            obj->moveSpeed = 0;
            obj->workA = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->velX = 0;
            obj->velY = 0;
            *(s16 *)(g_PlayerWork + 0x2E) = 255;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Rotate according to facing, update contact states and accelerate while unsupported. */
void x00_RotFacingUpdateContactStates(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->actionId = 0;
        g_PlayerWork[8] = obj->moveSpeed < 0;
        obj->interactFlag = 1;
        obj->auxFlag = 1;
        obj->groundState = 0;
        obj->brightness = 0;
        obj->wallFlags = 0;
        obj->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(obj) = 0;
        obj->moveSpeed = 0;
        obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->dirFlags = obj->groundAttr & 1;
        g_PlayerWork[0] = 0;
        common_SetHudAnimIfChanged(obj, 0x11);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->brightness = obj->brightness < 255 ? obj->brightness + 1 : obj->brightness;
        Anim_Tick(obj);
        common_WrapTurnByteAngle(obj);
        obj->y.w += 8 << 16;
        common_AccelerateTowardFacing(obj);
        if (obj->dirFlags & 1) {
            common_MoveWithWindDrift(obj);
            obj->rot = 256 - (obj->brightness >> 2);
        } else {
            common_MoveWithWindDrift(obj);
            obj->rot = obj->brightness >> 2;
        }
        if (!obj->groundAttr) {
            if (obj->dirFlags != g_PlayerWork[8]) {
                obj->moveSpeed = 0;
            }
            obj->interactFlag = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        if (obj->groundAttr & 2) {
            obj->substate = 0x13;
            obj->substate2 = 0;
        }
        obj->ledgeFall = 0;
        if (obj->hitFlag) {
            obj->hitFlag = 0;
            obj->velY2 = 0;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            break;
        }
        Coll_ProbeGroundThreePoints(obj, 0, 0);
        if (!(obj->hitFlag | obj->groundState | obj->contactState | obj->pad9F[0] | obj->groundAttr)) {
            obj->ledgeFall = 1;
            obj->velY2 += 0x223;
            obj->y.w += obj->velY2 * 256;
            *(s16 *)(g_PlayerWork + 0x20) = 33;
            if (obj->velY2 >= 0x447) {
                obj->ledgeFall = 0;
                obj->velY2 = 0;
                obj->groundState = 2;
                obj->actionId = 1;
                if (obj->substate == 3) {
                    obj->timer = 10;
                    obj->rot = 0;
                    obj->substate = 4;
                    obj->substate2 = 1;
                } else {
#ifdef VERSION_JP
                    obj->rotX = 0;
                    obj->rotY = (obj->dirFlags & 1) ? 0xF0 : 0x10;
                    obj->timer = 10;
                    obj->rot = 0;
#else
                    common_ClearHudActionState(obj);
#endif
                    obj->substate = 2;
                    obj->substate2 = 3;
                }
            }
        } else {
            obj->velY2 = 0;
            obj->groundState = 0;
        }
        break;
    }
#ifndef VERSION_JP
    if (!(sp_FrameCount & 3)) {
        Pad_StartVibration(0, 0, 255, 2);
    }
#endif
}

void x00_SpawnRandomlyFacingObjOne(s16 x, s16 y, s16 z);

/* Spawn a group of four objects at animation frame 0xBD. */
void x00_SpawnGroupFourObjsAnim(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->workA = 0;
        common_SetHudAnimIfChanged(obj, 0x22);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
#ifdef VERSION_JP
        if (*(u16 *)obj->anim == 0xEF) {
#else
        if (*(u16 *)obj->anim == 0xBD) {
#endif
            x00_SpawnRandomlyFacingObjOne(obj->x.h.i, obj->y.h.i, obj->z.h.i);
            x00_SpawnRandomlyFacingObjOne(obj->x.h.i + 1, obj->y.h.i - 2, obj->z.h.i);
            x00_SpawnRandomlyFacingObjOne(obj->x.h.i - 2, obj->y.h.i + 2, obj->z.h.i);
            x00_SpawnRandomlyFacingObjOne(obj->x.h.i + 2, obj->y.h.i, obj->z.h.i);
            Inventory_Remove(0, 4);
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        break;
    }
}

typedef struct {
    s16 duration, x, y, unk6;
} X00OffsetFrame;

extern void *x00_stageAnimC, *x00_stageAnimA;
extern u16 x00_offsetFrameIndex[];
extern X00OffsetFrame x00_offsetFrames[];

/* Follow a linked object with a fixed offset or a timed sequence of offsets. */
void x00_FollowLinkedObjFixedOffset(Obj *obj) {
    Obj *child;
    X00OffsetFrame *frame;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->drawMode = 0;
        switch (obj->subtype) {
        case 0:
            obj->tpage = 11;
            obj->renderFlags = 1;
            obj->anim = x00_stageAnimC;
            obj->clut = 0x79CF;
            obj->model = sp_StageSpriteModels[0];
            break;
        case 1:
            obj->renderFlags = 0;
            obj->tpage = 8;
            obj->anim = x00_stageAnimA;
            obj->model = sp_StageSpriteModels[0];
            break;
        }
        Anim_ReloadCountdown(obj);
        obj->state++;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        child = obj->child;
        switch (obj->subtype) {
        case 0:
            /* Finish all three position updates before checking the flag. */
            do {
                obj->xRef->h.i = child->xRef->h.i + 12;
                obj->y.h.i = child->y.h.i;
                obj->xRef2->h.i = child->xRef2->h.i;
            } while (0);
            if (g_Inv100YearOldKey) {
                obj->state++;
            }
            break;
        case 1:
            switch (obj->substate) {
            case 0:
                obj->workB = x00_offsetFrameIndex[(u16)child->workB];
                obj->timer2 = x00_offsetFrames[(u16)obj->workB].duration;
                obj->substate++;
                /* fall through */
            case 1:
                frame = &x00_offsetFrames[(u16)obj->workB];
                if (frame->duration == -2) {
                    obj->workB--;
                    frame = &x00_offsetFrames[(u16)obj->workB];
                }
                if (frame->duration == -1) {
                    obj->workB = x00_offsetFrameIndex[(u16)child->workB];
                    frame = &x00_offsetFrames[(u16)obj->workB];
                }
                if (--obj->timer2 == 0) {
                    obj->workB++;
                    obj->timer2 = frame->duration;
                }
                obj->xRef->h.i = child->xRef->h.i + frame->x;
                obj->y.h.i = child->y.h.i + frame->y;
                obj->xRef2->h.i = child->xRef2->h.i;
                break;
            }
            if (g_Inv1000YearOldKey) {
                obj->state++;
            }
            break;
        }
        break;
    case 2:
        Sound_PlayGetChannel(9);
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void x00_SpawnEffect7(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)Actor_AllocItem();

    if (child != NULL) {
        child->active = 4;
        child->type = OBJ_ITEM_STAGE_DISPATCH;
        child->subtype = variant;
        child->variant = 0;
        child->depth = -10;
        child->dirFlags = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->child = parent;
        child->animSelect = parent->workA;
    }
}

extern u8 g_EvBitingPlantFlower;
extern Pair16 x00_dirVelTable[];

/* Launch the object on contact, follow it with the camera and damp its bounce. */
void x00_LaunchObjOnContactFollow(Obj *obj) {
    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        /* Finish publishing the object before advancing its state. */
        do {
            obj->active = 1;
            obj->animSelect = 0;
            g_ActiveTargetObj = (u32)obj;
        } while (0);
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (Obj_DispatchIfVisible(obj) && (obj->onFlaggedCell & 1)) {
                /* Keep the velocity stores before the camera flag check. */
                do {
                    obj->onFlaggedCell = 0;
                    obj->groundState = 0;
                    obj->velX = x00_dirVelTable[obj->dirFlags].dx;
                    obj->velY = x00_dirVelTable[obj->dirFlags].dy;
                    obj->substate++;
                } while (0);
                if (!g_EvBitingPlantFlower && !obj->dirFlags) {
                    obj->animSelect = 1;
                    g_InputLocked = 1;
                    g_HudHidden = 1;
                    g_EventLocked = 1;
                    g_FadeMode = 3;
                    g_CamTargetOffset = 0;
                    /* Read the position pointer after setting the camera mode. */
                    sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
                    sp_CamTargetY = obj->y.w;
                }
            }
            break;
        case 1:
            Obj_ApplyVelocity(obj);
            obj->velY += 32;
            if (obj->velY > 0) {
                obj->groundState = 0;
            }
            if ((obj->hitFlag & 1) || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                if (obj->velY <= 256) {
                    obj->velY = 0;
                    obj->active = 2;
                    obj->substate++;
                } else {
                    obj->groundState = 1;
                    obj->hitFlag = 0;
                    obj->velY = -obj->velY / 4;
                }
            }
            /* fall through */
        case 2:
            if (obj->animSelect) {
                sp_CamTargetX = obj->xRef->w;
                sp_CamTargetY = obj->y.w;
            }
            Obj_DispatchIfVisible(obj);
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            g_ActiveTargetObj = 0;
            g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
            break;
        case 1:
            Obj_DispatchIfVisible(obj);
            StageFlags_Set(obj->brightness);
            break;
        }
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Wait for the animation, then dispatch or release the item by state. */
void x00_WaitAnimDispatchReleaseItem(Obj *obj) {
    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        obj->timer = 8;
        obj->state++;
        obj->substate = 0;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (--obj->timer == 0) obj->substate++;
            break;
        case 1:
            if (Anim_Tick(obj)) {
                g_FadeMode = 4;
                obj->substate++;
            }
            break;
        case 2:
            break;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawn a type 0xC object at the supplied integer coordinates. */
void x00_SpawnAnimPickupItem(Fix32 *position) {
    Obj *obj = (Obj *)Actor_AllocItem();

    if (obj) {
        obj->active = 1;
        obj->type = OBJ_ITEM_ANIM_PICKUP;
        obj->subtype = 8;
        obj->variant = 0x80;
        obj->depth = g_ItemDescs[g_ItemDescIds[22]][3];
        obj->dirFlags = 0;
        obj->xRef->w = (u32)position[0].h.i << 16;
        obj->y.w = (u32)position[1].h.i << 16;
        /* Keep the last coordinate store ahead of the area read. */
        *(volatile s32 *)&obj->xRef2->w = (u32)position[2].h.i << 16;
        obj->texSlot = g_Area;
    }
}

extern void *x00_stageAnimB;

/* Start a horizontally oscillating sprite for item 0x7E and reset the slot 0 counters. */
void x00_StartOscSpriteItem7E(Obj *obj) {
    u8 *active;

    switch (obj->state) {
    case 0:
        active = &g_ItemUseActive;
        if (*active) {
            if (g_ActiveItemId == 0x7E) {
                /* Reuse v1 for both constants. GCC otherwise uses v0 for both. */
                register s32 value asm("v1") = 8;

                *active = 0;
                obj->boxHalfW = value;
                obj->boxHalfH = value;
                value = 1;
                obj->active = value;
                obj->hitFlag = 0;
                obj->drawMode = 0;
                obj->renderFlags = value;
                obj->boxW = 16;
                obj->boxH = 16;
                obj->tpage = 6;
                obj->clut = 0x7C0F;
                obj->anim = x00_stageAnimB;
                obj->model = sp_StageSpriteModels[0];
                obj->originX = obj->x.h.i;
                obj->timer2 = 0;
                Anim_ReloadCountdown(obj);
                obj->state++;
            }
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        obj->x.h.i = obj->originX + (rcos(obj->timer2 & 0xFFF) >> 7);
        if ((obj->timer2 & 0xFFF) > 2048) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = 1;
        }
        obj->timer2 += 16;
        break;
    case 2:
        Audio_InvalidateAndRestart(0x77, 0);
        Text_AllocObject(50, 2);
        g_GemLevels[0] = 9;
        g_GemExp[0] = 60;
        g_HudGaugeCharge[0] = 60;
        g_HudGaugeFlashFrame[0] = 1;
        g_HudGaugeFlashTime[0] = 30;
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} X00Quad;

/* Draw the current frame as a translucent quad expanded by the object's margins. */
void x00_DrawFrameTransQuadExpand(Obj *obj) {
    X00Quad *quad;
    u8 *frame;
    s32 screen;
    s16 x, y;
    s32 base = obj->model;

    base += *(u16 *)obj->anim * 4;
    frame = (u8 *)obj->model + *(s16 *)(base + 2);
#ifdef VERSION_JP
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    quad = (X00Quad *)sp_NextPrim;
    if (!obj->subtype) {
        quad->code = 0x2D;
    } else {
        quad->code = 0x2C;
        quad->r = obj->workA;
        quad->g = obj->workA;
        quad->b = obj->workA;
        quad->code |= 2;
    }
#else
    if (Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ)) return;
    screen = sp_ProjXY;
    quad = (X00Quad *)sp_NextPrim;
    quad->code = 0x2C;
    quad->r = obj->workA;
    quad->g = obj->workA;
    quad->b = obj->workA;
    quad->code |= 2;
#endif
    quad->uv0 = *(u16 *)&frame[0];
    quad->uv1 = *(u16 *)&frame[4];
    quad->uv2 = *(u16 *)&frame[8];
    quad->uv3 = *(u16 *)&frame[12];
    quad->tpage = obj->tpage;
    quad->clut = obj->clut;
#ifndef VERSION_JP
    x = screen;
    y = screen >> 16;
#endif
    x += (s8)frame[14];
    quad->x0 = x - obj->workB;
    y += (s8)frame[15];
    quad->y0 = y - obj->workC;
    quad->x1 = quad->x0 + frame[10] + (u16)obj->workB * 2 - 1;
    quad->y1 = quad->y0;
    quad->x2 = quad->x0;
    quad->y2 = quad->y0 + frame[11] + obj->workC * 2 - 1;
    quad->x3 = quad->x1;
    quad->y3 = quad->y2;
    Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
    sp_NextPrim += sizeof(X00Quad);
}

/* Round each projection separately and add the origin first. */
#define X00_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the scaled, rotated parts of the current frame, mirrored by facing. */
void x00_DrawSpriteParts(Obj *obj) {
    X00Quad *quad;
    s32 screen, count;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    u32 scale;
    Pair16 *frame;
    u16 *index;
    typedef struct {
        u8 pad[10];
        u8 width, height;
        u16 uv;
        s8 dx, dy;
    } Part;
    Part *part;

#ifdef VERSION_JP
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
#else
    if (Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ)) return;
#endif
    /* Load both frame pointers before the projected screen coordinates. */
    do {
        frame = (Pair16 *)obj->model;
        index = obj->anim;
    } while (0);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    frame += *index;
    count = frame->dx;
    part = (Part *)(obj->model + frame->dy);
    /* The scale is defined only for the two camera axes. */
    switch ((s16)sp_FadeTarget) {
    case 0:
        scale = (sp_CamPosZ - obj->z.h.i) * 7 + 4096;
        break;
    case 1:
        scale = (obj->x.h.i - sp_CamPosX) * 7 + 4096;
        break;
    }
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    do {
        dx = (part->dx * scale - 0x1800) >> 12;
        dy = (part->dy * scale - 0x1800) >> 12;
        width = (part->width * scale + 0x1800) >> 12;
        height = (part->height * scale + 0x1800) >> 12;
        quad = (X00Quad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            quad->x0 = X00_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y0 = X00_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x1 = X00_PROJECT(x, g_CosTable256, (dx + width), -dy, angle, 64);
            quad->y1 = X00_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x2 = X00_PROJECT(x, g_CosTable256, -dx, (dy + height), back, 64);
            quad->y2 = X00_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x3 = X00_PROJECT(x, g_CosTable256, (dx + width), (dy + height), angle, 192);
            quad->y3 = X00_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X00_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y1 = X00_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x0 = X00_PROJECT(x, g_CosTable256, (dx + width), -dy, angle, 64);
            quad->y0 = X00_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x3 = X00_PROJECT(x, g_CosTable256, -dx, (dy + height), back, 64);
            quad->y3 = X00_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x2 = X00_PROJECT(x, g_CosTable256, (dx + width), (dy + height), angle, 192);
            quad->y2 = X00_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            quad->code = 0x2D;
            if (obj->renderFlags >> 7) quad->code |= 2;
            else quad->code &= ~2;
            ((u8 *)&quad->uv0)[0] = obj->auxParamA << 7;
            ((u8 *)&quad->uv0)[1] = 160;
            ((u8 *)&quad->uv1)[0] = (obj->auxParamA << 7) + part->width;
            ((u8 *)&quad->uv1)[1] = 160;
            ((u8 *)&quad->uv2)[0] = obj->auxParamA << 7;
            ((u8 *)&quad->uv2)[1] = 160 + part->height;
            ((u8 *)&quad->uv3)[0] = (obj->auxParamA << 7) + part->width;
            ((u8 *)&quad->uv3)[1] = 160 + part->height;
            quad->tpage = obj->tpage;
            quad->clut = obj->clut;
            if (obj->fixedDepth) {
                Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            } else {
                Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            }
            sp_NextPrim += sizeof(X00Quad);
        }
        part++;
    } while (--count);
}

#undef X00_PROJECT

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} X00FlatQuad;

/* Submit the textured quad and optionally extend its right edge with a white quad. */
void x00_SubmitTexQuadExtendRight(Obj *obj) {
    X00Quad *quad = (X00Quad *)sp_NextPrim;
    X00FlatQuad *flat;
    s32 screen, base;
    s16 x, y;
    u8 *frame;

#ifdef VERSION_JP
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
#else
    if (Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ)) {
        return;
    }
#endif
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    quad->x0 = x + obj->animSelect;
    quad->y0 = y + obj->workA;
    quad->x1 = x + *(s16 *)obj->padBC;
    quad->y1 = y + *(s16 *)&obj->groundAttr;
    quad->x2 = x + obj->clut2;
    quad->y2 = y + *(s16 *)&obj->auxParamA;
    quad->x3 = x + *(s16 *)&obj->auxParamB;
    quad->y3 = y + *(s16 *)((u8 *)obj + 0xCE);
    if (!Gfx_IsQuadOnScreen((u8 *)quad)) {
        return;
    }
    base = obj->model;
    base += *(u16 *)obj->anim * 4;
    frame = (u8 *)obj->model + *(s16 *)(base + 2);
    Gfx_SetPolyFT4((u8 *)obj, (u8 *)quad, frame);
    if (obj->fixedDepth) {
        Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
    } else {
        Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
    }
    sp_NextPrim += sizeof(X00Quad);
    if (obj->depthLayer == 1) {
        flat = (X00FlatQuad *)sp_NextPrim;
        flat->code = 0x29;
        flat->r = 255;
        flat->g = 255;
        flat->b = 255;
        flat->code &= ~2;
        *(u32 *)&flat->x0 = *(u32 *)&quad->x1;
        *(u32 *)&flat->x2 = *(u32 *)&quad->x3;
        flat->x1 = flat->x0 + 360;
        flat->y1 = flat->y0;
        flat->x3 = flat->x2 + 360;
        flat->y3 = flat->y2;
        if (obj->fixedDepth) {
            Gfx_AddPrimAtZ(&flat->tag, sp_CurFrameBuffer + 16, sp_ProjXY, obj->depth, 0x5000000);
        } else {
            Gfx_AddPrimAtOffsetZ(&flat->tag, sp_CurFrameBuffer + 16, sp_ProjXY, obj->depth, 0x5000000);
        }
        sp_NextPrim += sizeof(X00FlatQuad);
    }
}

/* Mark contact with an overlapping subtype-one object. */
void x00_MarkContactOverlapSubtypeOne(Obj *obj, Obj *other) {
    if (other->subtype != 1) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->xRef->h.i - other->xRef->h.i) >= 91) {
        return;
    }
    if ((u16)(obj->boxHalfH + (obj->y.h.i - other->y.h.i + 32)) <= obj->boxH + 64) {
        obj->padA8[0] = 4;
    }
}

/* Land on the slope between the second object's stored endpoints. */
s32 x00_LandOnSlopeSecondObjs(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 vertical;
    u16 horizontal;

    horizontal = obj->xRef->h.i - other->xRef->h.i;
    run = other->xRef->h.i - other->boxHalfW;
    horizontal += run;
    if (horizontal > run) return 0;
    vertical = obj->boxHalfH + (obj->y.h.i - other->y.h.i);
    rise = other->boxHalfH - other->y.h.i;
    if (vertical > rise + obj->boxH) return 0;
    pos = obj->xRef->h.i - other->boxHalfW;
    if (pos <= 0) offset = 0;
    else offset = pos * rise / run;
    if (other->boxHalfH - offset > obj->y.h.i + obj->boxHalfH) return 0;
    obj->y.h.i = other->boxHalfH - offset - obj->boxHalfH;
    obj->y.h.frac = 0;
    obj->velY2 = 0;
    obj->hitFlag = 1;
    return 1;
}

/* Push the object's horizontal edge to the slope at its current height. */
s32 x00_PushObjsHorizEdgeSlope(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 horizontal, vertical;

    horizontal = obj->xRef->h.i - other->xRef->h.i;
    run = other->xRef->h.i - other->boxHalfW;
    horizontal = (u16)(horizontal + 6) + (run + obj->boxHalfW);
    if (horizontal > (14 + run) + obj->boxW) return 0;
    vertical = obj->boxHalfH + (obj->y.h.i - other->y.h.i);
    rise = other->boxHalfH - other->y.h.i;
    if (vertical > rise + obj->boxH) return 0;
    pos = obj->y.h.i + obj->boxHalfH - other->y.h.i;
    if (pos <= 0) offset = 0;
    else offset = pos * run / rise;
    if (other->xRef->h.i - offset > obj->xRef->h.i + obj->boxHalfW) return 0;
    obj->xRef->h.i = other->xRef->h.i - offset - obj->boxHalfW;
    obj->xRef->h.frac = 0;
    return 1;
}

/* Choose a contact test by variant and notify each affected object. */
void x00_ChooseContactTestVariantNotify(Obj *obj, Obj *other) {
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) return;
    switch (other->variant) {
    case 0: case 1: case 2:
        x00_PushObjsHorizEdgeSlope(obj, other);
        break;
    case 3: case 4: case 5: case 6: case 7:
        if (x00_PushObjsHorizEdgeSlope(obj, other)) {
            if (obj->substate != 23) {
                obj->substate = 23;
                obj->substate2 = 0;
            }
            obj->groundAttr = 5;
            obj->slopeAngle = other->variant - 12;
            obj->hitFlag = 1;
            other->hitFlag = 1;
        }
        break;
    case 8: case 9:
        if (x00_LandOnSlopeSecondObjs(obj, other)) {
            if (obj->state != 2) {
                if (obj->substate != 23) {
                    obj->substate = 23;
                    obj->substate2 = 0;
                }
            }
            obj->groundAttr = 5;
            obj->slopeAngle = other->variant - 12;
            other->hitFlag = 1;
        }
        break;
    case 10: case 11:
        if (x00_LandOnSlopeSecondObjs(obj, other)) {
            obj->groundAttr = 5;
            obj->slopeAngle = other->variant - 12;
            other->hitFlag = 1;
            obj->pad9F[2] = 1;
        }
        break;
    case 12:
        if (x00_LandOnSlopeSecondObjs(obj, other)) {
            other->hitFlag = 1;
            obj->groundAttr = 5;
            obj->slopeAngle = -1;
            obj->pad9F[2] = 1;
        }
        break;
    }
}

s16 Contact_ResolveHorizOrTop(void *, void *);
s32 Contact_PushOutSolidX(u8 *, u8 *);

/* Select the object-pair handler based on whether the second object has a child. */
void x00_SelectObjPairHandlerOn(Obj *obj, Obj *other) {
    if (other->child == 0) {
#ifdef VERSION_JP
        Contact_SeparateMinAxis(obj, other);
#else
        Contact_ResolveHorizOrTop(obj, other);
#endif
    } else {
        Contact_PushOutSolidX((u8 *)obj, (u8 *)other);
    }
}


/* Run the object-pair handler. */
void x00_ContactSeparateMinAxis(Obj *obj, Obj *other) {
    Contact_SeparateMinAxis(obj, other);
}

/* Run the object-pair handler. */
void x00_ContactSeparateMinAxis2(Obj *obj, Obj *other) {
    Contact_SeparateMinAxis(obj, other);
}


/* Select the second object's facing from the contact result. */
void x00_SelectSecondObjsFacingContact(Obj *obj, Obj *other) {
    if (other->child == NULL) {
        s32 contact = (s16)Contact_SeparateSideOrTopImpulse(obj, other);
        u16 facing;

        if (contact > 0) {
            if (contact == 1) {
                facing = 2;
            } else if (contact == 3) {
                facing = 3;
            } else {
                return;
            }
            other->dirFlags = facing;
        }
    }
}


/* Run the object-pair handler when the second object has no child. */
void x00_ContactClassifyTopIfNoChild(Obj *obj, Obj *other) {
    if (other->child == NULL) {
        Contact_ClassifyTopFirst(obj, other);
    }
}

/* Run the object-pair handler. */
void x00_ContactSeparateSideOrTop(Obj *obj, Obj *other) {
    Contact_SeparateSideOrTopImpulse(obj, other);
}

/* Land on the slope or push the object below its underside.
   Keep the two interpolations separate so GCC emits both paths. */
s16 x00_LandOnSlopePushObj(Obj *obj, Obj *other) {
    s16 dx, dy, pos, rise, run, offset;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return 0;
    }
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + (other->boxHalfW + obj->boxHalfW)) > other->boxW + obj->boxW) {
        return 0;
    }
    dy = obj->y.h.i - other->y.h.i;
    if ((u16)(dy + (other->boxHalfH + obj->boxHalfH)) > obj->boxH + other->boxH) {
        return 0;
    }
    if (other->subtype == 2) {
        rise = other->originY - other->y.h.i;
        run = other->xRef->h.i - other->originX;
        pos = obj->xRef->h.i - other->originX;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->boxHalfH;
        if (other->originY - offset > obj->y.h.i + obj->boxHalfH) {
            return 0;
        }
        obj->y.h.i = other->originY - offset - obj->boxHalfH;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->hitFlag = 1;
        other->hitFlag = 1;
        return 1;
    } else if (dy <= 0) {
        rise = other->originY - other->y.h.i;
        run = other->xRef->h.i - other->originX;
        pos = obj->xRef->h.i - other->originX;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->boxHalfH;
        if (other->originY - offset > obj->y.h.i + obj->boxHalfH) {
            return 0;
        }
        obj->y.h.i = other->originY - offset - obj->boxHalfH;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->hitFlag = 1;
        other->hitFlag = 1;
        return 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
        return 3;
    }
}

/* Handle a sloped contact and copy the low byte of unk2C on landing for nonzero variants. */
void x00_HandleSlopeContactCopyLow(Obj *obj, Obj *other) {
    s16 dx, dy, x, pos, rise, run, offset;
    u16 test;

    other->hitFlag = 0;
    if (other->variant) {
        if (other->subtype == 2) {
            if (obj->slopeState != 3 && x00_LandOnSlopePushObj(obj, other) == 1) {
                obj->pad9F[1] = other->animTimer;
            }
        } else if (x00_LandOnSlopePushObj(obj, other) == 1) {
            obj->pad9F[1] = other->animTimer;
        }
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    dx = obj->xRef->h.i - other->xRef->h.i;
    x = other->boxHalfW + obj->boxHalfW;
    if ((u16)(dx + x) > other->boxW + obj->boxW) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->boxHalfH + obj->boxHalfH);
    if (test > obj->boxH + other->boxH) {
        return;
    }
    if (dx < 0) {
        s16 width = x;

        dx = -dx;
        x = -x;
        if ((u16)(width - dx) < 4) {
            obj->xRef->h.i = other->xRef->h.i + x;
            return;
        }
    }
    if (dy <= 0) {
        run = other->xRef->h.i - other->originX;
        rise = other->originY - other->y.h.i;
        pos = obj->xRef->h.i - other->originX;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->boxHalfH;
        if (other->originY - offset > obj->y.h.i + obj->boxHalfH) {
            return;
        }
        obj->y.h.i = other->originY - offset - obj->boxHalfH;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->hitFlag = 1;
        other->hitFlag = 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
    }
}

/* Resolve contact with a linked group, including side and underside hits. */
void x00_ResolveContactLinkedGroupIncluding(Obj *obj, Obj *other) {
    s16 dx, dy, x, width, side;
    u16 test;

    if (other->subtype == 0) {
        Contact_PushOutSolidX((u8 *)obj, (u8 *)other);
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    x = other->boxHalfW + obj->boxHalfW;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + x) > other->boxW + obj->boxW) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->boxHalfH + obj->boxHalfH);
    if (test > obj->boxH + other->boxH) {
        return;
    }
    width = x;
    side = dx;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW);
        width = x;
    }
    if ((u16)(width - dx) < 5) {
        obj->xRef->h.i = other->xRef->h.i + x;
        return;
    }
    if (dy <= 0) {
        if (obj->actionId == 2) {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
        } else if (!(obj->active & 2) && other->scriptControl) {
#ifndef VERSION_JP
            if (!sp_ContactBlocked) {
#endif
                Obj *parent = other->parent;
                Obj *child = other->child;

                other->scriptControl = 0;
                other->hitFlag = 1;
                parent->hitFlag = 1;
                child->hitFlag = 1;
                other->active = 2;
                parent->active = 2;
                child->active = 2;
                obj->active = 2;
                obj->state = 2;
                obj->substate = 1;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
#ifndef VERSION_JP
            }
#endif
        } else {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
            if (!obj->ceilingHitSide) {
                if (side >= 0) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 2;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
    }
}


/* Set the contact reaction according to the object mode and hit result. */
void x00_SetContactReactObjMode(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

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
            other->hitFlag = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->active & 2)) {
            other->hitFlag = 8;
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->active & 2)) {
#endif
                s32 x, otherX;

                obj->active = 2;
                otherX = other->xRef->h.i;
                x = obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = x < otherX;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3) {
            s32 x, otherX;

            x = obj->xRef->h.i;
            otherX = other->xRef->h.i;
            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
            other->limitY = otherX < x;
        }
        break;
    }
}

s32 Contact_TestBoxOverlapC(u8 *, u8 *);

/* Run the contact reaction and update facing for eligible object types. */
void x00_RunContactReactUpdateFacing(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        u8 type;

        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        type = obj->type;
        if (type == 10) {
            return;
        }
        if (type != 1) {
            u16 flags = obj->dirFlags;

            if (flags < 4) {
                facing = flags & 1;
            } else {
                facing = 3;
            }
        } else {
            facing = obj->dirFlags & 1;
        }
        other->dirFlags = facing;
        sp_ScanCount = 0;
    }
}

/* On a hit, copy facing and frame information to the affected object. */
void x00_OnHitCopyFacingFrame(Obj *obj, Obj *other) {
    if ((s16)Contact_ClassifyShallowXOrY((u8 *)obj, (u8 *)other) >= 0 &&
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other)) {
        Obj *target = other;
        u16 frame;

        if (target->animTimer != 0) {
            target = *(Obj **)((u8 *)target + 0x28);
        }
        target->dirFlags = obj->dirFlags & 1;
        frame = other->animTimer;
        target->onFlaggedCell = 1;
        target->brightness = frame;
    }
}

/* Apply type-specific contact changes and trigger the second object's reaction. */
void x00_ApplyTypeSpecificContactChanges(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        switch (obj->type) {
        case 0:
        case 9:
            *(s16 *)obj->padA8 -= 512;
            other->scriptControl = 1;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->actionFlag = 0;
                obj->active = 2;
                sp_ScanCount = 0;
            }
            break;
        case 1:
            obj->actionFlag = 0;
            obj->active = 2;
            other->scriptControl = 1;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        case 2:
        case 3:
        case 4:
        case 8:
            break;
        case 5:
        case 6:
        case 7:
            obj->scriptControl = 1;
            obj->active = 2;
            *(s16 *)obj->padA8 -= 512;
            other->scriptControl = 1;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->actionFlag = 0;
                obj->active = 2;
                sp_ScanCount = 0;
            }
            break;
        case 10:
            if (obj->subtype != 2) {
                obj->scriptControl = 1;
                obj->active = 2;
                sp_ScanCount = 0;
            }
            break;
        }
        if (obj->type != 8) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            Effect_Spawn(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Activate the second object on overlap unless the first has type 8. */
void x00_ActivateSecondObjOnOverlap(Obj *obj, Obj *other) {
    if (other->state == 0 && (s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) >= 0 &&
        obj->type != 8) {
        other->state = 1;
        other->substate = 0;
    }
}

/* Apply the contact response and turn the target away from the source. */
void x00_ApplyContactRespTurnTarget(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        if (other->scriptControl == 2) {
            g_Player.active = 1;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
        }
        other->scriptControl = 0;
        hit = Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
        if (hit) {
#ifdef VERSION_JP
            if (hit == 1) {
                u16 facing;

                other->active = 3;
                facing = obj->dirFlags;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                other->dirFlags = facing & 1;
            } else {
                u16 facing;

                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                facing = obj->dirFlags;
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
                other->dirFlags = 1 - (facing & 1);
            }
#else
            if (hit == 1) {
                other->active = 3;
                other->dirFlags = 1 - (obj->dirFlags & 1);
                if (other->state != 2) Effect_SpawnOverlaySpriteChild((u8 *)other);
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
            } else {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                other->dirFlags = 1 - (obj->dirFlags & 1);
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
            }
#endif
        }
        sp_ScanCount = 0;
    }
}

/* Emit a type-specific effect on contact when the second object lacks flag 2. */
void x00_EmitTypeSpecificEffectOn(Obj *obj, Obj *other) {
    if (!(other->active & 2) && (s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        switch (obj->type) {
        case 0:
        case 9:
            *(s16 *)obj->padA8 -= 512;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->actionFlag = 0;
                obj->active = 2;
                sp_ScanCount = 0;
            }
            break;
        case 1:
            obj->actionFlag = 0;
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        case 2:
        case 3:
        case 4:
            break;
        case 5:
        case 6:
        case 7:
            obj->scriptControl = 1;
            *(s16 *)obj->padA8 -= 512;
            obj->active = 2;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->actionFlag = 0;
                obj->active = 2;
                sp_ScanCount = 0;
            }
            break;
        case 8:
            obj->active = 2;
            obj->hitFlag = 0;
            obj->actionFlag = 0;
            *(s16 *)obj->padA8 = 1279;
            Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        if (obj->type != 8) {
            other->active = 3;
            other->onFlaggedCell = 1;
            Effect_Spawn(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* On contact, reduce the magnitude of values outside the signed 256-unit range. */
void x00_OnContactReduceMagnitudeValues(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
        other->hitFlag = 1;
        if (obj->groundState == 1 && *(u16 *)(g_PlayerWork + 0x20) == 1) {
            *(u16 *)(g_PlayerWork + 0x20) = 14;
            obj->velY2 = -1000;
        }
        if ((u16)(obj->moveSpeed + 256) > 512) {
            if (obj->moveSpeed < 0) {
                obj->moveSpeed += 48;
                if (obj->moveSpeed > -256) obj->moveSpeed = -256;
            } else {
                obj->moveSpeed -= 48;
                if (obj->moveSpeed < 256) obj->moveSpeed = 256;
            }
        }
    }
}

/* Link the target or start the contact reaction according to the hit result. */
void x00_LinkTargetStartContactReact(Obj *obj, Obj *other) {
    s32 hit = Coll_ClassifyBox(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    if ((s16)hit == 3 && obj->actionId == 1) {
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        other->hitFlag = 0;
        *(Obj **)OBJ_PAD_E4(obj) = other;
        obj->actionId = 2;
    } else if (!(other->active & 2) && !(obj->active & 2) && obj->groundState == 0 && (s16)hit < 2) {
        obj->active = 2;
        obj->state = 1;
        obj->dirFlags = hit;
        obj->substate = 0x35;
        obj->substate2 = 0;
    }
}


/* Link the affected object and advance both objects' reaction states. */
void x00_LinkAffectedObjAdvanceObjs(Obj *obj, Obj *other) {
    if (other->type != 0x12 || other->state != 0) {
        s16 hit = Coll_ClassifyBox(obj, other);

        if (hit != -1 && hit == 3 && obj->actionId == 1) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
        }
    }
}

/* Update the collision flags and start an effect on an eligible hit. */
void x00_UpdateCollFlagsStartEffect(Obj *obj, Obj *other) {
    s16 hit = Contact_SeparateMinAxis(obj, other);

    if (hit != 0) {
        u8 flags = obj->ceilingHitSide;

        if (flags & 2) {
            obj->ceilingHitSide = flags + 2;
        }
        if (hit == 1 && obj->actionId == hit) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Separate overlapping objects and flag a side hit or landing. */
void x00_OverlapObjsFlagSideHit(Obj *obj, Obj *other) {
    s16 dx, dy, x, y, width, height;

    if (obj->contactState == 5) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    x = other->boxHalfW + obj->boxHalfW;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + x) > other->boxW + obj->boxW) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    y = other->boxHalfH + obj->boxHalfH;
    if ((u16)(dy + y) > obj->boxH + other->boxH) {
        return;
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW);
        width = x;
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = (other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH);
        height = y;
    }
    if (width - dx < height - dy) {
        obj->xRef->h.i = other->xRef->h.i + x;
        if (x < 0) {
            obj->ceilingHitSide = 2;
        } else {
            obj->ceilingHitSide = 3;
        }
    } else if (y <= 0) {
        if (obj->groundState & 1) {
            obj->xRef->h.i = other->xRef->h.i + x;
            obj->ceilingHitSide = 2;
        } else {
            obj->y.h.i = other->y.h.i + y;
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
            obj->groundAttr = 9;
            obj->dirFlags = 1;
            obj->slopeAngle = -2;
            other->hitFlag = 1;
        }
    } else {
        obj->y.h.i = other->y.h.i + y;
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
    }
}

/* Link the target or update the player and object reactions on contact. */
void x00_LinkTargetUpdatePlayerObj(Obj *obj, Obj *other) {
    s32 hit = Contact_ClassifyWithMargin(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if ((s16)hit < 3) {
            other->hitFlag = 0;
            other->active = 2;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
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
        if (!sp_ContactBlocked && !(other->active & 2) && !(obj->active & 2)) {
#endif
            if (obj->actionId != 3 && (s16)hit == 3 && other->scriptControl == 1) {
                if (obj->actionId == 1) {
                    obj->actionId = 0;
                }
                other->active = 4;
                other->scriptControl = 2;
                obj->active = 2;
                g_PlayerState = 1;
                g_PlayerSubstate = 0x40;
                g_PlayerSubstate2 = 0;
                g_PlayerSubstate3 = 0;
            } else {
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
        if (other->active != 3) {
            other->active = 3;
            if (other->scriptControl == 2) {
                g_Player.active = 1;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
            }
            other->scriptControl = 0;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
        break;
    }
}

/* Record the side of contact when the two collision boxes overlap. */
void x00_RecordSideContactTwoColl(Obj *obj, Obj *other) {
    s32 x;

    other->hitFlag = 0;
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    x = (u16)obj->xRef->h.i - (u16)other->xRef->h.i;
    if ((u16)(x + (obj->boxHalfW + other->boxHalfW)) > obj->boxW + other->boxW) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->boxHalfH + other->boxHalfH)) > obj->boxH + other->boxH) {
        return;
    }
    other->hitFlag = (s16)x > 0 ? 3 : 2;
    obj->hitFlag = 2;
    sp_ScanCount = 0;
}


/* Resolve contact with the sloped floor or the lower wall. */
void x00_ResolveContactSlopeFloorLower(Obj *obj) {
    s16 z = obj->xRef2->h.i;

    if (z > 180) {
        return;
    }
    if (z == 180) {
        s16 y = obj->y.h.i;

        if (y >= -934) {
            s16 delta = obj->xRef->h.i - 3126;

            if (delta >= 0) {
                s32 slope = -132 * delta / 138;

                if ((s16)slope - 803 < y) {
                    u8 flags = obj->active;

                    obj->y.h.i = slope - 803;
                    obj->y.h.frac = 0;
                    obj->velY2 = 0;
                    if (flags & 2) {
                        obj->groundAttr = 9;
                        obj->slopeAngle = -2;
                        obj->hitFlag = 1;
                        return;
                    }
#ifndef VERSION_JP
                    if (sp_ContactBlocked) {
                        return;
                    }
#endif
                    obj->active = 2;
                    obj->dirFlags = 1;
                    obj->state = 2;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    Contact_DecTimer98((u8 *)obj, 1);
                }
            }
        }
    }
    if (obj->xRef2->h.i < 91) {
        Fix32 *x = obj->xRef;

        if (x->h.i >= 3125 && (u16)(-575 - obj->y.h.i) < 251) {
            x->h.i = 3125;
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (!(obj->active & 2) && !sp_ContactBlocked) {
#endif
                obj->active = 2;
                obj->dirFlags = 1;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
    }
}


/* Record a contact and set up the linked object’s facing and trigger. */
void x00_RecordContactSetUpLinked(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->contactState = 4;
        offset = sp_ContactOffset;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->workC = -3;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        obj->workB = offset;
        other->onFlaggedCell = 2;
        facing = obj->dirFlags;
        sp_ContactObj = other;
        other->dirFlags = facing & 1;
    }
}


/* Record contact and set the linked object's reaction and facing. */
void x00_RecordContactSetLinkedObjs(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestPointPushOutB((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        u16 offset;
        u16 facing;

        obj->contactState = 1;
        offset = sp_ContactOffset;
        obj->workC = 12;
        obj->velY2 = 0;
        obj->workB = offset;
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->hitFlag = 1;
        facing = obj->dirFlags;
        sp_ScanCount = 0;
        sp_ContactObj = other;
        linked->dirFlags = facing & 1;
    }
}

/* Record the contact when the target lies within the facing-side bounds. */
void x00_RecordContactTargetLiesFacing(Obj *obj, Obj *other) {
    if (other->variant == 0 && other->subtype != 2 &&
        (u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) < 91 &&
        (u16)(other->boxHalfW + (*(u16 *)(OBJ_PAD_E4(obj) + 4) - other->xRef->h.i)) < 19 &&
        (u16)(other->boxHalfH + (*(u16 *)(OBJ_PAD_E4(obj) + 6) - other->y.h.i + 2)) <= other->boxH &&
        !(obj->dirFlags & 1)) {
        u16 extent;

        obj->contactState = 2;
        extent = other->boxHalfW;
        obj->workC = 20;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        sp_ContactObj = other;
        obj->workB = -extent;
    }
}

/* Transfer facing and the pending hit to the linked target. */
void x00_TransferFacingPendingHitLinked(Obj *obj, Obj *other) {
    Obj *target;
    u16 facing;

    if (!other->child) {
        s16 hit = Contact_SeparateMinAxisStateful(obj, other);

        if (!hit) return;
        if (hit == 2) {
            if (!obj->onFlaggedCell) return;
            target = other->moveTable;
            facing = obj->dirFlags & 1;
        } else {
            if (hit == 1 && obj->active == 5) obj->hitFlag = 0;
            return;
        }
    } else {
        if ((s16)Contact_PushOutMirroredX((u8 *)obj, (u8 *)other) != 2 || !obj->onFlaggedCell) return;
        target = other;
        if (!target->animTimer) return;
        target = target->moveTable;
        facing = obj->dirFlags & 1;
    }
    target->dirFlags = facing;
    target->brightness = other->animTimer;
    target->onFlaggedCell = obj->onFlaggedCell;
    obj->onFlaggedCell = 0;
    sp_ScanCount = 0;
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void x00_ClearScratchCounterOnSuccessful(Obj *obj, Obj *other) {
    if (other->child == 0 && (s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

void Contact_ResolveDepthOverlap(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void x00_SelectObjPairHandlerType(Obj *obj, Obj *other) {
    if (other->child == 0) {
        u8 type = obj->dispatchList;
        if (type == 2 && obj->type == type) {
            Contact_ResolveDepthOverlap(obj, other);
        } else {
            Contact_SeparateMinAxisStateful(obj, other);
        }
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void x00_ClearScratchCounterOnSuccessful2(Obj *obj, Obj *other) {
    if (other->child == 0 && (s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void x00_ContactStatefulClearScratch(Obj *obj, Obj *other) {
    if ((s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

/* Resolve subtype-two collisions at the left edge, top and underside. */
void x00_ResolveSubtypeTwoCollLeft(Obj *obj, Obj *other) {
    s16 dx, dy, x, width;
    u16 test;
    s16 edge;

    if (other->subtype != 2) {
        Contact_ResolveDepthOverlap(obj, other);
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) return;
    if (obj->dirFlags & 1) edge = obj->boxHalfW;
    else edge = obj->boxW - obj->boxHalfW;
    dx = obj->xRef->h.i - other->xRef->h.i;
    x = other->boxHalfW + edge;
    if ((u16)dx > other->boxW + obj->boxW) return;
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->boxHalfH + (obj->boxH - obj->boxHalfH));
    if (test > obj->boxH + other->boxH) return;
    if (dx < 0) {
        width = x;
        dx = -dx;
        x = -x;
        if ((u16)(width - dx) < 4) {
            if (width != dx) {
                obj->xRef->h.i = other->xRef->h.i + x;
                obj->wallFlags = 2;
            }
            return;
        }
    }
    if (dy <= 0) {
        if (!(obj->groundState & 1)) {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + (obj->boxH - obj->boxHalfH));
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
        }
    } else if (obj->dispatchList != 2 || *(u16 *)&obj->state != 0x102) {
        obj->y.h.i = other->y.h.i + (obj->boxHalfH + (other->boxH - other->boxHalfH));
    }
}

s32 Contact_TestBoxOverlapE(u8 *, u8 *);

/* On overlap, update the linked objects and trigger the second object's state. */
void x00_OnOverlapUpdateLinkedObjs(void *a, void *b) {
    Obj *obj = a;
    Obj *other = b;

    if ((s16)Contact_TestBoxOverlapE(a, b)) {
        Obj *parent = obj->parent;
        Obj *child = obj->child;

        obj->scriptControl = 1;
        obj->hitFlag = 2;
        parent->hitFlag = 2;
        child->hitFlag = 2;
        obj->active = 2;
        parent->active = 2;
        child->active = 2;
        other->active = 4;
        other->state = 2;
        other->substate = 1;
        other->substate2 = 0;
        sp_ScanCount = 0;
    }
}

extern Frame8 *x00_propAnimE, *x00_propAnimI;
void x00_SpawnSixFallingSprites(Obj *parent, s16 x, s16 y, s16 z);

/* Toggle contact animations and sounds, then spawn six sprites on release. */
void x00_ToggleContactAnimsSoundsSpawn(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->substate = 0;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 12;
        obj->boxH = 28;
        obj->depth = g_Player.depth - 1;
        obj->timer = 0;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->renderFlags = 0;
        obj->tpage = 9;
        obj->anim = x00_propAnimE;
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag == 1) {
                    obj->substate = 1;
                    obj->hitFlag = 0;
                    obj->anim = x00_propAnimI;
                    Anim_ReloadCountdown(obj);
                }
                break;
            case 1:
                if (!obj->hitFlag) {
                    obj->substate = 0;
                    obj->timer = 0;
                    obj->anim = x00_propAnimE;
                    Anim_ReloadCountdown(obj);
                } else if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                    obj->timer++;
                    if (g_Player.moveSpeed) {
                        if (!((u16)obj->timer % 32)) Sound_PlayGetChannel(46);
                        else if (!((u16)obj->timer % 16)) Sound_PlayGetChannel(47);
                    }
                }
                break;
            }
            Anim_Tick(obj);
        }
        break;
    case 2:
        obj->state++;
        if (obj->scriptControl) Sound_PlayGetChannel(49);
        x00_SpawnSixFallingSprites(obj, obj->x.h.i + 8, obj->y.h.i - 6, obj->z.h.i);
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 x00_frameHitboxes[][4];

/* Advance the animation and apply the new frame's bounds and duration. */
s32 x00_AdvanceAnimApplyFramesBounds(Obj *obj) {
    /* Keep a separate bounds cursor per frame change to preserve register allocation. */
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        case 0xC000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Move by the frame offsets after advancing a nonterminal animation frame. */
s32 x00_MoveFrameOffsetsAdvanceNonterminal(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                /* Keep the signed delta in a1 so the low byte remains available to negate. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->offset;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->dirFlags & 1) dx = -amount;
                obj->xRef->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                /* Keep the signed delta in a1 so the low byte remains available to negate. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->offset;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->dirFlags & 1) dx = -amount;
                obj->xRef->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x8000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        case 0xC000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Check ground contact and update the tilt, or reset it on request. */
s32 x00_CheckGroundContactUpdateTilt(Obj *obj) {
    if (obj->hitFlag == 1) {
        obj->rot = 0;
        obj->moveSpeed = 0;
        obj->hitFlag = 0;
        *(s16 *)obj->padAE = -1;
        obj->groundState = 0;
        return 1;
    }
    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
        obj->hitFlag = 0;
        {
            typedef struct { u8 pad[0xAE]; u16 contact; } State;
            s16 angle;

            angle = sp_GroundSlope;
            if (angle < 0) angle = -angle;
            if (angle > 8) angle = 8;
            if (sp_GroundSlope < 0) angle = -angle;
            obj->rot = -angle & 255;
            obj->moveSpeed = angle;
            obj->workA = (u8)((u16)-angle << 2);
            ((State *)obj)->contact = sp_GroundSurface;
            obj->groundState = 0;
            if ((sp_GroundAttr >> 5) & 8) obj->health = 0;
        }
        return 1;
    }
    return 0;
}

/* Test the leading edge along the incline, with a separate limit for subtype nine. */
s32 x00_TestLeadingEdgeInclineLimit(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->animSelect;
    s16 dx, dy;

    if (obj->subtype == 9 && obj->dirFlags == 1 && obj->y.h.i < -100 &&
        obj->xRef->h.i < 1094) return 2;
    if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
        return 1;
    }
    if (obj->dirFlags) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * g_SinTable256[(u8)work->angle]) >> 12;
        dx = (work->offset * g_CosTable256[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + dx, obj->y.h.i + dy, (s16)obj->dirFlags) != 0;
}

extern u8 *x00_rowChoiceTables[];

/* Pick a random entry based on distance from the camera. */
s32 x00_RandomByCameraDist(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->xRef2->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->xRef->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = x00_rowChoiceTables[row];
    return choices[Rand() & 15];
}

typedef struct {
    u16 unk0, unk2;
    s16 dx;
    u8 pad6[4];
    u8 action, step;
    s16 rotation, unkE;
} X00Jump;

extern u8 g_MoveTableBounceA[];
extern Frame8 *x00_actorAnims[];

/* Rotate through a fall and two bounces, then resume the saved action. */
void x00_RotFallTwoBouncesResume(Obj *obj) {
    Obj *effect;
    X00Jump *saved = (X00Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->groundState = 2;
        saved->rotation = obj->rot;
        saved->unkE = 0;
        obj->hitFlag = 0;
        obj->velY = 0;
        obj->substate3++;
        if (!obj->moveTable) obj->moveTable = g_MoveTableBounceB;
        break;
    case 1:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 32;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        saved->rotation += 8;
        if (saved->rotation > 50) {
            obj->hitFlag = 0;
            obj->substate3++;
            saved->rotation = 192;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 32;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        saved->rotation += 5;
        if (saved->rotation > 255) saved->rotation = 256;
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!(obj->hitFlag & 8)) {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_STAGE_ANIM;
                    effect->subtype = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->hitFlag = 0;
            saved->rotation = 256;
            obj->moveTable = g_MoveTableBounceA;
            obj->timer = 2;
            obj->substate3++;
            *(u16 *)&obj->actionId = 29;
            obj->anim = x00_actorAnims[29];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 0;
            obj->hitFlag = 0;
            saved->rotation = 0;
            obj->velY = -768;
            obj->groundState = 1;
            obj->substate3++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 4:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!(obj->hitFlag & 8)) {
                    effect = Actor_AllocEffect();
                    if (effect) {
                        effect->active = 1;
                        effect->type = OBJ_EFFECT_STAGE_ANIM;
                        effect->subtype = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->timer = 2;
                obj->substate3++;
                *(u16 *)&obj->actionId = 29;
                obj->anim = x00_actorAnims[29];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->timer = 0;
            saved->rotation = 0;
            obj->groundState = 1;
            obj->velY = -512;
            obj->hitFlag = 0;
            obj->substate3++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 6:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (!obj->timer) {
            saved->rotation += 2;
            if (saved->rotation > 21) {
                saved->rotation = 224;
                obj->timer = 1;
                *(u16 *)&obj->actionId = 31;
                obj->anim = x00_actorAnims[31];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else {
            saved->rotation += 4;
            if (saved->rotation > 255) saved->rotation = 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!(obj->hitFlag & 8)) {
                    effect = Actor_AllocEffect();
                    if (effect) {
                        effect->active = 1;
                        effect->type = OBJ_EFFECT_STAGE_ANIM;
                        effect->subtype = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->hitFlag = 0;
                saved->rotation = 0;
                obj->timer = 20;
                obj->substate3++;
                *(u16 *)&obj->actionId = 23;
                obj->anim = x00_actorAnims[23];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = saved->action;
            obj->substate3 = saved->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
    if (obj->dirFlags) obj->rot = saved->rotation & 255;
    else obj->rot = -saved->rotation & 255;
}

/* Jump, spawn a landing effect and restore the saved state after a delay. */
void x00_JumpSpawnLandingEffectRestore(Obj *obj) {
    Obj *effect;
    X00Jump *saved = (X00Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        saved->rotation = obj->rot;
        saved->unkE = 0;
        obj->moveTable = g_MoveTableBounceA;
        obj->velY = -640;
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 22;
        obj->anim = x00_actorAnims[22];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->velY += 32;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
        }
        obj->hitFlag = 0;
        obj->timer = 0;
        obj->substate3++;
        break;
    case 3:
        if (obj->velY < 1024) {
            Obj_MoveXByFacingTable(obj);
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!(obj->hitFlag & 8)) {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_STAGE_ANIM;
                    effect->subtype = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->substate3++;
        } else if (obj->timer++ > 52) {
            obj->substate2 = 7;
            obj->substate3 = 1;
        }
        break;
    case 4:
        obj->timer = 30;
        obj->substate3++;
        *(u16 *)&obj->actionId = 23;
        obj->anim = x00_actorAnims[23];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = saved->action;
            obj->substate3 = saved->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Run into a jump, slide to a stop and choose a new action after a rest. */
void x00_RunJumpSlideStopChoose(Obj *obj) {
    X00Jump *saved = (X00Jump *)&obj->animSelect;
    s16 slope;
    /* Both slope checks need the sign in v0 and the facing in v1 for the XOR. */
    register u16 uphill asm("v0");
    register u16 facing asm("v1");
    s16 magnitude;
    u8 action;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        obj->moveTable = g_MoveTableBounceA;
        *(u16 *)&obj->actionId = 9;
        obj->anim = x00_actorAnims[9];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 12;
            obj->onFlaggedCell = 1;
            obj->velX = 512;
            obj->hitFlag = 0;
            obj->substate3++;
            *(u16 *)&obj->actionId = 17;
            obj->anim = x00_actorAnims[17];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 2:
        if (--obj->timer == -1) obj->substate3++;
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (!x00_CheckGroundContactUpdateTilt(obj)) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
        }
        obj->velX += 8;
        if (obj->velX > 592) obj->velX = 592;
        break;
    case 3:
        obj->groundState = 1;
        obj->moveTable = g_MoveTableBounceH;
        obj->velY = -768;
        obj->hitFlag = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 13;
        obj->anim = x00_actorAnims[13];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate3++;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            obj->rot = saved->unk2;
            if (obj->inView) {
                if (obj->dirFlags) saved->dx = -16;
                else saved->dx = 16;
                common_SpawnShortAreaEffect((s16)(obj->x.h.i + saved->dx), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->timer = 15;
            obj->substate3++;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
        }
        break;
    case 6:
        if (--obj->timer == -1) obj->substate3++;
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj)) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (obj->moveSpeed) {
            uphill = obj->moveSpeed > 0;
            facing = obj->dirFlags;
            uphill ^= facing;
            if (uphill) obj->timer = 15;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
        }
        break;
    case 7:
        obj->onFlaggedCell = 0;
        obj->velX = 592;
        obj->substate3++;
        /* fall through */
    case 8:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        x00_TestLeadingEdgeInclineLimit(obj);
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            slope = obj->moveSpeed;
            if (slope) {
                uphill = slope > 0;
                facing = obj->dirFlags;
                uphill ^= facing;
                if (!uphill) {
                    magnitude = slope;
                    if (magnitude < 0) magnitude = -magnitude;
                    obj->velX -= magnitude;
                }
            }
        } else {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        obj->velX -= 16;
        if (obj->velX < 0) obj->substate3++;
        break;
    case 9:
        obj->timer = 120;
        obj->substate3++;
        *(u16 *)&obj->actionId = 14;
        obj->anim = x00_actorAnims[14];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 10:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 11;
            obj->anim = x00_actorAnims[11];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 11:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 0;
            obj->substate3 = 0;
            action = x00_RandomByCameraDist(obj);
            if (action == 255) break;
            obj->substate2 = action;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

typedef struct {
    u8 unk0, bounces;
    u16 rotation;
    s16 dx;
} X00Spin;

/* Jump backward, spin on the rebound and recover through three poses. */
void x00_JumpBackwardSpinOnRebound(Obj *obj) {
    /* Each motion step uses its own local so GCC reloads the probe offset. */
    X00Spin *spin = (X00Spin *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        Sound_PlayGetChannel(7);
        obj->timer = 4;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate3++;
        *(u16 *)&obj->actionId = 32;
        obj->anim = x00_actorAnims[32];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->groundState = 1;
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->substate3++;
        }
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!obj->moveTable) {
                obj->rot = spin->rotation;
                obj->substate3 = 4;
#ifdef VERSION_JP
                obj->timer = 60;
#else
                obj->timer = 30;
#endif
                *(u16 *)&obj->actionId = 34;
                obj->anim = x00_actorAnims[34];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
                break;
            }
            obj->groundState = 1;
            obj->velY = -640;
            obj->rot = 0;
            obj->moveTable = g_MoveTableBounceB;
            obj->substate3++;
            spin->bounces = 1;
            *(u16 *)&obj->actionId = 33;
            obj->anim = x00_actorAnims[33];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->dirFlags) obj->rot = (obj->rot - 20) & 255;
        else obj->rot = (obj->rot + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 48;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!obj->moveTable) {
                    obj->rot = spin->rotation;
                    obj->substate3 = 4;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x00_actorAnims[34];
                    {
                        u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) obj->groundState = 1;
                    obj->moveTable = g_MoveTableBounceA;
                } else {
                    obj->rot = spin->rotation;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    obj->substate3++;
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x00_actorAnims[34];
                    {
                        u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->substate3++;
            *(u16 *)&obj->actionId = 42;
            obj->anim = x00_actorAnims[42];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 5:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 43;
            obj->anim = x00_actorAnims[43];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 44;
            obj->anim = x00_actorAnims[44];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->hitFlag = 0;
            obj->substate3 = 2;
            obj->onFlaggedCell = 0;
            obj->groundState = 0;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

/* Accelerate, brake past the camera margin and turn around after a delay. */
void x00_AccelBrakePastCamMargin(Obj *obj) {
    /* A shared test keeps both directional comparisons as branches. */
    s32 atMargin;
    X00Jump *saved = (X00Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        saved->unkE = 0;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        *(u16 *)&obj->actionId = 9;
        obj->anim = x00_actorAnims[9];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->onFlaggedCell = 1;
            obj->velX = 640;
            obj->moveTable = g_MoveTableBounceE;
            obj->hitFlag = 0;
            obj->substate3++;
            *(u16 *)&obj->actionId = 17;
            obj->anim = x00_actorAnims[17];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
            break;
        }
        if (obj->dirFlags) {
            if (obj->xRef->h.i < sp_CameraX - 48) {
                atMargin = 1;
                goto checkMargin;
            }
        } else {
            if (obj->xRef->h.i > sp_CameraX + 48) {
                atMargin = 1;
                goto checkMargin;
            }
        }
        atMargin = 0;
checkMargin:
        if (atMargin) {
            obj->substate3 = 3;
            saved->unkE = 0;
        }
        obj->velX += 16;
        if (obj->velX > 768) obj->velX = 768;
        break;
    case 3:
        obj->velX = 512;
        obj->onFlaggedCell = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 18;
        obj->anim = x00_actorAnims[18];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        x00_TestLeadingEdgeInclineLimit(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        obj->velX -= 16;
        if (obj->velX < 0) {
            obj->timer = 40;
            obj->substate3++;
            *(u16 *)&obj->actionId = 19;
            obj->anim = x00_actorAnims[19];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 90;
            obj->substate3++;
            *(u16 *)&obj->actionId = 39;
            obj->anim = x00_actorAnims[39];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->substate3 = 2;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern u8 x00_randChoicesA[], x00_repeatChoiceTable[];

/* Alternate short runs in opposite directions while in range, then choose a repeat. */
void x00_AltShortRunsInOpp(Obj *obj) {
    s32 inRange;
    typedef struct {
        u8 unk0, repeats;
        s16 unk2, dx;
        u8 pad6[4];
        u8 action, step;
        s16 rotation, unkE;
    } Run;
    Run *saved = (Run *)&obj->animSelect;
    u8 *choices;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        saved->unkE = 0;
        saved->repeats = 0;
        obj->timer = 60;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->moveTable = g_MoveTableBounceB;
        *(u16 *)&obj->actionId = 15;
        obj->anim = x00_actorAnims[15];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->timer = 8;
                obj->substate3++;
                *(u16 *)&obj->actionId = 16;
                obj->anim = x00_actorAnims[16];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (--obj->timer == -1 || x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x00_actorAnims[15];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->substate3++;
                saved->unkE = 0;
                obj->timer = 8;
                *(u16 *)&obj->actionId = 16;
                obj->anim = x00_actorAnims[16];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByTable(obj, 1 - obj->dirFlags);
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (obj->wallFlags) {
            if (obj->dirFlags != (obj->wallFlags & 1)) obj->timer = 0;
            obj->wallFlags = 0;
        }
        if (obj->dirFlags == 1) {
            saved->dx = 16;
        } else {
            saved->dx = -16;
        }
        if (Coll_ClassifySideContact(obj, obj->xRef->h.i + saved->dx, obj->y.h.i)) {
            obj->timer = 0;
        }
        if (--obj->timer == -1) {
            obj->substate3++;
            Obj_SetFacingByX(obj);
            obj->timer = 60;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x00_actorAnims[15];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) inRange = 0;
        else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) inRange = 0;
        else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
        if (inRange) {
            if (--obj->timer == -1) obj->substate3++;
        } else {
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        if (saved->repeats == 2) {
            obj->substate2 = 3;
            obj->substate3 = 0;
            break;
        }
        choices = x00_randChoicesA;
        if (saved->repeats) choices = x00_repeatChoiceTable;
        if (choices[Rand() & 15]) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        } else {
            obj->substate3 = 2;
            saved->repeats++;
            obj->timer = 8;
            *(u16 *)&obj->actionId = 16;
            obj->anim = x00_actorAnims[16];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    }
}

/* Move along the ground and choose a jump, pause or animation at the movement limits. */
void x00_MoveGroundChooseJumpPause(Obj *obj) {
    s16 sound;
    /* A shared test keeps both directional comparisons as branches. */
    s32 atMargin;
    X00Jump *saved = (X00Jump *)&obj->animSelect;
    s32 done;
    u8 action;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        saved->unkE = 0;
        obj->hitFlag = 0;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->moveTable = g_MoveTableBounceC;
        *(u16 *)&obj->actionId = 8;
        obj->anim = x00_actorAnims[8];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate3 = 5;
            break;
        }
        if (obj->dirFlags) {
            if (obj->xRef->h.i < sp_CameraX - 32) {
                atMargin = 1;
                goto checkMargin;
            }
        } else {
            if (obj->xRef->h.i > sp_CameraX + 32) {
                atMargin = 1;
                goto checkMargin;
            }
        }
        atMargin = 0;
checkMargin:
        if (atMargin) obj->substate3 = 2;
        break;
    case 2:
        obj->timer = 90;
        obj->wallFlags = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 11;
        obj->anim = x00_actorAnims[11];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->substate3++;
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 4:
        obj->substate2 = 0;
        obj->substate3 = 0;
        action = x00_RandomByCameraDist(obj);
        if (action != 255) {
            obj->substate2 = action;
        }
        break;
    case 5:
        obj->substate3++;
        *(u16 *)&obj->actionId = 6;
        obj->anim = x00_actorAnims[6];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 6:
        if (obj->animTimer == 1) {
            done = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->offset;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            done = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (done) {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->substate3 = 0;
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
                obj->dirFlags = 1 - obj->dirFlags;
            }
        }
        break;
    }
}

extern u8 x00_randIndexTable[];

/* Walk, pause for random animations and choose a new action or jump in range. */
void x00_WalkPauseRandAnimsChoose(Obj *obj) {
    u16 index;
    s16 sound;
    typedef struct {
        u8 variant, count;
        u8 pad2[8];
        u8 action, step;
        s16 rotation, unkE;
    } Walk;
    /* Keep the result in s1 across sound calls and the state pointer in s2. */
    register Walk *saved asm("s2") = (Walk *)&obj->animSelect;
    register s32 hit asm("s1");
    u8 action;

    switch (obj->substate3) {
    case 12:
        obj->substate3 = 0;
        obj->dirFlags = 1 - obj->dirFlags;
        /* fall through */
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        saved->count = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        saved->unkE = 0;
        obj->hitFlag = 0;
        obj->wallFlags = 0;
        obj->timer = 56;
        obj->substate3++;
        if (x00_repeatChoiceTable[Rand() & 15]) obj->timer = 96;
        *(u16 *)&obj->actionId = 7;
        obj->anim = x00_actorAnims[7];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->timer == -1) obj->substate3++;
        x00_MoveFrameOffsetsAdvanceNonterminal(obj);
        obj->y.h.i += 4;
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        hit = x00_TestLeadingEdgeInclineLimit(obj);
        if (hit) {
            if (hit == 1) {
                obj->substate3 = 8;
                break;
            }
            obj->substate3 = 8;
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) <= 90 &&
                (u16)(obj->xRef->h.i - sp_CameraX + 96) <= 192 &&
                obj->y.h.i + 16 <= sp_CameraY) {
                obj->substate3 = 13;
                obj->timer = 80;
                *(u16 *)&obj->actionId = 40;
                obj->anim = x00_actorAnims[40];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->substate3 = 0;
            }
        }
        break;
    case 3:
        if (saved->count == 3) {
            obj->substate3 = 6;
            break;
        }
        saved->count++;
        obj->substate3++;
        saved->variant = 0;
        index = x00_randIndexTable[Rand() & 15];
        *(u16 *)&obj->actionId = index;
        obj->anim = x00_actorAnims[index];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        if (obj->animTimer == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->offset;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) {
            if (!saved->variant) {
                action = x00_RandomByCameraDist(obj);
                if (action != 255) {
                    obj->substate2 = action;
                    obj->substate3 = 0;
                } else {
                    obj->substate3 = 1;
                }
            } else {
                obj->substate3++;
                *(s16 *)&obj->actionId = 3;
                if (saved->variant == 1) *(s16 *)&obj->actionId = 5;
                obj->anim = x00_actorAnims[*(s16 *)&obj->actionId];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        if (obj->animTimer == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->offset;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->substate3 = 0;
            } else {
                obj->substate3 = 1;
            }
        }
        break;
    case 6:
        obj->timer = 90;
        obj->wallFlags = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 10;
        obj->anim = x00_actorAnims[10];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            obj->substate3 = 0;
            action = x00_RandomByCameraDist(obj);
            if (action == 255) break;
            obj->substate2 = action;
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 8:
        obj->substate3++;
        *(u16 *)&obj->actionId = 6;
        obj->anim = x00_actorAnims[6];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 9:
        if (obj->animTimer == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->offset;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) obj->substate3++;
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 10:
        obj->timer = 60;
        obj->wallFlags = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 10;
        obj->anim = x00_actorAnims[10];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->timer == -1) {
            obj->substate3 = 12;
            action = x00_RandomByCameraDist(obj);
            if (action == 255) break;
            obj->substate2 = action;
            obj->substate3 = 0;
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 13:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            /* Scalar store keeps the facing reset before the scratchpad read. */
            *(u16 *)((u8 *)obj + 0x2E) = 0;
            obj->substate3 = 0;
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) <= 90 &&
                (u16)(obj->xRef->h.i - sp_CameraX + 64) <= 128 &&
                obj->y.h.i + 16 <= sp_CameraY) {
                obj->dirFlags = 1;
                saved->action = 1;
                saved->step = 2;
                obj->substate2 = 6;
                obj->substate3 = 0;
            }
        }
        break;
    }
}

extern Frame8 *x00_propAnimsA[];

/* Launch, accelerate downward and rotate according to facing. */
void x00_LaunchAccelDownwardRotFacing(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->active = 2;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        *(u16 *)&obj->actionId = 38;
        obj->dispatchList |= 0x80;
        obj->substate2++;
        obj->anim = x00_propAnimsA[0];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) obj->velY = 1024;
        obj->y.w += obj->velY * 256;
        break;
    }
    if (obj->dirFlags & 1) obj->rot = (obj->rot + 20) & 255;
    else obj->rot = (obj->rot - 20) & 255;
}

/* Fall, spawn an effect and follow the ground through a sequence of poses. */
void x00_FallSpawnEffectFollowGround(Obj *obj) {
    Obj *effect;
    s32 dx;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->dispatchList |= 0x80;
        if ((u32)(obj->subtype - 9) < 2) {
            StageFlags_Set(obj->brightness);
        }
        Event_SetFlagAndSpawnMarker(0, 6);
        obj->moveTable = g_MoveTableBounceB;
        obj->depth = -7;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        obj->velY = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        obj->y.w += obj->velY * 256;
        if (x00_CheckGroundContactUpdateTilt(obj)) obj->velY = 0;
        break;
    case 2:
        g_PlayerSubstate2 = 2;
        obj->timer = 4;
        obj->substate2++;
        *(u16 *)&obj->actionId = 35;
        obj->anim = x00_actorAnims[35];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 8;
            obj->substate2++;
            *(u16 *)&obj->actionId = 36;
            obj->anim = x00_actorAnims[36];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            effect = Actor_AllocEffect();
            if (effect) {
                effect->active = 1;
                effect->type = OBJ_EFFECT_STAGE_ANIM;
                effect->subtype = 0;
                dx = (obj->dirFlags & 1) ? 16 : -16;
                effect->x.h.i = obj->x.h.i + dx;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->dirFlags = obj->dirFlags & 1;
            }
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 4:
        if (--obj->timer == -1) {
            *(u16 *)&obj->actionId = 37;
            obj->anim = x00_actorAnims[37];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            obj->substate2++;
            obj->timer = 14;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 5:
        Obj_MoveXByFacingTable(obj);
        obj->y.h.i += 3;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            {
                typedef struct { u8 pad[0xAE]; u16 contact; } State;
                s16 angle;

                angle = sp_GroundSlope;
                if (angle < 0) angle = -angle;
                if (angle > 8) angle = 8;
                if (sp_GroundSlope < 0) angle = -angle;
                obj->rot = -angle & 255;
                obj->moveSpeed = angle;
                obj->workA = (u8)((u16)-angle << 2);
                ((State *)obj)->contact = sp_GroundSurface;
                obj->groundState = 0;
                if ((sp_GroundAttr >> 5) & 8) obj->health = 0;
            }
        }
        if (--obj->timer == -1) {
            g_PlayerActionId = 3;
            *(u16 *)&obj->actionId = 35;
            obj->anim = x00_actorAnims[35];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            obj->substate2++;
        }
        break;
    case 6:
        *(u16 *)&obj->actionId = 35;
        obj->anim = x00_actorAnims[35];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 7:
        *(u16 *)&obj->actionId = 38;
        obj->anim = x00_actorAnims[38];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->substate2++;
        break;
    case 8:
        break;
    }
}

/* Rebound from a hit, wait on the ground and return to the active state. */
void x00_ReboundHitWaitOnGround(Obj *obj) {
    /* Each motion step uses its own local so GCC reloads the probe offset. */
    X00Spin *spin = (X00Spin *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->dispatchList |= 0x80;
        Sound_PlayGetChannel(15);
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->rot = 0;
        obj->dirFlags = (1 - obj->limitY) & 1;
        obj->substate2++;
        *(u16 *)&obj->actionId = 41;
        obj->anim = x00_actorAnims[41];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!obj->moveTable) {
                obj->rot = spin->rotation;
                obj->substate2 = 4;
                obj->timer = 360;
                *(u16 *)&obj->actionId = 34;
                obj->anim = x00_actorAnims[34];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                break;
            }
            obj->groundState = 1;
            obj->active = 3;
            obj->velY = -640;
            obj->rot = 0;
            obj->moveTable = g_MoveTableBounceB;
            obj->substate2++;
            spin->bounces = 1;
            obj->hitFlag = 0;
            *(u16 *)&obj->actionId = 33;
            obj->anim = x00_actorAnims[33];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->dirFlags) obj->rot = (obj->rot - 20) & 255;
        else obj->rot = (obj->rot + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->moveTable) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->wallFlags) {
                if (obj->dirFlags != (obj->wallFlags & 1)) obj->moveTable = NULL;
                obj->wallFlags = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = NULL;
            }
            obj->velY += 48;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!obj->moveTable) {
                    obj->rot = spin->rotation;
                    obj->substate2 = 4;
                    obj->timer = 360;
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x00_actorAnims[34];
                    {
                        u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
#ifndef VERSION_JP
                    Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) obj->groundState = 1;
                    obj->moveTable = g_MoveTableBounceA;
                } else {
                    obj->rot = spin->rotation;
                    obj->timer = 360;
                    obj->substate2++;
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x00_actorAnims[34];
                    {
                        u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
#ifndef VERSION_JP
                    Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                }
            }
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->substate2++;
            *(u16 *)&obj->actionId = 42;
            obj->anim = x00_actorAnims[42];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 5:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 120;
            obj->substate2++;
            *(u16 *)&obj->actionId = 43;
            obj->anim = x00_actorAnims[43];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate2++;
            *(u16 *)&obj->actionId = 44;
            obj->anim = x00_actorAnims[44];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->depth = -9;
            obj->dispatchList &= 0x7F;
            obj->active = 1;
            obj->state = 1;
            if (obj->subtype == 8) obj->substate = 3;
            else obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 2;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->groundState = 0;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern u8 x00_subtypeIndexTable[], x00_subtypeIndexTableB[];

/* Land and wait near the camera, then walk or choose an action by subtype. */
void x00_LandWaitNearCamWalk(Obj *obj) {
    u16 index;
    s32 inRange;
    X00Jump *saved = (X00Jump *)&obj->animSelect;
    u16 x, z;
    u8 action;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        index = x00_subtypeIndexTable[obj->subtype];
        *(u16 *)&obj->actionId = index;
        obj->anim = x00_actorAnims[index];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            obj->rot = saved->unk2;
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (obj->variant == 1) break;
        x = obj->xRef->h.i - sp_CameraX + 160;
        z = obj->xRef2->h.i - sp_CameraZ + 45;
        if (z > 90 || x > 320) {
            obj->timer = 0;
        } else if (obj->timer++ > 60) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->timer = 120;
        obj->substate2++;
        index = x00_subtypeIndexTableB[obj->subtype];
        *(u16 *)&obj->actionId = index;
        obj->anim = x00_actorAnims[index];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if (obj->subtype) {
                action = x00_RandomByCameraDist(obj);
                if (action == 255) {
                    obj->substate2 = 2;
                    index = x00_subtypeIndexTable[obj->subtype];
                    *(u16 *)&obj->actionId = index;
                    obj->anim = x00_actorAnims[index];
                    {
                        u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                } else {
                    obj->substate2 = action;
                    obj->substate3 = 0;
                    obj->substate++;
                }
            } else {
                obj->timer = 120;
                obj->substate2++;
                Obj_SetFacingByX(obj);
                obj->moveTable = g_MoveTableBounceA;
                *(u16 *)&obj->actionId = 47;
                obj->anim = x00_actorAnims[47];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (x00_TestLeadingEdgeInclineLimit(obj)) obj->timer = 0;
        x00_CheckGroundContactUpdateTilt(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate2++;
            *(u16 *)&obj->actionId = 48;
            obj->anim = x00_actorAnims[48];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->substate2 = 2;
                index = x00_subtypeIndexTable[obj->subtype];
                *(u16 *)&obj->actionId = index;
                obj->anim = x00_actorAnims[index];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->substate2++;
                *(u16 *)&obj->actionId = 66;
                obj->anim = x00_actorAnims[66];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->substate++;
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            obj->substate3 = 0;
            action = x00_RandomByCameraDist(obj);
            if (action != 255) obj->substate2 = action;
        }
        break;
    }
}

/* Detach after three tilt cycles and bounce twice before returning to movement. */
void x00_DetachThreeTiltCyclesBounce(Obj *obj) {
    u16 index;
    Obj *effect;
    Obj *link;
    switch (obj->substate2) {
    case 0:
        obj->active = 5;
        obj->moveTable = g_MoveTableBounceA;
        obj->timer = 0;
        obj->timer2 = 0;
        obj->hitFlag = 0;
        obj->substate2++;
        index = x00_subtypeIndexTable[obj->subtype];
        *(u16 *)&obj->actionId = index;
        obj->anim = x00_actorAnims[index];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        link = obj->child;

        obj->xRef->h.i = (s16)(link->xRef->h.i - 14) - (u16)obj->timer2 * 2;
        obj->y.h.i = link->y.h.i - 23;
        obj->rot = -(link->rot >> 4) & 255;
        if (!obj->timer) {
            if (obj->rot) obj->timer = 1;
        } else if (!obj->rot) {
            obj->timer = 0;
            if (++obj->timer2 == 3) obj->substate2++;
        }
        break;
    case 2:
        link = obj->child;

        obj->xRef->h.i = (s16)(link->xRef->h.i - 14) - (u16)obj->timer2 * 2;
        obj->y.h.i = link->y.h.i - 23;
        obj->rot = -(link->rot >> 4) & 255;
        if (obj->rot >= 4) {
            obj->velY = 0;
            obj->substate2++;
        }
        break;
    case 3:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        obj->rot += 5;
        if (obj->rot > 50) {
            obj->groundState = 2;
            obj->rot = 192;
            obj->hitFlag = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 4:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        obj->rot += 5;
        if (obj->rot > 255) obj->rot = 256;
        if (obj->hitFlag == 1 || (obj->hitFlag & 8) ||
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            if (((sp_GroundAttr >> 5) & 15) == 15) obj->health = 0;
            if (!(obj->hitFlag & 8)) {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_STAGE_ANIM;
                    effect->subtype = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->active = 1;
            obj->timer = 2;
            obj->hitFlag = 0;
            obj->groundState = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 29;
            obj->anim = x00_actorAnims[29];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->groundState = 1;
            obj->velY = -768;
            obj->timer = 0;
            obj->hitFlag = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 6:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) obj->groundState = 2;
        if (obj->hitFlag == 1 || (obj->hitFlag & 8) ||
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            if (((sp_GroundAttr >> 5) & 15) == 15) obj->health = 0;
            if (!(obj->hitFlag & 8)) {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_STAGE_ANIM;
                    effect->subtype = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->timer = 2;
            obj->hitFlag = 0;
            obj->groundState = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 29;
            obj->anim = x00_actorAnims[29];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            obj->groundState = 1;
            obj->velY = -512;
            obj->timer = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x00_actorAnims[30];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 8:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) obj->groundState = 2;
        if (!obj->timer) {
            obj->rot += 2;
            if (obj->rot > 21) {
                obj->rot = 224;
                obj->timer = 1;
                *(u16 *)&obj->actionId = 31;
                obj->anim = x00_actorAnims[31];
                {
                    u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else {
            obj->rot += 4;
            if (obj->rot > 255) obj->rot = 256;
        }
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            if (((sp_GroundAttr >> 5) & 15) == 15) obj->health = 0;
            effect = Actor_AllocEffect();
            if (effect) {
                effect->active = 1;
                effect->type = OBJ_EFFECT_STAGE_ANIM;
                effect->subtype = 1;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i + 16;
                effect->z.h.i = obj->z.h.i;
            }
            obj->timer = 20;
            obj->hitFlag = 0;
            obj->groundState = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->actionId = 23;
            obj->anim = x00_actorAnims[23];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 9:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 2;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Wait in camera range after landing, then select a timed animation sequence by depth. */
void x00_WaitInCamRangeLanding(Obj *obj) {
    X00Jump *saved = (X00Jump *)&obj->animSelect;
    u16 x, z;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = 45;
        obj->anim = x00_actorAnims[45];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            obj->rot = saved->unk2;
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        x = obj->xRef->h.i - sp_CameraX + 160;
        z = obj->xRef2->h.i - sp_CameraZ + 45;
        if (x > 320) {
            obj->timer = 0;
        } else if (obj->timer++ >= 60) {
            if (z < 90) {
                obj->substate2 = 3;
            } else {
                obj->substate2 = 5;
            }
        }
        break;
    case 3:
        obj->timer = 180;
        obj->substate2++;
        *(u16 *)&obj->actionId = 48;
        obj->anim = x00_actorAnims[48];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 8;
            *(u16 *)&obj->actionId = 66;
            obj->anim = x00_actorAnims[66];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        obj->substate2++;
        *(u16 *)&obj->actionId = 61;
        obj->anim = x00_actorAnims[61];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 6:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->timer = 180;
            obj->substate2++;
            *(u16 *)&obj->actionId = 11;
            obj->anim = x00_actorAnims[11];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    case 8:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
}


/* Wait near the camera while following the link, then play the two animations. */
void x00_WaitNearCamLinkPlay(Obj *obj) {
    Obj *link;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceA;
        obj->timer = 0;
        obj->timer2 = 0;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = x00_subtypeIndexTable[obj->subtype];
        obj->anim = x00_actorAnims[*(u16 *)&obj->actionId];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        link = obj->child;
        obj->xRef->h.i = link->xRef->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->rot = -(link->rot >> 4) & 255;
        if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90 ||
            (u16)(obj->xRef->h.i - sp_CameraX + 64) > 128 ||
            (u16)(obj->y.h.i - sp_CameraY + 32) > 64) {
            obj->timer = 0;
        } else if (obj->timer++ > 120) {
            obj->substate2++;
        }
        break;
    case 2:
        link = obj->child;
        obj->xRef->h.i = link->xRef->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->rot = -(link->rot >> 4) & 255;
        obj->substate2++;
        obj->timer = 180;
        *(u16 *)&obj->actionId = 49;
        obj->anim = x00_actorAnims[49];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 3:
        link = obj->child;
        obj->xRef->h.i = link->xRef->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->rot = -(link->rot >> 4) & 255;
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
            *(u16 *)&obj->actionId = 66;
            obj->anim = x00_actorAnims[66];
            {
                u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 4:
        link = obj->child;
        obj->xRef->h.i = link->xRef->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->rot = -(link->rot >> 4) & 255;
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
}

extern Frame8 *x00_propAnimG, *x00_propAnimH;

/* Launch the sprite, detect landing, then wait before returning to the active state. */
void x00_LaunchSpriteDetectLandingWait(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        /* Scalar stores keep the speed and timer writes before the frame lookup. */
        *(u32 *)((u8 *)obj + 0x28) = (u32)g_MoveTableBounceB;
        *(s16 *)((u8 *)obj + 0x82) = -512;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = 24;
        obj->anim = x00_propAnimG;
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->velY += 48;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) obj->substate2++;
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->velY += 48;
        if (obj->velY > 2048) obj->velY = 2048;
        obj->y.w += obj->velY << 8;
        if (x00_CheckGroundContactUpdateTilt(obj)) obj->substate2++;
        break;
    case 3:
        obj->active = 1;
        *(s16 *)((u8 *)obj + 0x20) = 60;
        obj->substate2++;
        *(u16 *)&obj->actionId = 25;
        obj->anim = x00_propAnimH;
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 2;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Land and wait within the camera limits before resuming the movement sequence. */
void x00_LandWaitCamLimitsResuming(Obj *obj) {
    u16 index;
    /* Keep the horizontal offset in v1 through the depth calculation. */
    register u16 x asm("v1");
    u16 z, check;
    Fix32 *depth;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        index = x00_subtypeIndexTable[obj->subtype];
        *(u16 *)&obj->actionId = index;
        obj->anim = x00_actorAnims[index];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        /* Group the reads to preserve coordinate load order. */
        do {
            x = obj->xRef->h.i;
        } while (0);
        do {
            x = x - sp_CameraX;
            depth = obj->xRef2;
        } while (0);
        z = depth->h.i - sp_CameraZ + 45;
        check = x + 96;
        if (z > 90 || check > 192) {
            obj->timer = 0;
        } else if (obj->timer++ >= 70) {
            obj->timer = 10;
            obj->substate2++;
        }
        break;
    case 3:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 2;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

extern void (*x00_subtypeHandlersA[])(Obj *);

/* Dispatch subtype and movement handlers, shake on request and spawn the next object. */
void x00_DispatchSubtypeMoveHandlersShake(Obj *obj) {
    u8 *saved = (u8 *)&obj->animSelect;
    Obj *next;
    s32 jitter;
    s16 base;
    s32 x;
    s32 px, py, pz;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 16;
            obj->boxH = 32;
            obj->dirFlags &= 1;
            if (obj->dirFlags) obj->workB = -16;
            else obj->workB = 16;
            obj->model = sp_CommonSpriteModel;
            obj->tpage = 1;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = -9;
            saved[1] = 0;
            obj->rot = 0;
            obj->health = 3;
            obj->anim = NULL;
            obj->substate++;
            break;
        case 1:
            if (Obj_IsVisible(obj)) {
                obj->substate = 0;
                obj->state++;
            }
            break;
        }
        break;
    case 1:
        if (obj->substate == 1 && g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                if (obj->substate2 && g_EventLocked) {
                    Obj_DispatchIfVisible(obj);
                    break;
                }
                if (!obj->health) {
                    obj->active = 2;
                    obj->state = 2;
                    obj->substate = 2;
                    obj->substate2 = 0;
                    break;
                }
                if (obj->inView) x00_subtypeHandlersA[obj->subtype](obj);
                break;
            case 1:
                if (!obj->inView) break;
                switch (obj->substate2) {
                case 0: x00_WalkPauseRandAnimsChoose(obj); break;
                case 1: x00_MoveGroundChooseJumpPause(obj); break;
                case 2: x00_AltShortRunsInOpp(obj); break;
                case 3: x00_AccelBrakePastCamMargin(obj); break;
                case 4: x00_JumpBackwardSpinOnRebound(obj); break;
                case 5: x00_RunJumpSlideStopChoose(obj); break;
                case 6: x00_JumpSpawnLandingEffectRestore(obj); break;
                case 7: x00_RotFallTwoBouncesResume(obj); break;
                case 8:
                case 9:
                    break;
                }
                if (!obj->health) {
                    obj->active = 2;
                    obj->state = 2;
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->lastAnimIndex = obj->xRef->h.i;
            obj->pad9F[0] = 15;
        } else {
            jitter = Rand() & 3;
            base = obj->lastAnimIndex;
            base -= 2;
            obj->xRef->h.i = base + jitter;
            if (--obj->pad9F[0] == 0) {
                obj->contactState = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            if (g_EventLocked) {
                Obj_DispatchIfVisible(obj);
                break;
            }
            x00_ReboundHitWaitOnGround(obj);
            Obj_DispatchIfVisible(obj);
            if (!obj->health) {
                obj->active = 2;
                obj->state = 2;
                obj->substate = 2;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x00_FallSpawnEffectFollowGround(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x00_LaunchAccelDownwardRotFacing(obj);
            if (!Obj_DispatchIfVisible(obj)) obj->state = 3;
            break;
        case 3:
            Obj_DispatchIfVisible(obj);
            switch (obj->substate2) {
            case 0:
                /* Keep coordinate reads after the event flag stores. */
                do {
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                    g_FadeMode = 3;
                    g_CamTargetOffset = 0;
                } while (0);
                px = obj->x.h.i;
                py = obj->y.h.i;
                pz = obj->z.h.i;
                x = obj->xRef->w;
                sp_CamTargetY = obj->y.w;
                sp_CamTargetX = x;
                Effect_SpawnBurstEmitter(1, px, py, pz);
                Effect_SpawnBurstEmitter(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                next = Actor_AllocEnemy();
                if (next) {
                    next->active = 1;
                    next->type = OBJ_ENEMY_X00_RANDOM_PATROL;
                    next->brightness = obj->brightness;
                    next->texSlot = obj->texSlot;
                    next->x.h.i = obj->x.h.i;
                    next->y.h.i = obj->y.h.i;
                    next->z.h.i = obj->z.h.i;
                }
                obj->timer = 10;
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                if (--obj->timer == -1) obj->state = 3;
                break;
            }
            break;
        }
        break;
    case 3:
        if (obj->subtype == 5) (*(u16 *)obj->child)--;
        Actor_FreeEnemy(obj);
        break;
    }
}

extern Frame8 *x00_actorAnimsB[];

/* Fall onto the ground, cycle through random movements and update event flags on completion. */
void x00_FallGroundCycleRandMovements(Obj *obj) {
    s16 dx;

    switch (obj->state) {
    case 0:
        /* Scalar stores keep all four bounds before the scratchpad load. */
        *(s16 *)((u8 *)obj + 0x6C) = 8;
        *(s16 *)((u8 *)obj + 0x6E) = 16;
        *(s16 *)((u8 *)obj + 0x70) = 8;
        *(s16 *)((u8 *)obj + 0x72) = 16;
        obj->model = sp_CommonSpriteModel;
        obj->tpage = 1;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        obj->depth = 2;
        obj->rot = 0;
        obj->state++;
        *(u16 *)&obj->actionId = 0;
        obj->anim = x00_actorAnimsB[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate++;
            obj->timer = 30;
            obj->velY = -1024;
            break;
        case 1:
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            if (!obj->timer) {
                obj->y.w += obj->velY * 256;
                obj->velY += 32;
                if (obj->velY > 1024) obj->velY = 1024;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->substate2 = 3;
                    obj->moveTable = g_MoveTableBounceG;
                    obj->timer = 30;
                    obj->substate++;
                    g_FadeMode = 6;
                }
            } else {
                obj->timer--;
            }
            break;
        case 2:
            if (g_InputLocked) break;
            switch (obj->substate2) {
            case 0:
                switch (Rand() & 3) {
                case 0:
                    obj->substate2 = 2;
                    obj->moveTable = g_MoveTableBounceG;
                    obj->timer = 120;
                    *(u16 *)&obj->actionId = 1;
                    obj->anim = x00_actorAnimsB[1];
                    Anim_ReloadCountdown(obj);
                    Obj_SetFacingByX(obj);
                    break;
                case 1:
                    obj->substate2 = 1;
                    obj->moveTable = g_MoveTableBounceA;
                    obj->timer = 100;
                    *(u16 *)&obj->actionId = 1;
                    obj->anim = x00_actorAnimsB[1];
                    Anim_ReloadCountdown(obj);
                    break;
                case 2:
                    obj->substate2 = 2;
                    obj->moveTable = g_MoveTableBounceB;
                    obj->timer = 50;
                    *(u16 *)&obj->actionId = 1;
                    obj->anim = x00_actorAnimsB[1];
                    Anim_ReloadCountdown(obj);
                    obj->dirFlags = Rand() & 1;
                    break;
                case 3:
                    obj->substate2 = 3;
                    obj->moveTable = g_MoveTableBounceG;
                    obj->timer = 150;
                    *(u16 *)&obj->actionId = 2;
                    obj->anim = x00_actorAnimsB[2];
                    Anim_ReloadCountdown(obj);
                    break;
                }
                break;
            case 2:
                Anim_Tick(obj);
                if (obj->timer == 1) {
                    obj->substate2 = 1;
                    obj->moveTable = g_MoveTableBounceA;
                    obj->timer = 40;
                }
                /* fall through */
            case 1:
                Anim_Tick(obj);
                Obj_MoveByFacingTable(obj);
                dx = obj->x.h.i - 83;
                if ((u16)dx > 1037) {
                    if (dx < 0) obj->dirFlags = 0;
                    else obj->dirFlags = 1;
                } else {
                    dx = obj->x.h.i - sp_ViewLeft;
                    if ((u16)dx > 320) {
                        if (dx < 0) obj->dirFlags = 0;
                        else obj->dirFlags = 1;
                    }
                }
                goto ground;
            case 3:
                Anim_Tick(obj);
                Obj_MoveYByFacingTable(obj);
            ground:
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->rot = (-sp_GroundSlope * 4) & 255;
                }
                if (--obj->timer == -1) obj->substate2 = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate++;
            *(u16 *)&obj->actionId = 0;
            obj->anim = x00_actorAnimsB[0];
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
            Audio_StartUncachedEntry(0xA7, 0, 1);
            Inventory_Add(35, 1, 1);
            StageFlags_Set(obj->brightness);
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern Frame8 *x00_propAnimsB[];

/* Follow the linked object's position and counter its rotation. */
void x00_FollowLinkedObjsPosCounter(Obj *obj) {
    Obj *parent;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceA;
        obj->hitFlag = 0;
        *(u16 *)&obj->actionId = 45;
        obj->substate2++;
        obj->anim = x00_propAnimsB[0];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        parent = obj->child;
        obj->xRef->h.i = parent->xRef->h.i;
        obj->y.h.i = parent->y.h.i - 23;
        obj->rot = -(parent->rot >> 4) & 255;
        break;
    }
}

extern Frame8 *x00_propAnimsC[];

/* Start the animation and update its ground tilt. */
void x00_StartAnimUpdateGroundTilt(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->hitFlag = 1;
        obj->moveTable = g_MoveTableBounceA;
        *(u16 *)&obj->actionId = 58;
        obj->substate2++;
        obj->anim = x00_propAnimsC[0];
        {
            u8 *bounds = x00_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern void *x00_propAnimA;
extern u8 x00_randStateChoices[];

/* Choose a delay, a short walk around the saved X coordinate or a jump. */
void x00_ChooseDelayShortWalkX(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceA;
        obj->dirFlags = Rand() & 1;
        obj->anim = x00_propAnimA;
        Anim_ReloadCountdown(obj);
        switch (x00_randStateChoices[Rand() & 15]) {
        case 0:
            *(u16 *)&obj->actionId = 0;
            obj->timer = 60;
            obj->substate2 = 1;
            break;
        case 1:
            *(u16 *)&obj->actionId = 1;
            obj->timer = 90;
            obj->substate2 = 2;
            break;
        case 2:
            *(u16 *)&obj->actionId = 2;
            obj->velY2 = -512;
            obj->timer = 0;
            obj->substate2 = 4;
            break;
        }
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->substate2++;
        }
        Anim_Tick(obj);
        break;
    case 2:
        obj->anim = x00_propAnimA;
        Anim_ReloadCountdown(obj);
        obj->timer = 96;
        obj->substate2++;
        /* fall through */
    case 3:
        Anim_Tick(obj);
        Obj_MoveByFacingTable(obj);
        if (obj->xRef->h.i > obj->velX + 8) {
            obj->xRef->h.i = obj->velX + 8;
        }
        if (obj->xRef->h.i < obj->velX - 8) {
            obj->xRef->h.i = obj->velX - 8;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->variant * 16)));
        if (!(sp_FrameCount & 15) && !(Rand() & 3)) {
            Sound_Play(0x3A, 0);
        }
        if (--obj->timer == 0) {
            obj->substate2 = 0;
        }
        break;
    case 4:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->substate2 = 5;
        }
        break;
    case 5:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->variant * 16)))) {
            obj->substate2 = 0;
        }
        break;
    case 6:
        obj->depth = -7;
        Anim_Tick(obj);
        break;
    }
}

/* Initialize the vertical motion, then advance it until the collision check succeeds. */
void x00_InitVertMotionAdvanceColl(Obj *obj) {
    s16 x;
    u16 random;
    u8 kind;
    void *animation;

    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->moveTable = g_MoveTableBounceA;
        random = Rand();
        animation = x00_propAnimA;
        kind = obj->variant;
        obj->dirFlags = random & 1;
        *(u16 *)&obj->actionId = 0;
        obj->anim = animation;
        if (kind == 0) {
            obj->velY2 = -1024;
        } else {
            obj->velY2 = 128;
        }
        x = obj->xRef->h.i;
        obj->velY = obj->y.h.i;
        obj->velX = x;
        Anim_ReloadCountdown(obj);
        obj->substate2 = 1;
        break;
    case 1:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->variant * 16)))) {
            if (obj->limitY == 0) {
                obj->active = 1;
            }
            obj->substate = 1;
            obj->substate2 = 0;
            obj->hitFlag = 0;
        }
        break;
    }
}

/* Dispatch the update for substates 0 and 1. */
void x00_DispatchUpdateSubstates01(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x00_InitVertMotionAdvanceColl(obj);
        break;
    case 1:
        x00_ChooseDelayShortWalkX(obj);
        break;
    }
}

/* Initialize the sprite and dispatch movement, animation and removal. */
void x00_InitSpriteDispatchMoveAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->boxHalfW = 6;
        obj->boxW = 12;
        obj->boxHalfH = 6;
        obj->boxH = 12;
        obj->tpage = 11;
        obj->model = sp_StageSpriteModels[0];
        obj->drawMode = 0;
        obj->renderFlags = 0;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        obj->anim = x00_propAnimA;
        obj->depth = -9;
        Anim_ReloadCountdown(obj);
        if (Obj_IsVisible(obj)) obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->inView) {
            switch (obj->substate) {
            case 0:
                x00_InitVertMotionAdvanceColl(obj);
                break;
            case 1:
                x00_ChooseDelayShortWalkX(obj);
                break;
            }
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (!obj->inView) break;
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
            Inventory_Add(0, 1, 1);
            StageFlags_Set(obj->brightness);
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn a randomly facing object one priority below the player. */
void x00_SpawnRandomlyFacingObjOne(s16 x, s16 y, s16 z) {
    Obj *obj = Actor_AllocEnemy();

    if (obj != NULL) {
        obj->active = 2;
        obj->boxHalfW = 6;
        obj->boxW = 12;
        obj->boxHalfH = 6;
        obj->boxH = 12;
        obj->type = OBJ_ENEMY_X00_MOVE_ANIM;
        obj->dirFlags = Rand() & 1;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->tpage = 11;
        obj->variant = 1;
        obj->renderFlags = 0;
        obj->hitFlag = 0;
        obj->limitY = 1;
        obj->depth = g_Player.depth - 1;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_propAnimA;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

typedef struct {
    Fix32 x, y, z;
} X00Position;

extern void *x00_propAnimC;

/* Spawn type 3 at the original position or type 2 at the player position, then release. */
void x00_SpawnCounterOrFallingSprite(Obj *obj) {
    Obj *child;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            /* Keep the initialization stores before the subtype flag check. */
            do {
                obj->boxHalfW = 20;
                obj->boxW = 40;
                obj->boxHalfH = 24;
                obj->boxH = 48;
                obj->model = sp_StageSpriteModels[0];
                obj->tpage = 10;
                obj->renderFlags = 0;
                obj->drawMode = 0;
                obj->hitFlag = 0;
                obj->onFlaggedCell = 0;
                obj->depth = 0;
                obj->substate++;
            } while (0);
            if ((g_VisitedStageMask >> obj->subtype) & 1) {
                child = Actor_AllocEnemy();
                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_X00_MOVE_ANIM;
                    child->subtype = obj->subtype;
                    child->variant = obj->variant;
                    *(X00Position *)&child->x = *(X00Position *)&obj->x;
                    child->brightness = obj->brightness;
                    child->texSlot = obj->texSlot;
                    child->limitY = 0;
                }
                obj->state = 3;
            }
            break;
        case 1:
            if (Obj_IsVisible(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->substate3 = 0;
                obj->state++;
            }
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->inView || obj->substate) {
            break;
        }
        if (!obj->substate2) {
            obj->hitFlag = 0;
            obj->anim = x00_propAnimC;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (!obj->inView) {
            break;
        }
        switch (obj->substate) {
        case 0:
            obj->anim = x00_propAnimC;
            Anim_ReloadCountdown(obj);
            obj->substate = 1;
            break;
        case 1:
            break;
        case 2:
            child = PoolEC_Alloc();
            if (child) {
                child->active = 1;
                child->type = 2;
                child->dirFlags = (obj->dirFlags & 1) | 2;
                *(X00Position *)&child->x = *(X00Position *)&g_Player.x;
                child->subtype = obj->subtype;
                child->variant = obj->variant;
                child->brightness = obj->brightness;
                child->texSlot = obj->texSlot;
            }
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Alternate between checking the player and the four object slots for contact. */
void x00_AltCheckingPlayerFourObj(Obj *obj) {
    s32 contact;
    Obj *other, *player;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 25;
        obj->boxW = 50;
        obj->boxHalfH = 25;
        obj->boxH = 50;
        obj->state++;
        break;
    case 1:
        player = &g_Player;
        switch (obj->substate) {
        case 0:
            if (!Obj_IsVisible(obj)) {
                break;
            }
            if ((sp_FrameCount + sp_LoopIdx) & 1) {
                if (obj->subtype && (u16)(player->z.h.i - obj->z.h.i + 45) > 90) {
                    contact = 0;
                } else if ((u16)(player->x.h.i - obj->x.h.i + (player->boxHalfW + obj->boxHalfW)) >
                    player->boxW + obj->boxW) {
                    contact = 0;
                } else if ((u16)(player->y.h.i - obj->y.h.i + (obj->boxHalfH + player->boxHalfH)) >
                    obj->boxH + player->boxH) {
                    contact = 0;
                } else {
                    obj->onFlaggedCell = 1;
                    contact = 1;
                }
                if (contact) {
                    x00_SpawnThreeRisingDriftEffects(player->x.h.i, player->y.h.i - 16, player->z.h.i);
                    Sound_Play(0x39, 10);
                    if (obj->subtype == 0) {
                        Effect_SpawnAtFixedPos(22, 340, -190, 0);
                        Effect_SpawnAtFixedPos(22, 380, -190, 0);
                    } else {
                        Effect_SpawnAtFixedPos(22, 850, -150, 90);
                    }
                    obj->timer = 120;
                    obj->substate++;
                }
            } else {
                other = (Obj *)g_PoolEC;
                for (sp_ScanIdx = 0; sp_ScanIdx < 4; sp_ScanIdx++) {
                    if (other->active == 1) {
                        if (obj->subtype && (u16)(other->z.h.i - obj->z.h.i + 45) > 90) {
                            contact = 0;
                        } else if ((u16)(other->x.h.i - obj->x.h.i + (other->boxHalfW + obj->boxHalfW)) >
                            other->boxW + obj->boxW) {
                            contact = 0;
                        } else if ((u16)(other->y.h.i - obj->y.h.i + (obj->boxHalfH + other->boxHalfH)) >
                            obj->boxH + other->boxH) {
                            contact = 0;
                        } else {
                            obj->onFlaggedCell = 1;
                            contact = 1;
                        }
                        if (contact) {
                            x00_SpawnThreeRisingDriftEffects(other->x.h.i, other->y.h.i, other->z.h.i);
                            Sound_Play(0x39, 10);
                            if (obj->subtype == 0) {
                                Effect_SpawnAtFixedPos(22, 340, -190, 0);
                                Effect_SpawnAtFixedPos(22, 380, -190, 0);
                            } else {
                                Effect_SpawnAtFixedPos(22, 850, -150, 90);
                            }
                            obj->timer = 120;
                            obj->substate++;
                            break;
                        }
                    }
                    other = (Obj *)((u8 *)other + sizeof(g_PoolEC[0]));
                }
            }
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->substate = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 x00_subtypeAnimCounts[], x00_subtypeDxOffsets[][3];
extern void *x00_subtypeAnimGrid[][3];
extern s16 *x00_subtypeVelTables[];

/* Advance on contact, notify a lagging child and scatter effects before removal. */
void x00_AdvanceOnContactNotifyLagging(Obj *obj) {
    Fix32 pos[3];
    Obj *child;
    s32 dx, dy;

    switch (obj->state) {
    case 0:
        obj->tpage = 10;
        obj->renderFlags = 0;
        obj->animSelect = 0;
        obj->workA = 0;
        obj->workB = 0;
        obj->anim = x00_subtypeAnimGrid[obj->subtype][obj->animSelect];
        obj->model = sp_StageSpriteModels[0];
        obj->dirFlags = 1;
        obj->drawMode = 0;
        obj->depth = -12;
        switch (obj->subtype) {
        case 0:
        case 2:
        case 3:
            {
                /* Reuse v0 for the first value so the cursor stays in v1. */
                register s16 *base asm("v0") = x00_subtypeVelTables[obj->subtype];
                s16 *bounds;
                register s16 first asm("v0");

                bounds = base + obj->animSelect * 4;

                first = *bounds++;
                obj->boxHalfW = first;
                obj->boxHalfH = *bounds++;
                obj->boxW = *bounds++;
                obj->boxH = *bounds;
            }
            break;
        case 1:
            obj->active = 2;
            obj->boxHalfW = 0;
            obj->boxW = 0;
            obj->boxHalfH = 0;
            obj->boxH = 0;
            break;
        }
        obj->timer = 0;
        obj->state++;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        if (obj->onFlaggedCell) {
            if (obj->onFlaggedCell == 1) {
                if (++obj->animSelect >= x00_subtypeAnimCounts[obj->subtype]) {
                    obj->drawMode = 0xFF;
                }
                child = obj->child;
                if (child && obj->animSelect - child->animSelect >= 2) {
                    child->onFlaggedCell = 1;
                }
                if (obj->subtype == 0 && obj->animSelect == 2) {
                    pos[0].h.i = obj->xRef->h.i - 40;
                    pos[1].h.i = obj->y.h.i - 24;
                    pos[2].h.i = 0;
                    Obj_SpawnVelMode3(0, 0, (s32)pos, -256, -256);
                }
                obj->anim = x00_subtypeAnimGrid[obj->subtype][obj->animSelect];
                Anim_Step(obj, 0);
                {
                    /* Reuse v0 for the first value so the cursor stays in v1. */
                    register s16 *base asm("v0") = x00_subtypeVelTables[obj->subtype];
                    s16 *bounds;
                    register s16 first asm("v0");

                    bounds = base + obj->animSelect * 4;

                    first = *bounds++;
                    obj->boxHalfW = first;
                    obj->boxHalfH = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxH = *bounds;
                }
                obj->workA = (Rand() & 1) + 3;
                obj->workB = (Rand() & 7) + 5;
                obj->timer = 30;
            }
            obj->onFlaggedCell = 0;
        }
        if (*(u16 *)&obj->workB && --obj->workA == 0) {
            dx = (Rand() & 31) + x00_subtypeDxOffsets[obj->subtype][obj->animSelect];
            dy = Rand() & 63;
            x00_SpawnAnimReleaseEffect((s32)obj, (s16)(obj->x.h.i - dx), (s16)(obj->y.h.i - dy), obj->z.h.i);
            if ((obj->workB & 3) == 0) {
                Sound_PlayGetChannel(0x33);
            }
            obj->workA = (Rand() & 1) + 1;
            obj->workB--;
        }
        if (obj->timer && --obj->timer == 0) {
            if (obj->animSelect >= x00_subtypeAnimCounts[obj->subtype]) {
                StageFlags_Set(obj->brightness);
                obj->state++;
            } else {
                obj->active = 1;
            }
        }
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
