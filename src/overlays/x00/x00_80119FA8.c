#include "common.h"

extern u8 g_EvTaleOfEvilPigs;

/* Count down the event and restore the player's movement state. */
void x00_CountDownEventRestorePlayers(Obj *obj) {
    switch (obj->substate) {
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            obj->timer = 240;
            obj->substate2++;
            /* fall through */
        case 1:
            obj->originY++;
            if (--obj->timer == 0) {
                u8 *state;

                obj->substate = 2;
                obj->substate2 = 0;
                state = &g_PlayerState;
                if (*state != 1) {
                    g_PlayerDirFlags = 0;
                    *state = 1;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_InputLocked = 0;
                }
            }
            break;
        }
        break;
    case 5:
        if (g_EvTaleOfEvilPigs == 255 && g_PlayerY >= -199 && g_Player.hitFlag && g_PlayerState != 1) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 6:
        obj->originY = 84;
        break;
    }
}

extern void *x00_actorAnimsD[];

/* Position the sprite relative to the camera and cycle the palettes for types 1 and 3. */
void x00_PosSpriteRelCamCycle(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->renderFlags = 0x80;
        obj->dirFlags = 1;
        obj->tpage = 11;
        obj->drawMode = 7;
        obj->z.h.i = 200;
        obj->depth = 0;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->anim = x00_actorAnimsD[0];
            break;
        case 1:
            obj->renderFlags = 1;
            obj->anim = x00_actorAnimsD[1];
            obj->timer = 10;
            obj->timer2 = 0;
            break;
        case 2:
            obj->anim = x00_actorAnimsD[2 + obj->variant];
            break;
        case 3:
            obj->renderFlags = 0x81;
            obj->anim = x00_actorAnimsD[5];
            obj->timer = 10;
            obj->timer2 = 0;
            break;
        case 4:
            obj->anim = x00_actorAnimsD[6];
            obj->tpage = 9;
            obj->renderFlags = 0;
            obj->timer = 10;
            obj->timer2 = 0;
            obj->dirFlags = 1;
            obj->substate2 = 0;
            break;
        case 5:
            obj->anim = x00_actorAnimsD[7];
            obj->z.h.i = 0;
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            obj->depth = 10;
            break;
        case 6:
            obj->z.h.i = 0;
            obj->anim = x00_actorAnimsD[8];
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            obj->depth = 10;
            break;
        case 7:
            obj->anim = x00_actorAnimsD[9];
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            break;
        }
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->inView = 1;
        /* Finish the X update before loading the Y offset. */
        do {
            obj->x.h.i = obj->originX - sp_ViewLeft;
        } while (0);
        obj->y.h.i = obj->originY - sp_ViewBottom;
        ObjList3_Push(obj);
        switch (obj->subtype) {
        case 1:
            if (--obj->timer == 0) {
                obj->timer = 10;
                obj->timer2 ^= 1;
                obj->clut = GetClut(208, 493 + obj->timer2);
            }
            break;
        case 3:
            if (--obj->timer == 0) {
                obj->timer = 10;
                obj->timer2 ^= 1;
                obj->clut = GetClut(224, 493 + obj->timer2);
            }
            break;
        case 4:
            x00_CountDownEventRestorePlayers(obj);
            break;
        }
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x00_stageAnimD;

/* Animate the enlarged sprite until its timer expires or it leaves view. */
void x00_AnimLargeSpriteTimerExpires(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->drawMode = 1;
        obj->scale = 0x1400;
        obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->tpage = 12;
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 0;
        obj->anim = x00_stageAnimD;
        Anim_ReloadCountdown(obj);
        obj->timer = 60;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
            if (--obj->timer == -1) obj->state = 3;
        } else {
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

extern void *x00_npcAnimE;

/* Initialize the sprite in two steps, then update or release it. */
void x00_InitSpriteInTwoSteps(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s32 substate = obj->substate;

        switch (substate) {
        case 0: {
            u32 model = sp_AuxSpriteModel2;
            void *animation = x00_npcAnimE;
            u8 next = ((volatile Obj *)obj)->substate;

            obj->tpage = 1;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->onFlaggedCell = 0;
            obj->depth = 5;
            obj->dirFlags = 0;
            obj->model = model;
            obj->anim = animation;
            obj->substate = next + 1;
            break;
        }
        case 1:
            obj->state = state + 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            break;
        }
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern s16 x00_subtypeClutX[], x00_subtypeEnabled[], x00_subtypeClutAux[];
extern void **x00_subtypeAnimPtrs[];

/* Decode the subtype palette, scale and angle, then update its display. */
void x00_DecodeSubtypePalScaleAngle(Obj *obj) {
    u8 scale, angle;
    s32 offset;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 7;
        obj->renderFlags = 0;
        if (x00_subtypeEnabled[obj->subtype]) {
            obj->renderFlags = 1;
            obj->clut = GetClut(x00_subtypeClutX[obj->subtype], x00_subtypeEnabled[obj->subtype] + obj->variant);
        }
        obj->model = sp_StageSpriteModels[4];
        obj->anim = *x00_subtypeAnimPtrs[obj->subtype];
        /* Volatile stores keep the scale adjustment in each branch. */
        scale = *(u8 *)&obj->boxHalfW >> 4;
        if (scale < 12) {
            obj->scale = 4096 + (scale << 10);
            *(volatile s16 *)&obj->animIndex = (u8)scale;
        } else {
            obj->scale = 4096 - ((scale - 11) << 9);
            *(volatile s16 *)&obj->animIndex = -((scale - 11) >> 1);
        }
        angle = *(u8 *)&obj->boxHalfW & 15;
        if (angle < 8) obj->rot = angle << 2;
        else obj->rot = (-((angle - 7) << 5) / 8) & 255;
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, (s16)(obj->animIndex * 24 + 64));
#else
        offset = obj->animIndex << 5;
        Obj_DispatchIfVisibleMargin(obj, (s16)(x00_subtypeClutAux[obj->subtype] + offset));
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#ifndef VERSION_JP
/* Open the event message, wait for it to finish and release the task. */
void x00_OpenEventMsgWaitFinish(Obj *obj) {
    Obj **message = (Obj **)&obj->dispatchList;

    switch (obj->substate) {
    case 0:
        if (obj->inView) obj->substate++;
        else obj->substate = 2;
        break;
    case 1:
        if (!g_PlayerTempFlags[3]) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 0;
            obj->substate++;
        }
        break;
    case 2:
        obj->substate++;
        *message = Text_CreateAtPos(10, 0, 100, 236);
        break;
    case 3:
        if ((*message)->state == 2) {
            (*message)->state = 3;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            ObjPool10_Free((s32 *)obj);
        }
        break;
    }
}
#endif

extern s16 x00_controlTextIds[];

/* Display the indexed message on the side away from the player. */
void x00_DispIdxMsgOnSide(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        if (sp_CameraX > sp_ViewLeft + 160) obj->x.h.i = 80;
        else obj->x.h.i = 240;
        if (sp_CameraY > sp_ViewY[0] - 120) obj->y.h.i = 120;
        else obj->y.h.i = 216;
        obj->parent = Text_CreateAtPos(9, x00_controlTextIds[g_ControlScheme], obj->x.h.i, obj->y.h.i);
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_HudHidden = 0;
            Actor_FreeEffect(obj);
        }
        break;
    }
}

/* Use message zero for the first event stage, otherwise use the indexed message. */
void x00_UseMsgZeroFirstEvent(Obj *obj) {
    if (g_X00NpcProgressB == 1) {
        switch (obj->substate) {
        case 0:
            obj->substate++;
            if (sp_CameraX > sp_ViewLeft + 160) obj->x.h.i = 80;
            else obj->x.h.i = 240;
            if (sp_CameraY > sp_ViewY[0] - 120) obj->y.h.i = 120;
            else obj->y.h.i = 216;
            obj->parent = Text_CreateAtPos(9, 0, obj->x.h.i, obj->y.h.i);
            break;
        case 1:
            if (obj->parent->state == 2) {
                obj->parent->state = 3;
                g_InputLocked = 0;
                g_HudHidden = 0;
                Actor_FreeEffect(obj);
            }
            break;
        }
    } else {
        x00_DispIdxMsgOnSide(obj);
    }
}

extern void *x00_variantAnimsA[];

/* Initialize the sprite when its event flag permits, update it, or release it. */
void x00_InitSpriteEventFlagPermits(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_EvICantSwim != 0xFF) {
            obj->state = 3;
        } else {
            u32 model;
            u8 variant;

            obj->state = state + 1;
            obj->tpage = 8;
            model = sp_StageSpriteModels[0];
            variant = obj->variant;
            obj->renderFlags = 0;
            obj->model = model;
            obj->anim = x00_variantAnimsA[variant];
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern s8 x00_swingSinIndices[], x00_swingFrameOffsets[], x00_swingTimers[];
extern s8 x00_swingActionFrames[][12], x00_swingScaleTable[][12], x00_swingActions[][12];
extern u8 *x00_swingBounds[];
extern Pair16 x00_swingChildX[], x00_swingChildY[];

typedef struct {
    u16 action, pad, frame, padA;
    u16 timer, index;
    s32 padC, dx, dy, dz;
} X00Swing;

#define SWING(part) ((X00Swing *)&(part)->animSelect)

/* Swing linked objects through a table of angles, restarting the motion on contact. */
void x00_SwingLinkedObjsTblAngles(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    Obj *part, *child;
    u8 *bounds;
    s32 x, y, z, index;
    s32 update;
    /* Keep the update test and link traversal in v0 instead of using saved registers. */
    register Obj *next asm("v0");
    register s32 start asm("v0");
    s8 offset;

    switch (obj->state) {
    case 0:
        if (!obj->parent) {
            part = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            SWING(obj)->timer = 0;
            SWING(obj)->index = 0;
            SWING(obj)->dx = 0;
            SWING(obj)->dy = 0;
            SWING(obj)->dz = 0;
            bounds = x00_swingBounds[obj->subtype];
            for (;;) {
                part->animTimer = index++;
                part->moveTable = obj;
                part->onFlaggedCell = 0;
                part->hitFlag = 0;
                SWING(part)->action = 0;
                SWING(part)->frame = 105;
                part->boxHalfW = *bounds++;
                part->boxW = *bounds++;
                part->boxHalfH = *bounds++;
                part->boxH = *bounds++;
                part->rotX = 4096;
                part->rotY = 4096;
                part->rot = 4096;
                if (!part->child && (obj->subtype < 2 || obj->subtype == 3)) {
                    child = Actor_AllocEnemy();
                    if (child) {
                        child->active = 1;
                        child->texSlot = obj->texSlot;
                        child->type = OBJ_ENEMY_STAGE_CONTACT;
                        if (obj->subtype == 3) child->subtype = 7;
                        else child->subtype = 2;
                        child->dirFlags = 1;
                        child->variant = 0;
                        child->x.w = x00_swingChildX[obj->subtype].dx * 65536;
                        child->y.w = x00_swingChildY[obj->subtype].dx * 65536;
                        child->z.w = obj->xRef2->w;
                        child->child = part;
                    }
                }
                part = part->child;
                if (!part) break;
                SWING(part)->dx = part->x.w - x;
                SWING(part)->dy = part->y.w - y;
                SWING(part)->dz = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
            }
        }
        obj->state++;
        break;
    case 1:
        if (!obj->parent) {
            if (SWING(obj)->timer && --SWING(obj)->timer == 0) {
                SWING(obj)->timer = x00_swingTimers[SWING(obj)->index++];
                Sound_PlayGetChannel(45);
            }
            update = 0;
            if (obj->hitFlag == 1) {
                update = 1;
                SWING(obj)->action = 1;
                SWING(obj)->timer = 1;
                SWING(obj)->index = 0;
            }
            if (obj->onFlaggedCell == 1) {
                update = 1;
                SWING(obj)->action = x00_swingActions[obj->subtype][obj->brightness];
                SWING(obj)->timer = 1;
                SWING(obj)->index = 0;
            }
            part = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            matrix.t[0] = 0;
            matrix.t[1] = 0;
            matrix.t[2] = 0;
            for (;;) {
                start = update;
                if (start) {
                    SWING(part)->action = SWING(obj)->action;
                    SWING(part)->frame = x00_swingActionFrames[SWING(part)->action][index + x00_swingFrameOffsets[obj->subtype]];
                }
                rotation[0] = 0;
                rotation[1] = 0;
                if (obj->dirFlags == 0) {
                    rotation[2] = 4096 - g_SinTable[x00_swingSinIndices[SWING(part)->frame]] /
                                  x00_swingScaleTable[SWING(part)->action][index + x00_swingFrameOffsets[obj->subtype]];
                } else {
                    rotation[2] = g_SinTable[x00_swingSinIndices[SWING(part)->frame]] /
                                  x00_swingScaleTable[SWING(part)->action][index + x00_swingFrameOffsets[obj->subtype]];
                }
                RotMatrix(rotation, &matrix);
                if (!part->child) {
                    part->rotX = rotation[0];
                    part->rotY = rotation[1];
                    part->rot = rotation[2] * 2 - 4096;
                }
                in[0] = SWING(part)->dx;
                in[1] = SWING(part)->dy;
                in[2] = SWING(part)->dz;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                part->x.w = x;
                part->z.w = z;
                if (!part->child) {
                    offset = x00_swingSinIndices[SWING(part)->frame];
                    if (offset < 0) part->y.w = y + (s8)(offset / 10) * 65536;
                    else part->y.w = y - (s8)(offset / 10) * 65536;
                } else {
                    part->y.w = y;
                }
                next = part->child;
                if (!next) break;
                part = next;
                if (x00_swingSinIndices[++SWING(part)->frame] == 127) {
                    SWING(part)->frame--;
                    SWING(part)->action = 0;
                }
                index++;
            }
        }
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

#undef SWING

/* Use the x00 motion declaration. Other overlays use Pair16 for the same symbol. */
extern u8 g_MoveTableBounceA[];
/* This address has a different function in x09. */
extern void x00_SpawnTwoCounterSprites(s16 mode, s16 x, s16 y, s16 z);

extern s8 x00_swayDivOffsets[], x00_swayInitPitchDivs[], x00_swayPitchDivs[], x00_swayRollDivs[];

typedef struct {
    s8 *pitchDiv, *rollDiv;
    u16 pitchAmp, rollAmp, pitch, roll, contact;
} X00Sway;

#define SWAY(part) ((X00Sway *)((u8 *)(part) + 0xC0))

/* Start a two-axis swing from tip contact and damp it while rotating the links. */
void x00_ChainSwing(Obj *obj) {
    GteMatrix matrix;
    s32 in[4], out[4];
    s16 rotation[4];
    Obj *part, *prev;
    s32 x, y, z, update, index;
    s8 *pitchDiv, *rollDiv;
    X00Sway *sway;

    switch (obj->state) {
    case 0:
        if (!obj->parent) {
            part = obj;
            prev = obj;
            index = 0;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            obj->timer = 0;
            obj->originX = 0;
            obj->originY = 0;
            obj->originZ = 0;
            SWAY(obj)->contact = 0;
            for (;;) {
                part->animTimer = index++;
                part->moveTable = g_MoveTableBounceA;
                part->onFlaggedCell = 0;
                part->hitFlag = 0;
                part->animSelect = 0;
                part->workA = 0;
                part->workB = 0;
                part->workC = 0;
                *(u16 *)part->padBC = 128;
                *(u16 *)&part->groundAttr = 128;
                SWAY(part)->pitchDiv = x00_swayInitPitchDivs + x00_swayDivOffsets[obj->subtype];
                SWAY(part)->rollDiv = x00_swayInitPitchDivs + x00_swayDivOffsets[obj->subtype];
                SWAY(part)->pitchAmp = 0;
                SWAY(part)->rollAmp = 0;
                SWAY(part)->pitch = 0;
                SWAY(part)->roll = 0;
                part->rotX = 4096;
                part->rotY = 4096;
                part->rot = 4096;
#ifndef VERSION_JP
                part->interactFlag = 0;
#endif
                if (!part->child) {
                    part->boxHalfW = 16;
                    part->boxW = 32;
                    part->boxHalfH = 16;
                    part->boxH = 30;
#ifdef VERSION_JP
                    part->interactFlag = 0;
#endif
                } else {
                    part->active = 2;
                }
                part = part->child;
                if (!part) break;
                prev->originX = part->x.w - x;
                prev->originY = part->y.w - y;
                prev->originZ = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->state++;
        break;
    case 1:
        if (!obj->parent) {
            part = obj;
            for (;;) {
                if (!part->child) {
                    obj->dirFlags = part->dirFlags;
                    update = 0;
                    switch (part->hitFlag) {
                    case 1:
                        if (!obj->workA) {
                            update = 1;
                            switch (obj->dirFlags) {
                            case 0: obj->animSelect = 1; break;
                            case 1: obj->animSelect = 5; break;
                            case 2: obj->animSelect = 2; break;
                            case 3: obj->animSelect = 6; break;
                            }
                            obj->workA = 4;
                        }
                        part->hitFlag = 0;
                        break;
                    case 4:
                        if (!obj->workA) {
                            update = 1;
                            if (obj->dirFlags == 4) obj->animSelect = 3;
                            else obj->animSelect = 4;
                            obj->workA = 4;
                        }
                        part->hitFlag = 0;
                        break;
                    default:
                        if (obj->workA) obj->workA--;
                        break;
                    }
                    switch (part->onFlaggedCell) {
                    case 1:
                        obj->animSelect = 2;
                        obj->dirFlags = part->onFlaggedCell;
                        update = 1;
                        part->onFlaggedCell = 0;
                        break;
                    case 2:
                        if (SWAY(obj)->contact != 4 && g_PlayerContactState == 4) {
                            update = 2;
                            switch (obj->dirFlags) {
                            case 0: obj->animSelect = 1; break;
                            case 1: obj->animSelect = 5; break;
                            case 2: obj->animSelect = 2; break;
                            case 3: obj->animSelect = 6; break;
                            }
                        }
                        part->onFlaggedCell = 0;
                        break;
                    }
                    SWAY(obj)->contact = part->hitFlag;
                    break;
                }
                part = part->child;
            }
            part = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            /* The current pass uses the divisor tables selected on the previous pass. */
            pitchDiv = SWAY(obj)->pitchDiv;
            rollDiv = SWAY(obj)->rollDiv;
            sway = SWAY(obj);
            if (update) {
                part->animSelect = obj->animSelect;
                switch (obj->animSelect) {
                case 5:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 1:
                    sway->pitchDiv = x00_swayPitchDivs + x00_swayDivOffsets[obj->subtype];
                    sway->rollDiv = x00_swayRollDivs + x00_swayDivOffsets[obj->subtype];
                    obj->workB = 9;
                    obj->workC = 9;
                    *(u16 *)obj->padBC = 128;
                    *(u16 *)&obj->groundAttr = 128;
                    break;
                case 6:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 2:
                    sway->pitchDiv = x00_swayPitchDivs + x00_swayDivOffsets[obj->subtype];
                    sway->rollDiv = x00_swayRollDivs + x00_swayDivOffsets[obj->subtype];
                    obj->workB = 17;
                    obj->workC = 9;
                    *(u16 *)obj->padBC = 128;
                    *(u16 *)&obj->groundAttr = 64;
                    SWAY(obj)->pitch = (128 - SWAY(obj)->pitch) & 255;
                    break;
                case 3:
                    SWAY(obj)->roll = (128 - SWAY(obj)->roll) & 255;
                    /* fall through */
                case 4:
                    sway->pitchDiv = x00_swayPitchDivs + x00_swayDivOffsets[obj->subtype];
                    sway->rollDiv = x00_swayRollDivs + x00_swayDivOffsets[obj->subtype];
                    obj->workB = 9;
                    obj->workC = 9;
                    *(u16 *)obj->padBC = 32;
                    *(u16 *)&obj->groundAttr = 32;
                    break;
                }
            }
            for (;;) {
                if (update == 2 && !part->child && !obj->timer) {
                    x00_SpawnTwoCounterSprites(obj->subtype, part->x.h.i + 16, part->y.h.i + 32, part->z.h.i);
                    Sound_PlayGetChannel(50);
                    obj->timer = 120;
                }
                rotation[0] = Math_SinTableScale(SWAY(obj)->pitch, 15) * (SWAY(obj)->pitchAmp >> 2) / *pitchDiv;
                rotation[1] = 0;
                rotation[2] = Math_SinTableScale(SWAY(obj)->roll, 15) * (SWAY(obj)->rollAmp >> 2) / *rollDiv;
                RotMatrix(rotation, &matrix);
                part->rotX = rotation[0];
                part->rotY = rotation[1];
                part->rot = rotation[2];
                pitchDiv++;
                rollDiv++;
                in[0] = part->originX;
                in[1] = part->originY;
                in[2] = part->originZ;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->child) break;
                part = part->child;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
            }
            SWAY(obj)->pitchAmp += obj->workB;
            SWAY(obj)->rollAmp += obj->workC;
            if (SWAY(obj)->pitchAmp > *(u16 *)obj->padBC) obj->workB = 0;
            if (SWAY(obj)->rollAmp > *(u16 *)&obj->groundAttr) obj->workC = 0;
            /* Retain the unsigned test followed by the signed test on each axis. */
            if (SWAY(obj)->pitchAmp > 0) SWAY(obj)->pitchAmp--;
            else if ((s16)SWAY(obj)->pitchAmp < 0) SWAY(obj)->pitchAmp++;
            if (SWAY(obj)->rollAmp > 0) SWAY(obj)->rollAmp--;
            else if ((s16)SWAY(obj)->rollAmp < 0) SWAY(obj)->rollAmp++;
            SWAY(obj)->pitch = (SWAY(obj)->pitch - 4) & 255;
            if (obj->animSelect == 3) SWAY(obj)->roll += 2;
            else SWAY(obj)->roll -= 2;
            SWAY(obj)->roll &= 255;
            if (!SWAY(obj)->pitchAmp && !obj->lastAnimIndex && !SWAY(obj)->rollAmp) {
                SWAY(obj)->pitch = 0;
                SWAY(obj)->roll = 0;
            }
        }
        if (obj->timer) obj->timer--;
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

#undef SWAY

typedef struct {
    s16 *pitch, *yaw, *roll;
    s16 *pitchDiv, *yawDiv, *rollDiv;
    s16 *tilt;
} X00Angles;

#define ANGLES(part) ((X00Angles *)&(part)->workB)

extern s16 x00_tiltTableA[], x00_tiltTableB[], x00_tiltTableC[], x00_pitchAngleTable[];
extern s16 x00_pitchDivTables[][4], x00_yawDivTables[][4], x00_rollDivTables[][4];
extern s16 x00_partBaseRotX[][3], x00_partBaseRotY[][3], x00_partBaseRotZ[][3];
extern s16 x00_pitchAnglesA[], x00_pitchAnglesB[], x00_yawAnglesA[], x00_yawAnglesB[], x00_rollAnglesA[], x00_rollAnglesB[];

/* Start a rotation sequence from contact at the tip and transform each link. */
void x00_StartRotSeqContactTip(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    Obj *part, *prev, *child;
    X00Angles *angles;
    s16 *pitchDiv, *yawDiv, *rollDiv;
    s32 x, y, z, update;

    switch (obj->state) {
    case 0:
        obj->brightness = 0;
#ifndef VERSION_JP
        obj->interactFlag = 0;
#endif
        if (!obj->parent) {
            part = obj;
            prev = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                part->animSelect = 0;
                part->workA = 0;
                ANGLES(part)->pitch = x00_pitchAngleTable;
                ANGLES(part)->yaw = x00_pitchAngleTable;
                ANGLES(part)->roll = x00_pitchAngleTable;
                ANGLES(part)->pitchDiv = x00_pitchDivTables[obj->subtype];
                ANGLES(part)->yawDiv = x00_yawDivTables[obj->subtype];
                ANGLES(part)->rollDiv = x00_rollDivTables[obj->subtype];
                if (!part->child) {
                    part->boxHalfW = 20;
                    part->boxW = 40;
                    part->boxHalfH = 15;
                    part->boxH = 30;
                    ANGLES(part)->tilt = x00_tiltTableA;
                    if (obj->subtype == 4) {
                        child = Actor_AllocEnemy();
                        if (child) {
                            child->active = 1;
                            child->texSlot = obj->texSlot;
                            child->type = OBJ_ENEMY_STAGE_CONTACT;
                            child->dirFlags = 1;
                            child->subtype = 4;
                            child->variant = 0;
                            child->x.w = 1944 * 65536;
                            child->y.w = -306 * 65536;
                            child->z.w = 0;
                            child->child = part;
                        }
                    }
                } else {
                    part->active = 2;
                    ANGLES(part)->tilt = x00_tiltTableA;
                }
                part = part->child;
                if (!part) break;
                prev->originX = part->x.w - x;
                prev->originY = part->y.w - y;
                prev->originZ = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->state++;
        break;
    case 1:
#ifndef VERSION_JP
        if (g_PlayerZ > 45 && !obj->subtype) break;
#endif
        if (!obj->variant) Obj_DispatchIfVisible(obj);
        else Obj_DispatchIfVisibleX(obj, 64);
        if (!obj->inView || obj->parent) break;
        part = obj;
        for (;;) {
            if (!part->child) {
                update = 0;
                switch (part->hitFlag) {
                case 1:
                case 3:
                case 4:
                    if (!obj->workA) {
                        update = 1;
                        obj->animSelect = part->hitFlag;
                        obj->workA = 4;
                    }
                    break;
                default:
                    if (obj->workA) obj->workA--;
                    break;
                }
                switch (part->onFlaggedCell) {
                case 1:
                    obj->animSelect = 2;
                    update = 1;
                    break;
                case 2:
                    if (!obj->workA) {
                        update = 1;
                        obj->animSelect = 4;
                        obj->workA = 4;
                    }
                    break;
                }
                part->hitFlag = 0;
                part->onFlaggedCell = 0;
                obj->dirFlags = part->dirFlags;
                break;
            }
            part = part->child;
        }
        part = obj;
        x = obj->x.w;
        y = obj->y.w;
        z = obj->z.w;
        pitchDiv = ANGLES(obj)->pitchDiv;
        yawDiv = ANGLES(obj)->yawDiv;
        rollDiv = ANGLES(obj)->rollDiv;
        for (;;) {
            angles = ANGLES(part);
            if (update) {
                part->animSelect = obj->animSelect;
                switch (obj->animSelect) {
                case 1:
                    angles->pitch = x00_pitchAnglesA;
                    angles->tilt = x00_tiltTableB;
                    break;
                case 2:
                    angles->yaw = x00_yawAnglesA;
                    angles->roll = x00_rollAnglesA;
                    angles->tilt = x00_tiltTableB;
                    break;
                case 3:
                    angles->pitch = x00_pitchAnglesB;
                    angles->tilt = x00_tiltTableC;
                    break;
                case 4:
                    angles->yaw = x00_yawAnglesB;
                    angles->roll = x00_rollAnglesB;
                    angles->tilt = x00_tiltTableC;
                    break;
                }
            }
            rotation[0] = *angles->pitch / *pitchDiv;
            if (!obj->dirFlags) {
                rotation[1] = 4096 - *angles->yaw / *yawDiv;
                rotation[2] = 4096 - *angles->roll / *rollDiv;
            } else {
                rotation[1] = *angles->yaw / *yawDiv;
                rotation[2] = *angles->roll / *rollDiv;
            }
            if (!part->subtype) rotation[2] += 3796;
            RotMatrix(rotation, &matrix);
            if (!part->child) {
                part->rotX = x00_partBaseRotX[part->subtype][0] + rotation[0];
                part->rotY = x00_partBaseRotY[part->subtype][0] + rotation[1];
                part->rot = x00_partBaseRotZ[part->subtype][0] + rotation[2] + *angles->tilt;
                if (!part->subtype) part->rot += 300;
            } else {
                part->rotX = rotation[0];
                part->rotY = rotation[1];
                part->rot = rotation[2];
            }
            if ((u16)*++angles->pitch == 0x8000) angles->pitch--;
            if ((u16)*++angles->yaw == 0x8000) angles->yaw--;
            if ((u16)*++angles->roll == 0x8000) angles->roll--;
            if ((u16)*++angles->tilt == 0x8000) angles->tilt--;
            pitchDiv++;
            yawDiv++;
            rollDiv++;
            in[0] = part->originX;
            in[1] = part->originY;
            in[2] = part->originZ;
            ApplyMatrixLV(&matrix, in, out);
            x += out[0];
            y += out[1];
            z += out[2];
            if (!part->child) break;
            part = part->child;
            part->x.w = x;
            part->y.w = y;
            part->z.w = z;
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

#undef ANGLES

extern u16 (*x00_subtypeVariantCfg[])[8];
extern void (*x00_variantHandlersA[])(Obj *), (*x00_variantHandlersB[])(Obj *), (*x00_variantHandlersC[])(Obj *);

/* Initialize the configured object and dispatch its update by subtype and variant. */
void x00_InitCfgObjDispatchUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        volatile u16 *config = x00_subtypeVariantCfg[obj->subtype][obj->variant];
        u8 next;
        u16 velocity;

        obj->boxHalfW = *config++;
        obj->boxW = *config++;
        obj->boxHalfH = *config++;
        obj->velX2 = *config;
        obj->boxH = *config++;
        obj->actionFlag = *config++;
        obj->ceilingHitSide = *config++;
        obj->animTimer = *config;
        /* Keep the state read ahead of the last configuration halfword. */
        next = *(volatile u8 *)&obj->state;
        velocity = config[1];
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->dirFlags = 128;
        obj->timer = 0;
        obj->hitFlag = 0;
        obj->state = next + 1;
        obj->velY2 = velocity;
        break;
    }
    case 1: {
        s32 subtype;
        void (*update)(Obj *);

        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        subtype = obj->subtype;
        if (subtype == state) {
            goto subtypeOne;
        }
        if (subtype >= 2) {
            goto upperSubtype;
        }
        if (subtype == 0) {
            goto subtypeZero;
        }
        break;
    upperSubtype:
        if (subtype == 2) {
            goto subtypeTwo;
        }
        break;
    subtypeZero:
        update = x00_variantHandlersA[obj->variant];
        goto dispatch;
    subtypeOne:
        update = x00_variantHandlersB[obj->variant];
        goto dispatch;
    subtypeTwo:
        update = x00_variantHandlersC[obj->variant];
    dispatch:
        update(obj);
        break;
    }
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Move the flags value one step toward 0x80. */
void x00_FlagsStepTo80(Obj *obj) {
    u16 value = obj->dirFlags;

    if (value != 0x80) {
        if (value <= 0x80) {
            obj->dirFlags = value + 1;
        } else {
            obj->dirFlags = value - 1;
        }
    }
}

/* Increase the flags value unless it is already 0x8F. */
void x00_IncreaseFlagsValueAlready8F(Obj *obj) {
    u16 value = obj->dirFlags;

    if (value != 0x8F) {
        obj->dirFlags = value + 1;
    }
}

/* Move the flags value one step toward 0x87. */
void x00_MoveFlagsValueOneStep(Obj *obj) {
    u16 value = obj->dirFlags;

    if (value != 0x87) {
        if (value < 0x87) {
            obj->dirFlags = value + 1;
        } else {
            obj->dirFlags = value - 1;
        }
    }
}

/* Move the flags value one step toward 0x83. */
void x00_MoveFlagsValueOneStep2(Obj *obj) {
    u16 value = obj->dirFlags;

    if (value != 0x83) {
        if (value < 0x83) {
            obj->dirFlags = value + 1;
        } else {
            obj->dirFlags = value - 1;
        }
    }
}

/* Increase the flags value by two, capped at 0x8F. */
void x00_IncreaseFlagsValueTwoCapped(Obj *obj) {
    if ((obj->dirFlags += 2) > 0x8F) {
        obj->dirFlags = 0x8F;
    }
}

/* Increase the flags value by two, capped at 0x87. */
void x00_IncreaseFlagsValueTwoCapped2(Obj *obj) {
    if ((obj->dirFlags += 2) > 0x87) {
        obj->dirFlags = 0x87;
    }
}

/* Adjust three angles starting at the second child according to contact and time. */
void x00_AdjustThreeAnglesStartingSecond(Obj *obj) {
    /* Direct angle stores keep GCC from merging separate contact cases. */
    Obj *first, *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->substate) {
    case 0:
        obj->timer = 0;
        obj->brightness = 0;
        obj->substate++;
        /* fall through */
    case 1:
        first = obj->child->child;
        child = first->child;
        tip = child->child;
        contacts = first->hitFlag | ((tip->hitFlag << 2) | (child->hitFlag << 1));
        switch (contacts) {
        case 0:
            obj->timer = 0;
            value = first->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 1:
            obj->timer = 0;
            value = first->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 2:
            obj->timer++;
            value = first->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 3:
            obj->timer++;
            value = first->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->timer++ < 10) {
                if ((first->dirFlags += 2) > 0x8F) {
                    first->dirFlags = 0x8F;
                }
                if ((child->dirFlags += 2) > 0x8F) {
                    child->dirFlags = 0x8F;
                }
                if ((tip->dirFlags += 2) > 0x8F) {
                    tip->dirFlags = 0x8F;
                }
            } else {
                value = first->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) first->dirFlags = value + 1;
                    else first->dirFlags = value - 1;
                }
                value = child->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) child->dirFlags = value + 1;
                    else child->dirFlags = value - 1;
                }
                value = tip->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) tip->dirFlags = value + 1;
                    else tip->dirFlags = value - 1;
                }
            }
            break;
        }
        break;
    }
}

/* Adjust three child angles according to their contacts and the elapsed timer. */
void x00_AdjustThreeChildAnglesContacts(Obj *obj) {
    Obj *first, *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->substate) {
    case 0:
        obj->timer = 0;
        obj->brightness = 0;
        obj->substate++;
        /* fall through */
    case 1:
        first = obj->child;
        child = first->child;
        tip = child->child;
        contacts = first->hitFlag | ((tip->hitFlag << 2) | (child->hitFlag << 1));
        switch (contacts) {
        case 0:
            obj->timer = 0;
            value = first->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 1:
            obj->timer = 0;
            value = first->dirFlags;
            if (value != 0x83) {
                if (value < 0x83) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 2:
        case 6:
            obj->timer++;
            value = first->dirFlags;
            if (value != 0x83) {
                if (value < 0x83) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x83) {
                if (value < 0x83) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 3:
            obj->timer++;
            value = first->dirFlags;
            if (value != 0x83) {
                if (value < 0x83) first->dirFlags = value + 1;
                else first->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x83) {
                if (value < 0x83) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 4:
        case 5:
        case 7:
            if (obj->timer++ < 10) {
                if ((first->dirFlags += 2) > 0x87) {
                    first->dirFlags = 0x87;
                }
                if ((child->dirFlags += 2) > 0x87) {
                    child->dirFlags = 0x87;
                }
                if ((tip->dirFlags += 2) > 0x87) {
                    tip->dirFlags = 0x87;
                }
            } else {
                value = first->dirFlags;
                if (value != 0x83) {
                    if (value < 0x83) first->dirFlags = value + 1;
                    else first->dirFlags = value - 1;
                }
                value = child->dirFlags;
                if (value != 0x83) {
                    if (value < 0x83) child->dirFlags = value + 1;
                    else child->dirFlags = value - 1;
                }
                value = tip->dirFlags;
                if (value != 0x83) {
                    if (value < 0x83) tip->dirFlags = value + 1;
                    else tip->dirFlags = value - 1;
                }
            }
            break;
        }
        break;
    }
}

/* Adjust the three linked angles according to contact and the elapsed timer. */
void x00_AdjustThreeLinkedAnglesContact(Obj *obj) {
    Obj *child, *tip;
    u8 contacts;
    u16 value;

    switch (obj->substate) {
    case 0:
        obj->timer = 0;
        obj->brightness = 0;
        obj->substate++;
        /* fall through */
    case 1:
        child = obj->child;
        tip = child->child;
        contacts = obj->hitFlag | ((tip->hitFlag << 2) | (child->hitFlag << 1));
        switch (contacts) {
        case 0:
            obj->timer = 0;
            value = obj->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) obj->dirFlags = value + 1;
                else obj->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 1:
            obj->timer = 0;
            value = obj->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) obj->dirFlags = value + 1;
                else obj->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 2:
            obj->timer++;
            value = obj->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) obj->dirFlags = value + 1;
                else obj->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 3:
            obj->timer++;
            value = obj->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) obj->dirFlags = value + 1;
                else obj->dirFlags = value - 1;
            }
            value = child->dirFlags;
            if (value != 0x87) {
                if (value < 0x87) child->dirFlags = value + 1;
                else child->dirFlags = value - 1;
            }
            value = tip->dirFlags;
            if (value != 0x80) {
                if (value <= 0x80) tip->dirFlags = value + 1;
                else tip->dirFlags = value - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->timer++ < 10) {
                if ((obj->dirFlags += 2) > 0x8F) {
                    obj->dirFlags = 0x8F;
                }
                if ((child->dirFlags += 2) > 0x8F) {
                    child->dirFlags = 0x8F;
                }
                if ((tip->dirFlags += 2) > 0x8F) {
                    tip->dirFlags = 0x8F;
                }
            } else {
                value = obj->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) obj->dirFlags = value + 1;
                    else obj->dirFlags = value - 1;
                }
                value = child->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) child->dirFlags = value + 1;
                    else child->dirFlags = value - 1;
                }
                value = tip->dirFlags;
                if (value != 0x87) {
                    if (value < 0x87) tip->dirFlags = value + 1;
                    else tip->dirFlags = value - 1;
                }
            }
            break;
        }
        break;
    }
}


/* Position the child before dispatching the subtype update. */
void x00_PosChildDispatchSubtypeUpdate(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->rot = (128 - obj->dirFlags) << 4;
    distance = obj->actionFlag;
    y = (distance * g_SinTable256[obj->dirFlags]) << 4;
    x = (distance * g_CosTable256[obj->dirFlags]) << 4;
    child = obj->child;
    child->y.w = obj->y.w + y + (obj->velY2 << 16);
    obj->originY = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->originX = child->x.h.i;
    /* Separate signed shifts and the repeated store preserve the extents. */
    obj->boxW = x < 0 ? -x >> 16 : x >> 16;
    obj->boxHalfW = obj->boxW = obj->boxW;
    obj->boxH = obj->velX2 + (y < 0 ? -y >> 16 : y >> 16);
    switch (obj->subtype) {
    case 0:
        x00_AdjustThreeLinkedAnglesContact(obj);
        break;
    case 1:
        x00_AdjustThreeChildAnglesContacts(obj);
        break;
    case 2:
        x00_AdjustThreeAnglesStartingSecond(obj);
        break;
    }
}

/* Position the child and update the bounds. */
void x00_PosChildUpdateBounds(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->rot = (128 - obj->dirFlags) << 4;
    distance = obj->actionFlag;
    y = (distance * g_SinTable256[obj->dirFlags]) << 4;
    x = (distance * g_CosTable256[obj->dirFlags]) << 4;
    child = obj->child;
    child->y.w = obj->y.w + y + (obj->velY2 << 16);
    obj->originY = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->originX = child->x.h.i;
    obj->boxW = x < 0 ? -x >> 16 : x >> 16;
    obj->boxHalfW = obj->boxW = obj->boxW;
    obj->boxH = obj->velX2 + (y < 0 ? -y >> 16 : y >> 16);
}

/* Apply the horizontal offset and vertical oscillation to the child. */
void x00_ApplyHorizOffsetVertOsc(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->rot = (128 - obj->dirFlags) << 4;
    distance = obj->actionFlag;
    y = (distance * g_SinTable256[obj->dirFlags + 12]) << 4;
    x = distance << 16;
    child = obj->child;
    child->y.w = obj->y.w + y + (obj->velY2 << 16);
    obj->originY = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->originX = child->x.h.i;
    obj->boxW = x < 0 ? -x >> 16 : x >> 16;
    obj->boxHalfW = obj->boxW = obj->boxW;
    obj->boxH = obj->velX2 + (y < 0 ? -y >> 16 : y >> 16);
}

/* Project the signed distance two steps ahead of the rotation and update the bounds. */
void x00_ProjectSignedDistTwoSteps(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->rot = (128 - obj->dirFlags) << 4;
    distance = obj->actionFlag;
    y = (distance * g_SinTable256[obj->dirFlags + 2]) << 4;
    x = (distance * g_CosTable256[obj->dirFlags + 2]) << 4;
    obj->originY = (obj->y.w + y) >> 16;
    obj->originX = (obj->x.w + x) >> 16;
    obj->boxW = x < 0 ? -x >> 16 : x >> 16;
    obj->boxHalfW = obj->boxW = obj->boxW;
    obj->boxH = obj->velX2 + (y < 0 ? -y >> 16 : y >> 16);
}

/* Project the signed distance along the rotation and update the bounds. */
void x00_ProjectSignedDistRotUpdate(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->rot = (128 - obj->dirFlags) << 4;
    distance = obj->actionFlag;
    y = (distance * g_SinTable256[obj->dirFlags]) << 4;
    x = (distance * g_CosTable256[obj->dirFlags]) << 4;
    obj->originY = (obj->y.w + y) >> 16;
    obj->originX = (obj->x.w + x) >> 16;
    obj->boxW = x < 0 ? -x >> 16 : x >> 16;
    obj->boxHalfW = obj->boxW = obj->boxW;
    obj->boxH = obj->velX2 + (y < 0 ? -y >> 16 : y >> 16);
}

/* Turn within the trigger region and reset once the event flag is set. */
void x00_TurnTriggerRegionResetEvent(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        if ((u16)(obj->xRef->h.i - sp_CameraX + 32) < 65 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) <= 96 &&
            g_PlayerAreaFlag != 1) {
#else
        if ((u32)((u16)sp_CameraX - 1024) < 24 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) <= 96 &&
            g_PlayerAreaFlag != 1) {
#endif
            if (g_PlayerAreaFlag == 2) {
                obj->rotY = 0;
                obj->substate2++;
            } else if (!g_GameplayActive && g_PlayerControlMode < 3 && sp_CameraZ > 0) {
                obj->substate2 = 3;
                obj->rotY = 0xA00;
            }
        }
        break;
    case 1:
        obj->rotY = (obj->rotY - 32) & 0xFFF;
        if (obj->rotY <= 0xA00) obj->substate2++;
        break;
    case 2:
        break;
    case 3:
        obj->rotY = (obj->rotY + 32) & 0xFFF;
        if (!obj->rotY) obj->substate2++;
        break;
    case 4:
        if (g_GameplayActive) obj->substate2 = 0;
        break;
    }
}

/* Rotate each subtype through its trigger sequence while visible. */
void x00_RotSubtypeTriggerSeqVis(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
#ifndef VERSION_JP
        obj->interactFlag = 0;
#endif
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        switch (obj->subtype) {
        case 0:
            switch (obj->substate2) {
            case 0:
                if (sp_CameraY >= -120 && (u16)(obj->xRef->h.i - sp_CameraX + 64) < 128) {
                    obj->substate2++;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY - 16) & 0xFFF;
                if (obj->rotY <= 0xC00) obj->substate2++;
                break;
            case 2:
                break;
            }
            break;
        case 1:
            if (g_EvTheCuteWitch) {
                x00_TurnTriggerRegionResetEvent(obj);
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                if (obj->substate2 == 3) obj->rotY = 0x600;
                break;
            case 1:
                obj->rotY = (obj->rotY + 32) & 0xFFF;
                if (obj->rotY >= 0x600) obj->substate2++;
                break;
            case 2:
                break;
            case 3:
                obj->rotY = (obj->rotY - 32) & 0xFFF;
                if (!obj->rotY) obj->substate2 = 0;
                break;
            }
            break;
        case 3:
            if (g_Info3ToX00Trigger == 1) {
                switch (obj->substate2) {
                case 0:
                    if ((u16)(obj->xRef->h.i - sp_CameraX + 32) <= 64 &&
                        (u16)(obj->y.h.i - sp_CameraY + 48) <= 96) {
                        obj->substate2++;
                    }
                    break;
                case 1:
                    obj->rotY = (obj->rotY + 16) & 0xFFF;
                    if (obj->rotY >= 0x400) obj->substate2++;
                    break;
                case 2:
                    if (!obj->inView) {
                        obj->rotY = 0;
                        obj->substate2 = 0;
                    }
                    break;
                }
            }
            break;
        case 4:
            switch (obj->substate2) {
            case 0:
                if (*(u16 *)&g_PlayerState == 0x300) obj->substate2++;
                break;
            case 1:
                obj->rotY = (obj->rotY + 32) & 0xFFF;
                if (obj->rotY >= 0x600) obj->substate2++;
                break;
            case 2:
                obj->substate2++;
                g_PlayerState = 5;
                g_PlayerSubstate = 2;
                g_PlayerSubstate2 = 0;
                g_PlayerSubstate3 = 0;
                break;
            }
            break;
        case 5:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->rotY = (obj->rotY - 32) & 0xFFF;
                if (obj->rotY <= 0xA00) obj->substate2++;
                break;
            case 2:
                break;
            }
            break;
        case 6:
            if (g_InvKeyToOlPond) {
                switch (obj->substate2) {
                case 0:
                    if ((u16)(obj->xRef->h.i - sp_CameraX + 32) <= 64) {
                        /* Finish both stores before the event flag check. */
                        do {
                            obj->rotY = 0;
                            obj->substate2 = 1;
                        } while (0);
                        if (!g_GameplayActive) {
                            obj->substate2 = 3;
                            obj->rotY = 0xA00;
                        }
                    }
                    break;
                case 1:
                    obj->rotY = (obj->rotY - 32) & 0xFFF;
                    if (obj->rotY <= 0xA00) obj->substate2++;
                    break;
                case 2:
                    break;
                case 3:
                    obj->rotY = (obj->rotY + 32) & 0xFFF;
                    if (!obj->rotY) obj->substate2 = 0;
                    break;
                }
            }
            break;
        case 7:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                if (obj->substate2 == 3) obj->rotY = 0x600;
                break;
            case 1:
                obj->rotY = (obj->rotY + 32) & 0xFFF;
                if (obj->rotY >= 0x600) obj->substate2++;
                break;
            case 2:
                break;
            case 3:
                obj->rotY = (obj->rotY - 32) & 0xFFF;
                if (!obj->rotY) obj->substate2 = 0;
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

#ifdef VERSION_JP
/* Initialize and display a static model with a 360-unit visibility range. */
void x00_StaticModelRange360Jp(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->active = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 360);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
#endif

typedef struct {
    u16 bend, target;
    s16 initialX;
    u16 initialY;
    s32 dx, dy, dz;
} X00Link;

/* Link data occupies the object fields from 0xBC through 0xCF. */
#define LINK_DATA(part) ((X00Link *)(part)->padBC)

extern s16 x00_linkDivisors[];
extern u16 x00_linkTargetAngles[];

/* Store link offsets and rotate the chain from the parent in response to contact. */
void x00_StoreLinkOffsetsRotChain(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix, *transform;
    Obj *part, *prev;
    s32 x, y, z, delta;
    /* Otherwise GCC gives s2 to Y and shifts both coordinate registers. */
    register s32 angle __asm__("s2");
    s32 divisor;
    s32 step;
    s32 index;

    switch (obj->state) {
    case 0:
        if (obj->variant == 0) {
            part = obj;
            prev = obj->parent;
            divisor = 0;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            prev->child = NULL;
            prev = part;
            for (;;) {
                part->animSelect = 0;
                part->workA = 0;
                part->workB = x00_linkDivisors[divisor++];
                LINK_DATA(part)->bend = 4096;
                LINK_DATA(part)->target = 4096;
                LINK_DATA(part)->initialX = part->x.h.i;
                LINK_DATA(part)->initialY = part->y.h.i;
                if (part->child) {
                    part = part->child;
                    LINK_DATA(prev)->dx = part->x.w - x;
                    LINK_DATA(prev)->dy = part->y.w - y;
                    LINK_DATA(prev)->dz = part->z.w - z;
                    prev->boxHalfW = part->x.h.i;
                    prev->boxHalfH = part->y.h.i;
                    x = part->x.w;
                    y = part->y.w;
                    z = part->z.w;
                    prev = part;
                } else {
                    part->x.h.i -= 30;
                    LINK_DATA(part)->dx = part->x.w - x;
                    LINK_DATA(part)->dy = part->y.w - y;
                    LINK_DATA(part)->dz = part->z.w - z;
                    part->boxHalfW = part->x.h.i;
                    part->boxHalfH = part->y.h.i;
                    break;
                }
            }
        }
        obj->state++;
        break;
    case 1:
        if (obj->variant == 0) {
            /* Separate initialization so GCC keeps the first link in the scan loop. */
            do {
                part = obj;
                obj->animSelect = 0;
            } while (0);
            index = 0;
            while (1) {
                if (part->hitFlag) {
                    obj->animSelect = index;
                    part->hitFlag = 0;
                    break;
                }
                if (part->onFlaggedCell) {
                    obj->animSelect = index;
                    part->onFlaggedCell = 0;
                    break;
                }
                part = part->child;
                index++;
                if (part == NULL) {
                    break;
                }
            }
            step = obj->y.h.i - LINK_DATA(obj)->initialY;
            if (obj->animSelect != obj->workA) {
                obj->workA = obj->animSelect;
                LINK_DATA(obj)->target = x00_linkTargetAngles[obj->animSelect];
            }
            if (LINK_DATA(obj)->bend != LINK_DATA(obj)->target) {
                delta = LINK_DATA(obj)->target - LINK_DATA(obj)->bend;
                if ((u32)(delta + 1) < 3) {
                    LINK_DATA(obj)->bend = LINK_DATA(obj)->target;
                } else {
                    LINK_DATA(obj)->bend += delta / 4;
                }
            }
            part = obj;
            transform = &matrix;
            angle = 0;
            prev = obj->parent;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            part->x.w = x;
            part->y.w = y;
            part->z.w = z;
            for (;;) {
                /* Round toward zero like division by four, testing the original angle. */
                s32 rounded = angle;

                rotation[0] = 0;
                rotation[1] = 0;
                if (angle < 0) {
                    rounded = angle + 3;
                }
                rotation[2] = (rounded >> 2) + ((s16)LINK_DATA(obj)->bend - 4096) / part->workB;
                RotMatrix(rotation, transform);
                part->rotX = rotation[0];
                part->rotY = rotation[1];
                part->rot = rotation[2];
                in[0] = LINK_DATA(part)->dx;
                in[1] = LINK_DATA(part)->dy;
                in[2] = LINK_DATA(part)->dz;
                ApplyMatrixLV(transform, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->child) {
                    break;
                }
                prev = part;
                part = part->child;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
                prev->boxHalfW = part->x.h.i;
                prev->boxHalfH = part->y.h.i;
                angle += step;
            }
            part->boxHalfW = x >> 16;
            part->boxHalfH = y >> 16;
        }
        if (obj->variant < 9) {
            Obj_DispatchIfVisible(obj);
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

#undef LINK_DATA

typedef struct {
    u16 *pitch, *roll;
    u16 timer, pad;
    s32 dx, dy, dz;
} X00Chain;

#define CHAIN(part) ((X00Chain *)&(part)->workB)

extern u16 x00_chainRollAngles[];
extern u16 *x00_chainPitchTables[], *x00_chainAngleTables[];

/* Rotate successive links from two angle streams and set the event flag after contact. */
void x00_ChainRotate(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix;
    /* Preserve the gap between the matrix and saved registers. */
    u8 pad[16];
    u32 flags;
    /* Keep the delay in v0 instead of caching it outside the contact loop. */
    register s32 delay asm("v0");
    Obj *part, *prev;
    X00Chain *link;
    s32 x, y, z, update;

    switch (obj->state) {
    case 0:
        if (!obj->parent) {
            part = obj;
            prev = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                part->animSelect = 0;
                part->workA = 0;
                CHAIN(part)->pitch = x00_chainAngleTables[part->variant];
                CHAIN(part)->roll = x00_chainAngleTables[part->variant];
                switch (part->variant) {
                case 1:
                    /* Publish the bounds before testing the event flag. */
                    do {
                        part->boxHalfW = 16;
                        part->boxW = 32;
                        part->boxHalfH = 30;
                        part->boxH = 100;
                        CHAIN(part)->timer = 0;
                        part->depth = 0;
                    } while (0);
#ifndef VERSION_JP
                    if (!(g_AbilityFlags & 1)) {
                        x00_SpawnOrbitGroup(part->x.h.i, part->y.h.i, part->z.h.i, 0);
                    }
#endif
                    break;
                case 0:
                    part->active = 2;
                    part->depth = 0;
                    break;
                case 2:
                    part->active = 2;
                    part->depth = -1;
                    break;
                }
                part = part->child;
                if (!part) break;
                CHAIN(prev)->dx = part->x.w - x;
                CHAIN(prev)->dy = part->y.w - y;
                CHAIN(prev)->dz = part->z.w - z;
                x = part->x.w;
                y = part->y.w;
                z = part->z.w;
                prev = part;
            }
        }
        obj->state++;
        break;
    case 1:
        if (!obj->parent) {
            part = obj;
            for (;;) {
                if (part->variant == 1) {
                    /* The volatile accesses share one flag address across the loop.
                       Group the contact stores before each separate flag check. */
                    update = 0;
                    if (!(*(volatile u32 *)&g_AbilityFlags & 1) && !(Rand() & 63)) {
                        obj->animSelect = 2;
                        if (!(*(volatile u32 *)&g_AbilityFlags & 1)) update = 1;
                    }
                    if (part->hitFlag == 1 && !obj->workA) {
                        do {
                            obj->animSelect = 1;
                            obj->workA = 4;
                        } while (0);
                        if (!(g_AbilityFlags & 1)) update = 1;
                        delay = 40;
                        CHAIN(part)->timer = delay;
                    }
                    if (part->onFlaggedCell == 1 && !obj->workA) {
                        do {
                            obj->animSelect = 1;
                            obj->workA = 4;
                        } while (0);
                        if (!(g_AbilityFlags & 1)) update = 1;
                        delay = 40;
                        CHAIN(part)->timer = delay;
                    }
                    part->hitFlag = 0;
                    part->onFlaggedCell = 0;
                    obj->dirFlags = part->dirFlags;
                    if (!g_GameState.paused && CHAIN(part)->timer &&
                        --CHAIN(part)->timer == 0 && !((flags = *(volatile u32 *)&g_AbilityFlags) & 1)) {
                        *(volatile u32 *)&g_AbilityFlags = flags | 1;
#ifdef VERSION_JP
                        part = part->child;
                        x00_SpawnOrbitGroup(part->x.h.i, part->y.h.i, part->z.h.i, 0);
#endif
                        Audio_StartUncachedEntry(2, 0, 0);
                        Sound_PlayGetChannel(0x35);
                    }
                    break;
                }
                part = part->child;
            }
            part = obj;
            x = obj->x.w;
            y = obj->y.w;
            z = obj->z.w;
            for (;;) {
                link = CHAIN(part);
                if (update) {
                    part->animSelect = obj->animSelect;
                    switch (obj->animSelect) {
                    case 1:
                        link->pitch = x00_chainPitchTables[part->variant];
                        break;
                    case 2:
                        link->roll = x00_chainRollAngles;
                        break;
                    }
                }
                rotation[0] = *link->pitch;
                rotation[1] = 0;
                rotation[2] = *link->roll;
                RotMatrix(rotation, &matrix);
                part->rotX = rotation[0];
                part->rotY = rotation[1];
                part->rot = rotation[2];
                if (*++link->pitch == 0x8000) {
                    part->animSelect = 0;
                    link->pitch = x00_chainAngleTables[part->variant];
                }
                if (*++link->roll == 0x8000) {
                    link->roll = x00_chainAngleTables[part->variant];
                }
                in[0] = CHAIN(part)->dx;
                in[1] = CHAIN(part)->dy;
                in[2] = CHAIN(part)->dz;
                ApplyMatrixLV(&matrix, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->child) break;
                part = part->child;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
            }
        }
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

#undef CHAIN

/* Select the twelfth model when the event flag is set, then update or release it. */
void x00_SelectTwelfthModelEventFlag(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->active = 2;
        if (g_EvICantSwim == 0xFF) {
            /* Preserve both scratchpad reads. Without v1, GCC swaps the
               table pointer and offset registers. */
            register u8 *volatile *source asm("v1") = &sp_ModelFile;
            s32 *offsets;
            u8 *base;

            offsets = (s32 *)*source;
            base = *source;
            base += offsets[12];
            *(u8 **)((u8 *)obj + 0xA0) = base;
        }
        break;
    case 1:
        obj->inView = 1;
        ObjList4_Push(obj);
        break;
    case 2:
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}


/* Lower the sprite over 240 updates and restore the player's movement state. */
void x00_LowerSprite240UpdatesRestore(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->drawMode = 0;
        obj->depth = g_PlayerDepth + 1;
        obj->anim = x00_actorAnimsD[6];
        obj->model = sp_StageSpriteModels[0];
        obj->tpage = 9;
        obj->renderFlags = 0;
        obj->timer = 10;
        obj->timer2 = 0;
        obj->x.w = 240 * 65536;
        obj->y.w = -388 * 65536;
        obj->z.w = 0;
        obj->dirFlags = 1;
        obj->hitFlag = 0;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 88;
        obj->boxH = 136;
        Anim_ReloadCountdown(obj);
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
        case 2:
        case 3:
        case 4:
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                obj->timer = 240;
                obj->substate2++;
                /* fall through */
            case 1:
                obj->y.h.i++;
                if (--obj->timer == 0) {
                    u8 *state;

                    obj->substate = 2;
                    obj->substate2 = 0;
                    state = &g_PlayerState;
                    if (*state != 1) {
                        g_PlayerDirFlags = 0;
                        *state = 1;
                        g_PlayerSubstate = 0;
                        g_PlayerSubstate2 = 0;
                    }
                }
                break;
            }
            break;
        case 5:
            if (g_EvTaleOfEvilPigs == 255 && g_PlayerY >= -199 && g_PlayerHitFlag && g_PlayerState != 1) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 6:
            obj->y.w = -148 * 65536;
            break;
        }
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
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


/* Set subtype-zero bounds and align the sprite with the player. */
void x00_SetSubtypeZeroBoundsAlign(Obj *obj) {
    u8 layer;

    if (obj->subtype != 0) return;
    /* Scalar bounds and volatile clears preserve the player layer load order. */
    *(s16 *)((u8 *)obj + 0x6C) = 88;
    *(s16 *)((u8 *)obj + 0x6E) = 96;
    *(s16 *)((u8 *)obj + 0x70) = 4;
    *(s16 *)((u8 *)obj + 0x72) = 8;
    *(u8 *)((u8 *)obj + 0xA) = 17;
    layer = g_PlayerDepth;
    *(volatile s32 *)&obj->rotX = 0;
    *(volatile s32 *)&obj->rotY = 0;
    *(volatile s32 *)&obj->rot = 0;
    *(s8 *)((u8 *)obj + 0xF) = layer + 1;
    obj->xRef2->h.i = g_PlayerZRef[1];
    obj->state++;
}

/* Start a 128-tick rotation and descent when the player enters substate 5. */
void x00_Start128TickRotDescent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_Player.substate == 5) {
            obj->timer = 128;
            obj->substate++;
        }
        break;
    case 1:
        obj->rot += 32;
        obj->y.h.i += 2;
        if (--obj->timer == 0) {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    }
}

/* Initialize the sprite, then rotate and lower it before release. */
void x00_InitSpriteRotLowerRelease(Obj *obj) {
    u8 layer;

    switch (obj->state) {
    case 0:
        if (obj->subtype != 0) break;
        /* Scalar bounds and volatile clears preserve the player layer load order. */
        *(s16 *)((u8 *)obj + 0x6C) = 88;
        *(s16 *)((u8 *)obj + 0x6E) = 96;
        *(s16 *)((u8 *)obj + 0x70) = 4;
        *(s16 *)((u8 *)obj + 0x72) = 8;
        *(u8 *)((u8 *)obj + 0xA) = 17;
        layer = g_PlayerDepth;
        *(volatile s32 *)&obj->rotX = 0;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(s8 *)((u8 *)obj + 0xF) = layer + 1;
        obj->xRef2->h.i = g_PlayerZRef[1];
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 90);
        switch (obj->substate) {
        case 0:
            if (g_Player.substate == 5) {
                obj->timer = 128;
                obj->substate++;
            }
            break;
        case 1:
            obj->rot += 32;
            obj->y.h.i += 2;
            if (--obj->timer == 0) {
                obj->state = 2;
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

extern void *x00_parentActorAnim, *x00_childActorAnim;
extern u8 g_PlayerHitFlag;

/* Animate the paired objects and advance the event once the player is ready. */
void x00_AnimPairedObjsAdvanceEvent(Obj *obj) {
    s16 offset;

    switch (obj->substate2) {
    case 0: {
        Obj *child;
        s16 start;
        s16 end;
        Fix32 *position;

        obj->hitFlag = 0;
        obj->anim = x00_parentActorAnim;
        Anim_ReloadCountdown(obj);
        child = *(Obj *volatile *)&obj->parent;
        start = *(volatile s16 *)&obj->y.h.i;
        end = *(volatile s16 *)&obj->y.h.i;
        position = *(Fix32 *volatile *)&obj->xRef;
        obj->rotY = 256;
        obj->velX2 = start;
        obj->velY2 = end;
        child->xRef->h.i = position->h.i - 6;
        obj->substate2++;
        /* Fall through. */
    }
    case 1:
        offset = Math_SinScale((u8)(obj->rotY += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        Anim_Tick(obj->parent);
        Anim_Tick(obj);
        if (*(u16 *)&g_Player.state == 5 && g_PlayerHitFlag && g_PlayerBrightness) {
            obj->substate2 = 2;
            obj->timer = 40;
        }
        break;
    case 2:
        offset = Math_SinScale((u8)(obj->rotY += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        Anim_Tick(obj);
        Anim_Tick(obj->parent);
        if (obj->hitFlag) {
            /* Retain the child pointer until the animation call. */
            register Obj *child __asm__("$6") = obj->parent;

            child->anim = x00_childActorAnim;
            Anim_ReloadCountdown(child);
            g_PlayerBrightness = 0;
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 3: {
        /* Keep the position sum in v0 for the store before the bounds check. */
        register s16 y __asm__("$2");
        s16 next;
        s16 limit;

        Anim_Tick(obj);
        if ((obj->rotY += 4) > 512) {
            obj->rotY = 512;
        }
        offset = Math_SinScale((u8)obj->rotY, 4);
        if (offset < 0) {
            offset = -offset;
        }
        y = *(volatile s16 *)&obj->velX2 + offset;
        next = *(volatile s16 *)&obj->velX2 + 1;
        obj->velX2 = next;
        *(volatile s16 *)&obj->y.h.i = y;
        limit = obj->velY2;
        if (next < limit) {
            y = *(volatile s16 *)&obj->y.h.i;
            obj->velX2 = limit;
            obj->substate2 = 2;
            obj->velY2 = y + 16;
        }
        break;
    }
    }
}
