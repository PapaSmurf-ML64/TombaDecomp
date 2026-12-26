#include "common.h"

extern void (*g_AreaObjHandlers[])(Obj *);
extern u8 g_X09EnteredFlag;
extern u8 g_X04ToX09Trigger;

/* Update area zero: wait for the flag, start the area, then run the subtype handler and the area triggers. */
void x09_Area0Update(Obj *obj) {
    switch (obj->substate) {
    case 0: {
        u8 *flag = &g_TransitionActive;

        if (*flag) {
            if (Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->subtype = 0;
            obj->substate++;
            g_X09EnteredFlag = 1;
            if (g_Area == 0 && g_AreaEntry == 5) {
                g_GameplayActive = 1;
            }
        }
        break;
    }
    case 1:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_TrackPlayerX((u8 *)obj);
        *((u8 *)obj + 0x3C) = 0;
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        if (g_X04ToX09Trigger == 1 && g_PlayerAreaFlag == 2 && (u16)(sp_CameraX - 0xB44) < 0x60) {
            Player_ApproachAxisBy3(0xB74);
            if (sp_CameraZ > 0xBB8) {
                Event_TryStart((u8 *)obj, 1, 3);
                break;
            }
        }
        if (sp_CameraX < 0x4B0 && sp_CameraY >= -0x2CF) {
            Event_TryStart((u8 *)obj, 1, 0);
        } else if (sp_CameraZ == 0xB40 && sp_CameraX >= 0x11D5 && sp_CameraY >= -0x1D5) {
            Event_TryStart((u8 *)obj, 1, 2);
        } else if ((u16)(sp_CameraX - 0x1050) < 0x20 && sp_CameraZ < 0xAF0) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        if (sp_CameraZ < 0xB36) {
            s16 *y = &sp_CamPosY;

            *y += 2;
            if (*(s16 *)((u8 *)obj + 0x32) < *y) {
                *y = *(s16 *)((u8 *)obj + 0x32);
            }
        }
        break;
    case 3:
        g_AreaObjHandlers[obj->subtype](obj);
        break;
    }
}

extern void (*g_SubtypeObjHandlers[])(Obj *);
extern u8 g_EvFamiliarMansion;

/* Update the area NPC: run its callback, then drive camera locks, scrolls and dialogue by area and step. */
void x09_AreaUpdate(Obj *obj) {
    Obj *player = &g_Player;
    s16 *limit;
    s16 *scroll;
    s16 *offset;

    switch (obj->substate) {
    case 0:
        if (g_GameplayActive) {
            obj->substate++;
            obj->substate2 = 0;
            obj->subtype = 0;
        }
        Camera_TrackAndClampPlayer((u8 *)obj);
        break;
    case 1:
        g_SubtypeObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 1:
            switch (g_AreaEntry) {
            case 0:
                if (sp_CameraX >= 0x4B1 && sp_CameraY >= -0x59) {
                    obj->substate2 = 0;
                    Event_TryStart((u8 *)obj, 1, 0);
                    break;
                }
                switch (obj->substate2) {
                case 0:
                    if (sp_CameraX < 0x348) {
                        obj->substate2++;
                        g_GameState.cameraTransitionFlag = 0;
                        g_GameState.areaTransitionState = 3;
                    }
                    if (((s16 *)obj->originY)[1] < 0x3BC) {
                        ((s16 *)obj->originY)[1] = 0x3BC;
                    }
                    break;
                case 1:
                    limit = (s16 *)obj->originY;
                    if (limit[1] < 0x3BC) {
                        limit[1] = 0x3BC;
                    }
                    if (g_GameState.areaTransitionState == 1) {
                        obj->substate2++;
                    }
                    break;
                case 2:
                    if (sp_CameraX < 0x276) {
                        obj->substate2++;
                        g_GameState.cameraTransitionFlag = 0;
                        g_GameState.areaTransitionState = 4;
                    }
                    goto clamp;
                case 3:
                    if (sp_CameraX < 200) {
                        if (g_EvFamiliarMansion == 0) {
                            player->state = 5;
                            player->substate = 0;
                            player->substate2 = 0;
                            obj->substate2++;
                        } else {
                            obj->substate2 = 0;
                            g_AreaEntry = 1;
                        }
                    }
                    goto clamp;
                case 4:
                    scroll = &sp_CamPosX;
                    if (--*scroll < g_CamBoundMinX) {
                        *scroll = g_CamBoundMinX;
                        *(s16 *)&obj->pad48[2] = 30;
                        obj->substate2++;
                    }
                    sp_CamRotY -= 2;
                    if (sp_CamPosY + sp_CamRotY < -0x156) {
                        sp_CamRotY = -0x156 - sp_CamPosY;
                        *(s16 *)&obj->pad48[2] = 30;
                        obj->substate2++;
                    }
                    break;
                case 5:
                    if (*(s16 *)&obj->pad48[2] != 0) {
                        (*(s16 *)&obj->pad48[2])--;
                        break;
                    }
                    offset = &sp_CamRotY;
                    *offset += 2;
                    if (*offset > 0) {
                        *offset = 0;
                        obj->substate2 = 0;
                        *(s16 *)&obj->pad48[2] = 0;
                        Audio_StartUncachedEntry(0x1C, 0, 1);
                        g_AreaEntry = 1;
                    }
                    break;
                }
                break;
            case 1:
            case 2:
                if (g_PlayerAreaFlag == 2) {
                    if (sp_CameraX >= 0x71) {
                        Player_ApproachAxisBy3(0x90);
                        g_AreaEntry = 1;
                    } else {
                        Player_ApproachAxisBy3(0x48);
                        g_AreaEntry = 2;
                    }
                    if (sp_CameraZ >= 0x3D) {
                        Event_TryStart((u8 *)obj, 1, (u8)g_AreaEntry);
                    }
                }
            clamp:
                if (((s16 *)obj->originY)[1] > 0x1E0) {
                    ((s16 *)obj->originY)[1] = 0x1E0;
                }
                break;
            }
            break;
        case 2:
            if (sp_CameraX >= 0x1C9 && sp_CameraY >= -0x39) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 3:
            if (sp_CameraX < 20 && sp_CameraY >= -0x47) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraX >= 0x129 && sp_CameraY >= -0x47) {
                obj->subtype = 1;
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 4:
            if (sp_CameraX < 20 && sp_CameraY >= -0xDB) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraX >= 0x12A && sp_CameraY >= -0x21) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 5:
            if (sp_CameraX < 20 && sp_CameraY >= -0x31) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraX >= 0x12D && sp_CameraY >= -0xD3) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        }
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        break;
    }
}

/* Set the camera offsets once, then rotate the view and set the camera translation from its position. */
void x09_CameraArea6(u8 *o) {
    s32 *camera;

    if (o[5] == 0) {
        o[5]++;
        sp_ViewCam.h[3] = -0x42;
        *(s32 *)(o + 0x78) = 0x400;
        *(s32 *)(o + 0x7C) = -0x5A00;
        sp_ViewCam.h[5] = -0x164;
    }
    camera = (s32 *)&sp_ViewCam.h[8];
    *(s32 *)(o + 8) = **(s32 **)(o + 0x34) - (160 << 16);
#ifdef VERSION_EU
    *(s32 *)(o + 12) = *camera + (128 << 16);
#else
    *(s32 *)(o + 12) = *camera + (120 << 16);
#endif
    *(s32 *)(o + 16) = **(s32 **)(o + 0x38);
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    RotMatrixY(*(s32 *)(o + 0x24) + (*(s32 *)(o + 0x7C) << 4) / 360, &sp_ViewCam.mat);
    RotMatrixX(*(s32 *)(o + 0x20) + (*(s32 *)(o + 0x78) << 4) / 360, &sp_ViewCam.mat);
    sp_ViewCam.mat.t[0] = -sp_ViewCam.h[1];
    sp_ViewCam.mat.t[1] = -sp_ViewCam.h[3];
    sp_ViewCam.mat.t[2] = -sp_ViewCam.h[5];
    sp_GteVecIn.x = -sp_ViewCam.h[7];
    sp_GteVecIn.y = -sp_ViewCam.h[9];
    sp_GteVecIn.z = -sp_ViewCam.h[11];
    ApplyMatrixSV(&sp_ViewCam.mat, &sp_GteVecIn, &sp_GteVecOut);
    sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
    sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
    sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
}

void x09_Area0Update(Obj *obj);
void x09_AreaUpdate(Obj *obj);
void x09_CameraArea6(u8 *obj);

/* Select the object update for the current area. */
void x09_SelectObjUpdateArea(Obj *obj) {
    switch (g_Area) {
    case 0:
        x09_Area0Update(obj);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        x09_AreaUpdate(obj);
        break;
    case 6:
        x09_CameraArea6((u8 *)obj);
        break;
    }
}

extern u8 x09_clutImageA[];

typedef struct {
    u8 pad[3];
    u8 count;
#ifdef VERSION_JP
    void *parts[64];
#else
    void *parts[88];
#endif
    u8 loaded;
} X09PartList;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 offsets[1]; /* Variable-length table indexed by part. */
} X09PartFile;

/* Upload the palette and copy the tiles once, then append the visible model parts. */
void x09_UploadPalCopyTilesAppend(X09PartList *list, X09PartFile *file) {
    TileRect rect;
    u8 count = file->count;
    s32 *offsets = file->offsets;
    s16 i, first, last;

    switch (g_Area) {
    case 0:
        if ((g_EvilPigsDefeated & 1) && !list->loaded) {
            rect.x = 176;
            rect.y = 496;
            rect.w = 16;
            rect.h = 1;
            LoadImage(&rect, x09_clutImageA);
            rect.x = 10;
            rect.y = 368;
            rect.w = 22;
            rect.h = 64;
            MoveImage(&rect, 42, 320);
            rect.x = 32;
            rect.y = 272;
            rect.w = 22;
            rect.h = 16;
            MoveImage(&rect, 32, 256);
            list->loaded++;
        }
        if (g_TransitionActive) {
            if (g_NextStage == 3) {
                first = count - 16;
                last = count - 1;
                for (i = first; i <= last; i++) {
                    list->parts[list->count] = (u8 *)file + offsets[i];
                    list->count++;
                }
            } else if (g_NextStage == 1) {
                first = count - 20;
                last = count - 4;
                for (i = first; i <= last; i++) {
                    list->parts[list->count] = (u8 *)file + offsets[i];
                    list->count++;
                }
                last = 27;
                for (i = 19; i <= last; i++) {
                    list->parts[list->count] = (u8 *)file + offsets[i];
                    list->count++;
                }
            } else {
                s16 hi;

                first = (sp_ViewLeft - 900) / 80;

                if (first < 0) first = 0;
                first += 28;
                hi = first + 8;
                if (hi >= count) hi = count - 1;
                for (i = first; i <= hi; i++) {
                    list->parts[list->count] = (u8 *)file + offsets[i];
                    list->count++;
                }
            }
        }
        if (g_DepthLayerCur == 32 || !g_GameplayActive) {
            /* Keep the quotient in v0 and its upper bound in v1 so the
               index is copied separately while the bounds are clamped. */
            register s16 hi asm("v1");
            register s32 start asm("v0");

            if (!g_CamScrollMode) {
                /* The unadjusted dividend shares v1 with the other path. */
#ifdef VERSION_JP
                register s32 cam asm("v1") = sp_ViewLeft - 1560;
#else
                register s32 cam asm("v1") = sp_ViewLeft - 1640;
#endif
                start = cam / 80;
            } else {
#ifdef VERSION_JP
                start = (sp_ViewLeft + Math_CameraAngleBias() - 1560) / 80;
#else
                start = (sp_ViewLeft + Math_CameraAngleBias() - 1640) / 80;
#endif
            }
            first = start;
#ifdef VERSION_JP
            hi = start + 7;
#else
            hi = start + 8;
#endif
            if (first < 0) first = 0;
            if (hi > 28) hi = 28;
            for (i = first; i <= hi; i++) {
                list->parts[list->count] = (u8 *)file + offsets[i];
                list->count++;
            }
        }
#ifdef VERSION_JP
        if (!g_CamScrollMode) {
            first = (sp_ViewLeft - 900) / 80;
            if (first < 0) first = 0;
            first += 28;
            last = first + 8;
        } else {
            first = (sp_ViewLeft + Math_CameraAngleBias() - 900) / 80;
            if (first < 0) first = 0;
            first += 27;
            last = first + 8;
        }
        if (last >= count) last = count - 1;
#else
        if (!g_CamScrollMode) {
            first = (sp_ViewLeft - 940) / 80;
            if (first < 0) first = 0;
            first += 28;
            last = first + 8;
        } else {
            first = (sp_ViewLeft + Math_CameraAngleBias() - 940) / 80;
            if (first < 0) first = 0;
            first += 27;
            last = first + 10;
        }
        if (last >= count) last = count - 1;
#endif
        for (i = first; i <= last; i++) {
            list->parts[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        for (i = 0; i < 64; i++) {
            if (i >= count) break;
            list->parts[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    }
}

void RotMatrix(void *, void *);

/* Initialize the object matrix and set its rotation. */
void x09_InitObjMatrix(Obj *obj) {
    GteSVec rotation;
    void *matrix = (u8 *)obj + 0x48;

    Gte_CopyBaseCameraMatrix(matrix);
    rotation.x = obj->rotX;
    rotation.y = obj->rotY;
    rotation.z = obj->rot;
    RotMatrix(&rotation, matrix);
}

/* Rotate the local offset by the parent's matrix and record the X and Y movement. */
void x09_ApplyParentMatrix(Obj *obj) {
    GteMatrix unused; /* Preserve the stack slot before the local vector. */
    GteSVec offset;
    Obj *parent = obj->parent;
    GteMatrix *matrix = (GteMatrix *)obj->pad48;

    obj->x.h.i = matrix->t[0];
    obj->y.h.i = matrix->t[1];
    obj->z.h.i = matrix->t[2];
    Gte_CopyBaseCameraMatrix(matrix);
    offset.x = obj->originX >> 16;
    offset.y = obj->originY >> 16;
    offset.z = obj->originZ >> 16;
    SetRotMatrix(parent->pad48);
    ApplyRotMatrix(&offset, matrix->t);
    matrix->t[0] += parent->x.h.i;
    matrix->t[1] += parent->y.h.i;
    matrix->t[2] += parent->z.h.i;
    obj->velX2 = matrix->t[0] - obj->x.h.i;
    obj->velY2 = matrix->t[1] - obj->y.h.i;
}

extern u32 g_ActiveTargetObj;
extern u8 g_X09EventFlagA;
void x09_OscRotRevAccelTwo(Obj *obj);
void x09_DispatchMoveUpdateSubstate(Obj *obj);
void x09_SpawnChildGroupSubtypeRetaining(Obj *obj);

/* Link the child chain to this object, then update its motion and rotation while active. */
void x09_LinkChildChainObjUpdate(Obj *obj) {
    u8 state = obj->state;
    Obj *child;
    GteSVec rotation;
    void *matrix;

    switch (state) {
    case 0:
        child = obj->child;
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->scriptControl = 0;
        obj->brightness = 0;
#ifndef VERSION_JP
        obj->interactFlag = 0;
#endif
        obj->auxWork32 = obj->x.h.i;
        *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
        obj->scale = obj->z.h.i;
        while (child != NULL) {
            *(Obj **)((u8 *)child + 0xA8) = obj;
            if ((child->dispatchList == 4 && child->parent != obj) || child->dispatchList == 3) {
                child->parent = obj;
                child->originX = child->x.w - obj->x.w;
                child->originY = child->y.w - obj->y.w;
                child->originZ = child->z.w - obj->z.w;
            }
            child = child->child;
        }
        obj->originX = obj->xRef->w;
        obj->originY = obj->y.w;
        obj->originZ = obj->xRef2->w;
        if (obj->dirFlags == 2) {
            /* A plain pointer store keeps the second load after it. */
            *(Obj **)(g_ActiveTargetObj + 0x94) = obj;
            g_StageTaskObj->child = obj;
        } else {
            x09_SpawnChildGroupSubtypeRetaining(obj);
        }
        break;
    case 1:
        if (g_GameState.depthLayerCur == 32 || g_GameplayActive != 1) {
            Obj_DispatchIfVisibleX(obj, 0xA0);
            x09_OscRotRevAccelTwo(obj);
            x09_DispatchMoveUpdateSubstate(obj);
            matrix = (u8 *)obj + 0x48;
            Gte_CopyBaseCameraMatrix(matrix);
            rotation.x = obj->rotX;
            rotation.y = obj->rotY;
            rotation.z = obj->rot;
            RotMatrix(&rotation, matrix);
            if (obj->subtype == 0 && g_ItemUseActive && g_ActiveItemId == 0x8A) {
                g_X09EventFlagA = 1;
            }
        }
        break;
    case 2:
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}

/* Oscillate the rotation by reversing acceleration at the two velocity limits. */
void x09_OscRotRevAccelTwo(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->velX = 128;
        obj->animIndex = -2;
        obj->limitY = obj->velX;
        ((s32 *)&obj->animSelect)[2] = 0;
        obj->substate3++;
        break;
    case 1: {
        s32 *work = (s32 *)&obj->animSelect;

        work[2] += obj->velX;
        obj->velX += obj->animIndex;
        if (obj->velX == obj->limitY || obj->velX == -obj->limitY) {
            /* Widen before negation to keep the signed load. */
            s32 acceleration = obj->animIndex;
            obj->animIndex = -acceleration;
        }
        obj->rot = work[2] >> 8;
        break;
    }
    }
}

void x09_PlayRequestedSfxPairMove(Obj *obj);
void x09_MoveDownTimedIntervalSelect(Obj *obj);
void x09_MoveUpTimedIntervalSelect(Obj *obj);

/* Dispatch the movement update by substate. */
void x09_DispatchMoveUpdateSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x09_PlayRequestedSfxPairMove(obj);
        break;
    case 1:
        x09_MoveDownTimedIntervalSelect(obj);
        break;
    case 2:
        x09_MoveUpTimedIntervalSelect(obj);
        break;
    }
}


/* Play the requested sound pair and move vertically until the timer expires. */
void x09_PlayRequestedSfxPairMove(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_MushroomEffect) {
            if (obj->scriptControl == 1) {
                obj->substate2 = 1;
                obj->timer = 32;
                obj->velY = 0x100;
                Sound_QueuePitchEffect(0x93, 1, 8, 120);
                Sound_PlayGetChannel(0x91);
            } else if (obj->scriptControl == 2) {
                obj->substate2 = 2;
                obj->timer = 32;
                obj->velY = 0x100;
                Sound_QueuePitchEffect(0x94, 1, -8, 120);
                Sound_PlayGetChannel(0x92);
            }
        }
        break;
    case 1:
        obj->y.w -= obj->velY << 8;
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->velY << 8;
        if (--obj->timer == -1) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Move down for a timed interval, selecting the next step from the initial flags. */
void x09_MoveDownTimedIntervalSelect(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_MushroomEffect == 0) {
            obj->substate2 = 1;
            obj->scriptControl = 3;
            obj->timer = 32;
            obj->velY = 256;
        } else {
            switch (obj->scriptControl) {
            case 1:
                break;
            case 2:
                obj->substate2 = 2;
                obj->timer = 64;
                obj->velY = 256;
                Sound_QueuePitchEffect(0x94, 1, -8, 120);
                Sound_PlayGetChannel(0x92);
                break;
            }
        }
        break;
    case 1:
        obj->y.w += obj->velY * 256;
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->velY * 256;
        if (--obj->timer == -1) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Move up for a timed interval, selecting the next step from the initial flags. */
void x09_MoveUpTimedIntervalSelect(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_MushroomEffect == 0) {
            obj->substate2 = 1;
            obj->scriptControl = 3;
            obj->timer = 32;
            obj->velY = 256;
        } else if (obj->scriptControl == 2) {
            break;
        } else if (obj->scriptControl == 1) {
            obj->substate2 = 2;
            obj->timer = 64;
            obj->velY = 256;
            Sound_QueuePitchEffect(0x93, 1, 8, 120);
            Sound_PlayGetChannel(0x91);
        }
        break;
    case 1:
        obj->y.w -= obj->velY * 256;
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 2:
        obj->y.w -= obj->velY * 256;
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    }
}

Obj *x09_SpawnParentLinkedActor(Obj *parent, s32 index);

/* Spawn the child group for this subtype, retaining two children of subtype 5. */
void x09_SpawnChildGroupSubtypeRetaining(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        x09_SpawnParentLinkedActor(obj, 0);
        break;
    case 1:
        x09_SpawnParentLinkedActor(obj, 1);
        x09_SpawnParentLinkedActor(obj, 2);
        x09_SpawnParentLinkedActor(obj, 3);
        break;
    case 2:
        x09_SpawnParentLinkedActor(obj, 4);
        x09_SpawnParentLinkedActor(obj, 5);
        x09_SpawnParentLinkedActor(obj, 6);
        x09_SpawnParentLinkedActor(obj, 7);
        break;
    case 4:
        x09_SpawnParentLinkedActor(obj, 8);
        x09_SpawnParentLinkedActor(obj, 9);
        break;
    case 5:
        g_ActiveTargetObj = (u32)x09_SpawnParentLinkedActor(obj, 10);
        g_StageTaskObj = x09_SpawnParentLinkedActor(obj, 11);
        x09_SpawnParentLinkedActor(obj, 12);
        break;
    case 8:
        x09_SpawnParentLinkedActor(obj, 13);
        x09_SpawnParentLinkedActor(obj, 14);
        x09_SpawnParentLinkedActor(obj, 15);
        x09_SpawnParentLinkedActor(obj, 16);
        x09_SpawnParentLinkedActor(obj, 17);
        x09_SpawnParentLinkedActor(obj, 18);
        break;
    case 9:
        x09_SpawnParentLinkedActor(obj, 19);
        break;
    case 10:
        x09_SpawnParentLinkedActor(obj, 20);
        break;
    case 11:
        x09_SpawnParentLinkedActor(obj, 21);
        x09_SpawnParentLinkedActor(obj, 22);
        break;
    }
}

extern u8 x09_entrySubtypes[];
extern u8 x09_entryVariants[];
extern u8 x09_entryDirFlags[];
extern s16 x09_entryPosX[];
extern s16 x09_entryPosY[];

/* Spawn a type 0x1C object and record its parent-relative position for flag 1. */
Obj *x09_SpawnParentLinkedActor(Obj *parent, s32 index) {
    Obj *obj = Actor_AllocEnemy();

    if (!obj) {
        return 0;
    }
    obj->active = 1;
    obj->texSlot = 0;
    obj->type = OBJ_ENEMY_X09_PARENT_LINKED;
    obj->subtype = x09_entrySubtypes[index * 8];
    obj->variant = x09_entryVariants[index * 8];
    obj->drawMode = 0;
    obj->dirFlags = x09_entryDirFlags[index * 8];
    obj->depth = 0;
    obj->x.w = (u32)x09_entryPosX[index * 4] << 16;
    obj->y.w = (u32)x09_entryPosY[index * 4] << 16;
    obj->z.w = 2880 << 16;
    if (obj->dirFlags == 1) {
        obj->originX = obj->x.w - parent->x.w;
        obj->originY = obj->y.w - parent->y.w;
        obj->originZ = obj->z.w - parent->z.w;
    }
    obj->parent = parent;
    obj->child = 0;
    return obj;
}

extern u8 x09_flaggedSpawnEntries[][6];
extern s16 x09_flaggedSpawnPosX[];
extern s16 x09_spawnPosY[];

/* Spawn an object at its preset position and save the offset from its parent. */
Obj *x09_SpawnObjPresetPosSave(Obj *parent, s32 index) {
    Obj *obj = Stage_SpawnFlaggedEntry(x09_flaggedSpawnEntries[index]);

    obj->dirFlags = 0;
    obj->x.w = (u32)x09_flaggedSpawnPosX[index * 2] << 16;
    obj->y.w = (u32)x09_spawnPosY[index * 2] << 16;
    obj->z.w = 2880 << 16;
    obj->originX = obj->x.w - parent->x.w;
    obj->originY = obj->y.w - parent->y.w;
    obj->originZ = obj->z.w - parent->z.w;
    obj->parent = parent;
    obj->child = 0;
    return obj;
}

/* One animated track of a g_ScorePopupPool entry: a mode, a timer and two moving values with their velocities. */
typedef struct {
    s16 mode;
    s16 timer;
    s16 unk4, unk6, unk8, unkA;
    s16 unkC, unkE, unk10, unk12;
} X09Track;

/* Six tracks followed by the control record. */
typedef struct {
    X09Track tracks[6];
    X09Track control;
} X09TrackSet;

extern s16 *x09_subtypeParentData[];

/* Wait, then animate the six tracks and run the control record's sequence until it finishes. */
void x09_WaitAnimSixTracksRun(Obj *obj) {
    X09Track *track;
    s16 *step;
    s32 i;

    switch (obj->state) {
    case 0:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj) == 0) {
            obj->state++;
        }
        for (i = 0; i < 6; i++) {
            track = &((X09TrackSet *)g_ScorePopupPool)[*(u16 *)&obj->auxParamA].tracks[i];
            switch (track->mode) {
            case 0:
            case 6:
                break;
            case 2:
            case 3:
                if (track->unkC <= 0) {
                    track->unkE = 0;
                }
                if (track->unk10 <= 0) {
                    track->unk12 = 0;
                }
                /* Fall through. */
            case 1:
            case 4:
            case 5:
                track->unk6 -= track->unkC;
                track->unkA -= track->unk10;
                track->unkC += track->unkE;
                track->unk10 += track->unk12;
                if (--track->timer <= 0) {
                    step = &x09_spawnPosY[track->mode * 9];
                    track->timer = *step++;
                    track->unkC = *step++;
                    track->unkE = *step++;
                    track->unk10 = *step++;
                    track->unk12 = *step;
                    track->mode++;
                }
                break;
            }
        }
        track = &((X09TrackSet *)g_ScorePopupPool)[*(u16 *)&obj->auxParamA].control;
        switch (track->mode) {
        case 0:
            break;
        case 1:
            if (--track->timer <= 0) {
                obj->parent = (Obj *)x09_subtypeParentData[obj->subtype];
                track->timer = 18;
                track->mode++;
            }
            break;
        case 2:
            step = (s16 *)obj->parent;
            track->unk4 += step[0];
            track->unk6 += step[1];
            track->unk8 -= step[0];
            track->unkA -= step[1];
            obj->parent = (Obj *)(step + 2);
            if (--track->timer <= 0) {
                track->timer = 30;
                track->mode++;
            }
            break;
        case 3:
            if (--track->timer <= 0) {
                obj->state = 2;
            }
            break;
        }
        break;
    case 2:
        g_ScorePopupPool[*(u16 *)&obj->auxParamA].active = -1;
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void x09_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    Score_Update(value);
    for (i = 7; i >= 0; i--) {
        if (g_ScorePopupPool[i].active == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = Actor_AllocEffect();
    if (!o) {
        return;
    }
    o->obj.type = 0;
    o->obj.active = 1;
    o->obj.drawMode = 4;
    o->obj.model = sp_CommonEffectModel;
    o->obj.tpage = 21;
    o->obj.depth = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.animTimer = 0;
    *(volatile u16 *)&o->obj.timer = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.subtype = 0;
    } else if (value < 10000) {
        o->obj.subtype = 1;
    } else if (value < 20000) {
        o->obj.subtype = 2;
    } else if (value < 50000) {
        o->obj.subtype = 3;
    } else {
        o->obj.subtype = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.subtype);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(ScorePopupSlot);
        ScoreDigit *column = (ScoreDigit *)g_ScorePopupPool + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&g_ScorePopupPool[o->display.slot] + 6;
    g_Pool214Stack[0] = g_HudDigitAnims;
    g_HudGaugeSpritePtr = g_HudGaugeSprites;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}

extern void *x09_stageAnimA;

/* Initialize the sprite, then release it after its animation finishes. */
void x09_InitSpriteReleaseAnimFinishes(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->substate = 0;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->dirFlags = 0;
        obj->tpage = 9;
        obj->model = sp_TexSlots[3];
        obj->anim = x09_stageAnimA;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (Anim_Tick(obj)) {
            obj->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn a type 0x26 object at its fixed starting position. */
void x09_SpawnAnimReleaseEffect(void) {
    Obj *obj = Actor_AllocEffect();

    if (obj != NULL) {
        Fix32 *x = obj->xRef;
        Fix32 *z;

        obj->active = 1;
        obj->type = OBJ_EFFECT_X09_ANIM_RELEASE;
        x->w = 0x7430000;
        z = obj->xRef2;
        obj->y.w = (s32)0xFCC00000;
        z->w = 0xB540000;
        obj->subtype = 0;
        obj->variant = 0;
    }
}

extern s16 x09_frameCoords[][8];

/* Copy four coordinate pairs for the current frame and clear the third components. */
void x09_CopyFourCoordPairsFrame(Obj *obj) {
    s16 *coords = (s16 *)&obj->animSelect;

    coords[0] = x09_frameCoords[*(u16 *)obj->anim][0];
    coords[1] = x09_frameCoords[*(u16 *)obj->anim][1];
    coords[2] = 0;
    coords[4] = x09_frameCoords[*(u16 *)obj->anim][2];
    coords[5] = x09_frameCoords[*(u16 *)obj->anim][3];
    coords[6] = 0;
    coords[8] = x09_frameCoords[*(u16 *)obj->anim][4];
    coords[9] = x09_frameCoords[*(u16 *)obj->anim][5];
    coords[10] = 0;
    coords[12] = x09_frameCoords[*(u16 *)obj->anim][6];
    coords[13] = x09_frameCoords[*(u16 *)obj->anim][7];
    coords[14] = 0;
}

extern void *x09_actorAnims[];

/* Set up the animated object and allocate a child with the other frame. */
void x09_SetUpAnimObjAllocate(Obj *obj) {
    Obj *child;
    u32 *model = &sp_AuxSpriteModel2;

    obj->tpage = 1;
    obj->renderFlags = 0;
    obj->depthLayer = 0;
    obj->model = *model;
    obj->subtype = 1;
    obj->variant = 1;
    obj->anim = x09_actorAnims[1];
    Anim_ReloadCountdown(obj);
    x09_CopyFourCoordPairsFrame(obj);
    obj->timer = 0;

    child = Actor_AllocEffect();
    if (child != NULL) {
        child->active = 1;
        child->texSlot = obj->texSlot;
        child->dispatchList = obj->dispatchList;
        child->type = obj->type;
        child->subtype = obj->subtype;
        child->originX = 0;
        child->originY = 0;
        child->originZ = 0;
        child->parent = obj;
        *child->xRef = *obj->xRef;
        child->y = obj->y;
        *child->xRef2 = *obj->xRef2;
        child->drawMode = obj->drawMode;
        child->dirFlags = 1;
        child->depth = 0;
        child->rotX = 0;
        child->rotY = 0;
        child->rot = 0;
        child->auxWork32 = child->x.h.i;
        *(s32 *)child->pad60 = child->y.h.i;
        child->scale = child->z.h.i;
        child->state++;
        child->tpage = 1;
        child->renderFlags = 0;
        child->depthLayer = 0;
        child->model = *model;
        child->subtype = 0;
        child->variant = 0;
        child->anim = x09_actorAnims[0];
        x09_CopyFourCoordPairsFrame(child);
    }
}

extern void *x09_stageAnims[];

/* Set up two sprites with separate palettes and fixed corner coordinates. */
void x09_SetUpTwoSpritesPals(Obj *obj) {
    Obj *child;
    u32 *model = &sp_AuxSpriteModel2;

    {
        s16 *coords = (s16 *)&obj->animSelect;

        coords[0] = -32;
        coords[1] = -36;
        coords[2] = 0;
        coords[4] = 16;
        coords[5] = -36;
        coords[6] = 0;
        coords[8] = -32;
        coords[9] = 12;
        coords[10] = 0;
        coords[12] = 16;
        coords[13] = 12;
        coords[14] = 0;
    }
    obj->tpage = 11;
    obj->renderFlags = 1;
    obj->clut = GetClut(288, 481);
    obj->depthLayer = 0;
    obj->model = *model;
    obj->subtype = 1;
    obj->anim = x09_stageAnims[2];
    obj->timer = 0;
    child = Actor_AllocEffect();
    if (child != NULL) {
        u32 childModel;
        void *frame;

        child->active = 1;
        child->texSlot = obj->texSlot;
        child->dispatchList = obj->dispatchList;
        child->type = obj->type;
        child->subtype = obj->subtype;
        child->originX = 0;
        child->originY = 0;
        child->originZ = 0;
        child->parent = obj;
        *child->xRef = *obj->xRef;
        child->y = obj->y;
        *child->xRef2 = *obj->xRef2;
        child->drawMode = obj->drawMode;
        child->dirFlags = 0x81;
        child->depth = 0;
        child->rotX = 0;
        child->rotY = 0;
        child->rot = 0;
        child->auxWork32 = child->x.h.i;
        *(s32 *)child->pad60 = child->y.h.i;
        child->scale = child->z.h.i;
        child->state++;
        child->tpage = 11;
        child->renderFlags = 1;
        child->clut = GetClut(288, 494);
        child->depthLayer = 0;
        childModel = *model;
        child->subtype = 0;
        frame = x09_stageAnims[0];
        {
            s16 *coords = (s16 *)&child->animSelect;

            coords[0] = -43;
            coords[1] = -76;
            coords[2] = 0;
            coords[4] = 30;
            coords[5] = -76;
            coords[6] = 0;
            coords[8] = -43;
            coords[9] = 12;
            coords[10] = 0;
            coords[12] = 30;
            coords[13] = 12;
            coords[14] = 0;
        }
        child->model = childModel;
        child->anim = frame;
    }
}

/* Count down from 60, then spawn two type-0x2C objects on opposite sides. */
void x09_CountDown60SpawnTwo(Obj *obj) {
    Obj *child;
    u8 step = obj->substate2;

    switch (step) {
    case 0:
        obj->substate2 = step + 1;
        obj->timer = 60;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        child = Actor_AllocEnemy();
        if (child != NULL) {
            child->active = 1;
            child->type = OBJ_ENEMY_X09_DRIFT_SPRITE;
            child->xRef->w = obj->xRef->w - (22 << 16);
            child->y = obj->y;
            child->xRef2->w = obj->xRef2->w - (26 << 16);
            child->subtype = 1;
            child->rot = 0xC0;
        }
        child = Actor_AllocEnemy();
        if (child != NULL) {
            child->active = 1;
            child->type = OBJ_ENEMY_X09_DRIFT_SPRITE;
            child->xRef->w = obj->xRef->w + (14 << 16);
            child->y = obj->y;
            child->xRef2->w = obj->xRef2->w - (22 << 16);
            child->subtype = 0;
            child->rot = 0x40;
        }
        obj->substate2 = 0;
        break;
    }
}
