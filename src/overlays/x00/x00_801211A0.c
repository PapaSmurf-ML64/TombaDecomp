#include "common.h"

#ifndef VERSION_JP
/* Check the score threshold and hold the event flags during the wait. */
void x00_CheckScoreThreshHoldEvent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->unk69 == 1 && D_800A543A == 1) obj->substate++;
        break;
    case 1:
        if ((u32)D_8009BCD4 < 100000) {
            if (!g_EventFlags[16]) {
                Audio_StartUncachedEntry(16, 0, 0);
                obj->substate++;
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA6 = 1;
            } else {
                obj->substate--;
            }
        } else if (g_EventFlags[16] != 255) {
            Audio_InvalidateAndRestart(16, 0);
            obj->substate++;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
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
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->substate = 1;
        break;
    }
}
#endif

/* Advance the rotation or timer phase for the current variant. */
void x00_AdvanceRotTimerPhaseVariant(Obj *obj) {
    switch (obj->variant) {
    case 0:
        obj->unk84 = (obj->unk84 + 32) & 0xFFF;
        if (obj->unk84 >= 0x400) obj->substate++;
        break;
    case 1:
        obj->unk84 = (obj->unk84 - 32) & 0xFFF;
        if (obj->unk84 <= 0xC00) obj->substate++;
        break;
    case 2:
        obj->y.w += 0x8000;
        obj->unk84 += 8;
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

extern u8 D_80138248[];
void x00_SpawnSixPartsZTrigger(Obj *obj);

/* Synchronize the linked parts and start all six motion sequences. */
void x00_SyncLinkedPartsStartSix(Obj *obj) {
    Fix32 pos[3];

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk88 = 0xC00;
        obj->unkA = 19;
        obj->animIndex = 0xC00;
        obj->animStartFrame = 0xC00;
        obj->unk78 = 0xC00;
        obj->unk84 = 0;
        obj->rot = 0;
        obj->unk69 = 0;
        obj->timer = 32;
        if (!obj->variant) {
#ifdef VERSION_JP
            obj->unk6C = 18;
            obj->unk6E = 36;
            obj->unk70 = 36;
            obj->unk72 = 36;
#else
            obj->unk6C = 14;
            obj->unk6E = 28;
            obj->unk70 = 36;
            obj->unk72 = 36;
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
                if (obj->unk69 == 1 && D_800A543A == 1) obj->substate++;
                break;
            case 1:
                if ((u32)D_8009BCD4 < 100000) {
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
            obj->unk69 = 0;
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
                Obj_SpawnClass4Kind9(D_80138248, (s16 *)pos, 0, -1024, (u8 *)obj);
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

extern Frame8 *D_8013A544[];

/* Save the initial position and draw with camera-relative parallax. */
void x00_SaveInitPosDrawCam(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->anim = D_8013A544[obj->subtype];
        obj->model = D_1F8002D4[0];
        obj->depth = 3;
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        if (D_1F800176 < 1818) {
            s16 x = (s16)(obj->unk30 - D_1F800176) >> 3;
#ifdef VERSION_EU
            s16 y = (s16)(obj->unk34 - D_1F800186) >> 1;
#else
            s16 y = (s16)(obj->unk34 - D_1F80017A[0]) >> 1;
#endif

            /* Scalar stores keep the camera offset after both coordinates. */
            *(s16 *)((u8 *)obj + 0x12) = x;
            *(s16 *)((u8 *)obj + 0x16) = y;
            *(s16 *)((u8 *)obj + 0x1A) = 0;
            *(s16 *)((u8 *)obj + 0x16) -= (D_800A38D8 >> 8) * 4;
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

extern Frame8 *D_8013A550;

/* Draw the near layer and cycle its palette back and forth every 15 frames. */
void x00_DrawNearLayerCyclePal(Obj *obj) {
    s16 x, y;
    u16 row;

    switch (obj->state) {
    case 0:
        obj->unk1E = 8;
        *(s16 *)((u8 *)obj + 8) = GetClut(192, 487);
        obj->unkD = 1;
        obj->anim = D_8013A550;
        obj->model = D_1F8002D4[0];
        obj->depth = 2;
        obj->timer = 15;
        obj->unk22 = 0;
        obj->state++;
        obj->substate = 0;
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        break;
    case 1:
#ifndef VERSION_JP
        if (D_1F800176 >= 861) break;
#endif
        /* Scalar coordinate stores keep the subsequent camera offsets in order. */
        x = (s16)(obj->unk30 - D_1F800176) >> 1;
#ifdef VERSION_EU
        y = (s16)(obj->unk34 - D_1F800186) >> 1;
#else
        y = (s16)(obj->unk34 - D_1F80017A[0]) >> 1;
#endif
        *(s16 *)((u8 *)obj + 0x12) = x;
        *(s16 *)((u8 *)obj + 0x16) = y;
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        *(s16 *)((u8 *)obj + 0x16) -= (D_800A38D8 >> 8) * 4;
        obj->x.h.i -= D_800A38DC >> 10;
        row = obj->unk8 & 0x7FC0;
        switch (obj->substate) {
        case 0:
            if (!obj->timer) {
                if (obj->unk22 == 6) {
                    row -= 64;
                    obj->unk22--;
                    obj->substate++;
                } else {
                    row += 64;
                    obj->unk22++;
                }
                obj->timer = 15;
            }
            break;
        case 1:
            if (!obj->timer) {
                if (!obj->unk22) {
                    row += 64;
                    obj->unk22++;
                    obj->substate--;
                } else {
                    row -= 64;
                    obj->unk22--;
                }
                obj->timer = 15;
            }
            break;
        }
        obj->unk8 &= 0x803F;
        obj->unk8 |= row;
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

extern Frame8 *D_8013A554[];

/* Draw the distant layer, wrapping variant zero at the left edge. */
void x00_DrawFarLayerWrappingVariant(Obj *obj) {
    s16 x;

    switch (obj->state) {
    case 0:
        obj->unk1E = 12;
        obj->unkD = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->anim = D_8013A554[obj->variant];
        obj->model = D_1F8002D4[0];
        obj->depth = 0;
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        if (D_1F800176 < 1817) break;
        if (obj->variant) {
            x = (s16)(obj->unk30 - D_1F800176) >> 3;
        } else {
            x = obj->unk30 - D_1F800176;
            if (x < -512) x = (x & 0xFFF) >> 3;
            else x >>= 3;
            if (x >= 384) break;
        }
        obj->x.h.i = x;
        obj->y.h.i = ((obj->unk34 - D_1F800186) & 0xFFFu) >> 4;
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
    if (D_8009BCEC & 2) x00_SpawnFollowingLaunchEnemy(obj->x.h.i, obj->y.h.i, obj->z.h.i);
    if (D_8009C10E != 255) x00_SpawnOrbitGroup(0, 0, 0, 6);
    if (!D_8009C617) {
        obj->state = 5;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->unk7 = 0;
    }
    D_8009E454 = NULL;
}

/* Set the timer when the area and progress conditions hold. */
void x00_SetTimerAreaProgConds(Obj *obj) {
    if (g_Area == 3 && D_8009C10D == 0xFF && D_8009BCEA == 0) {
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
    if (obj->y.h.i + D_8009C650->unk70 >= D_8009C650->y.h.i) {
        obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
        aligned = 1;
    }
    if (obj->velX2 < 0) {
        obj->xRef->h.i -= 8;
        if (obj->xRef->h.i <= D_8009C650->xRef->h.i) {
            obj->xRef->h.i = D_8009C650->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else {
        obj->xRef->h.i += 8;
        if (obj->xRef->h.i >= D_8009C650->xRef->h.i) {
            obj->xRef->h.i = D_8009C650->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    }
    if (Coll_ProbeGroundThreePoints(obj, 270, 1)) {
        common_SetHudAnimIfChanged(obj, 13);
        obj->unkAC = 3;
        obj->unk9C = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->xRef->h.i = D_8009C650->xRef->h.i;
        obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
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
            obj->unk9C = 2;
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
        if (obj->unk69 || Coll_ProbeGroundThreePoints(obj, 0, 0)) {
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
                *(s16 *)(D_8009B698 + 0x2E) = 255;
                common_StartAnimAtFrame(obj, 0x37, 2);
                obj->substate2 = 5;
            }
        } else {
            obj->velX2 -= 16;
            if (obj->velX2 < 0) {
                *(s16 *)(D_8009B698 + 0x2E) = 255;
                common_StartAnimAtFrame(obj, 0x37, 2);
                obj->substate2 = 5;
            }
        }
        if (obj->unk69) {
            obj->y.h.i += 2;
            obj->velY2 = 0;
        }
        if (Coll_ProbeGroundThreePoints(obj, 0, 0)) {
            obj->velY2 = 0;
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->unk9C = 0;
            D_8009B698[8] = 0;
            obj->active = 1;
            obj->unkB2 = 0;
            obj->unkB6 = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->velX = 0;
            obj->velY = 0;
            *(s16 *)(D_8009B698 + 0x2E) = 255;
            obj->rot = D_80114638[obj->unkB0];
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Rotate according to facing, update contact states and accelerate while unsupported. */
void x00_RotFacingUpdateContactStates(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->unkAC = 0;
        D_8009B698[8] = obj->unkB2 < 0;
        obj->unkA4 = 1;
        obj->unkC7 = 1;
        obj->unk9C = 0;
        obj->brightness = 0;
        obj->unk9D = 0;
        obj->unkC6 = 0;
        OBJ_UNK_E3(obj) = 0;
        obj->unkB2 = 0;
        obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->dirFlags = obj->unkBE & 1;
        D_8009B698[0] = 0;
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
        if (!obj->unkBE) {
            if (obj->dirFlags != D_8009B698[8]) {
                obj->unkB2 = 0;
            }
            obj->unkA4 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        if (obj->unkBE & 2) {
            obj->substate = 0x13;
            obj->substate2 = 0;
        }
        obj->unkAD = 0;
        if (obj->unk69) {
            obj->unk69 = 0;
            obj->velY2 = 0;
            obj->rot = D_80114638[obj->unkB0];
            break;
        }
        Coll_ProbeGroundThreePoints(obj, 0, 0);
        if (!(obj->unk69 | obj->unk9C | obj->unk9E | obj->pad9F[0] | obj->unkBE)) {
            obj->unkAD = 1;
            obj->velY2 += 0x223;
            obj->y.w += obj->velY2 * 256;
            *(s16 *)(D_8009B698 + 0x20) = 33;
            if (obj->velY2 >= 0x447) {
                obj->unkAD = 0;
                obj->velY2 = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                if (obj->substate == 3) {
                    obj->timer = 10;
                    obj->rot = 0;
                    obj->substate = 4;
                    obj->substate2 = 1;
                } else {
#ifdef VERSION_JP
                    obj->unk84 = 0;
                    obj->unk88 = (obj->dirFlags & 1) ? 0xF0 : 0x10;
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
            obj->unk9C = 0;
        }
        break;
    }
#ifndef VERSION_JP
    if (!(D_1F8001F8 & 3)) {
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
        obj->unkB6 = 0;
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

extern void *D_8013A428, *D_801340D0;
extern u16 D_80138250[];
extern X00OffsetFrame D_80138258[];

/* Follow a linked object with a fixed offset or a timed sequence of offsets. */
void x00_FollowLinkedObjFixedOffset(Obj *obj) {
    Obj *child;
    X00OffsetFrame *frame;

    switch (obj->state) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unkA = 0;
        switch (obj->subtype) {
        case 0:
            obj->unk1E = 11;
            obj->unkD = 1;
            obj->anim = D_8013A428;
            obj->unk8 = 0x79CF;
            obj->model = D_1F8002D4[0];
            break;
        case 1:
            obj->unkD = 0;
            obj->unk1E = 8;
            obj->anim = D_801340D0;
            obj->model = D_1F8002D4[0];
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
            if (D_8009C412) {
                obj->state++;
            }
            break;
        case 1:
            switch (obj->substate) {
            case 0:
                obj->unkB8 = D_80138250[(u16)child->unkB8];
                obj->unk22 = D_80138258[(u16)obj->unkB8].duration;
                obj->substate++;
                /* fall through */
            case 1:
                frame = &D_80138258[(u16)obj->unkB8];
                if (frame->duration == -2) {
                    obj->unkB8--;
                    frame = &D_80138258[(u16)obj->unkB8];
                }
                if (frame->duration == -1) {
                    obj->unkB8 = D_80138250[(u16)child->unkB8];
                    frame = &D_80138258[(u16)obj->unkB8];
                }
                if (--obj->unk22 == 0) {
                    obj->unkB8++;
                    obj->unk22 = frame->duration;
                }
                obj->xRef->h.i = child->xRef->h.i + frame->x;
                obj->y.h.i = child->y.h.i + frame->y;
                obj->xRef2->h.i = child->xRef2->h.i;
                break;
            }
            if (D_8009C430) {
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
        child->animSelect = parent->unkB6;
    }
}

extern u8 D_8009C1B5;
extern Pair16 D_801382D0[];

/* Launch the object on contact, follow it with the camera and damp its bounce. */
void x00_LaunchObjOnContactFollow(Obj *obj) {
    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        /* Finish publishing the object before advancing its state. */
        do {
            obj->active = 1;
            obj->animSelect = 0;
            D_8009BCB0 = (u32)obj;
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
                    obj->unk9C = 0;
                    obj->velX = D_801382D0[obj->dirFlags].unk0;
                    obj->velY = D_801382D0[obj->dirFlags].unk2;
                    obj->substate++;
                } while (0);
                if (!D_8009C1B5 && !obj->dirFlags) {
                    obj->animSelect = 1;
                    D_8009BCA7 = 1;
                    D_8009BCA6 = 1;
                    D_8009BCAA = 1;
                    D_800A38BB = 3;
                    D_800A38D0 = 0;
                    /* Read the position pointer after setting the camera mode. */
                    D_1F80018C = (*(Fix32 *volatile *)&obj->xRef)->w;
                    D_1F800190 = obj->y.w;
                }
            }
            break;
        case 1:
            Obj_ApplyVelocity(obj);
            obj->velY += 32;
            if (obj->velY > 0) {
                obj->unk9C = 0;
            }
            if ((obj->unk69 & 1) || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                if (obj->velY <= 256) {
                    obj->velY = 0;
                    obj->active = 2;
                    obj->substate++;
                } else {
                    obj->unk9C = 1;
                    obj->unk69 = 0;
                    obj->velY = -obj->velY / 4;
                }
            }
            /* fall through */
        case 2:
            if (obj->animSelect) {
                D_1F80018C = obj->xRef->w;
                D_1F800190 = obj->y.w;
            }
            Obj_DispatchIfVisible(obj);
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            D_8009BCB0 = 0;
            D_8007DE28[D_8007DD88[obj->subtype]](obj);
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
                D_800A38BB = 4;
                obj->substate++;
            }
            break;
        case 2:
            break;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->subtype]](obj);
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
        obj->depth = g_ItemDescs[D_8007E61C[22]][3];
        obj->dirFlags = 0;
        obj->xRef->w = (u32)position[0].h.i << 16;
        obj->y.w = (u32)position[1].h.i << 16;
        /* Keep the last coordinate store ahead of the area read. */
        *(volatile s32 *)&obj->xRef2->w = (u32)position[2].h.i << 16;
        obj->unk1D = g_Area;
    }
}

extern void *D_8013A420;

/* Start a horizontally oscillating sprite for item 0x7E and reset the slot 0 counters. */
void x00_StartOscSpriteItem7E(Obj *obj) {
    u8 *active;

    switch (obj->state) {
    case 0:
        active = &D_8009BCA8;
        if (*active) {
            if (D_8009BCA9 == 0x7E) {
                /* Reuse v1 for both constants. GCC otherwise uses v0 for both. */
                register s32 value asm("v1") = 8;

                *active = 0;
                obj->unk6C = value;
                obj->unk70 = value;
                value = 1;
                obj->active = value;
                obj->unk69 = 0;
                obj->unkA = 0;
                obj->unkD = value;
                obj->unk6E = 16;
                obj->unk72 = 16;
                obj->unk1E = 6;
                obj->unk8 = 0x7C0F;
                obj->anim = D_8013A420;
                obj->model = D_1F8002D4[0];
                obj->unk30 = obj->x.h.i;
                obj->unk22 = 0;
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
        obj->x.h.i = obj->unk30 + (rcos(obj->unk22 & 0xFFF) >> 7);
        if ((obj->unk22 & 0xFFF) > 2048) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = 1;
        }
        obj->unk22 += 16;
        break;
    case 2:
        Audio_InvalidateAndRestart(0x77, 0);
        Text_AllocObject(50, 2);
        D_8009C100[0] = 9;
        D_8009C104[0] = 60;
        D_800B07CC[0] = 60;
        D_800B07D4[0] = 1;
        D_800B07D0[0] = 30;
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
    Gte_ProjectObject(obj, &D_1F800070, &D_1F800074);
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    quad = (X00Quad *)sp_NextPrim;
    if (!obj->subtype) {
        quad->code = 0x2D;
    } else {
        quad->code = 0x2C;
        quad->r = obj->unkB6;
        quad->g = obj->unkB6;
        quad->b = obj->unkB6;
        quad->code |= 2;
    }
#else
    if (Gte_ProjectObject(obj, &D_1F800070, &D_1F800074)) return;
    screen = D_1F800070;
    quad = (X00Quad *)sp_NextPrim;
    quad->code = 0x2C;
    quad->r = obj->unkB6;
    quad->g = obj->unkB6;
    quad->b = obj->unkB6;
    quad->code |= 2;
#endif
    quad->uv0 = *(u16 *)&frame[0];
    quad->uv1 = *(u16 *)&frame[4];
    quad->uv2 = *(u16 *)&frame[8];
    quad->uv3 = *(u16 *)&frame[12];
    quad->tpage = obj->unk1E;
    quad->clut = obj->unk8;
#ifndef VERSION_JP
    x = screen;
    y = screen >> 16;
#endif
    x += (s8)frame[14];
    quad->x0 = x - obj->unkB8;
    y += (s8)frame[15];
    quad->y0 = y - obj->unkBA;
    quad->x1 = quad->x0 + frame[10] + (u16)obj->unkB8 * 2 - 1;
    quad->y1 = quad->y0;
    quad->x2 = quad->x0;
    quad->y2 = quad->y0 + frame[11] + obj->unkBA * 2 - 1;
    quad->x3 = quad->x1;
    quad->y3 = quad->y2;
    Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, D_1F800074, obj->depth, 0x9000000);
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
    Gte_ProjectObject(obj, &D_1F800070, &D_1F800074);
#else
    if (Gte_ProjectObject(obj, &D_1F800070, &D_1F800074)) return;
#endif
    /* Load both frame pointers before the projected screen coordinates. */
    do {
        frame = (Pair16 *)obj->model;
        index = obj->anim;
    } while (0);
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    frame += *index;
    count = frame->unk0;
    part = (Part *)(obj->model + frame->unk2);
    /* The scale is defined only for the two camera axes. */
    switch ((s16)D_1F8001C8) {
    case 0:
        scale = (D_1F8000F6 - obj->z.h.i) * 7 + 4096;
        break;
    case 1:
        scale = (obj->x.h.i - D_1F8000EE) * 7 + 4096;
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
            quad->x0 = X00_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y0 = X00_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x1 = X00_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y1 = X00_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x2 = X00_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y2 = X00_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x3 = X00_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y3 = X00_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X00_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y1 = X00_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x0 = X00_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y0 = X00_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x3 = X00_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y3 = X00_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x2 = X00_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y2 = X00_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            quad->code = 0x2D;
            if (obj->unkD >> 7) quad->code |= 2;
            else quad->code &= ~2;
            ((u8 *)&quad->uv0)[0] = obj->unkC6 << 7;
            ((u8 *)&quad->uv0)[1] = 160;
            ((u8 *)&quad->uv1)[0] = (obj->unkC6 << 7) + part->width;
            ((u8 *)&quad->uv1)[1] = 160;
            ((u8 *)&quad->uv2)[0] = obj->unkC6 << 7;
            ((u8 *)&quad->uv2)[1] = 160 + part->height;
            ((u8 *)&quad->uv3)[0] = (obj->unkC6 << 7) + part->width;
            ((u8 *)&quad->uv3)[1] = 160 + part->height;
            quad->tpage = obj->unk1E;
            quad->clut = obj->unk8;
            if (obj->unkB) {
                Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, D_1F800074, obj->depth, 0x9000000);
            } else {
                Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, D_1F800074, obj->depth, 0x9000000);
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
    Gte_ProjectObject(obj, &D_1F800070, &D_1F800074);
#else
    if (Gte_ProjectObject(obj, &D_1F800070, &D_1F800074)) {
        return;
    }
#endif
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    quad->x0 = x + obj->animSelect;
    quad->y0 = y + obj->unkB6;
    quad->x1 = x + *(s16 *)obj->padBC;
    quad->y1 = y + *(s16 *)&obj->unkBE;
    quad->x2 = x + obj->unkC4;
    quad->y2 = y + *(s16 *)&obj->unkC6;
    quad->x3 = x + *(s16 *)&obj->unkCC;
    quad->y3 = y + *(s16 *)((u8 *)obj + 0xCE);
    if (!Gfx_IsQuadOnScreen((u8 *)quad)) {
        return;
    }
    base = obj->model;
    base += *(u16 *)obj->anim * 4;
    frame = (u8 *)obj->model + *(s16 *)(base + 2);
    Gfx_SetPolyFT4((u8 *)obj, (u8 *)quad, frame);
    if (obj->unkB) {
        Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, D_1F800074, obj->depth, 0x9000000);
    } else {
        Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, D_1F800074, obj->depth, 0x9000000);
    }
    sp_NextPrim += sizeof(X00Quad);
    if (obj->unkE == 1) {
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
        if (obj->unkB) {
            Gfx_AddPrimAtZ(&flat->tag, sp_CurFrameBuffer + 16, D_1F800070, obj->depth, 0x5000000);
        } else {
            Gfx_AddPrimAtOffsetZ(&flat->tag, sp_CurFrameBuffer + 16, D_1F800070, obj->depth, 0x5000000);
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
    if ((u16)(obj->unk70 + (obj->y.h.i - other->y.h.i + 32)) <= obj->unk72 + 64) {
        obj->padA8[0] = 4;
    }
}

/* Land on the slope between the second object's stored endpoints. */
s32 x00_LandOnSlopeSecondObjs(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 vertical;
    u16 horizontal;

    horizontal = obj->xRef->h.i - other->xRef->h.i;
    run = other->xRef->h.i - other->unk6C;
    horizontal += run;
    if (horizontal > run) return 0;
    vertical = obj->unk70 + (obj->y.h.i - other->y.h.i);
    rise = other->unk70 - other->y.h.i;
    if (vertical > rise + obj->unk72) return 0;
    pos = obj->xRef->h.i - other->unk6C;
    if (pos <= 0) offset = 0;
    else offset = pos * rise / run;
    if (other->unk70 - offset > obj->y.h.i + obj->unk70) return 0;
    obj->y.h.i = other->unk70 - offset - obj->unk70;
    obj->y.h.frac = 0;
    obj->velY2 = 0;
    obj->unk69 = 1;
    return 1;
}

/* Push the object's horizontal edge to the slope at its current height. */
s32 x00_PushObjsHorizEdgeSlope(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 horizontal, vertical;

    horizontal = obj->xRef->h.i - other->xRef->h.i;
    run = other->xRef->h.i - other->unk6C;
    horizontal = (u16)(horizontal + 6) + (run + obj->unk6C);
    if (horizontal > (14 + run) + obj->unk6E) return 0;
    vertical = obj->unk70 + (obj->y.h.i - other->y.h.i);
    rise = other->unk70 - other->y.h.i;
    if (vertical > rise + obj->unk72) return 0;
    pos = obj->y.h.i + obj->unk70 - other->y.h.i;
    if (pos <= 0) offset = 0;
    else offset = pos * run / rise;
    if (other->xRef->h.i - offset > obj->xRef->h.i + obj->unk6C) return 0;
    obj->xRef->h.i = other->xRef->h.i - offset - obj->unk6C;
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
            obj->unkBE = 5;
            obj->unkB0 = other->variant - 12;
            obj->unk69 = 1;
            other->unk69 = 1;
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
            obj->unkBE = 5;
            obj->unkB0 = other->variant - 12;
            other->unk69 = 1;
        }
        break;
    case 10: case 11:
        if (x00_LandOnSlopeSecondObjs(obj, other)) {
            obj->unkBE = 5;
            obj->unkB0 = other->variant - 12;
            other->unk69 = 1;
            obj->pad9F[2] = 1;
        }
        break;
    case 12:
        if (x00_LandOnSlopeSecondObjs(obj, other)) {
            other->unk69 = 1;
            obj->unkBE = 5;
            obj->unkB0 = -1;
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
    if ((u16)(dx + (other->unk6C + obj->unk6C)) > other->unk6E + obj->unk6E) {
        return 0;
    }
    dy = obj->y.h.i - other->y.h.i;
    if ((u16)(dy + (other->unk70 + obj->unk70)) > obj->unk72 + other->unk72) {
        return 0;
    }
    if (other->subtype == 2) {
        rise = other->unk34 - other->y.h.i;
        run = other->xRef->h.i - other->unk30;
        pos = obj->xRef->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return 0;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
        return 1;
    } else if (dy <= 0) {
        rise = other->unk34 - other->y.h.i;
        run = other->xRef->h.i - other->unk30;
        pos = obj->xRef->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return 0;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
        return 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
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

    other->unk69 = 0;
    if (other->variant) {
        if (other->subtype == 2) {
            if (obj->unkA2 != 3 && x00_LandOnSlopePushObj(obj, other) == 1) {
                obj->pad9F[1] = other->unk2C;
            }
        } else if (x00_LandOnSlopePushObj(obj, other) == 1) {
            obj->pad9F[1] = other->unk2C;
        }
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    dx = obj->xRef->h.i - other->xRef->h.i;
    x = other->unk6C + obj->unk6C;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + obj->unk70);
    if (test > obj->unk72 + other->unk72) {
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
        run = other->xRef->h.i - other->unk30;
        rise = other->unk34 - other->y.h.i;
        pos = obj->xRef->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->velY2 = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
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
    x = other->unk6C + obj->unk6C;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + obj->unk70);
    if (test > obj->unk72 + other->unk72) {
        return;
    }
    width = x;
    side = dx;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
        width = x;
    }
    if ((u16)(width - dx) < 5) {
        obj->xRef->h.i = other->xRef->h.i + x;
        return;
    }
    if (dy <= 0) {
        if (obj->unkAC == 2) {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
        } else if (!(obj->active & 2) && other->scriptControl) {
#ifndef VERSION_JP
            if (!D_1F8001A4) {
#endif
                Obj *parent = other->parent;
                Obj *child = other->child;

                other->scriptControl = 0;
                other->unk69 = 1;
                parent->unk69 = 1;
                child->unk69 = 1;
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
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            if (!obj->unkA6) {
                if (side >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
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
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->active = 4;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->unk69 = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->active & 2)) {
            other->unk69 = 8;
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
            other->unk69 = 0;
            other->unk7A = otherX < x;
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
        D_1F80019E = 0;
    }
}

/* On a hit, copy facing and frame information to the affected object. */
void x00_OnHitCopyFacingFrame(Obj *obj, Obj *other) {
    if ((s16)Contact_ClassifyShallowXOrY((u8 *)obj, (u8 *)other) >= 0 &&
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other)) {
        Obj *target = other;
        u16 frame;

        if (target->unk2C != 0) {
            target = *(Obj **)((u8 *)target + 0x28);
        }
        target->dirFlags = obj->dirFlags & 1;
        frame = other->unk2C;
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
                obj->unkA5 = 0;
                obj->active = 2;
                D_1F80019E = 0;
            }
            break;
        case 1:
            obj->unkA5 = 0;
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
                obj->unkA5 = 0;
                obj->active = 2;
                D_1F80019E = 0;
            }
            break;
        case 10:
            if (obj->subtype != 2) {
                obj->scriptControl = 1;
                obj->active = 2;
                D_1F80019E = 0;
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
        D_1F80019E = 0;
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
                obj->unkA5 = 0;
                obj->active = 2;
                D_1F80019E = 0;
            }
            break;
        case 1:
            obj->unkA5 = 0;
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
                obj->unkA5 = 0;
                obj->active = 2;
                D_1F80019E = 0;
            }
            break;
        case 8:
            obj->active = 2;
            obj->unk69 = 0;
            obj->unkA5 = 0;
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
        other->unk69 = 1;
        if (obj->unk9C == 1 && *(u16 *)(D_8009B698 + 0x20) == 1) {
            *(u16 *)(D_8009B698 + 0x20) = 14;
            obj->velY2 = -1000;
        }
        if ((u16)(obj->unkB2 + 256) > 512) {
            if (obj->unkB2 < 0) {
                obj->unkB2 += 48;
                if (obj->unkB2 > -256) obj->unkB2 = -256;
            } else {
                obj->unkB2 -= 48;
                if (obj->unkB2 < 256) obj->unkB2 = 256;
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
    if ((s16)hit == 3 && obj->unkAC == 1) {
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        other->unk69 = 0;
        *(Obj **)OBJ_PAD_E4(obj) = other;
        obj->unkAC = 2;
    } else if (!(other->active & 2) && !(obj->active & 2) && obj->unk9C == 0 && (s16)hit < 2) {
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

        if (hit != -1 && hit == 3 && obj->unkAC == 1) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->unk69 = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
        }
    }
}

/* Update the collision flags and start an effect on an eligible hit. */
void x00_UpdateCollFlagsStartEffect(Obj *obj, Obj *other) {
    s16 hit = Contact_SeparateMinAxis(obj, other);

    if (hit != 0) {
        u8 flags = obj->unkA6;

        if (flags & 2) {
            obj->unkA6 = flags + 2;
        }
        if (hit == 1 && obj->unkAC == hit) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->unk69 = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Separate overlapping objects and flag a side hit or landing. */
void x00_OverlapObjsFlagSideHit(Obj *obj, Obj *other) {
    s16 dx, dy, x, y, width, height;

    if (obj->unk9E == 5) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    x = other->unk6C + obj->unk6C;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    y = other->unk70 + obj->unk70;
    if ((u16)(dy + y) > obj->unk72 + other->unk72) {
        return;
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
        width = x;
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = (other->unk72 - other->unk70) + (obj->unk72 - obj->unk70);
        height = y;
    }
    if (width - dx < height - dy) {
        obj->xRef->h.i = other->xRef->h.i + x;
        if (x < 0) {
            obj->unkA6 = 2;
        } else {
            obj->unkA6 = 3;
        }
    } else if (y <= 0) {
        if (obj->unk9C & 1) {
            obj->xRef->h.i = other->xRef->h.i + x;
            obj->unkA6 = 2;
        } else {
            obj->y.h.i = other->y.h.i + y;
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            obj->unkBE = 9;
            obj->dirFlags = 1;
            obj->unkB0 = -2;
            other->unk69 = 1;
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
    switch (obj->unkAC) {
    case 1:
        if ((s16)hit < 3) {
            other->unk69 = 0;
            other->active = 2;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!D_1F8001A4 && !(other->active & 2) && !(obj->active & 2)) {
#endif
            if (obj->unkAC != 3 && (s16)hit == 3 && other->scriptControl == 1) {
                if (obj->unkAC == 1) {
                    obj->unkAC = 0;
                }
                other->active = 4;
                other->scriptControl = 2;
                obj->active = 2;
                D_800A539C = 1;
                D_800A539D = 0x40;
                D_800A539E = 0;
                D_800A539F = 0;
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
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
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

    other->unk69 = 0;
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    x = (u16)obj->xRef->h.i - (u16)other->xRef->h.i;
    if ((u16)(x + (obj->unk6C + other->unk6C)) > obj->unk6E + other->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk69 = (s16)x > 0 ? 3 : 2;
    obj->unk69 = 2;
    D_1F80019E = 0;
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
                        obj->unkBE = 9;
                        obj->unkB0 = -2;
                        obj->unk69 = 1;
                        return;
                    }
#ifndef VERSION_JP
                    if (D_1F8001A4) {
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
            if (!(obj->active & 2) && !D_1F8001A4) {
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

        obj->unk9E = 4;
        offset = D_1F8003BC;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->unkBA = -3;
        obj->velY2 = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->onFlaggedCell = 2;
        facing = obj->dirFlags;
        D_1F8003C0 = other;
        other->dirFlags = facing & 1;
    }
}


/* Record contact and set the linked object's reaction and facing. */
void x00_RecordContactSetLinkedObjs(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestPointPushOutB((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        u16 offset;
        u16 facing;

        obj->unk9E = 1;
        offset = D_1F8003BC;
        obj->unkBA = 12;
        obj->velY2 = 0;
        obj->unkB8 = offset;
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->unk69 = 1;
        facing = obj->dirFlags;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        linked->dirFlags = facing & 1;
    }
}

/* Record the contact when the target lies within the facing-side bounds. */
void x00_RecordContactTargetLiesFacing(Obj *obj, Obj *other) {
    if (other->variant == 0 && other->subtype != 2 &&
        (u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) < 91 &&
        (u16)(other->unk6C + (*(u16 *)(OBJ_PAD_E4(obj) + 4) - other->xRef->h.i)) < 19 &&
        (u16)(other->unk70 + (*(u16 *)(OBJ_PAD_E4(obj) + 6) - other->y.h.i + 2)) <= other->unk72 &&
        !(obj->dirFlags & 1)) {
        u16 extent;

        obj->unk9E = 2;
        extent = other->unk6C;
        obj->unkBA = 20;
        obj->velY2 = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        obj->unkB8 = -extent;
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
            target = other->unk28;
            facing = obj->dirFlags & 1;
        } else {
            if (hit == 1 && obj->active == 5) obj->unk69 = 0;
            return;
        }
    } else {
        if ((s16)Contact_PushOutMirroredX((u8 *)obj, (u8 *)other) != 2 || !obj->onFlaggedCell) return;
        target = other;
        if (!target->unk2C) return;
        target = target->unk28;
        facing = obj->dirFlags & 1;
    }
    target->dirFlags = facing;
    target->brightness = other->unk2C;
    target->onFlaggedCell = obj->onFlaggedCell;
    obj->onFlaggedCell = 0;
    D_1F80019E = 0;
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void x00_ClearScratchCounterOnSuccessful(Obj *obj, Obj *other) {
    if (other->child == 0 && (s16)Contact_SeparateMinAxisStateful(obj, other)) {
        D_1F80019E = 0;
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
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void x00_ContactStatefulClearScratch(Obj *obj, Obj *other) {
    if ((s16)Contact_SeparateMinAxisStateful(obj, other)) {
        D_1F80019E = 0;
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
    if (obj->dirFlags & 1) edge = obj->unk6C;
    else edge = obj->unk6E - obj->unk6C;
    dx = obj->xRef->h.i - other->xRef->h.i;
    x = other->unk6C + edge;
    if ((u16)dx > other->unk6E + obj->unk6E) return;
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + (obj->unk72 - obj->unk70));
    if (test > obj->unk72 + other->unk72) return;
    if (dx < 0) {
        width = x;
        dx = -dx;
        x = -x;
        if ((u16)(width - dx) < 4) {
            if (width != dx) {
                obj->xRef->h.i = other->xRef->h.i + x;
                obj->unk9D = 2;
            }
            return;
        }
    }
    if (dy <= 0) {
        if (!(obj->unk9C & 1)) {
            obj->y.h.i = other->y.h.i - (other->unk70 + (obj->unk72 - obj->unk70));
            obj->y.h.frac = 0;
            obj->unk69 = 1;
        }
    } else if (obj->dispatchList != 2 || *(u16 *)&obj->state != 0x102) {
        obj->y.h.i = other->y.h.i + (obj->unk70 + (other->unk72 - other->unk70));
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
        obj->unk69 = 2;
        parent->unk69 = 2;
        child->unk69 = 2;
        obj->active = 2;
        parent->active = 2;
        child->active = 2;
        other->active = 4;
        other->state = 2;
        other->substate = 1;
        other->substate2 = 0;
        D_1F80019E = 0;
    }
}

extern Frame8 *D_8013A514, *D_8013A518;
void x00_SpawnSixFallingSprites(Obj *parent, s16 x, s16 y, s16 z);

/* Toggle contact animations and sounds, then spawn six sprites on release. */
void x00_ToggleContactAnimsSoundsSpawn(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->substate = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 12;
        obj->unk72 = 28;
        obj->depth = g_Player.depth - 1;
        obj->timer = 0;
        obj->scriptControl = 0;
        obj->unk69 = 0;
        obj->unkD = 0;
        obj->unk1E = 9;
        obj->anim = D_8013A514;
        obj->model = D_1F8002D4[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                if (obj->unk69 == 1) {
                    obj->substate = 1;
                    obj->unk69 = 0;
                    obj->anim = D_8013A518;
                    Anim_ReloadCountdown(obj);
                }
                break;
            case 1:
                if (!obj->unk69) {
                    obj->substate = 0;
                    obj->timer = 0;
                    obj->anim = D_8013A514;
                    Anim_ReloadCountdown(obj);
                } else if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                    obj->timer++;
                    if (g_Player.unkB2) {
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

extern u8 D_8013831C[][4];

/* Advance the animation and apply the new frame's bounds and duration. */
s32 x00_AdvanceAnimApplyFramesBounds(Obj *obj) {
    /* Keep a separate bounds cursor per frame change to preserve register allocation. */
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->anim;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Move by the frame offsets after advancing a nonterminal animation frame. */
s32 x00_MoveFrameOffsetsAdvanceNonterminal(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->anim;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                /* Keep the signed delta in a1 so the low byte remains available to negate. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->unk4;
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
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->unk4;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->dirFlags & 1) dx = -amount;
                obj->xRef->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Check ground contact and update the tilt, or reset it on request. */
s32 x00_CheckGroundContactUpdateTilt(Obj *obj) {
    if (obj->unk69 == 1) {
        obj->rot = 0;
        obj->unkB2 = 0;
        obj->unk69 = 0;
        *(s16 *)obj->padAE = -1;
        obj->unk9C = 0;
        return 1;
    }
    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        {
            typedef struct { u8 pad[0xAE]; u16 contact; } State;
            s16 angle;

            angle = D_1F80027E;
            if (angle < 0) angle = -angle;
            if (angle > 8) angle = 8;
            if (D_1F80027E < 0) angle = -angle;
            obj->rot = -angle & 255;
            obj->unkB2 = angle;
            obj->unkB6 = (u8)((u16)-angle << 2);
            ((State *)obj)->contact = D_1F800284;
            obj->unk9C = 0;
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
    if ((obj->unk9D & 2) && obj->dirFlags == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->dirFlags) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * D_8007D788[(u8)work->angle]) >> 12;
        dx = (work->offset * D_8007DB88[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + dx, obj->y.h.i + dy, (s16)obj->dirFlags) != 0;
}

extern u8 *D_80138424[];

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
    choices = D_80138424[row];
    return choices[Rand() & 15];
}

typedef struct {
    u16 unk0, unk2;
    s16 dx;
    u8 pad6[4];
    u8 action, step;
    s16 rotation, unkE;
} X00Jump;

extern u8 D_800771FC[];
extern Frame8 *D_801394A8[];

/* Rotate through a fall and two bounces, then resume the saved action. */
void x00_RotFallTwoBouncesResume(Obj *obj) {
    Obj *effect;
    X00Jump *saved = (X00Jump *)&obj->animSelect;

    switch (obj->unk7) {
    case 0:
        obj->unk9C = 2;
        saved->rotation = obj->rot;
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->velY = 0;
        obj->unk7++;
        if (!obj->unk28) obj->unk28 = D_80077214;
        break;
    case 1:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 32;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        saved->rotation += 8;
        if (saved->rotation > 50) {
            obj->unk69 = 0;
            obj->unk7++;
            saved->rotation = 192;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            if (!(obj->unk69 & 8)) {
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
            obj->unk69 = 0;
            saved->rotation = 256;
            obj->unk28 = D_800771FC;
            obj->timer = 2;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 29;
            obj->anim = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 0;
            obj->unk69 = 0;
            saved->rotation = 0;
            obj->velY = -768;
            obj->unk9C = 1;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->unk9C = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!(obj->unk69 & 8)) {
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
                obj->unk7++;
                *(u16 *)&obj->unkAC = 29;
                obj->anim = D_801394A8[29];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->timer = 0;
            saved->rotation = 0;
            obj->unk9C = 1;
            obj->velY = -512;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
                *(u16 *)&obj->unkAC = 31;
                obj->anim = D_801394A8[31];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        } else {
            saved->rotation += 4;
            if (saved->rotation > 255) saved->rotation = 256;
        }
        if (obj->velY > 0) {
            obj->unk9C = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!(obj->unk69 & 8)) {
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
                obj->unk69 = 0;
                saved->rotation = 0;
                obj->timer = 20;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 23;
                obj->anim = D_801394A8[23];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = saved->action;
            obj->unk7 = saved->step;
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

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        saved->rotation = obj->rot;
        saved->unkE = 0;
        obj->unk28 = D_800771FC;
        obj->velY = -640;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 22;
        obj->anim = D_801394A8[22];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->velY += 32;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->unk9C = 2;
        }
        obj->unk69 = 0;
        obj->timer = 0;
        obj->unk7++;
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
            if (!(obj->unk69 & 8)) {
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
            obj->unk7++;
        } else if (obj->timer++ > 52) {
            obj->substate2 = 7;
            obj->unk7 = 1;
        }
        break;
    case 4:
        obj->timer = 30;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 23;
        obj->anim = D_801394A8[23];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = saved->action;
            obj->unk7 = saved->step;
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

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        obj->unk7++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        obj->unk28 = D_800771FC;
        *(u16 *)&obj->unkAC = 9;
        obj->anim = D_801394A8[9];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 17;
            obj->anim = D_801394A8[17];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 2:
        if (--obj->timer == -1) obj->unk7++;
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
            obj->unk7 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->unk7 = 0;
        }
        obj->velX += 8;
        if (obj->velX > 592) obj->velX = 592;
        break;
    case 3:
        obj->unk9C = 1;
        obj->unk28 = D_80077250;
        obj->velY = -768;
        obj->unk69 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 13;
        obj->anim = D_801394A8[13];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk7++;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->unk7 = 0;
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
            obj->unk7++;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->unk7 = 0;
        }
        break;
    case 6:
        if (--obj->timer == -1) obj->unk7++;
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj)) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->unk7 = 0;
            break;
        }
        if (obj->unkB2) {
            uphill = obj->unkB2 > 0;
            facing = obj->dirFlags;
            uphill ^= facing;
            if (uphill) obj->timer = 15;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->unk7 = 0;
        }
        break;
    case 7:
        obj->onFlaggedCell = 0;
        obj->velX = 592;
        obj->unk7++;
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
            slope = obj->unkB2;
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
            obj->unk7 = 0;
            break;
        }
        obj->velX -= 16;
        if (obj->velX < 0) obj->unk7++;
        break;
    case 9:
        obj->timer = 120;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 14;
        obj->anim = D_801394A8[14];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 10:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 11;
            obj->anim = D_801394A8[11];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 11:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 0;
            obj->unk7 = 0;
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

    switch (obj->unk7) {
    case 0:
        Sound_PlayGetChannel(7);
        obj->timer = 4;
        obj->velY = -1024;
        obj->unk28 = D_8007722C;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 32;
        obj->anim = D_801394A8[32];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        obj->unk9C = 1;
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->unk9C = 2;
            obj->unk7++;
        }
        break;
    case 2:
        x00_AdvanceAnimApplyFramesBounds(obj);
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!obj->unk28) {
                obj->rot = spin->rotation;
                obj->unk7 = 4;
#ifdef VERSION_JP
                obj->timer = 60;
#else
                obj->timer = 30;
#endif
                *(u16 *)&obj->unkAC = 34;
                obj->anim = D_801394A8[34];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
                break;
            }
            obj->unk9C = 1;
            obj->velY = -640;
            obj->rot = 0;
            obj->unk28 = D_80077214;
            obj->unk7++;
            spin->bounces = 1;
            *(u16 *)&obj->unkAC = 33;
            obj->anim = D_801394A8[33];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->dirFlags) obj->rot = (obj->rot - 20) & 255;
        else obj->rot = (obj->rot + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 48;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->unk9C = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!obj->unk28) {
                    obj->rot = spin->rotation;
                    obj->unk7 = 4;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    *(u16 *)&obj->unkAC = 34;
                    obj->anim = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                    }
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) obj->unk9C = 1;
                    obj->unk28 = D_800771FC;
                } else {
                    obj->rot = spin->rotation;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    obj->unk7++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->anim = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->unk7++;
            *(u16 *)&obj->unkAC = 42;
            obj->anim = D_801394A8[42];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            obj->unk7++;
            *(u16 *)&obj->unkAC = 43;
            obj->anim = D_801394A8[43];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 44;
            obj->anim = D_801394A8[44];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 7:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->unk69 = 0;
            obj->unk7 = 2;
            obj->onFlaggedCell = 0;
            obj->unk9C = 0;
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

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        obj->unk7++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        *(u16 *)&obj->unkAC = 9;
        obj->anim = D_801394A8[9];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->onFlaggedCell = 1;
            obj->velX = 640;
            obj->unk28 = D_8007725C;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 17;
            obj->anim = D_801394A8[17];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            obj->unk7 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->substate2 = 4;
            obj->unk7 = 0;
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
            obj->unk7 = 3;
            saved->unkE = 0;
        }
        obj->velX += 16;
        if (obj->velX > 768) obj->velX = 768;
        break;
    case 3:
        obj->velX = 512;
        obj->onFlaggedCell = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 18;
        obj->anim = D_801394A8[18];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            obj->unk7 = 0;
            break;
        }
        obj->velX -= 16;
        if (obj->velX < 0) {
            obj->timer = 40;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 19;
            obj->anim = D_801394A8[19];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->timer = 90;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 39;
            obj->anim = D_801394A8[39];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->unk7 = 2;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern u8 D_801382EC[], D_801382FC[];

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

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        saved->repeats = 0;
        obj->timer = 60;
        obj->unk7++;
        Obj_SetFacingByX(obj);
        obj->unk28 = D_80077214;
        *(u16 *)&obj->unkAC = 15;
        obj->anim = D_801394A8[15];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->timer = 8;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 16;
                obj->anim = D_801394A8[16];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->unk7 = 0;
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
            obj->unk7 = 0;
            break;
        }
        if (--obj->timer == -1 || x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->timer = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 15;
            obj->anim = D_801394A8[15];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->unk7++;
                saved->unkE = 0;
                obj->timer = 8;
                *(u16 *)&obj->unkAC = 16;
                obj->anim = D_801394A8[16];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->unk7 = 0;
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
            obj->unk7 = 0;
            break;
        }
        if (obj->unk9D) {
            if (obj->dirFlags != (obj->unk9D & 1)) obj->timer = 0;
            obj->unk9D = 0;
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
            obj->unk7++;
            Obj_SetFacingByX(obj);
            obj->timer = 60;
            *(u16 *)&obj->unkAC = 15;
            obj->anim = D_801394A8[15];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) > 90) inRange = 0;
        else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
        else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
        if (inRange) {
            if (--obj->timer == -1) obj->unk7++;
        } else {
            obj->substate2 = 0;
            obj->unk7 = 0;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        if (saved->repeats == 2) {
            obj->substate2 = 3;
            obj->unk7 = 0;
            break;
        }
        choices = D_801382EC;
        if (saved->repeats) choices = D_801382FC;
        if (choices[Rand() & 15]) {
            obj->substate2 = 3;
            obj->unk7 = 0;
        } else {
            obj->unk7 = 2;
            saved->repeats++;
            obj->timer = 8;
            *(u16 *)&obj->unkAC = 16;
            obj->anim = D_801394A8[16];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->unk7++;
        Obj_SetFacingByX(obj);
        obj->unk28 = D_8007722C;
        *(u16 *)&obj->unkAC = 8;
        obj->anim = D_801394A8[8];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveByFacingTable(obj);
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->unk7 = 0;
            break;
        }
        if (x00_TestLeadingEdgeInclineLimit(obj)) {
            obj->unk7 = 5;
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
        if (atMargin) obj->unk7 = 2;
        break;
    case 2:
        obj->timer = 90;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 11;
        obj->anim = D_801394A8[11];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->unk7++;
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 4:
        obj->substate2 = 0;
        obj->unk7 = 0;
        action = x00_RandomByCameraDist(obj);
        if (action != 255) {
            obj->substate2 = action;
        }
        break;
    case 5:
        obj->unk7++;
        *(u16 *)&obj->unkAC = 6;
        obj->anim = D_801394A8[6];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 6:
        if (obj->unk2C == 1) {
            done = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->unk4;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            done = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (done) {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->unk7 = 0;
            } else {
                obj->substate2 = 0;
                obj->unk7 = 0;
                obj->dirFlags = 1 - obj->dirFlags;
            }
        }
        break;
    }
}

extern u8 D_8013830C[];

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

    switch (obj->unk7) {
    case 12:
        obj->unk7 = 0;
        obj->dirFlags = 1 - obj->dirFlags;
        /* fall through */
    case 0:
        obj->unk28 = D_80077214;
        saved->count = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->unk9D = 0;
        obj->timer = 56;
        obj->unk7++;
        if (D_801382FC[Rand() & 15]) obj->timer = 96;
        *(u16 *)&obj->unkAC = 7;
        obj->anim = D_801394A8[7];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->timer == -1) obj->unk7++;
        x00_MoveFrameOffsetsAdvanceNonterminal(obj);
        obj->y.h.i += 4;
        if (!x00_CheckGroundContactUpdateTilt(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->substate2 = 7;
            obj->unk7 = 0;
            break;
        }
        hit = x00_TestLeadingEdgeInclineLimit(obj);
        if (hit) {
            if (hit == 1) {
                obj->unk7 = 8;
                break;
            }
            obj->unk7 = 8;
            if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) <= 90 &&
                (u16)(obj->xRef->h.i - sp_CameraX + 96) <= 192 &&
                obj->y.h.i + 16 <= D_1F80016E) {
                obj->unk7 = 13;
                obj->timer = 80;
                *(u16 *)&obj->unkAC = 40;
                obj->anim = D_801394A8[40];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        } else {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->unk7 = 0;
            }
        }
        break;
    case 3:
        if (saved->count == 3) {
            obj->unk7 = 6;
            break;
        }
        saved->count++;
        obj->unk7++;
        saved->variant = 0;
        index = D_8013830C[Rand() & 15];
        *(u16 *)&obj->unkAC = index;
        obj->anim = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        if (obj->unk2C == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->unk4;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) {
            if (!saved->variant) {
                action = x00_RandomByCameraDist(obj);
                if (action != 255) {
                    obj->substate2 = action;
                    obj->unk7 = 0;
                } else {
                    obj->unk7 = 1;
                }
            } else {
                obj->unk7++;
                *(s16 *)&obj->unkAC = 3;
                if (saved->variant == 1) *(s16 *)&obj->unkAC = 5;
                obj->anim = D_801394A8[*(s16 *)&obj->unkAC];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        if (obj->unk2C == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->unk4;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) {
            action = x00_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->unk7 = 0;
            } else {
                obj->unk7 = 1;
            }
        }
        break;
    case 6:
        obj->timer = 90;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->anim = D_801394A8[10];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            obj->unk7 = 0;
            action = x00_RandomByCameraDist(obj);
            if (action == 255) break;
            obj->substate2 = action;
        }
        x00_AdvanceAnimApplyFramesBounds(obj);
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 8:
        obj->unk7++;
        *(u16 *)&obj->unkAC = 6;
        obj->anim = D_801394A8[6];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 9:
        if (obj->unk2C == 1) {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
            sound = ((Frame8 *)obj->anim)->unk4;
            if (sound) Sound_Play(sound >> 8, sound & 255);
        } else {
            hit = x00_AdvanceAnimApplyFramesBounds(obj);
        }
        if (hit) obj->unk7++;
        Obj_MoveYByFacingTable(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 10:
        obj->timer = 60;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->anim = D_801394A8[10];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->timer == -1) {
            obj->unk7 = 12;
            action = x00_RandomByCameraDist(obj);
            if (action == 255) break;
            obj->substate2 = action;
            obj->unk7 = 0;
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
            obj->unk7 = 0;
            if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) <= 90 &&
                (u16)(obj->xRef->h.i - sp_CameraX + 64) <= 128 &&
                obj->y.h.i + 16 <= D_1F80016E) {
                obj->dirFlags = 1;
                saved->action = 1;
                saved->step = 2;
                obj->substate2 = 6;
                obj->unk7 = 0;
            }
        }
        break;
    }
}

extern Frame8 *D_80139540[];

/* Launch, accelerate downward and rotate according to facing. */
void x00_LaunchAccelDownwardRotFacing(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->unkB = 1;
        obj->depth = 4;
        obj->active = 2;
        obj->velY = -1024;
        obj->unk28 = D_8007722C;
        *(u16 *)&obj->unkAC = 38;
        obj->dispatchList |= 0x80;
        obj->substate2++;
        obj->anim = D_80139540[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        obj->unk9C = 0;
        obj->dispatchList |= 0x80;
        if ((u32)(obj->subtype - 9) < 2) {
            StageFlags_Set(obj->brightness);
        }
        Event_SetFlagAndSpawnMarker(0, 6);
        obj->unk28 = D_80077214;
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
        D_800A539E = 2;
        obj->timer = 4;
        obj->substate2++;
        *(u16 *)&obj->unkAC = 35;
        obj->anim = D_801394A8[35];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 36;
            obj->anim = D_801394A8[36];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 37;
            obj->anim = D_801394A8[37];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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

                angle = D_1F80027E;
                if (angle < 0) angle = -angle;
                if (angle > 8) angle = 8;
                if (D_1F80027E < 0) angle = -angle;
                obj->rot = -angle & 255;
                obj->unkB2 = angle;
                obj->unkB6 = (u8)((u16)-angle << 2);
                ((State *)obj)->contact = D_1F800284;
                obj->unk9C = 0;
                if ((sp_GroundAttr >> 5) & 8) obj->health = 0;
            }
        }
        if (--obj->timer == -1) {
            D_800A5444 = 3;
            *(u16 *)&obj->unkAC = 35;
            obj->anim = D_801394A8[35];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
            obj->substate2++;
        }
        break;
    case 6:
        *(u16 *)&obj->unkAC = 35;
        obj->anim = D_801394A8[35];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    case 7:
        *(u16 *)&obj->unkAC = 38;
        obj->anim = D_801394A8[38];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        obj->unk28 = D_8007722C;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->rot = 0;
        obj->dirFlags = (1 - obj->unk7A) & 1;
        obj->substate2++;
        *(u16 *)&obj->unkAC = 41;
        obj->anim = D_801394A8[41];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->substate2++;
        }
        break;
    case 2:
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (x00_CheckGroundContactUpdateTilt(obj)) {
            if (!obj->unk28) {
                obj->rot = spin->rotation;
                obj->substate2 = 4;
                obj->timer = 360;
                *(u16 *)&obj->unkAC = 34;
                obj->anim = D_801394A8[34];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                break;
            }
            obj->unk9C = 1;
            obj->active = 3;
            obj->velY = -640;
            obj->rot = 0;
            obj->unk28 = D_80077214;
            obj->substate2++;
            spin->bounces = 1;
            obj->unk69 = 0;
            *(u16 *)&obj->unkAC = 33;
            obj->anim = D_801394A8[33];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->dirFlags) obj->rot = (obj->rot - 20) & 255;
        else obj->rot = (obj->rot + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->animSelect;

            if (obj->unk28) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            if (obj->unk9D) {
                if (obj->dirFlags != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->dirFlags == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->unk28 = NULL;
            }
            obj->velY += 48;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->unk9C = 2;
            if (x00_CheckGroundContactUpdateTilt(obj)) {
                if (!obj->unk28) {
                    obj->rot = spin->rotation;
                    obj->substate2 = 4;
                    obj->timer = 360;
                    *(u16 *)&obj->unkAC = 34;
                    obj->anim = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) obj->unk9C = 1;
                    obj->unk28 = D_800771FC;
                } else {
                    obj->rot = spin->rotation;
                    obj->timer = 360;
                    obj->substate2++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->anim = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 42;
            obj->anim = D_801394A8[42];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 43;
            obj->anim = D_801394A8[43];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 44;
            obj->anim = D_801394A8[44];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->onFlaggedCell = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern u8 D_80138430[], D_80138438[];

/* Land and wait near the camera, then walk or choose an action by subtype. */
void x00_LandWaitNearCamWalk(Obj *obj) {
    u16 index;
    s32 inRange;
    X00Jump *saved = (X00Jump *)&obj->animSelect;
    u16 x, z;
    u8 action;

    switch (obj->substate2) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->substate2++;
        index = D_80138430[obj->subtype];
        *(u16 *)&obj->unkAC = index;
        obj->anim = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        z = obj->xRef2->h.i - D_1F800172 + 45;
        if (z > 90 || x > 320) {
            obj->timer = 0;
        } else if (obj->timer++ > 60) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->timer = 120;
        obj->substate2++;
        index = D_80138438[obj->subtype];
        *(u16 *)&obj->unkAC = index;
        obj->anim = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if (obj->subtype) {
                action = x00_RandomByCameraDist(obj);
                if (action == 255) {
                    obj->substate2 = 2;
                    index = D_80138430[obj->subtype];
                    *(u16 *)&obj->unkAC = index;
                    obj->anim = D_801394A8[index];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                    }
                } else {
                    obj->substate2 = action;
                    obj->unk7 = 0;
                    obj->substate++;
                }
            } else {
                obj->timer = 120;
                obj->substate2++;
                Obj_SetFacingByX(obj);
                obj->unk28 = D_800771FC;
                *(u16 *)&obj->unkAC = 47;
                obj->anim = D_801394A8[47];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 48;
            obj->anim = D_801394A8[48];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            if (inRange) {
                obj->substate2 = 2;
                index = D_80138430[obj->subtype];
                *(u16 *)&obj->unkAC = index;
                obj->anim = D_801394A8[index];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            } else {
                obj->substate2++;
                *(u16 *)&obj->unkAC = 66;
                obj->anim = D_801394A8[66];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->substate++;
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            obj->unk7 = 0;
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
        obj->unk28 = D_800771FC;
        obj->timer = 0;
        obj->unk22 = 0;
        obj->unk69 = 0;
        obj->substate2++;
        index = D_80138430[obj->subtype];
        *(u16 *)&obj->unkAC = index;
        obj->anim = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        link = obj->child;

        obj->xRef->h.i = (s16)(link->xRef->h.i - 14) - (u16)obj->unk22 * 2;
        obj->y.h.i = link->y.h.i - 23;
        obj->rot = -(link->rot >> 4) & 255;
        if (!obj->timer) {
            if (obj->rot) obj->timer = 1;
        } else if (!obj->rot) {
            obj->timer = 0;
            if (++obj->unk22 == 3) obj->substate2++;
        }
        break;
    case 2:
        link = obj->child;

        obj->xRef->h.i = (s16)(link->xRef->h.i - 14) - (u16)obj->unk22 * 2;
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
            obj->unk9C = 2;
            obj->rot = 192;
            obj->unk69 = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        if (obj->unk69 == 1 || (obj->unk69 & 8) ||
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            if (((sp_GroundAttr >> 5) & 15) == 15) obj->health = 0;
            if (!(obj->unk69 & 8)) {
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
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 29;
            obj->anim = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->unk9C = 1;
            obj->velY = -768;
            obj->timer = 0;
            obj->unk69 = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) obj->unk9C = 2;
        if (obj->unk69 == 1 || (obj->unk69 & 8) ||
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            if (((sp_GroundAttr >> 5) & 15) == 15) obj->health = 0;
            if (!(obj->unk69 & 8)) {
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
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 29;
            obj->anim = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            obj->unk9C = 1;
            obj->velY = -512;
            obj->timer = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 30;
            obj->anim = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 8:
        Obj_MoveXByFacingTable(obj);
        obj->velY += 64;
        if (obj->velY > 1280) obj->velY = 1280;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) obj->unk9C = 2;
        if (!obj->timer) {
            obj->rot += 2;
            if (obj->rot > 21) {
                obj->rot = 224;
                obj->timer = 1;
                *(u16 *)&obj->unkAC = 31;
                obj->anim = D_801394A8[31];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
                }
            }
        } else {
            obj->rot += 4;
            if (obj->rot > 255) obj->rot = 256;
        }
        if (obj->unk69 == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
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
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->rot = 0;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 23;
            obj->anim = D_801394A8[23];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 9:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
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
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->substate2++;
        *(u16 *)&obj->unkAC = 45;
        obj->anim = D_801394A8[45];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        z = obj->xRef2->h.i - D_1F800172 + 45;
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
        *(u16 *)&obj->unkAC = 48;
        obj->anim = D_801394A8[48];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 8;
            *(u16 *)&obj->unkAC = 66;
            obj->anim = D_801394A8[66];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        obj->substate2++;
        *(u16 *)&obj->unkAC = 61;
        obj->anim = D_801394A8[61];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 6:
        if (x00_AdvanceAnimApplyFramesBounds(obj)) {
            obj->timer = 180;
            obj->substate2++;
            *(u16 *)&obj->unkAC = 11;
            obj->anim = D_801394A8[11];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        obj->unk28 = D_800771FC;
        obj->timer = 0;
        obj->unk22 = 0;
        obj->unk69 = 0;
        obj->substate2++;
        *(u16 *)&obj->unkAC = D_80138430[obj->subtype];
        obj->anim = D_801394A8[*(u16 *)&obj->unkAC];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        link = obj->child;
        obj->xRef->h.i = link->xRef->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->rot = -(link->rot >> 4) & 255;
        if ((u16)(obj->xRef2->h.i - D_1F800172 + 45) > 90 ||
            (u16)(obj->xRef->h.i - sp_CameraX + 64) > 128 ||
            (u16)(obj->y.h.i - D_1F80016E + 32) > 64) {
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
        *(u16 *)&obj->unkAC = 49;
        obj->anim = D_801394A8[49];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
            *(u16 *)&obj->unkAC = 66;
            obj->anim = D_801394A8[66];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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

extern Frame8 *D_80139508, *D_8013950C;

/* Launch the sprite, detect landing, then wait before returning to the active state. */
void x00_LaunchSpriteDetectLandingWait(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        /* Scalar stores keep the speed and timer writes before the frame lookup. */
        *(u32 *)((u8 *)obj + 0x28) = (u32)D_80077214;
        *(s16 *)((u8 *)obj + 0x82) = -512;
        obj->unk69 = 0;
        obj->substate2++;
        *(u16 *)&obj->unkAC = 24;
        obj->anim = D_80139508;
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        *(u16 *)&obj->unkAC = 25;
        obj->anim = D_8013950C;
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        x00_AdvanceAnimApplyFramesBounds(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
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
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->substate2++;
        index = D_80138430[obj->subtype];
        *(u16 *)&obj->unkAC = index;
        obj->anim = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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
        z = depth->h.i - D_1F800172 + 45;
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
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

extern void (*D_8013843C[])(Obj *);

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
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 16;
            obj->unk72 = 32;
            obj->dirFlags &= 1;
            if (obj->dirFlags) obj->unkB8 = -16;
            else obj->unkB8 = 16;
            obj->model = D_1F8002D0;
            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk69 = 0;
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
        if (obj->substate == 1 && D_8009BCAA) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (!obj->unk9E) {
            switch (obj->substate) {
            case 0:
                if (obj->substate2 && D_8009BCAA) {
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
                if (obj->inView) D_8013843C[obj->subtype](obj);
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
                obj->unk9E = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            if (D_8009BCAA) {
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
                    D_8009BCA7 = 1;
                    D_8009BCAA = 1;
                    D_800A38BB = 3;
                    D_800A38D0 = 0;
                } while (0);
                px = obj->x.h.i;
                py = obj->y.h.i;
                pz = obj->z.h.i;
                x = obj->xRef->w;
                D_1F800190 = obj->y.w;
                D_1F80018C = x;
                Effect_SpawnBurstEmitter(1, px, py, pz);
                Effect_SpawnBurstEmitter(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                next = Actor_AllocEnemy();
                if (next) {
                    next->active = 1;
                    next->type = OBJ_ENEMY_X00_RANDOM_PATROL;
                    next->brightness = obj->brightness;
                    next->unk1D = obj->unk1D;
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

extern Frame8 *D_80139F00[];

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
        obj->model = D_1F8002D0;
        obj->unk1E = 1;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk69 = 0;
        obj->onFlaggedCell = 0;
        obj->depth = 2;
        obj->rot = 0;
        obj->state++;
        *(u16 *)&obj->unkAC = 0;
        obj->anim = D_80139F00[0];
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
            D_1F80018C = obj->xRef->w;
            D_1F800190 = obj->y.w;
            if (!obj->timer) {
                obj->y.w += obj->velY * 256;
                obj->velY += 32;
                if (obj->velY > 1024) obj->velY = 1024;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->substate2 = 3;
                    obj->unk28 = D_80077244;
                    obj->timer = 30;
                    obj->substate++;
                    D_800A38BB = 6;
                }
            } else {
                obj->timer--;
            }
            break;
        case 2:
            if (D_8009BCA7) break;
            switch (obj->substate2) {
            case 0:
                switch (Rand() & 3) {
                case 0:
                    obj->substate2 = 2;
                    obj->unk28 = D_80077244;
                    obj->timer = 120;
                    *(u16 *)&obj->unkAC = 1;
                    obj->anim = D_80139F00[1];
                    Anim_ReloadCountdown(obj);
                    Obj_SetFacingByX(obj);
                    break;
                case 1:
                    obj->substate2 = 1;
                    obj->unk28 = D_800771FC;
                    obj->timer = 100;
                    *(u16 *)&obj->unkAC = 1;
                    obj->anim = D_80139F00[1];
                    Anim_ReloadCountdown(obj);
                    break;
                case 2:
                    obj->substate2 = 2;
                    obj->unk28 = D_80077214;
                    obj->timer = 50;
                    *(u16 *)&obj->unkAC = 1;
                    obj->anim = D_80139F00[1];
                    Anim_ReloadCountdown(obj);
                    obj->dirFlags = Rand() & 1;
                    break;
                case 3:
                    obj->substate2 = 3;
                    obj->unk28 = D_80077244;
                    obj->timer = 150;
                    *(u16 *)&obj->unkAC = 2;
                    obj->anim = D_80139F00[2];
                    Anim_ReloadCountdown(obj);
                    break;
                }
                break;
            case 2:
                Anim_Tick(obj);
                if (obj->timer == 1) {
                    obj->substate2 = 1;
                    obj->unk28 = D_800771FC;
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
                    dx = obj->x.h.i - D_1F800176;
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
                    obj->rot = (-D_1F80027E * 4) & 255;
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
            *(u16 *)&obj->unkAC = 0;
            obj->anim = D_80139F00[0];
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

extern Frame8 *D_8013955C[];

/* Follow the linked object's position and counter its rotation. */
void x00_FollowLinkedObjsPosCounter(Obj *obj) {
    Obj *parent;

    switch (obj->substate2) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk69 = 0;
        *(u16 *)&obj->unkAC = 45;
        obj->substate2++;
        obj->anim = D_8013955C[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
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

extern Frame8 *D_80139590[];

/* Start the animation and update its ground tilt. */
void x00_StartAnimUpdateGroundTilt(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->unk69 = 1;
        obj->unk28 = D_800771FC;
        *(u16 *)&obj->unkAC = 58;
        obj->substate2++;
        obj->anim = D_80139590[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->anim)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->anim)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        x00_AdvanceAnimApplyFramesBounds(obj);
        x00_CheckGroundContactUpdateTilt(obj);
        break;
    }
}

extern void *D_8013A5B4;
extern u8 D_80138468[];

/* Choose a delay, a short walk around the saved X coordinate or a jump. */
void x00_ChooseDelayShortWalkX(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->dirFlags = Rand() & 1;
        obj->anim = D_8013A5B4;
        Anim_ReloadCountdown(obj);
        switch (D_80138468[Rand() & 15]) {
        case 0:
            *(u16 *)&obj->unkAC = 0;
            obj->timer = 60;
            obj->substate2 = 1;
            break;
        case 1:
            *(u16 *)&obj->unkAC = 1;
            obj->timer = 90;
            obj->substate2 = 2;
            break;
        case 2:
            *(u16 *)&obj->unkAC = 2;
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
        obj->anim = D_8013A5B4;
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
        if (!(D_1F8001F8 & 15) && !(Rand() & 3)) {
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
        obj->unk28 = D_800771FC;
        random = Rand();
        animation = D_8013A5B4;
        kind = obj->variant;
        obj->dirFlags = random & 1;
        *(u16 *)&obj->unkAC = 0;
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
            if (obj->unk7A == 0) {
                obj->active = 1;
            }
            obj->substate = 1;
            obj->substate2 = 0;
            obj->unk69 = 0;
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
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        obj->unk1E = 11;
        obj->model = D_1F8002D4[0];
        obj->unkA = 0;
        obj->unkD = 0;
        obj->unk69 = 0;
        obj->onFlaggedCell = 0;
        obj->anim = D_8013A5B4;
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
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        obj->type = OBJ_ENEMY_X00_MOVE_ANIM;
        obj->dirFlags = Rand() & 1;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->unk1E = 11;
        obj->variant = 1;
        obj->unkD = 0;
        obj->unk69 = 0;
        obj->unk7A = 1;
        obj->depth = g_Player.depth - 1;
        obj->model = D_1F8002D4[0];
        obj->anim = D_8013A5B4;
        obj->unkA = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

typedef struct {
    Fix32 x, y, z;
} X00Position;

extern void *D_8013A44C;

/* Spawn type 3 at the original position or type 2 at the player position, then release. */
void x00_SpawnCounterOrFallingSprite(Obj *obj) {
    Obj *child;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            /* Keep the initialization stores before the subtype flag check. */
            do {
                obj->unk6C = 20;
                obj->unk6E = 40;
                obj->unk70 = 24;
                obj->unk72 = 48;
                obj->model = D_1F8002D4[0];
                obj->unk1E = 10;
                obj->unkD = 0;
                obj->unkA = 0;
                obj->unk69 = 0;
                obj->onFlaggedCell = 0;
                obj->depth = 0;
                obj->substate++;
            } while (0);
            if ((D_8009C616 >> obj->subtype) & 1) {
                child = Actor_AllocEnemy();
                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_X00_MOVE_ANIM;
                    child->subtype = obj->subtype;
                    child->variant = obj->variant;
                    *(X00Position *)&child->x = *(X00Position *)&obj->x;
                    child->brightness = obj->brightness;
                    child->unk1D = obj->unk1D;
                    child->unk7A = 0;
                }
                obj->state = 3;
            }
            break;
        case 1:
            if (Obj_IsVisible(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->unk7 = 0;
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
            obj->unk69 = 0;
            obj->anim = D_8013A44C;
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
            obj->anim = D_8013A44C;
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
                child->unk1D = obj->unk1D;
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
        obj->unk6C = 25;
        obj->unk6E = 50;
        obj->unk70 = 25;
        obj->unk72 = 50;
        obj->state++;
        break;
    case 1:
        player = &g_Player;
        switch (obj->substate) {
        case 0:
            if (!Obj_IsVisible(obj)) {
                break;
            }
            if ((D_1F8001F8 + D_1F800198) & 1) {
                if (obj->subtype && (u16)(player->z.h.i - obj->z.h.i + 45) > 90) {
                    contact = 0;
                } else if ((u16)(player->x.h.i - obj->x.h.i + (player->unk6C + obj->unk6C)) >
                    player->unk6E + obj->unk6E) {
                    contact = 0;
                } else if ((u16)(player->y.h.i - obj->y.h.i + (obj->unk70 + player->unk70)) >
                    obj->unk72 + player->unk72) {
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
                for (D_1F80019C = 0; D_1F80019C < 4; D_1F80019C++) {
                    if (other->active == 1) {
                        if (obj->subtype && (u16)(other->z.h.i - obj->z.h.i + 45) > 90) {
                            contact = 0;
                        } else if ((u16)(other->x.h.i - obj->x.h.i + (other->unk6C + obj->unk6C)) >
                            other->unk6E + obj->unk6E) {
                            contact = 0;
                        } else if ((u16)(other->y.h.i - obj->y.h.i + (obj->unk70 + other->unk70)) >
                            obj->unk72 + other->unk72) {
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

extern s16 D_80138478[], D_80138480[][3];
extern void *D_80138498[][3];
extern s16 *D_80138528[];

/* Advance on contact, notify a lagging child and scatter effects before removal. */
void x00_AdvanceOnContactNotifyLagging(Obj *obj) {
    Fix32 pos[3];
    Obj *child;
    s32 dx, dy;

    switch (obj->state) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->animSelect = 0;
        obj->unkB6 = 0;
        obj->unkB8 = 0;
        obj->anim = D_80138498[obj->subtype][obj->animSelect];
        obj->model = D_1F8002D4[0];
        obj->dirFlags = 1;
        obj->unkA = 0;
        obj->depth = -12;
        switch (obj->subtype) {
        case 0:
        case 2:
        case 3:
            {
                /* Reuse v0 for the first value so the cursor stays in v1. */
                register s16 *base asm("v0") = D_80138528[obj->subtype];
                s16 *bounds;
                register s16 first asm("v0");

                bounds = base + obj->animSelect * 4;

                first = *bounds++;
                obj->unk6C = first;
                obj->unk70 = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk72 = *bounds;
            }
            break;
        case 1:
            obj->active = 2;
            obj->unk6C = 0;
            obj->unk6E = 0;
            obj->unk70 = 0;
            obj->unk72 = 0;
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
                if (++obj->animSelect >= D_80138478[obj->subtype]) {
                    obj->unkA = 0xFF;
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
                obj->anim = D_80138498[obj->subtype][obj->animSelect];
                Anim_Step(obj, 0);
                {
                    /* Reuse v0 for the first value so the cursor stays in v1. */
                    register s16 *base asm("v0") = D_80138528[obj->subtype];
                    s16 *bounds;
                    register s16 first asm("v0");

                    bounds = base + obj->animSelect * 4;

                    first = *bounds++;
                    obj->unk6C = first;
                    obj->unk70 = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk72 = *bounds;
                }
                obj->unkB6 = (Rand() & 1) + 3;
                obj->unkB8 = (Rand() & 7) + 5;
                obj->timer = 30;
            }
            obj->onFlaggedCell = 0;
        }
        if (*(u16 *)&obj->unkB8 && --obj->unkB6 == 0) {
            dx = (Rand() & 31) + D_80138480[obj->subtype][obj->animSelect];
            dy = Rand() & 63;
            x00_SpawnAnimReleaseEffect((s32)obj, (s16)(obj->x.h.i - dx), (s16)(obj->y.h.i - dy), obj->z.h.i);
            if ((obj->unkB8 & 3) == 0) {
                Sound_PlayGetChannel(0x33);
            }
            obj->unkB6 = (Rand() & 1) + 1;
            obj->unkB8--;
        }
        if (obj->timer && --obj->timer == 0) {
            if (obj->animSelect >= D_80138478[obj->subtype]) {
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
