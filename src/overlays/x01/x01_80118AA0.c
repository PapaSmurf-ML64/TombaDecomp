#include "common.h"

/* Try spawning on alternate ticks and report 90 attempts. */
s32 x01_TrySpawnOnAltTicks(Obj *parent) {
    if ((sp_FrameCount + sp_LoopIdx) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = Actor_AllocEffect();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_RANDOM_BURST;
                obj->subtype = 1;
                obj->variant = 0;
                random = Rand();
                obj->xRef->w = parent->xRef->w;
                obj->y.w = parent->y.w;
                obj->xRef2->w = parent->xRef2->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->xRef->w += (g_CosTable256[angle] * radius) >> 4;
                obj->y.w += (g_SinTable[angle] * radius) >> 4;
            }
        }
        return ++parent->timer >= 90;
    }
    return 0;
}

extern void *x01_stageAnimG;

/* Advance the event through animation, a task change and the final delay. */
void x01_AdvanceEventAnimTaskChange(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 7;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x01_stageAnimG;
        obj->depth = -12;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (g_X01EventPhaseB == 2) {
                obj->substate++;
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->timer = 0;
                obj->substate++;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            if (x01_TrySpawnOnAltTicks(obj)) {
                g_X01EventPhaseB = 3;
                obj->substate++;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 3:
            Obj_DispatchIfVisible(obj);
            obj->substate++;
            g_InputLocked = 1;
            g_GameState.areaTransitionState = 3;
            break;
        case 4:
            if (g_GameState.areaTransitionState == 1) {
                sp_MainState = 1;
                sp_MovieId = 9;
                sp_FadeLevel = 2;
                Seq_PrepareStage(0);
                Thread_Open(1, Movie_Thread);
                obj->substate++;
            }
            break;
        case 5:
            g_X01EventPhaseB = 4;
            g_GameState.areaTransitionState = 4;
            Seq_StartStageDefault();
            obj->substate++;
            break;
        case 6:
            Audio_StartUncachedEntry(164, 0, 0);
            obj->timer = 480;
            obj->substate++;
            break;
        case 7:
            if (--obj->timer == -1) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Try spawning on alternate ticks and report 120 attempts. */
s32 x01_TrySpawnOnAltTicks2(Obj *parent) {
    if ((sp_FrameCount + sp_LoopIdx) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = Actor_AllocEffect();
            if (obj != NULL) {
                obj->active = 1;
                obj->type = OBJ_EFFECT_RANDOM_BURST;
                obj->subtype = 1;
                obj->variant = 0;
                random = Rand();
                obj->xRef->w = parent->xRef->w;
                obj->y.w = parent->y.w;
                obj->xRef2->w = parent->xRef2->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->xRef->w += (g_CosTable256[angle] * radius) >> 4;
                obj->y.w += (g_SinTable[angle] * radius) >> 4;
            }
        }
        return ++parent->timer >= 120;
    }
    return 0;
}

extern void *x01_stageAnimF;

/* Move from the camera toward x = 2910 while spinning and spawning objects. */
void x01_MoveCamTowardX2910(Obj *obj) {
    /* A field access makes GCC reload the camera after the velocity store. */
    struct CameraX { s16 x; } *camera;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 10;
        obj->renderFlags = 0;
        /* Scalar writes keep the model and animation reads in order. */
        *(s32 *)((u8 *)obj + 0x3C) = sp_StageSpriteModels[0];
        *(void **)((u8 *)obj + 0x24) = x01_stageAnimF;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->originZ = obj->xRef2->h.i;
        obj->drawMode = 2;
        obj->rot = 0;
        obj->depth = -10;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (g_ItemUseActive && g_ActiveItemId == 13) {
                /* Keep the camera reads interleaved with the coordinate writes. */
                *(s16 *)((u8 *)obj->xRef + 2) = sp_CameraX;
                *(s16 *)((u8 *)obj + 0x16) = sp_CameraY - 32;
                obj->xRef2->h.i = sp_CameraZ;
                obj->substate++;
            }
            break;
        case 1:
            Obj_DispatchIfVisible(obj);
            obj->timer = 60;
            obj->velY = 384;
            obj->substate++;
            camera = (struct CameraX *)&sp_CameraX;
            obj->velX = (s32)((2910U - camera->x) << 8) / 32;
            if (camera->x < 2910) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
            obj->rotY = 0;
            break;
        case 2:
            Obj_DispatchIfVisible(obj);
            if (obj->rotY <= 64) {
                obj->xRef->w += obj->velX * 256;
                obj->y.w -= (g_CosTable256[obj->rotY & 255] * obj->velY) >> 4;
                obj->rotY += 2;
            }
            if (obj->dirFlags) {
                obj->rot += 4;
            } else {
                obj->rot -= 4;
            }
            x01_TrySpawnOnAltTicks2(obj);
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 3:
            g_X01EventPhaseB = 1;
            Inventory_Remove(13, 1);
            obj->state = 3;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern u8 g_MoveTableBounceA[];
extern void *x01_stageAnimA, *x01_stageAnimB, *x01_stageAnimC;
extern void *x01_subtypeAnimsA[], *x01_stageAnimD, *x01_stageAnimE;

/* Set up six animation variants and bob the fourth one vertically. */
void x01_SetUpSixAnimVariants(Obj *obj) {
    u8 state = obj->state;
    u8 phase;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->tpage = 11;
        obj->model = sp_StageSpriteModels[0];
        switch (obj->variant) {
        case 0:
            obj->renderFlags = 0;
            obj->anim = x01_stageAnimA;
            break;
        case 1:
            obj->renderFlags = 0;
            obj->anim = x01_stageAnimB;
            break;
        case 2:
            obj->renderFlags = 0;
            obj->anim = x01_stageAnimC;
            break;
        case 3:
            obj->renderFlags = 0;
            obj->anim = x01_subtypeAnimsA[obj->subtype];
            Anim_ReloadCountdown(obj);
            break;
        case 4:
            obj->renderFlags = 128;
            obj->anim = x01_stageAnimD;
            break;
        case 5:
            if (g_EvWhereBarrelRolls) {
                obj->state = 3;
                break;
            }
            obj->xRef->h.i = 1720;
            obj->y.h.i = -40;
            obj->renderFlags = 128;
            obj->anim = x01_stageAnimE;
            Anim_ReloadCountdown(obj);
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->variant) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            phase = obj->substate2;
            switch (phase) {
            case 0:
                obj->substate2 = phase + 1;
                obj->dirFlags = Rand() & 1;
                obj->moveTable = g_MoveTableBounceA;
                obj->velY = 128;
                obj->rotY = Rand() & 240;
                obj->timer = 4;
                break;
            case 1:
                Obj_MoveXByFacingTable(obj);
                obj->y.w += (g_SinTable[obj->rotY & 255] * obj->velY) >> 4;
                obj->rotY = (obj->rotY + 2) & 255;
                if (!obj->rotY && !--obj->timer) {
                    obj->dirFlags = 1 - obj->dirFlags;
                    obj->timer = 4;
                }
                break;
            }
            Anim_Tick(obj);
            break;
        case 5:
            if (g_EvWhereBarrelRolls == 255) {
                obj->state = 3;
            } else {
                Anim_Tick(obj);
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x01_actorAnimsE[];

extern void *x01_stageAnimH;
extern u8 x01_variantAnimStarts[];
void x01_UpdatePrimaryObjLinkedPart(Obj *obj);

/* Initialize the linked parts and select their motion from contact flags. */
void x01_InitLinkedPartsSelectMotion(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->tpage = 8;
        obj->renderFlags = 0;
#ifndef VERSION_JP
        obj->depthLayer = obj->depth;
#endif
        obj->model = sp_StageSpriteModels[0];
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->health = 0;
        obj->originX = obj->xRef->w;
        obj->originY = obj->y.w;
        obj->animIndex = 0;
        obj->animStartFrame = x01_variantAnimStarts[obj->variant];
        obj->displayHealth = 0;
        switch (obj->subtype) {
        case 0:
            obj->anim = x01_stageAnimH;
            obj->boxHalfW = 12;
            obj->boxW = 24;
            obj->boxHalfH = 14;
            obj->onFlaggedCell = 0;
            obj->hitFlag = 0;
            obj->scriptControl = 0;
            obj->boxH = 26;
            break;
        case 1:
#ifdef VERSION_JP
            obj->depth = 6;
            obj->active = 2;
#else
            obj->active = 2;
            obj->depth = obj->depthLayer + 6;
#endif
            obj->boxHalfH = 0;
            obj->boxHalfW = 4;
            obj->boxW = 4;
            break;
        case 2:
            obj->depth = 2;
            obj->active = 2;
            obj->anim = x01_actorAnimsE[0];
            obj->boxHalfW = 4;
            obj->boxW = 4;
            obj->boxHalfH = 0;
            {
                GteSVec *v = (GteSVec *)&obj->animSelect;
                Obj *parent;
                s16 dx, dy;

                parent = obj->parent;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->xRef->h.i - obj->xRef->h.i;
                if (sp_FadeTarget & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->boxHalfW;
                    v[1].z = dx + obj->boxW;
                    v[2].z = dx - obj->boxHalfW;
                    v[3].z = dx + obj->boxW;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->boxHalfW;
                    v[1].x = dx + obj->boxW;
                    v[2].x = dx - obj->boxHalfW;
                    v[3].x = dx + obj->boxW;
                }
            }
            break;
        }
        break;
    case 1:
        if (g_EventLocked || obj->subtype == 2) {
            Obj_DispatchIfVisibleX(obj, 64);
            break;
        }
        if (!obj->substate) {
            if (!Obj_DispatchIfVisibleX(obj, 64)) {
                goto clearContact;
            }
            if (obj->scriptControl == 1) {
                obj->substate = 1;
                obj->substate2 = 0;
            } else if (obj->onFlaggedCell == 1) {
                if (((u16)obj->dirFlags >> 1) == 2) {
                    obj->substate = 3;
                } else {
                    obj->substate = 2;
                }
                obj->substate2 = 0;
            } else if (obj->hitFlag == 4) {
                obj->substate = 3;
                obj->substate2 = 0;
            } else if (obj->hitFlag == 1) {
                obj->substate = 4;
                obj->substate2 = 0;
            }
        } else {
            Obj_DispatchIfVisibleX(obj, 64);
        }
        x01_UpdatePrimaryObjLinkedPart(obj);
clearContact:
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        obj->displayHealth = 0;
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern void (*x01_parentStateHandlers[])(Obj *);
extern void (*x01_childStateHandlers[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void x01_UpdatePrimaryObjLinkedPart(Obj *obj) {
    if (obj->subtype == 0) {
        x01_parentStateHandlers[obj->substate](obj);
        x01_childStateHandlers[obj->substate](obj->child);
        obj->child->substate2 = obj->substate2;
        if (obj->child->inView == 0) {
            obj->child->inView = 1;
            ObjList4_Push(obj->child);
        }
    }
}

/* Restore the starting position and initialize the strip on the linked part. */
void x01_RestoreStartingPosInitStrip(Obj *obj) {
    if (!obj->substate2) {
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        if (obj->subtype) {
            {
                GteSVec *v = (GteSVec *)&obj->animSelect;
                Obj *parent;
                s16 dx, dy;

                obj->anim = x01_actorAnimsE[0];
                parent = obj->parent;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->xRef->h.i - obj->xRef->h.i;
                if (sp_FadeTarget & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->boxHalfW;
                    v[1].z = dx + obj->boxW;
                    v[2].z = dx - obj->boxHalfW;
                    v[3].z = dx + obj->boxW;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->boxHalfW;
                    v[1].x = dx + obj->boxW;
                    v[2].x = dx - obj->boxHalfW;
                    v[3].x = dx + obj->boxW;
                }
            }
        }
        obj->substate2++;
    }
}

/* Oscillate around the saved x position and halve the swing at each full cycle. */
s32 x01_OscXPosHalveSwing(Obj *obj) {
    /* Multiplication by -1 keeps both acceleration loads signed. */
    obj->xRef->w = obj->originX + g_SinTable[(obj->rotX >> 8) & 255] * (s8)obj->ceilingHitSide * 16;
    obj->rotX += obj->velX;
    obj->velX += obj->velX2;
    if (obj->velX == obj->animIndex) {
        if (--obj->timer == -1) {
            obj->animIndex = 0;
            obj->velX = 0;
            obj->velX2 = 0;
            obj->rotX = 0;
            return 1;
        }
        obj->velX2 = obj->velX2 * -1;
        obj->velX /= 2;
        obj->animIndex /= 2;
        obj->velX2 /= 2;
    } else if (obj->velX == -obj->animIndex) {
        obj->velX2 = obj->velX2 * -1;
    }
    return 0;
}

extern u8 x01_flaggedSpawnEntryA[];
void x01_SpawnFallingBlinkEffect(s32 x, s32 y, s32 z);
Obj *x01_SpawnNumberedStageActor(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z);

/* Oscillate, spawn the selected object on the return stroke, then settle. */
void x01_OscSpawnObjOnReturn(Obj *obj) {
    Obj *part;
    u32 angle;

    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        obj->velY = 0x340;
        /* Use scalar stores to keep each flag load after the position reset. */
        if (!obj->animIndex) {
            *(s32 *)((u8 *)obj + 0x14) = obj->originY;
            *(s32 *)((u8 *)obj + 0x84) = 0;
            if (!g_PlayerVelX2) {
                obj->dirFlags = 4;
            } else {
                if ((obj->dirFlags >> 1) & 1) {
                    obj->animIndex = 512;
                    obj->velX = 512;
                    obj->velX2 = -16;
                } else {
                    obj->animIndex = -512;
                    obj->velX = -512;
                    obj->velX2 = 16;
                }
                obj->ceilingHitSide = 32;
                obj->timer = 2;
            }
        }
        obj->brightness = 0;
        obj->substate2++;
        if (!g_Area) {
            Sound_PlayGetChannel(66);
        } else {
            Sound_PlayGetChannel(71);
        }
        break;
    case 1:
        if (!obj->scriptControl) {
            obj->substate2++;
            break;
        }
        if ((obj->dirFlags >> 1) != 2 && x01_OscXPosHalveSwing(obj)) {
            obj->dirFlags = 4;
        }
        angle = (obj->rotY >> 8) & 255;
        if (angle > 128) {
            obj->y.w += g_CosTable256[angle] * (obj->velY - 256) >> 4;
        } else {
            obj->y.w += g_CosTable256[angle] * obj->velY >> 4;
        }
        obj->rotY += 0x280;
        angle = (u32)obj->rotY >> 8;
        if (!(angle & 255)) {
            *(s32 *)((u8 *)obj + 0x14) = obj->originY;
            if (!g_Area) {
                Sound_PlayGetChannel(67);
            } else {
                Sound_PlayGetChannel(72);
            }
        }
        break;
    case 2:
        obj->rotY = 0;
        obj->velY = (obj->originY - obj->child->y.w) / 15 >> 8;
        obj->velX2 = ((obj->originX - obj->xRef->w) >> 8) / 64;
        obj->animIndex = 0;
        obj->active = 2;
        obj->substate2++;
        break;
    case 3:
        obj->y.w -= g_CosTable256[(obj->rotY >> 8) & 255] * obj->velY >> 4;
        if (obj->scriptControl) {
            obj->y.w -= g_CosTable256[(obj->rotY >> 8) & 255] * obj->velY >> 4;
        }
        obj->xRef->w += obj->velX2 << 8;
        obj->rotY += 512;
        if (((obj->rotY >> 8) & 255) > obj->animStartFrame) {
            switch (obj->variant) {
            case 1:
                if (!obj->health) {
                    part = Stage_SpawnFlaggedEntry(x01_flaggedSpawnEntryA);
                    if (!part) {
                        obj->health = 1;
                        break;
                    }
                    part->active = 5;
                    part->depth = 3;
                    part->dirFlags = 0;
                    part->xRef->w = obj->xRef->w;
                    part->y.w = obj->y.w;
                    part->xRef2->w = obj->xRef2->w;
                    obj->health = 1;
                    x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                    obj->brightness = 1;
                    if (!g_Area) {
                        Sound_PlayGetChannel(68);
                    } else {
                        Sound_PlayGetChannel(73);
                    }
                }
                break;
            case 0:
                break;
            case 3:
            case 4:
                if (!obj->health) {
                    obj->parent = x01_SpawnNumberedStageActor(0, 0, obj->variant, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                    obj->health = 1;
                    if (obj->parent) {
                        x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                        obj->brightness = 1;
                        if (!g_Area) {
                            Sound_PlayGetChannel(68);
                        } else {
                            Sound_PlayGetChannel(73);
                        }
                    }
                }
                break;
            }
        }
        if (((obj->rotY >> 8) & 255) > 64) {
            if (!obj->brightness) {
                x01_SpawnFallingBlinkEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
                obj->brightness = 1;
                if (!g_Area) {
                    Sound_PlayGetChannel(68);
                } else {
                    Sound_PlayGetChannel(73);
                }
            }
            obj->active = 1;
            obj->velX = 0;
            obj->velX2 = 0;
            obj->animIndex = 0;
            obj->rotX = 0;
            obj->xRef->w = obj->originX;
            if (obj->y.w >= obj->originY) {
                obj->substate2++;
                obj->y.w = obj->originY;
                obj->xRef->w = obj->originX;
                obj->velX = 0;
                obj->velY = 0;
                obj->velX2 = 0;
                obj->velY2 = 0;
                obj->rotX = 0;
                obj->rotY = 0;
                obj->animIndex = 0;
                obj->velY = 512;
            }
        }
        break;
    case 4:
        obj->rotY += 1024;
        if ((obj->rotY >> 8) & 128) {
            obj->substate2++;
        } else {
            obj->y.w -= g_CosTable256[(obj->rotY >> 8) & 255] * obj->velY >> 4;
            if (obj->hitFlag) {
                obj->hitFlag = 0;
            }
            if (obj->scriptControl) {
                obj->substate2 = 0;
            }
        }
        break;
    case 5:
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->onFlaggedCell = 0;
        break;
    }
}

/* Choose the strip width and animation from the parent angle and movement phase. */
void x01_ChooseStripWidthAnimParent(Obj *obj) {
    s32 angle;

    switch (obj->substate2) {
    case 0:
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (sp_FadeTarget & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->boxHalfW;
                v[1].z = dx + obj->boxW;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->boxHalfW;
                v[1].x = dx + obj->boxW;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 1:
        obj->rotY = obj->parent->rotY;
        angle = (obj->rotY >> 8) & 255;
        if (angle < 96) {
            obj->boxHalfW = 3;
            obj->boxW = 3;
        } else if (angle < 160) {
            obj->boxHalfW = 4;
            obj->boxW = 3;
        } else {
            obj->boxHalfW = 4;
            obj->boxW = 4;
        }
        /* fall through */
    case 2:
        *(s16 *)&obj->actionId = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 3:
        obj->boxHalfW = 4;
        obj->boxW = 4;
        *(s16 *)&obj->actionId = 3;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 4:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 5:
        *(s16 *)&obj->actionId = 0;
        break;
    }
    obj->anim = x01_actorAnimsE[*(s16 *)&obj->actionId];
}

/* Swing around the saved position and damp the motion each cycle. */
void x01_SwingDampAroundSavedPos(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        if (obj->displayHealth) {
            if ((obj->dirFlags >> 1) & 1) {
                obj->animIndex = 768;
                obj->velX = 768;
                obj->velX2 = -24;
            } else {
                obj->animIndex = -768;
                obj->velX = -768;
                obj->velX2 = 24;
            }
            obj->timer = 3;
        } else {
            if ((obj->dirFlags >> 1) & 1) {
                obj->animIndex = 512;
                obj->velX = 512;
                obj->velX2 = -16;
            } else {
                obj->animIndex = -512;
                obj->velX = -512;
                obj->velX2 = 16;
            }
            obj->timer = 2;
        }
        obj->ceilingHitSide = 64;
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        obj->xRef->w = obj->originX + g_SinTable[(obj->rotX >> 8) & 255] * (s8)obj->ceilingHitSide * 16;
        obj->y.w = obj->originY - (s8)obj->ceilingHitSide * 65536 +
                   g_CosTable256[(obj->rotX >> 8) & 255] * (s8)obj->ceilingHitSide * 16;
        obj->rotX += obj->velX;
        obj->velX += obj->velX2;
        if (obj->velX == obj->animIndex) {
            if (--obj->timer == -1) {
                obj->substate2++;
                break;
            }
            obj->velX2 *= -1;
            obj->velX /= 2;
            obj->animIndex /= 2;
            obj->velX2 /= 2;
        } else if (obj->velX == -obj->animIndex) {
            obj->velX2 *= -1;
        }
        if (obj->scriptControl) {
            obj->substate = 1;
            obj->substate2 = 1;
            obj->velY = 832;
            obj->rotY = 0;
            obj->ceilingHitSide = 32;
            obj->brightness = 0;
            if (!g_GameState.area) {
                Sound_PlayGetChannel(66);
            } else {
                Sound_PlayGetChannel(71);
            }
        }
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        break;
    }
}

/* Initialize the strip once, then update its far end. */
void x01_InitStripUpdateFarEnd(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            obj->anim = x01_actorAnimsE[0];
            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (sp_FadeTarget & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->boxHalfW;
                v[1].z = dx + obj->boxW;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->boxHalfW;
                v[1].x = dx + obj->boxW;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Move through a vertical arc and return to the saved position. */
void x01_MoveVertArcReturnPos(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        obj->velY = 512;
        break;
    case 1:
        obj->rotY += 4;
        if (obj->rotY & 128) {
            obj->substate2++;
        } else {
            obj->y.w -= (g_CosTable256[obj->rotY & 255] * obj->velY) >> 4;
        }
        break;
    case 2:
        obj->substate = 0;
        obj->substate2 = 0;
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        break;
    }
}

/* Update the strip and select its animation from the current state. */
void x01_UpdateStripSelectAnimState(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        *(s16 *)&obj->actionId = 3;
        obj->substate2++;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (sp_FadeTarget & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->boxHalfW;
                v[1].z = dx + obj->boxW;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->boxHalfW;
                v[1].x = dx + obj->boxW;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 1:
        *(s16 *)&obj->actionId = 3;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 2:
        *(s16 *)&obj->actionId = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    }
    obj->anim = x01_actorAnimsE[*(s16 *)&obj->actionId];
}

/* Apply one cycle of vertical motion, stopping early on contact. */
void x01_ApplyOneCycleVertMotion(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        obj->velY = 512;
        obj->velY2 = -128;
        obj->timer = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->timer > 0) {
            obj->substate2 = 2;
            break;
        }
        obj->rotY += 4;
        if (!(obj->rotY & 255)) {
            obj->velY += obj->velY2;
            obj->y.w = obj->originY;
            obj->timer++;
        }
        obj->y.w += (g_CosTable256[obj->rotY & 255] * obj->velY) >> 4;
        if (obj->scriptControl == 1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->y.w = obj->originY;
        obj->xRef->w = obj->originX;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->animIndex = 0;
        obj->timer = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Clear the animation index when starting this strip. */
void x01_ClearAnimIdxStartingStrip(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        *(s16 *)&obj->actionId = 0;
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent;
            s16 dx, dy;

            obj->anim = x01_actorAnimsE[0];
            parent = obj->parent;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->xRef->h.i - obj->xRef->h.i;
            if (sp_FadeTarget & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->boxHalfW;
                v[1].z = dx + obj->boxW;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->boxHalfW;
                v[1].x = dx + obj->boxW;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->animSelect;
            Obj *parent = obj->parent;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->xRef->h.i - obj->xRef->h.i;

            if (sp_FadeTarget & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->boxHalfW;
                v[3].z = dx + obj->boxW;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->boxHalfW;
                v[3].x = dx + obj->boxW;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Rotate the linked pair near the camera and reset once both parts leave view. */
void x01_RotLinkedPairNearCam(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (g_Area) {
        case 0:
        case 1:
            obj->substate2++;
            break;
        case 2:
            obj->rotY = 2048;
            obj->substate2 = 4;
            break;
        }
        break;
    case 1:
        if (sp_CameraY >= -320 && (u32)((u16)sp_CameraX - 2851) < 149) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->rotY = (obj->rotY + 8) & 0xFFF;
        if (obj->rotY >= 1536) {
            obj->substate2++;
        }
        break;
    case 3:
        if (!obj->inView && !obj->child->inView) {
            obj->rotY = 0;
            obj->substate2 = 1;
        }
        break;
    case 4:
        break;
    }
}

/* Rotate each subtype according to area, progress and parent state. */
void x01_RotSubtypeAreaProgParent(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
#ifndef VERSION_JP
        if (!obj->subtype) {
            obj->brightness = obj->depth;
        }
#endif
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            switch (obj->substate2) {
            case 0:
                if (!g_EvSaveTheDwarves) {
                    obj->substate2 = 3;
                } else if (sp_CameraY >= -320 && (u16)(obj->xRef->h.i - sp_CameraX + 64) < 128) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY - 16) & 0xFFF;
                if (obj->rotY <= 0xC00) {
                    obj->substate2++;
                }
                break;
            case 2:
                if (!obj->inView) {
                    obj->rotY = 0;
                    obj->substate2 = 0;
                }
                break;
            }
#ifndef VERSION_JP
            obj->depth = obj->brightness - 4;
#endif
            break;
        case 1:
            x01_RotLinkedPairNearCam(obj);
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                switch (g_Area) {
                case 0:
                case 1:
                    obj->substate2++;
                    break;
                case 2:
                    obj->rotY = 0x800;
                    obj->substate2 = 4;
                    break;
                }
                break;
            case 1:
                obj->substate2 = obj->parent->substate2;
                break;
            case 2:
                obj->rotY = (obj->rotY - 8) & 0xFFF;
                if (obj->rotY <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 3:
                if (!obj->inView && !obj->parent->inView) {
                    obj->rotY = 0;
                    obj->substate2 = 1;
                }
                break;
            case 4:
                break;
            }
            break;
        case 3:
            switch (obj->substate2) {
            case 0:
                if (g_NextArea != 2 && g_TransitionActive) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY - 24) & 0xFFF;
                if (obj->rotY <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 4:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->rotY = (obj->rotY + 24) & 0xFFF;
                if (obj->rotY >= 0x600) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 5:
            switch (obj->substate2) {
            case 0:
                if (g_NextArea != 4 && g_TransitionActive) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 24) & 0xFFF;
                if (obj->rotY >= 0x600) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 6:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->rotY = (obj->rotY - 24) & 0xFFF;
                if (obj->rotY <= 0xA00) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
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

extern u16 x01_boxHalfW, x01_boxW, x01_boxHalfH, x01_boxH;


/* Initialize collision bounds and update the sprite while its progress flags permit. */
void x01_InitCollBoundsUpdateSprite(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -x01_boxHalfW;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + x01_boxW;
        top = -x01_boxHalfH;
        *(s16 *)(obj + 0x70) = top;
        height = x01_boxH;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (g_EvTheFlowerTower != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (g_X01EventPhaseB >= 4) {
        close:
            obj[4] = 3;
        } else {
#ifdef VERSION_JP
            Obj_DispatchIfVisibleMargin((Obj *)obj, 0x5C);
#else
            Obj_DispatchIfVisibleMargin((Obj *)obj, 0x92);
#endif
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        Actor_FreeProp((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void x01_SetSubtypeBoundsUpdateObj(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 subtype = obj->subtype;

        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        if (subtype == 0) {
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 68;
            obj->boxH = 96;
        } else {
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 0;
            obj->boxH = 80;
        }
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Accelerate the rotation on contact and update the offset position. */
void x01_AccelRotOnContactUpdate(Obj *obj) {
    s32 offset;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 10;
        obj->boxHalfH = 10;
        obj->boxW = 20;
        obj->boxH = 20;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            obj->substate++;
            obj->animSelect = 0;
            obj->rot = 0;
            obj->hitFlag = 0;
            /* fall through */
        case 1:
            if (Obj_DispatchIfVisibleX(obj, 96)) {
                if (obj->hitFlag) {
                    if (!obj->animSelect) {
                        Sound_PlayGetChannel(75);
                    }
                    if (obj->rot > -112) {
                        obj->rot -= obj->animSelect >> 8;
                        obj->animSelect += 16;
                    }
                }
#ifdef VERSION_JP
                offset = Math_CosScale2(((obj->rot >> 4) + 64) & 255, 410);
#else
                offset = Math_CosScale2(((obj->rot >> 4) + 64) & 255, 410) + 16;
#endif
                obj->originX = obj->xRef->h.i + offset;
                /* Store Y before reading the player depth. */
                *(s32 *)((u8 *)obj + 0x34) = obj->y.h.i + Math_SinTableScale(((obj->rot >> 4) + 64) & 255, 410);
                obj->originZ = g_PlayerZRef[1];
            }
            if (g_PlayerXRef[1] < 1340) {
                obj->substate++;
            }
            break;
        case 2:
            if (Obj_DispatchIfVisibleX(obj, 36)) {
                obj->substate = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

typedef struct SwingPoint {
    s16 x, y, z;
    s16 centerX, centerY, centerZ;
    s16 radius;
    s16 count, span;
    s16 tilt;
    s16 unk14, amplitude;
    s16 minAngle, angle, maxAngle;
    s16 speed, unk20;
} SwingPoint;

extern SwingPoint g_SwingPoints[], g_SwingPointsAlt[];

typedef struct SwingSample {
    s16 step, count, index, activeIndex, pivot;
    s16 x, y, z;
} SwingSample;

extern s16 g_SwingAngle[][17];
extern SwingPoint x01_swingInitPoints[];
/* The split names individual fields in the array of 34-byte swing points. */
extern s16 g_SwingSegCount[][17], g_SwingRadius[][17], g_SwingBaseZ[][17];
extern s16 g_SwingPointZ[][17], g_SwingBaseY[][17], g_SwingPointY[][17];
extern s16 g_SwingBaseX[][17], g_SwingActiveFlags[][17], g_SwingLastSegCount;
extern SwingSample g_SwingSampleBuf;
/* Keep the active index store ahead of the child lookup. */
extern struct { s16 index; } g_SwingSampleIdx;
extern u8 x01_flaggedSpawnEntryB[];

void x01_ComputePosArcTwoSwing(SwingSample *sample);
void x01_AdvancePtAngleRemainsLimit(Obj *obj);

/* Build a linked path across the swing points and carry the player on contact. */
void x01_BuildLinkedPathSwingPts(Obj *obj) {
    Obj *part;
    Obj *prev;
    Obj *extra;
    SwingSample *sample;
    s32 i, j;
    s16 dy;
    SVec2 start, end;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 6; i++) {
            g_SwingPoints[i] = x01_swingInitPoints[i];
        }
        sample = &g_SwingSampleBuf;
        obj->actionFlag = 16;
        obj->ceilingHitSide = 8;
        if (!obj->parent) {
            prev = obj;
            for (j = 0; j < 6; j++) {
                g_SwingPointZ[j][0] = g_SwingBaseZ[j][0];
                g_SwingPointY[j][0] = g_SwingBaseY[j][0] - Math_CosScale((u8)g_SwingAngle[j][0], g_SwingRadius[j][0]);
                g_SwingPoints[j].x = g_SwingBaseX[j][0] + Math_SinScale((u8)g_SwingAngle[j][0], g_SwingRadius[j][0]);
                for (i = 0; i < g_SwingSegCount[j][0]; i++) {
                    if (i == 0 && j == 0) {
                        obj->drawMode = 17;
                        obj->variant = 0;
                        obj->depth = 0;
                        obj->active = 2;
                        sample->step = 0;
                        sample->count = g_SwingPoints[0].count;
                        sample->index = 0;
                        sample->activeIndex = -1;
                        sample->pivot = 0;
                        x01_ComputePosArcTwoSwing(sample);
                        obj->x.w = (g_SwingPoints[0].z + sample->z) << 16;
                        obj->y.w = (g_SwingPoints[0].y + sample->y) << 16;
                        obj->z.w = (g_SwingPoints[0].x + sample->x) << 16;
                        obj->animSelect = g_SwingPoints[0].y + sample->y;
                        obj->workA = g_SwingPoints[0].y + sample->y;
                        obj->workB = 0;
                        obj->workC = 0;
                        *(u16 *)&obj->pantsType = 0xFFFF;
                    } else {
                        part = Actor_AllocProp();
                        if (part) {
                            s32 data = *(s32 *)((u8 *)obj + 0xA0);
                            part->dispatchList = 4;
                            part->active = 1;
                            part->type = OBJ_PROP_X01_SWING_PATH;
                            part->interactFlag = 0;
                            part->brightness = 0;
                            part->subtype = j;
                            part->variant = i;
                            part->dirFlags = 0;
                            part->drawMode = 17;
                            part->depth = 0;
                            *(s32 *)((u8 *)part + 0xA0) = data;
                            sample->step = i;
                            sample->count = g_SwingSegCount[j][0];
                            sample->index = j;
                            sample->activeIndex = -1;
                            sample->pivot = 0;
                            x01_ComputePosArcTwoSwing(sample);
                            part->x.w = (g_SwingPointZ[j][0] + sample->z) << 16;
                            part->y.w = (g_SwingPointY[j][0] + sample->y) << 16;
                            part->z.w = (g_SwingPoints[j].x + sample->x) << 16;
                            part->parent = prev;
                            prev->child = part;
                            prev = part;
                            part->animSelect = g_SwingPointY[j][0] + sample->y;
                            part->workA = g_SwingPointY[j][0] + sample->y;
                            part->workB = 0;
                            part->workC = 0;
                            *(s16 *)part->padBC = part->x.h.i;
                            *(s16 *)&part->groundAttr = part->y.h.i;
                            *(s16 *)((u8 *)part + 0xC0) = part->z.h.i;
                        }
                        /* The original assumes the last allocation succeeded here. */
                        if (j == 3 && i == g_SwingLastSegCount - 1) {
                            extra = Stage_SpawnFlaggedEntry(x01_flaggedSpawnEntryB);
                            if (extra) {
                                extra->active = 1;
                                extra->x.w = part->x.w;
                                extra->y.w = part->y.w;
                                extra->z.w = part->z.w;
                                extra->parent = part;
                            }
                        }
                    }
                }
            }
            part->child = NULL;
        }
        obj->state++;
        break;
    case 1:
        sample = &g_SwingSampleBuf;
        if (!obj->parent) {
            g_SwingSampleIdx.index = -1;
            for (part = obj->child; part; part = part->child) {
                if ((part->hitFlag || (part->subtype >= 4 && g_PlayerXRef[1] >= 1456)) &&
                    part->variant >= 3 && g_SwingSegCount[part->subtype][0] - part->variant >= 4) {
                    sample->activeIndex = part->subtype;
                    if (sample->activeIndex != *(u16 *)&obj->pantsType) {
                        s32 k;
                        for (k = 5 * sizeof(SwingPoint); k >= 0; k -= sizeof(SwingPoint)) {
                            *(s16 *)((u8 *)g_SwingActiveFlags + k) = 1;
                        }
                    }
                    sample->pivot = part->variant;
                    x01_AdvancePtAngleRemainsLimit(part);
                    break;
                }
            }
            *(u16 *)&obj->pantsType = sample->activeIndex;
        }
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
#else
        Obj_DispatchIfVisibleX(obj, 160);
        if (obj->inView) {
            if (!Obj_IsVisible(obj)) {
                obj->inView = 0;
            }
            if (obj->inView) {
#endif
                sample->step = obj->variant;
                sample->count = g_SwingSegCount[obj->subtype][0];
                sample->index = obj->subtype;
                x01_ComputePosArcTwoSwing(sample);
                obj->workA = g_SwingPointY[obj->subtype][0] + sample->y;
                if (obj->animSelect != obj->workA) {
                    obj->animSelect += (obj->workA - obj->animSelect) >> 2;
                }
                obj->xRef->w = (g_SwingPoints[obj->subtype].x + sample->x) << 16;
                obj->y.w = obj->animSelect << 16;
                /* Reuse the loop counter to keep the X delta across the sound call. */
                i = (u16)obj->xRef->h.i - *(u16 *)obj->padBC;
                dy = obj->y.h.i - *(s16 *)&obj->groundAttr;
                *(s16 *)obj->padBC = obj->xRef->h.i;
                *(s16 *)&obj->groundAttr = obj->y.h.i;
                if (sample->activeIndex != -1 && obj->subtype == sample->activeIndex) {
                    if (obj->hitFlag) {
                        if (!*(u16 *)&obj->workB) {
                            (*(u16 *)&obj->workB)++;
                            if (!obj->workC) {
                                Sound_PlayGetChannel(77);
                            } else {
                                Sound_PlayGetChannel(78);
                            }
                            obj->workC ^= 1;
                        }
                        if (!g_PlayerGroundState) {
                            /* The X store must precede the Y load. */
                            *(s16 *)((u8 *)g_PlayerXRef + 2) += i;
                            g_PlayerY += dy;
                        }
                        obj->hitFlag = 0;
                    } else {
                        obj->workB = 0;
                    }
                }
                start.x = obj->xRef->h.i;
                start.y = obj->y.h.i;
                part = obj->child;
                if (part) {
                    end.x = part->xRef->h.i;
                    end.y = part->y.h.i;
                } else {
                    end.x = obj->xRef->h.i + 16;
                    end.y = obj->y.h.i;
                }
                obj->rot = Math_AngleBetween(start, end) << 4;
                obj->originX = end.x;
                obj->originY = end.y;
                obj->boxHalfW = 0;
                obj->boxHalfH = start.y - end.y;
                if (obj->boxHalfH < 0) {
                    obj->boxHalfH = 0;
                }
                obj->boxW = end.x - start.x;
                obj->boxH = end.y - start.y + 12;
                if (obj->boxH < 12) {
                    obj->boxH = obj->boxHalfH + 12;
                }
            }
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Compute a position along the arc between two swing points. */
void x01_ComputePosArcTwoSwing(SwingSample *sample) {
    SwingPoint *point = &g_SwingPoints[sample->index];
    s32 step = sample->step;
    s32 scale = (sample->count - step) * point->unk20 / sample->count;
    s16 xDelta = sample->step * point->span / sample->count;
    s16 yDelta = sample->step * point->span * (100 - scale) / 100 / sample->count;
    s16 dy = (g_SwingPoints + 1)[sample->index].y - point->y;
    s16 dx = (g_SwingPoints + 1)[sample->index].x - point->x;
    s16 angle = (2048 - point->span) / 2;
    s16 offset;
    s16 phase;
    s16 xAngle = angle + xDelta;
    s16 yAngle = angle + yDelta;

    dx = (dx << 12) / rcos(angle);
    sample->x = (rcos(angle) - rcos(xAngle)) * (dx / 2) / 4096;
    offset = -((rsin(angle) - rsin(yAngle)) * (dx / 2) / 4096);
    if (sample->activeIndex == sample->index) {
        if (sample->step < sample->pivot) {
            phase = (sample->step - sample->pivot) * 64 / sample->pivot;
        } else {
            phase = (sample->step - sample->pivot) * 64 / (sample->count - sample->pivot);
        }
        offset += Math_CosScale2(phase & 255, point->amplitude);
    }
    sample->y = sample->step * dy / sample->count + offset * point->tilt / 100;
    sample->z = 0;
}

/* Negate the selected table angle and wrap it to 12 bits. */
s32 x01_NegateTableAngle(s32 index) {
    return -g_SwingAngle[index][0] & 0xFFF;
}

/* Advance each point while its angle remains within the corresponding limit. */
void x01_AdvancePtAngleRemainsLimit(Obj *obj) {
    SwingPoint *point = &g_SwingPoints[obj->subtype];

    if (point->angle < point->maxAngle) {
        if (point->speed == 1) {
            Sound_PlayGetChannel(75);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle += point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
    point = &g_SwingPointsAlt[obj->subtype];
    if (point->angle > point->minAngle) {
        if (point->speed == 1) {
            Sound_PlayGetChannel(76);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle -= point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
}

extern void *x01_effectAnimsA[];

/* Build a vertical chain of nineteen objects and link each to its neighbors. */
void x01_BuildVertChainNineteenObjs(Obj *obj) {
    Obj *parts[19];
    Obj *prev;
    Obj *part;
    s32 i;

    switch (obj->state) {
    case 0:
        if (!obj->subtype) {
            parts[0] = obj;
            for (i = 1; i < 19; i++) {
                prev = Actor_AllocProp();
                if (!prev) {
                    break;
                }
                parts[i] = prev;
            }
            /* The original sorts all entries even on an early allocation failure. */
            Sort_U32Insertion(19, (u32 *)parts);
            obj = parts[0];
            obj->boxHalfW = 4;
            obj->boxW = 8;
            obj->boxHalfH = 10;
            obj->boxH = 20;
            obj->tpage = 10;
            obj->renderFlags = 0;
            obj->model = sp_StageSpriteModels[0];
            obj->variant = 0;
            obj->anim = x01_effectAnimsA[0];
            *(s16 *)&obj->actionId = 0;
            obj->rot = 0;
            obj->state++;
            prev = obj;
            for (i = 1; i < 19; i++) {
                part = parts[i];
                part->active = 1;
                part->type = 16;
                part->dirFlags = 1;
                part->subtype = 1;
                *(s16 *)&part->actionId = i;
                part->variant = i % 4;
                part->drawMode = prev->drawMode;
                part->model = sp_StageSpriteModels[0];
                part->anim = x01_effectAnimsA[obj->variant];
                part->tpage = prev->tpage;
                part->boxHalfW = 4;
                part->boxW = 8;
                part->boxHalfH = 10;
                part->boxH = 20;
                part->renderFlags = 0;
                part->rot = 0;
                part->originX = 0;
                part->originY = 16 << 16;
                part->originZ = 0;
                part->xRef->w = prev->xRef->w + part->originX;
                part->y.w = prev->y.w + part->originY;
                part->xRef2->w = prev->xRef2->w + part->originZ;
                part->parent = prev;
                prev->child = part;
                prev = part;
            }
            part->child = NULL;
        } else {
            obj->state++;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 g_AreaTransitionState, g_EvSourceOfEvilMagic;
/* This alias of g_GameState.x01SwitchFlags keeps the two first-visit stores distinct. */
extern u8 g_X01SwitchFlags[];

/* Start an interaction and remember whether the selected event has run. */
void x01_StartInteractRememberEventRun(Obj *obj) {
    u8 state = obj->state;
    u8 step;

    switch (state) {
    case 0:
        if (g_EvLookAndSee < 2) {
            obj->state = 2;
            break;
        }
        obj->x.w = 4178 << 16;
        obj->y.w = -1773 * 65536;
        obj->z.w = 1344 << 16;
#ifdef VERSION_JP
        obj->active = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->hitFlag = 0;
#else
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 24;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->active = 1;
        obj->hitFlag = 0;
#endif
        obj->state++;
        if (obj->subtype == 1) {
            obj->substate = 1;
        } else {
            obj->substate = 0;
        }
        obj->substate2 = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        step = obj->substate;
        switch (step) {
        case 0:
#ifdef VERSION_JP
            if (obj->hitFlag) {
#else
            if (g_PlayerControlMode == 1 && obj->hitFlag && (sp_PadPressed & 16)) {
#endif
                obj->substate = step + 1;
                obj->substate2 = 0;
                obj->hitFlag = 0;
            }
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                Seq_PrepareStage(1);
#ifdef VERSION_JP
                g_PlayerState = 5;
                g_PlayerSubstate = 98;
                g_InputLocked = 1;
                g_AreaTransitionState = 3;
#else
                g_InputLocked = 1;
                g_AreaTransitionState = 3;
#endif
                obj->substate2++;
                /* fall through */
            case 1:
                if (g_AreaTransitionState == 1) {
                    Sound_StopAll();
                    sp_MainState = 1;
#ifdef VERSION_JP
                    if (g_EvSourceOfEvilMagic) {
                        sp_MovieId = 8;
                    } else {
                        sp_MovieId = 5;
                    }
#else
                    if (g_EvSourceOfEvilMagic) {
                        sp_MovieId = 8;
                        if (!g_GameState.x01SwitchFlags[1]) {
                            sp_AreaExitRequest = 0;
                            g_X01SwitchFlags[1] = 1;
                        } else {
                            sp_AreaExitRequest = 1;
                        }
                    } else {
                        sp_MovieId = 5;
                        if (!g_GameState.x01SwitchFlags[0]) {
                            sp_AreaExitRequest = 0;
                            g_X01SwitchFlags[0] = 1;
                        } else {
                            sp_AreaExitRequest = 1;
                        }
                    }
#endif
                    sp_FadeLevel = 2;
                    Thread_Open(1, Movie_Thread);
                    obj->substate++;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                g_AreaTransitionState = 4;
                Seq_StartStageDefault();
                obj->substate2++;
                /* fall through */
            case 1:
                if (!g_AreaTransitionState) {
                    g_PlayerMoveSpeed = 0;
#ifdef VERSION_JP
                    g_PlayerState = 1;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
#endif
                    g_InputLocked = 0;
                    Audio_InvalidateAndRestart(22, 0);
                    obj->substate = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* The wider variant uses only the signed low byte of the initial facing. */
void x01_WiderVariantUsesSignedLow(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        obj->boxHalfW = 118;
        obj->boxW = 238;
        obj->boxHalfH = 4;
        obj->boxH = 8;
        obj->drawMode = 17;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->limitY = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->originZ = (s8)obj->dirFlags * 4096;
        obj->dirFlags = 2;
        obj->hitFlag = 0;
        obj->state++;
        break;
    case 1:
        obj->boxHalfW = 118;
        obj->boxW = 236;
        obj->boxHalfH = 4;
        obj->boxH = 8;
        obj->drawMode = 17;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->originZ = obj->dirFlags * 4096;
        obj->dirFlags = 2;
        obj->hitFlag = 0;
        obj->state++;
        break;
    }
}

/* Tilt under contact, then slow to a stop when the center is unloaded. */
void x01_TiltContactSlowStopCenter(Obj *obj) {
    s16 speed;

    obj->dirFlags = 2;
    if (obj->hitFlag) {
        obj->hitFlag = 0;
        if ((u16)(obj->velX2 + 8) < 16) {
            obj->dirFlags = 2;
        } else {
            obj->dirFlags = 0;
            if (obj->velX2 < 0) {
                obj->dirFlags = 1;
            }
        }
    }
    switch (obj->dirFlags) {
    case 0:
        speed = obj->velX - 10;
        obj->velX = speed - (obj->velX2 >> 1);
        if (obj->velX < -1536) {
            obj->velX = -1536;
        }
        break;
    case 1:
        speed = obj->velX + 10;
        obj->velX = speed - (obj->velX2 >> 1);
        if (obj->velX > 1536) {
            obj->velX = 1536;
        }
        break;
    case 2:
        if (obj->velX) {
            if (obj->velX > 0) {
                obj->velX -= 16;
                if (obj->velX < 0) {
                    obj->velX = 0;
                }
            } else {
                obj->velX += 16;
                if (obj->velX > 0) {
                    obj->velX = 0;
                }
            }
        }
        break;
    }
    switch (obj->subtype) {
    case 0:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > 0x38E00) {
                obj->originZ = 0x38E00;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < -0x38E00) {
                obj->originZ = -0x38E00;
                obj->velX = 0;
            }
        }
        break;
    case 1:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > 0x80000) {
                obj->originZ = 0x80000;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < 0) {
                obj->originZ = 0;
                obj->velX = 0;
            }
        }
        break;
    }
    obj->rot = (obj->originZ >> 8) & 4095;
}

extern struct SpawnDesc x01_spawnDescA;

/* Initialize the wide object and advance its rotation during the event. */
void x01_InitWideObjAdvanceRot(Obj *obj) {
    Fix32 position[3];
    u8 state = obj->state;

    switch (state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->boxHalfW = 118;
            obj->boxW = 238;
            obj->boxHalfH = 4;
            obj->boxH = 8;
            obj->drawMode = 17;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->limitY = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->originZ = (s8)obj->dirFlags * 4096;
            obj->dirFlags = 2;
            obj->hitFlag = 0;
            obj->state++;
            break;
        case 1:
            obj->boxHalfW = 118;
            obj->boxW = 236;
            obj->boxHalfH = 4;
            obj->boxH = 8;
            obj->drawMode = 17;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->originZ = obj->dirFlags * 4096;
            obj->dirFlags = 2;
            obj->hitFlag = 0;
            obj->state++;
            break;
        }
        if (obj->variant && g_GameState.flagDirtyMirrorState == 4) {
            position[0].h.i = obj->xRef->h.i;
            position[1].h.i = obj->y.h.i - 24;
            position[2].h.i = obj->xRef2->h.i;
            Obj_SpawnFromDesc(&x01_spawnDescA, (s32)position, 1, 0, 0);
        }
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 120);
        if (!obj->variant) {
            if (!g_EventLocked) {
                x01_TiltContactSlowStopCenter(obj);
            }
            break;
        }
        switch (obj->substate) {
        case 0:
            x01_TiltContactSlowStopCenter(obj);
            if (g_GameState.flagDirtyMirrorState == 1) {
                obj->rot = 0;
                obj->velX = 0;
                obj->originZ = 0;
                obj->hitFlag = 0;
                obj->substate++;
            }
            break;
        case 1:
            if (g_GameState.flagDirtyMirrorState >= 2) {
                obj->originZ += 64;
                if (obj->originZ > 910) {
                    obj->originZ = 910;
                }
                obj->rot = obj->originZ & 4095;
                if (obj->rot >= 512) {
                    g_GameState.flagDirtyMirrorState = 3;
                    obj->substate++;
                }
            }
            break;
        case 2:
            obj->originZ += 32;
            if (obj->originZ > 910) {
                obj->originZ = 910;
            }
            obj->rot = obj->originZ & 4095;
            if (g_GameState.flagDirtyMirrorState == 4) {
                obj->rot = 0;
                obj->velX = 0;
                obj->originZ = 0;
                obj->substate = 0;
                obj->hitFlag = 0;
                obj->variant = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern s16 x01_subtypeBounds[][2], x01_subtypeOriginZ[], x01_jumpVelY[];

/* Start a swing on contact and attenuate its rotation over 48 ticks. */
void x01_StartSwingOnContactAttenuate(Obj *obj) {
    u8 state = obj->state;
    s16 radius;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->boxHalfW = 12;
        obj->boxW = 24;
        bounds = x01_subtypeBounds[obj->subtype];
        obj->boxHalfH = *bounds++;
        obj->boxH = *bounds;
        obj->state++;
        obj->originZ = x01_subtypeOriginZ[obj->subtype];
        obj->originY = obj->y.h.i - 24;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->onFlaggedCell = 0;
        obj->active = 3;
        obj->depth = 4;
        break;
    case 1:
        if (obj->boxHalfW > obj->boxHalfH) {
            radius = obj->boxHalfW + 32;
        } else {
            radius = obj->boxHalfH + 32;
        }
        if (g_EventLocked) {
            Obj_DispatchIfVisibleMargin(obj, radius);
            break;
        }
        Obj_DispatchIfVisibleMargin(obj, radius);
        if (!obj->substate) {
            if (obj->active == 1) {
                obj->active = 3;
            }
            if (!obj->child) {
                obj->active = 1;
                obj->substate++;
            }
        }
        switch (obj->substate2) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->velX2 = 128;
                if (obj->dirFlags & 1) {
                    obj->velX2 = 0;
                }
                obj->onFlaggedCell = 0;
                obj->timer = 0;
                obj->substate2++;
                obj->velY2 = x01_jumpVelY[0];
            }
            break;
        case 1:
            if (obj->onFlaggedCell) {
                if (obj->dirFlags & 1) {
                    if ((u8)(obj->velX2 - 64) < 128) {
                        obj->velX2 = (~obj->velX2 - 127) & 255;
                    }
                } else {
                    if ((u8)(obj->velX2 - 64) > 128) {
                        obj->velX2 = (~obj->velX2 - 127) & 255;
                    }
                }
                obj->onFlaggedCell = 0;
                obj->timer = ((obj->velX2 >> 4) & 15) - 15;
            }
            obj->velX2 = (obj->velX2 + 16) & 255;
            obj->velX = g_SinTable[obj->velX2];
            obj->rot = (obj->velX >> obj->velY2) & 4095;
            if (++obj->timer == 48) {
                obj->rot = 0;
                obj->substate2--;
            }
            if (obj->timer < 0) {
                obj->velY2 = x01_jumpVelY[0];
            } else {
                obj->velY2 = x01_jumpVelY[(obj->timer >> 3) & 15];
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

void x01_BendStripContactPtDamp(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void x01_ClearEntryFlagsUpdateObj(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->state) {
    case 0:
#ifdef VERSION_JP
        {
            u8 *p = *(u8 **)((u8 *)obj + 0xA0);

            p += 4;
            count = *(u16 *)p;
            p += 4;
            do {
                *(s16 *)(p + 34) = 0;
                p += 52;
            } while (--count);
        }
#else
        flags = &obj->actionFlag;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
#endif
        obj->onFlaggedCell = 0;
        obj->brightness = 0;
        obj->scriptControl = 0;
        obj->velY = 0;
        obj->originY = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        if (sp_CamPosX < 1200) {
            obj->inView = 1;
            ObjList4_Push(obj);
        }
        x01_BendStripContactPtDamp(obj, (s16)(sp_CameraX - obj->x.h.i) >> 4);
        obj->onFlaggedCell = 0;
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
