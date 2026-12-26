#include "x14.h"

s32 Contact_TestBoxOverlapC(u8 *, u8 *);

/* Reflect a 16-way direction at the screen margins and play a bounce sound. */
u8 x14_Reflect16WayDirScreen(Obj *obj, u8 direction) {
    u8 reflected;
    s32 offset;

    switch (direction) {
    case 0:
        if (obj->xRef->h.i > sp_ViewLeft + 300) {
            reflected = 8 - direction;
            direction = (reflected + (Rand() & 3)) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (obj->xRef->h.i > sp_ViewLeft + 300) {
            reflected = 8 - direction;
            offset = (Rand() & 3) - 2;
            direction = (reflected + offset) & 15;
            Sound_PlayGetChannel(7);
        } else if (obj->y.h.i < (s16)sp_ViewBottom - 200) {
            direction = (-direction) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 4:
        if (obj->y.h.i < (s16)sp_ViewBottom - 200) {
            reflected = -direction;
            direction = (reflected + (Rand() & 1)) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 5:
    case 6:
    case 7:
        if (obj->xRef->h.i < sp_ViewLeft + 20) {
            direction = (8 - direction) & 15;
            Sound_PlayGetChannel(7);
        } else if (obj->y.h.i < (s16)sp_ViewBottom - 200) {
            direction = (-direction) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 8:
        if (obj->xRef->h.i < sp_ViewLeft + 20) {
            reflected = 8 - direction;
            direction = (reflected + (Rand() & 1)) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 9:
    case 10:
    case 11:
        if (obj->xRef->h.i < sp_ViewLeft + 20) {
            reflected = 8 - direction;
            offset = (Rand() & 3) - 2;
            direction = (reflected + offset) & 15;
            Sound_PlayGetChannel(7);
        } else if (obj->y.h.i > (s16)sp_ViewBottom - 40) {
            direction = (-direction) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 12:
        if (obj->y.h.i > (s16)sp_ViewBottom - 40) {
            reflected = -direction;
            direction = (reflected + (Rand() & 16)) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    case 13:
    case 14:
    case 15:
        if (obj->xRef->h.i > sp_ViewLeft + 300) {
            direction = (8 - direction) & 15;
            Sound_PlayGetChannel(7);
        } else if (obj->y.h.i > (s16)sp_ViewBottom - 40) {
            direction = (-direction) & 15;
            Sound_PlayGetChannel(7);
        }
        break;
    }
    return direction;
}

/* Pull the other object closer until it is within 16 units. */
s32 x14_PullObjCloser16Units(Obj *obj, Obj *other) {
    s32 dx = other->xRef->h.i - obj->xRef->h.i;
    s32 dy = other->y.h.i - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) <= 16) {
        return 1;
    }
    obj->originZ = Math_Atan2(dx, dy) & 0xFF;
    angle = (obj->originZ + 128) & 0xFF;
    dy = obj->velX * g_SinTable256[angle] >> 12;
    dx = obj->velX * g_CosTable256[angle] >> 12;
    other->xRef->w += dx << 8;
    other->y.w += dy << 8;
    if ((obj->velX -= 32) < 512) {
        obj->velX = 512;
    }
    return 0;
}

/* Check facing and distance before pulling in the other object. */
s32 x14_CheckFacingDistPullingIn(Obj *obj, Obj *other) {
    s32 dx, dy;
    /* Keep the facing bit and the subsequent angle differences in v0.
     * Reuse a2 for the angle after testing the facing. */
    register s32 raw asm("v0");
    register s32 angle asm("a2");
    s32 rotation;

    if (!other) {
        goto fail;
    }
    if (!other->scriptControl) {
        return 0;
    }
    {
        register s32 facing asm("a2") = 64;

        if (!(other->dirFlags & 2)) {
            /* The local unsigned mask keeps the comparison unsigned.
             * A literal threshold changes GCC's choice of register. */
            u32 mask = 1;

            raw = other->dirFlags & mask;
            facing = (raw < mask) << 7;
        }
        raw = facing - obj->rot;
    }
    if (((raw + 32) & 255U) > 64) {
        return 0;
    }
    dx = other->xRef->h.i - obj->xRef->h.i;
    dy = other->y.h.i - obj->y.h.i;
    raw = Math_Atan2(dx, dy);
    angle = raw;
    rotation = obj->rot;
    /* Separate the byte cast and mask so both use v1. */
    {
        register s32 facing asm("v1") = (u8)angle;

        obj->slopeAngle = facing;
    }
    {
        register s32 direction asm("v1") = angle & 255;

        obj->originZ = direction;
    }
    raw -= rotation;
    if (((raw + 32) & 255U) <= 64) {
        goto checkDistance;
    }
fail:
    return 0;

checkDistance:
    {
        /* Keep the products separate until the distance calculation. */
        register s32 xx asm("v0") = dx * dx;
        register s32 yy asm("v1") = dy * dy;

        return SquareRoot0(xx + yy) <= 40;
    }
}

extern s16 x14_areaSfxIdsA[], x14_areaSfxIdsB[];
extern u8 x14_areaMovieIds[], x14_areaItemIds[], x14_areaEventBits[];
extern void *x14_eventAnimB, *x14_eventAnimC, *x14_eventAnimD;
void x14_SpawnTwelveTrisOffsetParent(Obj *parent, s16 x, s16 y, s16 z);

/* Pull in the linked object, bounce around the screen and set the area flag. */
void x14_PullInLinkedObjBounce(Obj *obj) {
    Obj *other = (Obj *)g_ActiveTargetObj;
    s16 scale;
    /* Pin the camera offset and Y coordinate for the return velocity calculation. */
    register s32 offset asm("a0");
    u32 enlarged;
    register s32 y asm("v0");
    s32 bit;

    switch (obj->substate2) {
    case 0:
        if (x14_CheckFacingDistPullingIn(obj, other)) {
            Sound_PlayGetChannel(x14_areaSfxIdsA[g_Area]);
            obj->velX = 1280;
            obj->substate2++;
            other->active = 2;
            other->state = 2;
            other->substate = 4;
            other->substate2 = 0;
            other->substate3 = 0;
            obj->scriptControl = 1;
        }
        break;
    case 1:
        {
            s32 angle = obj->rot;
            u32 delta = (*(u8 *)&obj->originZ - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->rot++;
                    } else {
                        obj->rot += 2;
                    }
                } else if (delta < 255) {
                    obj->rot -= 2;
                } else {
                    obj->rot--;
                }
                obj->rot = *(u8 *)&obj->rot;
            }
        }
        if (x14_PullObjCloser16Units(obj, other)) {
            obj->fixedDepth = 1;
            obj->depth = 4;
            obj->substate2++;
            g_HudHidden = 0;
            if (g_PlayerContactState) {
                g_PlayerContactState = 0;
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
            }
            other->state = 2;
            other->inView = 0;
            other->substate = 4;
            other->substate2 = 1;
            obj->actionFlag = 64;
            /* Group animation changes so GCC can share the final playback call. */
            do {
                obj->anim = x14_eventAnimB;
                Anim_ReloadCountdown(obj);
            } while (0);
        }
        break;
    case 2:
        enlarged = obj->actionFlag + 2;
        /* Signed byte stores keep the high-bit scale limits sign-extended. */
        if (enlarged >= 128) {
            *(s8 *)&obj->actionFlag = -128;
        } else {
            obj->actionFlag = enlarged;
        }
        {
            s32 angle = obj->rot;
            u32 delta = (*(u8 *)&obj->originZ - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->rot++;
                    } else {
                        obj->rot += 2;
                    }
                } else if (delta < 255) {
                    obj->rot -= 2;
                } else {
                    obj->rot--;
                }
                obj->rot = *(u8 *)&obj->rot;
            }
        }
        if (Anim_Tick(obj)) {
            obj->velX = 1280;
            *(s8 *)&obj->actionFlag = -128;
            obj->substate2++;
            obj->slopeAngle = (obj->slopeAngle + 128) & 255;
            do {
                obj->anim = x14_eventAnimD;
                Anim_ReloadCountdown(obj);
            } while (0);
        }
        if (g_PlayerContactState) {
            g_PlayerContactState = 0;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        break;
    case 3:
        if (g_PlayerContactState) {
            g_PlayerContactState = 0;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        enlarged = obj->actionFlag + 2;
        if (enlarged > 255) {
            *(s8 *)&obj->actionFlag = -1;
        } else {
            obj->actionFlag = enlarged;
        }
        Anim_Tick(obj);
        obj->velY2 = obj->velX * g_SinTable256[obj->slopeAngle] >> 12;
        obj->velX2 = obj->velX * g_CosTable256[obj->slopeAngle] >> 12;
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        if ((obj->velX += 64) > 5376) {
            obj->velX = 5376;
            obj->timer = 90;
            *(s8 *)&obj->actionFlag = -1;
            obj->substate2++;
        }
        obj->slopeAngle = x14_Reflect16WayDirScreen(obj, (u16)obj->slopeAngle >> 4) << 4;
        break;
    case 4:
        Anim_Tick(obj);
        obj->velY2 = obj->velX * g_SinTable256[obj->slopeAngle] >> 12;
        obj->velX2 = obj->velX * g_CosTable256[obj->slopeAngle] >> 12;
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->slopeAngle = x14_Reflect16WayDirScreen(obj, (u16)obj->slopeAngle >> 4) << 4;
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 5:
        scale = obj->actionFlag - 1;
        if (scale <= 0) {
            obj->actionFlag = 0;
        } else {
            obj->actionFlag = scale;
        }
        Anim_Tick(obj);
        obj->velY2 = obj->velX * g_SinTable256[obj->slopeAngle] >> 12;
        obj->velX2 = obj->velX * g_CosTable256[obj->slopeAngle] >> 12;
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->slopeAngle = x14_Reflect16WayDirScreen(obj, (u16)obj->slopeAngle >> 4) << 4;
        if ((obj->velX -= 64) < 1024) {
            obj->substate2++;
            /* Keep the two velocity calculations and the area lookup in order. */
            offset = sp_CameraX > sp_CamPosX ? -16 : 16;
            do {
                obj->velX = (sp_CameraX32 + offset - obj->xRef->w) >> 15;
            } while (0);
            offset = sp_CameraY32;
            y = obj->y.w + 8;
            offset -= y;
            y = offset >> 15;
            obj->velY = y;
            obj->timer = 128;
            obj->slopeAngle = 64;
            obj->depth = -9;
            do {
                Movie_SeekAndStartCd(x14_areaMovieIds[g_Area]);
            } while (0);
        }
        break;
    case 6:
        scale = obj->actionFlag - 2;
        if (scale <= 0) {
            obj->actionFlag = 0;
        } else {
            obj->actionFlag = scale;
        }
        {
            s32 angle = obj->rot;
            u32 delta = (*(u8 *)&obj->slopeAngle - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->rot++;
                    } else {
                        obj->rot += 2;
                    }
                } else if (delta < 255) {
                    obj->rot -= 2;
                } else {
                    obj->rot--;
                }
                obj->rot = *(u8 *)&obj->rot;
            }
        }
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        if (--obj->timer == 0) {
            obj->timer = 60;
            obj->actionFlag = 0;
            obj->ceilingHitSide = 0;
            obj->eventFlag = 1;
            obj->substate2++;
#ifndef VERSION_JP
            x14_SpawnTwelveTrisOffsetParent(obj, 0, 0, 0);
#endif
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 7:
        enlarged = obj->actionFlag + 2;
        if (enlarged > 255) {
            *(s8 *)&obj->actionFlag = -1;
        } else {
            obj->actionFlag = enlarged;
        }
        obj->ceilingHitSide = obj->actionFlag;
        {
            s32 angle = obj->rot;
            u32 delta = (*(u8 *)&obj->slopeAngle - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->rot++;
                    } else {
                        obj->rot += 2;
                    }
                } else if (delta < 255) {
                    obj->rot -= 2;
                } else {
                    obj->rot--;
                }
                obj->rot = *(u8 *)&obj->rot;
            }
        }
        Anim_Tick(obj);
        if (--obj->timer == 0) {
            Sound_PlayGetChannel(x14_areaSfxIdsB[g_Area]);
            obj->timer = 60;
            obj->substate2++;
            do {
                obj->anim = x14_eventAnimC;
                Anim_ReloadCountdown(obj);
            } while (0);
        }
        break;
    case 8:
        enlarged = obj->actionFlag + 2;
        if (enlarged > 255) {
            obj->anim = NULL;
            *(s8 *)&obj->actionFlag = -1;
        } else {
            obj->actionFlag = enlarged;
        }
        obj->ceilingHitSide = obj->actionFlag;
        if (--obj->timer == -1) {
            obj->anim = NULL;
            obj->substate2++;
            Seq_PrepareStage(1);
            bit = x14_areaEventBits[g_Area];
            g_CutsceneStage = 4;
            g_GameState.evilPigsDefeated |= 1 << bit;
            Inventory_Remove(x14_areaItemIds[g_Area], 1);
        }
        break;
    case 9:
        obj->anim = NULL;
        break;
    }
}

extern volatile s16 x14_eventAnimIdxA, x14_eventAnimStartA;
extern volatile s16 x14_eventAnimIdxB, x14_eventAnimStartB;
extern volatile s16 x14_eventAnimIdxC, x14_eventAnimStartC;

/* Move one pixel per update between the area's two height limits. */
void x14_MoveOnePixelUpdateAreas(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        switch (g_Area) {
        case 1:
            ((volatile Obj *)obj)->animIndex = x14_eventAnimIdxC;
            obj->animStartFrame = x14_eventAnimStartC;
            break;
        case 5:
            ((volatile Obj *)obj)->animIndex = x14_eventAnimIdxA;
            obj->animStartFrame = x14_eventAnimStartA;
            break;
        case 7:
            ((volatile Obj *)obj)->animIndex = x14_eventAnimIdxB;
            obj->animStartFrame = x14_eventAnimStartB;
            break;
        }
        obj->substate3++;
        break;
    case 1:
        if (++obj->y.h.i > obj->animIndex) {
            obj->y.h.i = obj->animIndex;
            obj->substate3++;
        }
        break;
    case 2:
        if (--obj->y.h.i < obj->animStartFrame) {
            obj->y.h.i = obj->animStartFrame;
            obj->substate3 = 1;
        }
        break;
    }
}

extern s16 x14_areaClutY[], x14_areaAngles[];
extern volatile s16 x14_eventAnimIdxD, x14_eventAnimStartD;
extern void *x14_eventAnimA;

/* Set up the area object and update its orbit, spin or movement between limits. */
void x14_SetUpAreaObjUpdate(Obj *obj) {
    Obj *other;
    s32 dx, dy, angle, next;
    u16 *area;

    switch (obj->state) {
    case 0:
        obj->state++;
        area = &g_Area;
        obj->rotX = 0;
        obj->rotY = 0;
        angle = x14_areaAngles[*area];
        obj->rot = angle;
        obj->drawMode = 9;
        obj->tpage = 8;
        obj->ceilingHitSide = 0;
        obj->actionFlag = 0;
        obj->eventFlag = 0;
        obj->scriptControl = 0;
        obj->renderFlags = 1;
        obj->originZ = angle;
        obj->originX = obj->rot;
        obj->clut = x14_areaClutY[*area] << 6 | 15;
        obj->model = sp_ExtraSpriteModels[0];
        obj->anim = x14_eventAnimA;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
#ifndef VERSION_JP
        if (g_GameState.paused) break;
#endif
        switch (g_Area) {
        case 0:
            other = (Obj *)g_PopupEffectActive;
            if (!obj->scriptControl && other) {
                obj->rot = ((4096 - other->rot) >> 4) & 255;
                obj->xRef->h.i = other->x.h.i;
                obj->y.h.i = other->y.h.i;
            }
            break;
        case 2:
            other = (Obj *)g_PopupEffectActive;
            if (!obj->scriptControl && other) {
                obj->originX = (obj->originX + 1) & 255;
                dx = g_CosTable256[obj->originX];
                dy = g_SinTable256[obj->originX];
                obj->xRef->w = other->xRef->w + (dx * 7 << 8);
                obj->y.w = other->y.w + (dy * 7 << 8);
                obj->rot = (obj->originX + 128) & 255;
            }
            break;
        case 3:
            if (!obj->scriptControl) obj->rot = (obj->rot - 1) & 255;
            break;
        case 4:
            if (!obj->scriptControl) obj->rot = (obj->rot + 1) & 255;
            break;
        case 5:
            if (!obj->scriptControl) {
                obj->rot = (obj->rot + 1) & 255;
                x14_MoveOnePixelUpdateAreas(obj);
            }
            break;
        case 6:
            if (obj->scriptControl) break;
            obj->rot = (obj->rot + 1) & 255;
            switch (obj->substate3) {
            case 0:
                /* Store the first limit before fetching the second. */
                ((volatile Obj *)obj)->animIndex = x14_eventAnimIdxD;
                obj->animStartFrame = x14_eventAnimStartD;
                obj->substate3++;
                break;
            case 1:
                if (++obj->x.h.i > obj->animIndex) {
                    obj->x.h.i = obj->animIndex;
                    next = obj->substate3 + 1;
                    goto setDirection;
                }
                break;
            case 2:
                if (--obj->x.h.i < obj->animStartFrame) {
                    next = 1;
                    obj->x.h.i = obj->animStartFrame;
setDirection:
                    obj->substate3 = next;
                }
                break;
            }
            break;
        case 1:
        case 7:
            if (!obj->scriptControl) x14_MoveOnePixelUpdateAreas(obj);
            break;
        default:
            return;
        }
        x14_PullInLinkedObjBounce(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern void *x14_eventAnimF;

/* Spin the model and set an offset from the player's distance and bearing. */
void x14_SpinModelSetOffsetPlayers(Obj *obj) {
    s16 dx, dy;
    /* Keep the object in s0 across the angle calculation. */
    register s32 distance asm("s1");
    u8 state;

    switch (obj->state) {
    case 0:
        obj->active = 2;
        obj->drawMode = 2;
        obj->tpage = 16;
        obj->renderFlags = 128;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->timer = 20;
        obj->state++;
        g_PopupEffectActive = (s32)obj;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x14_eventAnimF;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        obj->rot = (obj->rot + 2) & 255;
        state = obj->substate;
        switch (state) {
        case 0:
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 1:
            if (g_GameplayActive == 1) {
                obj->substate = state + 1;
            }
            break;
        case 2:
            if (!g_InputLocked) {
                dx = g_PlayerXRef[1] - obj->xRef->h.i;
                dy = g_PlayerY - obj->y.h.i;
                distance = SquareRoot0(dx * dx + dy * dy);
                if (distance > 10) {
                    if (distance > 160) {
                        distance = 160;
                    }
                    distance = 170 - distance;
                    obj->originZ = Math_Atan2(dx, dy) & 255;
                    distance <<= 2;
                    g_WindVelY = distance * g_SinTable[(obj->originZ + 72) & 255] >> 12;
                    /* Reload the angle after storing the first component. */
                    do {
                        g_WindVelX = distance * g_CosTable256[(obj->originZ + 72) & 255] >> 12;
                    } while (0);
                    break;
                }
            }
            g_WindVelX = 0;
            g_WindVelY = 0;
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

extern u16 x14_variantExtents[];
extern void *x14_eventAnimE;

/* Set the sprite bounds and animation, then update or release it. */
void x14_SetSpriteBoundsAnimUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 variant;
        u16 extent;
        void *animation;
        u32 model;

        obj->state = state + 1;
        obj->boxHalfW = 2;
        obj->boxW = 6;
        variant = obj->variant;
        obj->boxHalfH = 56;
        extent = x14_variantExtents[variant];
        obj->tpage = 16;
        obj->renderFlags = 0;
        animation = x14_eventAnimE;
        obj->boxH = extent;
        model = sp_StageSpriteModels[0];
        obj->anim = animation;
        obj->model = model;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Set the smaller bounds and follow the parent at a rotated offset. */
void x14_SetSmallerBoundsFollowParent(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->drawMode = 16;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        *(s32 *)((u8 *)obj + 0xA0) = 0;
        obj->boxHalfW = 6;
        obj->boxW = 12;
        obj->boxHalfH = 6;
        obj->boxH = 12;
        break;
    case 1:
        {
            Obj *parent = obj->parent;
            GteSVec offset;
            /* Pass the scratch matrix in a0 and a1 separately so GCC reloads
               its address for the product instead of saving it across the call. */
            register GteMatrix *init asm("a0");
            register GteMatrix *scratch asm("a1");
            GteMatrix *matrix = (GteMatrix *)obj->pad48;

            init = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(init);
            offset.x = obj->originX >> 16;
            offset.y = obj->originY >> 16;
            offset.z = obj->originZ >> 16;
            scratch = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, scratch, matrix);
            ApplyRotMatrix(&offset, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            Obj_DispatchIfVisible(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Set the larger bounds and follow the parent at a rotated offset. */
void x14_SetLargerBoundsFollowParent(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->drawMode = 0;
        obj->anim = NULL;
        obj->boxHalfW = 10;
        obj->boxW = 20;
        obj->boxHalfH = 10;
        obj->boxH = 20;
        break;
    case 1:
        {
            Obj *parent = obj->parent;
            GteSVec offset;
            /* Pass the scratch matrix in a0 and a1 separately so GCC reloads
               its address for the product instead of saving it across the call. */
            register GteMatrix *init asm("a0");
            register GteMatrix *scratch asm("a1");
            GteMatrix *matrix = (GteMatrix *)obj->pad48;

            init = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(init);
            offset.x = obj->originX >> 16;
            offset.y = obj->originY >> 16;
            offset.z = obj->originZ >> 16;
            scratch = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, scratch, matrix);
            ApplyRotMatrix(&offset, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            Obj_DispatchIfVisible(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern void *x14_eventSubtypeAnims[];

/* Set up a sprite and draw it at a quarter of its offset from the camera. */
void x14_SetUpSpriteDrawQuarter(Obj *actor) {
    /* Keep the object in a3 so the state, X pointer and draw argument can
       reuse a0 in separate paths. Type and dx in v1 preserve load order. */
    register Obj *obj __asm__("a3") = actor;
    register Obj *draw __asm__("a0");
    register u8 type __asm__("v1");
    u32 model;
    s32 xpos;
    s32 ypos;
#ifdef VERSION_EU
    register u8 next __asm__("v0");
#else
    u8 next;
#endif
    register u8 state __asm__("a0") = obj->state;
    register Fix32 *x __asm__("a0");
    s16 cameraX;
    s16 cameraY;
    register s16 dx __asm__("v1");
    s16 dy;

    switch (state) {
    case 0:
#ifdef VERSION_EU
        obj->renderFlags = 0;
        obj->tpage = 13;
        obj->y.h.i += 96;
        obj->anim = x14_eventSubtypeAnims[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 3;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
#else
        type = obj->subtype;
        obj->tpage = 13;
        obj->renderFlags = 0;
        x = obj->xRef;
        obj->anim = x14_eventSubtypeAnims[type];
        model = sp_StageSpriteModels[0];
        /* Keep the priority store before the state reload. */
        *(volatile s8 *)&obj->depth = 3;
        next = *(volatile u8 *)&obj->state;
        obj->model = model;
        xpos = x->h.i;
        ypos = obj->y.h.i;
        obj->state = next + 1;
        obj->originX = xpos;
        obj->originY = ypos;
#endif
        break;
    case 1:
        draw = obj;
        cameraX = sp_ViewLeft;
#ifdef VERSION_EU
        cameraY = sp_ViewY[6];
#else
        cameraY = sp_ViewY[0];
#endif
        draw->inView = 1;
        dx = draw->originX - cameraX;
        dy = draw->originY - cameraY;
        draw->z.h.i = 0;
        draw->x.h.i = (s16)dx >> 2;
        draw->y.h.i = (s16)dy >> 2;
        ObjList6_Push(draw);
        break;
    case 2:
        next = state + 1;
        obj->state = next;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern Obj *g_LinkedObj;

/* Flip facing and launch the player, then apply the area movement until landing. */
void x14_FlipFacingLaunchPlayerApply(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velY2 = -1280;
        obj->dirFlags = 1 - (obj->dirFlags & 1);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->rot = 0;
        if (obj->contactState) {
            g_LinkedObj->scriptControl = 0;
        }
        obj->contactState = 0;
        obj->throwAngle = 0;
        obj->eventFlag = 0;
        obj->padC3 = 0;
        obj->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        common_HandControlAndClear(obj);
        obj->depth = -8;
        common_SyncHealthOrGameOver(obj);
        obj->interactFlag = 0;
        obj->hitFlag = 0;
        obj->velY = 0;
        obj->moveTable = g_MoveTableBounceG;
        common_SetHudAnimIfChanged(obj, 57);
        obj->y.w += obj->velY2 << 8;
        Sound_Play(35, 36);
        Sound_PlayGetChannel(31);
        obj->substate2++;
        break;
    case 2:
        Anim_Tick(obj);
        if (!obj->hitFlag && !(obj->dirFlags & 2)) {
            Obj_MoveXByTable(obj, obj->dirFlags ^ 1);
        }
        obj->xRef->w += g_GameState.windX << 8;
        obj->y.w += g_GameState.windY << 8;
        obj->velY2 += 64;
        obj->y.w += obj->velY2 << 8;
        if (obj->velY2 > 0) {
            common_SetHudAnimIfChanged(obj, 58);
            obj->groundState = 2;
            obj->substate2++;
        }
        if (Coll_ClampOrProbeCeiling(obj)) {
            common_SetHudAnimIfChanged(obj, 58);
            obj->groundState = 2;
            obj->velY2 = 0;
            obj->substate2 = 3;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (!obj->hitFlag && !(obj->dirFlags & 2)) {
            Obj_MoveXByTable(obj, obj->dirFlags ^ 1);
        }
        obj->xRef->w += g_GameState.windX << 8;
        obj->y.w += g_GameState.windY << 8;
        obj->y.w += obj->velY2 << 8;
        if ((obj->velY2 += 64) > 1664) {
            obj->velY2 = 1664;
        }
        if (obj->hitFlag || Coll_ProbeGroundThreePoints(obj, 0, 0)) {
            common_HandControlAndClear(obj);
            common_SetHudAnimIfChanged(obj, 0);
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

void common_AlignLinkedPickRot(Obj *);

/* Align the player with the linked object, then release it on a button press. */
void x14_AlignPlayerLinkedObjRelease(Obj *obj) {
    /* Keep the linked object in the argument register during both updates. */
    register Obj *linked asm("a0");
    s16 reached;

    switch (obj->substate2) {
    case 1:
        obj->timer++;
        obj->y.h.i += 8;
        reached = 0;
        if (obj->y.h.i + g_HeldObj->boxHalfH > g_HeldObj->y.h.i) {
            obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached = 1;
        }
        if (obj->velX2 < 0) {
            obj->xRef->h.i -= 8;
            if (obj->xRef->h.i <= g_HeldObj->xRef->h.i) {
                obj->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    common_AlignLinkedPickRot(obj);
                    common_StopAndCopyTableRot(obj);
                }
            }
        } else {
            obj->xRef->h.i += 8;
            if (obj->xRef->h.i >= g_HeldObj->xRef->h.i) {
                obj->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    common_AlignLinkedPickRot(obj);
                    common_StopAndCopyTableRot(obj);
                }
            }
        }
        if (obj->timer > 10) {
            common_AlignLinkedPickRot(obj);
            common_StopAndCopyTableRot(obj);
        }
        break;
    case 2:
        obj->xRef->w += g_GameState.windX << 8;
        obj->y.w += g_GameState.windY << 8;
#ifdef VERSION_JP
        if (g_PadHeld[0] & 0x8000) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x2000) {
            obj->dirFlags = 0;
        }
#else
        Coll_ClampOrProbeCeiling(obj);
        if (g_PadHeld[0] & 0x80) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x20) {
            obj->dirFlags = 0;
        }
#endif
        linked = g_HeldObj;
        linked->dirFlags = obj->dirFlags & 1;
        linked->xRef->h.i = obj->xRef->h.i;
        linked->y.h.i = obj->y.h.i + linked->boxHalfH;
        if (sp_PadPressed & sp_BtnJump) {
            obj->hitFlag = 0;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
#ifdef VERSION_JP
            if (g_PadHeld[0] & 0x4000) {
#else
            if (g_PadHeld[0] & 0x40) {
#endif
                ((Obj *)g_PlayerWork)->animTimer = 15;
            } else {
                ((Obj *)g_PlayerWork)->animTimer = 14;
            }
            if (((Obj *)g_PlayerWork)->dirFlags != ((Obj *)g_PlayerWork)->animTimer) {
                g_HeldObj->substate2 = 7;
                common_SetAnimFromStatus(obj);
                Anim_ReloadCountdown(obj);
                ((Obj *)g_PlayerWork)->dirFlags = ((Obj *)g_PlayerWork)->animTimer;
            }
            obj->groundState = 0;
            obj->velY2 = 0;
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            Sound_Play(34, 35);
            obj->velY2 = 0;
            common_SetHudAnimIfChanged(obj, 29);
            obj->rot = 512;
            obj->substate2 = 4;
        } else {
            common_HoldCurrentObjOnCircle(obj);
        }
        break;
    case 4:
        g_HeldObj->state = 2;
        g_HeldObj->substate = 3;
        g_HeldObj->substate2 = 0;
        linked = g_HeldObj;
        linked->dirFlags = obj->dirFlags & 1;
#ifdef VERSION_JP
        if (g_PadHeld[0] & 0x4000) {
#else
        if (g_PadHeld[0] & 0x40) {
#endif
            linked->dirFlags |= 2;
        }
        obj->groundState = 0;
        obj->actionId = 0;
        obj->substate = 62;
        obj->substate2 = 0;
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X14Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X14Part;

/* Shift the two products separately before adding them to the screen origin. */
#define X14_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the rotated sprite using the raw texture colors. */
void x14_DrawSpriteParts(Obj *obj) {
    X14Quad *quad;
    X14Part *part;
    /* Keep the frame in a1 and reload the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y, width, height;
    s16 screenX, screenY;
    u16 angle, back;
    u32 scale;

    if (!obj->anim) return;
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    screenX = screen;
    screenY = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X14Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        quad = (X14Quad *)sp_NextPrim;
        /* The signed tests and separate unsigned bytes keep the part pointer
           in its original stack slot and delay widening until the scale update. */
        if (*(s8 *)&obj->actionFlag) {
            u8 amount = obj->actionFlag;

            if (obj->eventFlag) {
                scale = 256 - amount;
                if (!scale) continue;
            } else {
                scale = amount + 256;
            }
            x = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            x = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->ceilingHitSide) {
            u8 amount = obj->ceilingHitSide;

            if (obj->eventFlag) {
                scale = 256 - amount;
                if (!scale) continue;
            } else {
                scale = amount + 256;
            }
            y = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            y = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->dirFlags & 1) {
            quad->x0 = X14_PROJECT(screenX, g_CosTable256, -x, -y, back, 192);
            quad->y0 = X14_PROJECT(screenY, g_SinTable, -x, -y, back, 192);
            quad->x1 = X14_PROJECT(screenX, g_CosTable256, (x + width), -y, angle, 64);
            quad->y1 = X14_PROJECT(screenY, g_SinTable, (x + width), -y, angle, 64);
            quad->x2 = X14_PROJECT(screenX, g_CosTable256, -x, (y + height), back, 64);
            quad->y2 = X14_PROJECT(screenY, g_SinTable, -x, (y + height), back, 64);
            quad->x3 = X14_PROJECT(screenX, g_CosTable256, (x + width), (y + height), angle, 192);
            quad->y3 = X14_PROJECT(screenY, g_SinTable, (x + width), (y + height), angle, 192);
        } else {
            x = -(x + width);
            quad->x1 = X14_PROJECT(screenX, g_CosTable256, -x, -y, back, 192);
            quad->y1 = X14_PROJECT(screenY, g_SinTable, -x, -y, back, 192);
            quad->x0 = X14_PROJECT(screenX, g_CosTable256, (x + width), -y, angle, 64);
            quad->y0 = X14_PROJECT(screenY, g_SinTable, (x + width), -y, angle, 64);
            quad->x3 = X14_PROJECT(screenX, g_CosTable256, -x, (y + height), back, 64);
            quad->y3 = X14_PROJECT(screenY, g_SinTable, -x, (y + height), back, 64);
            quad->x2 = X14_PROJECT(screenX, g_CosTable256, (x + width), (y + height), angle, 192);
            quad->y2 = X14_PROJECT(screenY, g_SinTable, (x + width), (y + height), angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            quad->code = 0x2D;
            if (obj->renderFlags >> 7) {
                quad->code |= 2;
            } else {
                quad->code &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) ((u16 *)&quad->uv0)[1] = obj->clut;
            if (obj->fixedDepth) {
                Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x09000000);
            } else {
                Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x09000000);
            }
            sp_NextPrim += sizeof(*quad);
        }
    } while (part++, --sp_RenderTemp);
}

/* Double the scale adjustments and tint the texture with the object intensity. */
void x14_DoubleScaleAdjustmentsTintTex(Obj *obj) {
    X14Quad *quad;
    X14Part *part;
    /* Keep the frame in a1 and reload the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y, width, height;
    s16 screenX, screenY;
    u16 angle, back;
    u32 scale;
    s32 failed;

    if (!obj->anim) return;
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    screenX = screen;
    screenY = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X14Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        quad = (X14Quad *)sp_NextPrim;
        /* The signed tests and separate unsigned bytes keep the part pointer
           in its original stack slot and delay widening until the scale update. */
        if (*(s8 *)&obj->actionFlag) {
            u8 amount = obj->actionFlag;

            if (obj->eventFlag) {
                scale = 256 - amount * 2;
                if (!scale) continue;
            } else {
                scale = amount * 2 + 256;
            }
            x = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            x = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->ceilingHitSide) {
            u8 amount = obj->ceilingHitSide;

            if (obj->eventFlag) {
                scale = 256 - amount * 2;
                if (!scale) continue;
            } else {
                scale = amount * 2 + 256;
            }
            y = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            y = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->dirFlags & 1) {
            quad->x0 = X14_PROJECT(screenX, g_CosTable256, -x, -y, back, 192);
            quad->y0 = X14_PROJECT(screenY, g_SinTable, -x, -y, back, 192);
            quad->x1 = X14_PROJECT(screenX, g_CosTable256, (x + width), -y, angle, 64);
            quad->y1 = X14_PROJECT(screenY, g_SinTable, (x + width), -y, angle, 64);
            quad->x2 = X14_PROJECT(screenX, g_CosTable256, -x, (y + height), back, 64);
            quad->y2 = X14_PROJECT(screenY, g_SinTable, -x, (y + height), back, 64);
            quad->x3 = X14_PROJECT(screenX, g_CosTable256, (x + width), (y + height), angle, 192);
            quad->y3 = X14_PROJECT(screenY, g_SinTable, (x + width), (y + height), angle, 192);
        } else {
            x = -(x + width);
            quad->x1 = X14_PROJECT(screenX, g_CosTable256, -x, -y, back, 192);
            quad->y1 = X14_PROJECT(screenY, g_SinTable, -x, -y, back, 192);
            quad->x0 = X14_PROJECT(screenX, g_CosTable256, (x + width), -y, angle, 64);
            quad->y0 = X14_PROJECT(screenY, g_SinTable, (x + width), -y, angle, 64);
            quad->x3 = X14_PROJECT(screenX, g_CosTable256, -x, (y + height), back, 64);
            quad->y3 = X14_PROJECT(screenY, g_SinTable, -x, (y + height), back, 64);
            quad->x2 = X14_PROJECT(screenX, g_CosTable256, (x + width), (y + height), angle, 192);
            quad->y2 = X14_PROJECT(screenY, g_SinTable, (x + width), (y + height), angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            quad->code = 0x2C;
            if (obj->renderFlags >> 7) {
                quad->code |= 2;
            } else {
                quad->code &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) ((u16 *)&quad->uv0)[1] = obj->clut;
            quad->r = quad->g = quad->b = *(u8 *)&obj->velX2;
            if (obj->fixedDepth) {
                failed = Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x09000000);
            } else {
                failed = Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x09000000);
            }
            if (!failed) sp_NextPrim += sizeof(*quad);
        }
    } while (part++, --sp_RenderTemp);
}

#undef X14_PROJECT

/* Start the hit reaction and orient the first object toward the second. */
void x14_StartHitReactOrientFirst(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && sp_ContactBlocked == 0) {
#endif
        s32 otherX, x;

        obj->active = 2;
        otherX = other->xRef->h.i;
        x = obj->xRef->h.i;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->dirFlags = x < otherX;
        Contact_DecTimer98((u8 *)obj, 2);
        sp_ScanCount = 0;
    }
}

/* Apply the hit reaction to the object selected by the second object’s subtype. */
void x14_ApplyHitReactObjSecond(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && sp_ContactBlocked == 0) {
#endif
        if (other->subtype == 1) {
            other->active = 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        } else {
            s32 otherX, x;

            obj->active = 2;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        sp_ScanCount = 0;
    }
}

/* Gate the directional hit response on the game state flag. */
void x14_GateDirHitRespOn(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
        s32 otherX, x;

        obj->active = 2;
        otherX = other->xRef->h.i;
        x = obj->xRef->h.i;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->dirFlags = x < otherX;
        Contact_DecTimer98((u8 *)obj, 2);
        sp_ScanCount = 0;
    }
#else
    if (!g_InputLocked) {
        if (obj->actionId != 2 && !(obj->active & 2) &&
            (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && sp_ContactBlocked == 0) {
            s32 otherX, x;

            obj->active = 2;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 2);
            sp_ScanCount = 0;
        }
    }
#endif
}

/* Apply the area-specific contact reaction and reset the second object. */
void x14_ApplyAreaSpecificContactReact(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && sp_ContactBlocked == 0) {
#endif
        if (g_Area == 7) {
            s32 otherX, x;

            obj->active = 2;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 1);
        } else {
            if (obj->xRef->h.i > other->xRef->h.i) {
                obj->dirFlags = 1;
                obj->velX2 = 512;
            } else {
                obj->dirFlags = 0;
                obj->velX2 = -512;
            }
            g_PlayerWork[9] = 10;
            obj->state = 6;
            obj->substate = 7;
            obj->substate2 = 0;
        }
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        sp_ScanCount = 0;
    }
}

/* On overlap, run the contact reaction and reset the second object's state if hit. */
void x14_OnOverlapRunContactReact(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapC(a, b) >= 0) {
        if (Contact_ApplyReactionWithSfx(a, b)) {
            Obj *obj = (Obj *)b;
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Effect_SpawnBurstEmitter(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        sp_ScanCount = 0;
    }
}

s16 Coll_ProbeSideB(u8 *, s16, s16);

/* Select the contact test by area and subtype, then apply the hit reaction. */
void x14_SelectContactTestAreaSubtype(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2)) {
#else
    if (obj->actionId != 2 && !(obj->active & 2)) {
#endif
        if (other->subtype == 1 && g_Area != 7) {
            if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i + obj->boxHalfH) &&
                (s16)sp_GroundSurface == ((*(s16 *)&other->actionId + 1) & 3)) {
                obj->active = 2;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags &= 1;
                Contact_DecTimer98((u8 *)obj, 1);
                sp_ScanCount = 0;
            }
#ifdef VERSION_JP
        } else if ((s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
        } else if ((s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && !sp_ContactBlocked) {
#endif
            s32 otherX, x;

            obj->active = 2;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 3);
            sp_ScanCount = 0;
        }
    }
}


/* Choose the scripted or normal reaction after contact. */
void x14_ChooseScriptedNormalReactContact(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (sp_ContactBlocked == 0 && obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#endif
        if (obj->actionId >= 2) {
            u8 active = 2;

            obj->active = active;
            obj->dirFlags = 1;
            obj->state = active;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        } else {
            obj->actionId = 0;
            other->active = 2;
            other->scriptControl = 1;
            common_SetHudAnimAndLatch(obj, 16, 0);
            obj->active = 6;
            obj->state = 5;
            obj->substate = 101;
            obj->substate2 = 0;
        }
        sp_ScanCount = 0;
    }
}


/* Trigger the nonzero-subtype object on contact and update the first object when allowed. */
void x14_TriggerNonzeroSubtypeObjOn(u8 *a, u8 *b) {
    Obj *obj = (Obj *)a;
    Obj *other = (Obj *)b;

#ifdef VERSION_JP
    if (!(obj->active & 2) && other->subtype && (s16)Contact_TestBoxOverlapA(a, b)) {
        other->hitFlag = 1;
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        obj->active = 2;
        obj->dirFlags = 1;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        if (other->subtype == 1) {
            Contact_DecTimer98(a, 2);
        } else {
            Contact_DecTimer98(a, 1);
        }
        sp_ScanCount = 0;
    }
#else
    if (obj->actionId != 2 && !(obj->active & 2) && other->subtype && (s16)Contact_TestBoxOverlapA(a, b)) {
        other->hitFlag = 1;
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        if (sp_ContactBlocked == 0) {
            obj->active = 2;
            obj->dirFlags = 1;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98(a, 1);
            sp_ScanCount = 0;
        }
    }
#endif
}

/* Start the hit reaction and reset both objects’ substates. */
void x14_StartHitReactResetObjs(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && sp_ContactBlocked == 0) {
#endif
        s32 otherX, x;

        obj->active = 2;
        otherX = other->xRef->h.i;
        x = obj->xRef->h.i;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->dirFlags = x < otherX;
        Contact_DecTimer98((u8 *)obj, 2);
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        sp_ScanCount = 0;
    }
}

/* Run the hit reaction and clear the scratch counter on overlap. */
void x14_RunHitReactClearScratch(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapC(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
        sp_ScanCount = 0;
    }
}

/* Choose the contact reaction and clear the script state before dispatch. */
void x14_ChooseContactReactClearScript(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (sp_ContactBlocked == 0 && obj->actionId != 2 && !(obj->active & 2) &&
        (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#endif
        if (obj->actionId >= 2) {
            u8 active = 2;

            obj->active = active;
            obj->dirFlags = 1;
            obj->state = active;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        } else {
            other->active = 2;
            other->scriptControl = 1;
            obj->actionId = 0;
            common_SetHudAnimAndLatch(obj, 16, 0);
            obj->active = 6;
            obj->state = 5;
            obj->substate = 101;
            obj->substate2 = 0;
        }
        sp_ScanCount = 0;
    }
}

/* Link the second object or select a contact reaction by mode and relative X. */
void x14_LinkSecondObjSelectContact(Obj *obj, Obj *other) {
    s16 hit = Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) return;
    switch (obj->actionId) {
    case 1:
        if (hit < 3) {
            u8 active = 2;
            other->active = 4;
            other->state = active;
            other->substate = 1;
            other->substate2 = 0;
            other->hitFlag = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = active;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !sp_ContactBlocked && !(obj->active & 2)) {
#endif
            u8 active = 2;
            s32 x, otherX;
            obj->active = active;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = active;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 1);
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


/* Reset the second object on contact and spawn an effect for type 10. */
void x14_ResetSecondObjOnContact(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapMirrored((u8 *)obj, (u8 *)other) != -1) {
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        if (obj->type == 10) {
            Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        other->active = 2;
        other->state = 1;
        other->substate = 0;
        other->substate2 = 0;
        sp_ScanCount = 0;
    }
}


/* Select the contact response from the objects' relative horizontal positions. */
void x14_SelectContactRespObjsRel(Obj *obj, Obj *other) {
    s16 hit = Contact_SeparateMinAxis(obj, other);

    if (hit && hit == 1) {
        if (obj->xRef->h.i > other->xRef->h.i) {
            obj->groundAttr = 8;
            obj->slopeAngle = 2;
        } else {
            obj->groundAttr = 9;
            obj->slopeAngle = -2;
        }
    }
}

/* Check the swept horizontal range and record the contacted object. */
void x14_CheckSweptHorizRangeRecord(Obj *obj, Obj *other) {
    s16 extent;
    s16 x;
    u16 distance;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    extent = *(s16 *)&OBJ_PAD_E4(obj)[4] - obj->xRef->h.i;
    if (extent < 0) {
        extent = -extent;
    }
    x = *(s16 *)&OBJ_PAD_E4(obj)[4] - other->xRef->h.i;
    if (obj->dirFlags & 1) {
        distance = x + (other->boxHalfW + extent);
    } else {
        distance = x + other->boxHalfW;
    }
    if (distance > other->boxW + extent) {
        return;
    }
    /* Reuse the horizontal extent for the vertical range check. */
    extent = other->boxHalfH + (*(s16 *)&OBJ_PAD_E4(obj)[6] - other->y.h.i);
    if ((u16)extent > other->boxH) {
        return;
    }
    obj->contactState = 3;
    obj->velY2 = 0;
    obj->workB = 0;
    obj->workC = 0;
    other->hitFlag = 2;
    sp_ScanCount = 0;
    sp_ContactObj = other;
}

/* On overlap, switch the first object to state 2 and trigger its effect. */
void x14_OnOverlapSwitchFirstObj(Obj *obj, Obj *other) {
    if (obj->type == 0x47 && obj->subtype >= 3) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    if ((u16)((obj->xRef->h.i - other->xRef->h.i) + (other->boxHalfW + obj->boxHalfW)) >
            other->boxW + obj->boxW) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->boxHalfH + other->boxHalfH)) >
            obj->boxH + other->boxH) {
        return;
    }
    obj->active = 2;
    obj->state = 2;
    obj->substate = 0;
    obj->substate2 = 0;
    Effect_SpawnBurstEmitter(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}


/* Clamp the active coordinate at the outer bounds or probe 16 units ahead. */
s32 x14_ClampCoordOuterBoundsProbe(Obj *obj) {
    s32 offset;

    if (obj->limitY & 1) {
        offset = -16;
        if (obj->xRef->h.i < g_CamBoundMinX - 144) {
            obj->xRef->h.i = g_CamBoundMinX - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->xRef->h.i > g_CamBoundMaxX + 144) {
            obj->xRef->h.i = g_CamBoundMaxX + 144;
            return 1;
        }
    }
    return Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, obj->limitY) != 0;
}

/* Clamp at the outer bounds, probe ahead, then check 18 units below the object. */
s32 x14_ClampOuterBoundsProbeAhead(Obj *obj) {
    s32 offset;

    if (obj->dirFlags & 1) {
        offset = -16;
        if (obj->xRef->h.i < g_CamBoundMinX - 144) {
            obj->xRef->h.i = g_CamBoundMinX - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->xRef->h.i > g_CamBoundMaxX + 144) {
            obj->xRef->h.i = g_CamBoundMaxX + 144;
            return 1;
        }
    }
    if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, obj->dirFlags & 1)) {
        return Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 18) != 0;
    }
    return 1;
}

/* Clear the contact flag on landing, or probe both sides while still airborne. */
s32 x14_ClearContactFlagOnLanding(Obj *obj) {
    if (obj->hitFlag == 1) {
        obj->hitFlag = 0;
        return 1;
    }
    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 18)) {
        obj->hitFlag = 0;
        return 1;
    }
#ifdef VERSION_EU
    if (obj->y.h.i > g_CamBoundMaxY + 128) {
#else
    if (obj->y.h.i > g_CamBoundMaxY + 120) {
#endif
        return 1;
    }
    if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i, 1)) {
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i, 0);
    }
    return 0;
}

/* Load the selected animation and its four bounding values. */
void x14_LoadAnimFourBoundingValues(Obj *obj, s16 index) {
    u8 *bounds = (u8 *)obj->parent;

    bounds += index * 4;
    obj->boxHalfW = *bounds++;
    obj->boxW = *bounds++;
    obj->boxHalfH = *bounds++;
    obj->boxH = *bounds;
    *(s16 *)&obj->actionId = index;
    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[index];
    Anim_ReloadCountdown(obj);
}


/* Check whether the point is inside the camera bounds. */
s32 x14_IsInCameraBounds(s16 *point) {
    s32 visible = (u16)(point[0] - sp_CamPosX + 0xA0) < 0x141;

    if (visible) {
        return (u16)(point[1] - sp_CamPosY + 0x6E) < 0xDD;
    }
    return 0;
}

extern s32 x14_stepIndexTable[];

/* Pick the animation and bounds from bits 1 to 3 of unkB8. */
void x14_PickAnimBoundsBits1(Obj *obj) {
    s16 index = x14_stepIndexTable[(obj->workB >> 1) & 7];
    u8 *bounds = (u8 *)obj->parent + index * 4;

    obj->boxHalfW = *bounds++;
    obj->boxW = *bounds++;
    obj->boxHalfH = *bounds++;
    obj->boxH = *bounds;
    *(s16 *)&obj->actionId = index;
    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[index];
    Anim_ReloadCountdown(obj);
}

extern void **x14_typeAnimTables[];
extern Obj *x14_typeParentData[];
extern Obj *x14_typeChildData[];

/* Initialize event tables and choose the area-seven level from entries equal to 0xFF. */
void x14_InitEventTblsChooseArea(Obj *obj) {
    s16 *work = (s16 *)((u8 *)obj + 0xB4);
    s32 i;
    s32 count;
    s32 model;

    *(s16 *)((u8 *)obj + 0xC0) = 0;
    *(s16 *)((u8 *)obj + 0xC2) = 0;
    *(s16 *)((u8 *)obj + 0xC4) = 0;
    *(s16 *)((u8 *)obj + 0xC6) = 0;
    *(s16 *)((u8 *)obj + 0x1E) = 4;
    model = sp_CommonSpriteModel;
    obj->animSelect = 0;
    *(s16 *)((u8 *)obj + 0xAE) = 0;
    obj->rotX = 0;
    obj->rotY = 0;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->scriptControl = 0;
    obj->model = model;
    *(void ***)((u8 *)obj + 0xA8) = x14_typeAnimTables[obj->type];
    obj->parent = x14_typeParentData[obj->type];
    obj->child = x14_typeChildData[obj->type];
    *(void **)((u8 *)obj + 0x24) = **(void ***)((u8 *)obj + 0xA8);
    if (g_Area == 7) {
        i = 0;
        count = 0;
        for (; i < 256; i++) {
            if (g_EventFlags[i] == 255) {
                count++;
            }
        }
        if (count <= 50) {
            i = 7;
        } else if (count <= 60) {
            i = 6;
        } else if (count <= 70) {
            i = 5;
        } else if (count <= 80) {
            i = 4;
        } else if (count <= 90) {
            i = 3;
        } else if (count <= 100) {
            i = 2;
        } else if (count <= 110) {
            i = 1;
        } else {
            i = 0;
        }
        work[8] = i;
    }
}

extern u8 x14_randChanceTableD[];

/* Count down the current animation and switch to a nearby action if available. */
void x14_CountDownAnimSwitchAction(Obj *obj) {
    s32 selected;
    X14Timing *table;
    s32 index;

    Anim_Tick(obj);
    switch (obj->substate2) {
    case 0:
        table = (X14Timing *)obj->child;
        obj->rot = 0;
        index = *(s16 *)obj->padAE;
        table += index;
        obj->timer = table->delay;
        obj->substate2++;
        /* Fall through. */
    case 1:
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        if (g_Area != 7) {
            selected = 0;
            goto checkAction;
        }
        *(s16 *)&obj->auxParamA = 0;
        if ((u16)(obj->xRef->h.i - sp_CameraX + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if ((u16)(obj->y.h.i - sp_CameraY + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if (!x14_randChanceTableD[Rand() & 15]) {
            *(s16 *)&obj->auxParamA = 2;
        } else {
            *(s16 *)&obj->auxParamA = 1;
        }
        selected = 1;
checkAction:
        if (selected) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

void x14_SpawnTwoGroupsTwelveEffects(s16 subtype, s16 x, s16 y, s16 z);

/* Choose a visible destination and play the departure and arrival animations. */
void x14_ChooseVisDestPlayDeparture(Obj *obj) {
    /* Keep the work pointer in s0 and the destination index in a0. */
    register u16 *work asm("s0") = &obj->animSelect;
    s16 *point;
    s32 found, count, visible;
    s32 i;
    register s32 index asm("a0");

    switch (obj->substate2) {
    case 0:
        count = 0;
        point = (s16 *)obj->child;
        obj->rot = 0;
        obj->slopeAngle = 0;
        for (index = 0; index < 16; index++) {
            if ((u16)(point[0] - sp_CamPosX + 0xA0) < 0x141) {
                found = (u16)(point[1] - sp_CamPosY + 0x6E) < 0xDD;
            } else {
                found = 0;
            }
            count += found;
            point += 4;
            /* A scalar write keeps the camera reads inside the visibility loop. */
            *(s16 *)((u8 *)obj + 0xB0) |= found << index;
        }
        if (count) {
            found = 0;
            for (i = 0; i < 16; i++) {
                index = Rand() & 15;
                if ((obj->slopeAngle >> index) & 1) {
                    *(s16 *)obj->padAE = index;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                for (i = 0; i < 16; i++) {
                    if ((obj->slopeAngle >> i) & 1) {
                        *(s16 *)obj->padAE = i;
                        break;
                    }
                }
            }
        } else {
            *(s16 *)obj->padAE = 0;
        }
        obj->eventFlag = count;
        obj->substate2++;
#ifndef VERSION_JP
        x14_SpawnTwoGroupsTwelveEffects(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 1:
        {
            u8 *bounds = (u8 *)obj->parent;

            bounds += 12;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            *(s16 *)&obj->actionId = 3;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[3];
            Anim_ReloadCountdown(obj);
        }
        obj->active = 2;
#ifdef VERSION_JP
        obj->timer = 10;
#else
        obj->timer = 30;
#endif
        obj->substate2++;
        if (work[7] == 1) {
            g_HudHidden = 0;
            g_EventLocked = 0;
            work[7] = 0;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 16;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 4;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[4];
                Anim_ReloadCountdown(obj);
            }
            obj->velY = -1024;
            obj->timer = 30;
            obj->substate2++;
        }
        if (sp_FrameCount & 3) {
            obj->inView = 0;
        }
        break;
    case 3:
        if (sp_FrameCount & 1) {
            obj->inView = 0;
        }
        Anim_Tick(obj);
        obj->velY += 32;
        obj->y.w += obj->velY << 8;
        if (obj->velY > -512) {
            obj->inView = 0;
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 4:
        obj->inView = 0;
        if (--obj->timer == -1) {
            point = (s16 *)obj->child;
            point += *(s16 *)obj->padAE * 4;
            obj->x.h.i = point[0];
            obj->y.h.i = point[1];
            obj->subtype = point[3];
            obj->substate2++;
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 16;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 4;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[4];
                Anim_ReloadCountdown(obj);
            }
#ifdef VERSION_JP
            obj->timer = 40;
#else
            x14_SpawnTwoGroupsTwelveEffects(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            obj->timer = 60;
#endif
            Obj_SetFacingByX(obj);
        }
        break;
    case 5:
        Anim_Tick(obj);
        if (sp_FrameCount & 3) {
            obj->inView = 0;
        }
        if (--obj->timer == -1) {
            if (obj->subtype == 1) {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 0;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
                    Anim_ReloadCountdown(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    bounds += 8;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 2;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
                    Anim_ReloadCountdown(obj);
                }
            }
            if ((u16)(obj->xRef->h.i - sp_ViewLeft + 16) > 352) {
                visible = 0;
            } else {
                visible = (u16)(sp_ViewBottom - obj->y.h.i + 16) <= 256;
            }
            if (!visible) {
                obj->substate2 = 0;
                obj->inView = 0;
            } else {
                obj->inView = 1;
                obj->active = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
                obj->substate++;
            }
        }
        break;
    }
}

extern u8 x14_randChanceTableC[];
extern u8 x14_randChanceTableB[];
extern u8 x14_randChanceTable[];
extern void (*x14_areaHandlers[])(Obj *);
extern u16 x14_phaseWorkValues[];

/* Face the camera and cycle the area-seven actions or wait for the next choice. */
void x14_FaceCamCycleAreaSeven(Obj *obj) {
    s32 selected;
    u16 *work = &obj->animSelect;
    u8 *table;
    s32 direction;

    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        Obj_SetFacingByX(obj);
        if (!*(u16 *)&obj->auxParamA) {
            if (obj->animSelect < 1800) {
                table = x14_randChanceTableC;
            } else if (obj->animSelect < 3600) {
                table = x14_randChanceTableB;
            } else {
                table = x14_randChanceTable;
            }
            if (!table[Rand() & 15]) {
                obj->substate++;
                obj->substate2 = 0;
                return;
            }
        }
        /* Preserve the area and angle load order as in x14_ChooseActionFaceCamRun. */
        *(s32 *)((u8 *)obj + 0x38) =
            Math_Atan2((s16)(sp_CameraX - obj->xRef->h.i), (s16)(sp_CameraY - obj->y.h.i)) & 255;
        obj->workA = g_Area;
        direction = ((((volatile Obj *)obj)->originZ + 8) & 255) >> 4;
        obj->workB = direction;
#ifndef VERSION_JP
        obj->dirFlags = ~((direction - 4) >> 3) & 1;
#endif
        obj->substate2++;
        if (work[9] < 2) {
            if (work[8]) {
                if (work[6] > work[8] - 1) work[6] = 0;
                work[1] = x14_phaseWorkValues[work[6]];
                work[6]++;
            } else if (x14_randChanceTable[Rand() & 15]) {
                work[1] = 7;
            } else {
                obj->substate2 = 2;
                obj->timer = 40;
                return;
            }
        } else {
            work[1] = 7;
            work[9] = 0;
        }
        /* Fall through. */
    case 1:
#ifndef VERSION_JP
        if (g_PlayerControlMode == 3) break;
#endif
        x14_areaHandlers[work[1]](obj);
        if (work[1] == 7 || *(s16 *)&obj->actionId != 18) break;
        if (g_Area != 7) {
            selected = 0;
            goto checkAction;
        }
        *(s16 *)&obj->auxParamA = 0;
        if ((u16)(obj->xRef->h.i - sp_CameraX + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if ((u16)(obj->y.h.i - sp_CameraY + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if (!x14_randChanceTableD[Rand() & 15]) {
            *(s16 *)&obj->auxParamA = 2;
        } else {
            *(s16 *)&obj->auxParamA = 1;
        }
        selected = 1;
checkAction:
        if (selected) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}


/* Choose an action, face the camera and run the area handler until its delay ends. */
void x14_ChooseActionFaceCamRun(Obj *obj) {
    u8 *table;
    s32 direction;

#ifndef VERSION_JP
    if (g_GameState.paused || g_PlayerControlMode == 3) {
        obj->substate++;
        obj->substate2 = 0;
        return;
    }
#endif
    if (g_Area == 7) {
        x14_FaceCamCycleAreaSeven(obj);
        return;
    }
    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        if (obj->animSelect < 1800) {
            table = x14_randChanceTableC;
        } else if (obj->animSelect < 3600) {
            table = x14_randChanceTableB;
        } else {
            table = x14_randChanceTable;
        }
        if (!table[Rand() & 15]) {
            obj->substate++;
            obj->substate2 = 0;
            return;
        }
        /* The scalar store and volatile reload preserve the area and angle load order. */
        *(s32 *)((u8 *)obj + 0x38) =
            Math_Atan2((s16)(sp_CameraX - obj->xRef->h.i), (s16)(sp_CameraY - obj->y.h.i)) & 255;
        obj->workA = g_Area;
        direction = ((((volatile Obj *)obj)->originZ + 8) & 255) >> 4;
        obj->workB = direction;
#ifndef VERSION_JP
        obj->dirFlags = ~((direction - 4) >> 3) & 1;
#endif
        obj->substate2++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        x14_areaHandlers[g_Area](obj);
#else
        if (g_PlayerControlMode != 3) {
            x14_areaHandlers[g_Area](obj);
        }
#endif
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

void x14_SpawnBossFollowSprite(Obj *parent);

/* Bounce twice, spinning on the second bounce, then wait after landing. */
void x14_BounceTwiceSpinningOnSecond(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceB;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        obj->groundState = 1;
        obj->substate2++;
        {
            u8 *bounds = (u8 *)obj->parent;

            bounds += 64;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            *(s16 *)&obj->actionId = 16;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[16];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        x14_ClampCoordOuterBoundsProbe(obj);
        obj->velY += 48;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->hitFlag = 0;
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if ((obj->velY += 48) > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        Obj_MoveXByTable(obj, obj->limitY);
        x14_ClampCoordOuterBoundsProbe(obj);
        if (x14_ClearContactFlagOnLanding(obj)) {
            obj->groundState = 1;
            obj->velY = -512;
            obj->velX = 384;
            obj->substate2++;
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 60;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 15;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[15];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 3:
        if (obj->limitY & 1) {
            obj->xRef->w -= obj->velX << 8;
            obj->rot = (obj->rot + 20) & 255;
        } else {
            obj->xRef->w += obj->velX << 8;
            obj->rot = (obj->rot - 20) & 255;
        }
        if (x14_ClampCoordOuterBoundsProbe(obj)) {
            obj->velX = 0;
        }
        if ((obj->velY += 32) > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x14_ClearContactFlagOnLanding(obj)) {
                obj->timer = 240;
                obj->groundState = 0;
                obj->rot = 0;
                obj->velX = 0;
                obj->dirFlags &= 1;
                obj->substate2++;
                {
                    u8 *bounds = (u8 *)obj->parent;

                    bounds += 52;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 13;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[13];
                    Anim_ReloadCountdown(obj);
                }
#ifndef VERSION_JP
                x14_SpawnBossFollowSprite(obj);
#endif
            }
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
#ifdef VERSION_JP
            obj->substate2++;
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 56;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 14;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[14];
                Anim_ReloadCountdown(obj);
            }
#else
            obj->substate = 2;
            obj->substate2 = 0;
            obj->substate3 = 0;
#endif
        }
        break;
#ifdef VERSION_JP
    case 5:
        if (Anim_Tick(obj)) {
            obj->onFlaggedCell = 0;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            obj->rot = 0;
        }
        break;
#endif
    }
}

/* Time the animation changes, then turn the player toward the object and reset. */
void x14_TimeAnimChangesTurnPlayer(Obj *obj) {
    Obj *player;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->timer = 8;
        obj->substate2++;
        {
            u8 *bounds = (u8 *)obj->parent;

            bounds += 44;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            *(s16 *)&obj->actionId = 11;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[11];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 48;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 12;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[12];
                Anim_ReloadCountdown(obj);
            }
            obj->timer = 8;
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        {
            u8 *bounds = (u8 *)obj->parent;

            bounds += 48;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            *(s16 *)&obj->actionId = 12;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[12];
            Anim_ReloadCountdown(obj);
        }
        obj->timer = 120;
        obj->substate2++;
        break;
    case 4:
        if (--obj->timer == -1) {
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 48;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 12;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[12];
                Anim_ReloadCountdown(obj);
            }
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 5:
        Anim_Tick(obj);
        /* The original tests player before assigning it. */
        if (!(player->active & 2) && --obj->timer == -1) {
            s32 x, playerX;

            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 56;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 14;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[14];
                Anim_ReloadCountdown(obj);
            }
            player = &g_Player;
            obj->substate2++;
            player->active = 2;
            x = obj->xRef->h.i;
            playerX = g_Player.xRef->h.i;
            g_Player.state = 2;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_Player.dirFlags = playerX < x;
            Contact_DecTimer98((u8 *)player, 1);
        }
        break;
    case 6:
        if (Anim_Tick(obj)) {
            obj->active = 1;
            obj->onFlaggedCell = 0;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            obj->rot = 0;
        }
        break;
    case 7:
        break;
    }
}

/* Track the falling object, play an impact effect, then bounce and settle. */
void x14_TrackFallingObjPlayImpact(Obj *obj) {
    s32 hit;
    /* Holding X and the bounds pointer separately keeps the animation
       pointer load between the two tracking stores. */
    register s32 startX __asm__("v0");
    s32 startY;
    void **animations;
    register u8 *bounds __asm__("v1");

    switch (obj->substate2) {
    case 0:
        g_GameState.inputLocked = 1;
        g_GameState.hudHidden = 1;
        g_GameState.eventLock = 1;
        /* Struct accesses keep the position loads after these stores. */
        ((struct { u8 mode; } *)&g_FadeMode)->mode = 3;
        ((Fix32 *)&g_CamTargetOffset)->w = 0;
        bounds = (u8 *)obj->parent;
        startX = obj->xRef->w;
        startY = obj->y.w;
        sp_CamTargetY = startY;
        animations = *(void ***)obj->padA8;
        sp_CamTargetX = startX;
        obj->groundState = 0;
        obj->scriptControl = 1;
        obj->substate2++;
        bounds += 60;
        obj->boxHalfW = *bounds++;
        obj->boxW = *bounds++;
        obj->boxHalfH = *bounds++;
        obj->boxH = *bounds;
        *(s16 *)&obj->actionId = 15;
        obj->anim = animations[15];
        Anim_ReloadCountdown(obj);
        obj->moveTable = g_MoveTableBounceL;
        break;
    case 1:
        if (obj->dirFlags & 2) {
            obj->y.w += 0x48000;
            hit = x14_ClearContactFlagOnLanding(obj);
        } else {
            Obj_MoveXByFacingTable(obj);
            hit = x14_ClampOuterBoundsProbeAhead(obj);
        }
        if (hit) {
            /* Load all impact coordinates before advancing the state. */
            register s32 x __asm__("a1") = obj->x.h.i;
            register s32 y __asm__("a2") = obj->y.h.i;
            register s32 z __asm__("a3") = obj->z.h.i;
            obj->scriptControl = 0;
            obj->substate2++;
            Effect_Spawn(1, x, y, z);
            Sound_PlayGetChannel(6);
        }
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 20) & 255;
        } else {
            obj->rot = (obj->rot - 20) & 255;
        }
        goto track;
    case 2:
        if (obj->dirFlags & 2) obj->limitY = obj->dirFlags & 1;
        else obj->limitY = ~obj->dirFlags & 1;
        Sound_PlayGetChannel(7);
        obj->velY = -1024;
        obj->groundState = 1;
        obj->scriptControl = 0;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate2++;
        /* Fall through. */
    case 3:
        if (obj->limitY) {
            obj->rot = (obj->rot + 20) & 255;
        } else {
            obj->rot = (obj->rot - 20) & 255;
        }
        Obj_MoveXByTable(obj, obj->limitY);
        x14_ClampCoordOuterBoundsProbe(obj);
        if ((obj->velY += 64) > 1024) obj->velY = 1024;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x14_ClearContactFlagOnLanding(obj)) {
                obj->groundState = 0;
                obj->rot = 0;
                obj->substate2++;
                obj->dirFlags &= 1;
            }
        }
track:
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 4:
        {
            u8 *bounds = (u8 *)obj->parent;

            bounds += 52;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            *(s16 *)&obj->actionId = 13;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[13];
            Anim_ReloadCountdown(obj);
        }
        obj->timer = 60;
        obj->substate2++;
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        g_FadeMode = 6;
#ifndef VERSION_JP
        x14_SpawnBossFollowSprite(obj);
#endif
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->rot = 0;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

extern u8 g_EvilPigGateStates[];
extern s16 x14_areaTextIds[];

/* Play the area event once, wait for it to finish, then restore the animation. */
void x14_PlayAreaEventWaitFinish(Obj *obj) {
    SPos pos;
    Obj *event;

    Obj_DispatchIfVisible(obj);
    Anim_Tick(obj);
    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        g_InputLocked = 1;
        /* Keep the timer store ahead of the area lookup. */
        do {
            obj->timer = 60;
        } while (0);
        if (g_EvilPigGateStates[g_Area] == 2) {
            obj->substate2 = 4;
        } else {
#ifndef VERSION_JP
            g_PlayerInteractHit = 2;
#endif
            g_EvilPigGateStates[g_Area] = 2;
            obj->substate2++;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
            {
                u8 *bounds = (u8 *)obj->parent;

                bounds += 76;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                *(s16 *)&obj->actionId = 19;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[19];
                Anim_ReloadCountdown(obj);
            }
#ifndef VERSION_JP
            g_PlayerInteractHit = 0;
#endif
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        *(Obj **)((u8 *)obj + 0xA0) = Text_CreateDefault(2, x14_areaTextIds[g_Area], &pos);
        obj->substate2++;
        break;
    case 3:
        event = *(Obj **)((u8 *)obj + 0xA0);
        if (event->state == 2) {
            event->state = 3;
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            g_InputLocked = 0;
            obj->state++;
            obj->substate = 0;
            obj->substate2 = 0;
            if (!obj->subtype) {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 0;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
                    Anim_ReloadCountdown(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    bounds += 8;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 2;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
                    Anim_ReloadCountdown(obj);
                }
            }
        }
        break;
    }
}

/* Initialize the area event and dispatch its active and hit reaction states. */
void x14_InitAreaEventDispatchHit(Obj *obj) {
    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            Obj_SetFacingByX(obj);
            x14_InitEventTblsChooseArea(obj);
            if (!obj->subtype) {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 0;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
                    Anim_ReloadCountdown(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->parent;

                    bounds += 8;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 2;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
                    Anim_ReloadCountdown(obj);
                }
            }
            g_ActiveTargetObj = (u32)obj;
            obj->substate++;
            break;
        case 1:
            if (g_GameplayActive) {
                x14_PlayAreaEventWaitFinish(obj);
            }
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x14_ChooseVisDestPlayDeparture(obj);
            break;
        case 1:
            x14_ChooseActionFaceCamRun(obj);
            break;
        case 2:
            x14_CountDownAnimSwitchAction(obj);
            break;
        }
        obj->animSelect++;
        break;
    case 2:
        if (*(u16 *)((u8 *)obj + 0xC2) == 1) {
            g_HudHidden = 0;
            g_EventLocked = 0;
            *(u16 *)((u8 *)obj + 0xC2) = 0;
        }
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x14_BounceTwiceSpinningOnSecond(obj);
            break;
        case 1:
            x14_TimeAnimChangesTurnPlayer(obj);
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
#ifndef VERSION_JP
                x14_SpawnBossFollowSprite(obj);
#endif
                obj->rot = 0;
                obj->substate2++;
                {
                    u8 *bounds = (u8 *)obj->parent;

                    bounds += 56;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    *(s16 *)&obj->actionId = 14;
                    obj->anim = (*(void ***)((u8 *)obj + 0xA8))[14];
                    Anim_ReloadCountdown(obj);
                }
                break;
            case 1:
                if (Anim_Tick(obj)) {
                    obj->onFlaggedCell = 0;
                    obj->active = 1;
                    obj->state = 1;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    obj->substate3 = 0;
                }
                break;
            }
            break;
        case 3:
            x14_TrackFallingObjPlayImpact(obj);
            break;
        case 4:
            if (obj->substate2 == 1) {
                obj->inView = 0;
            }
            break;
        }
        obj->animSelect++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s32 x14_areaSfxIdsC[];

/* Play the sound selected by the current area. */
void x14_PlayAreaSound(void) {
    Sound_PlayGetChannel(x14_areaSfxIdsC[g_Area]);
}

extern s32 x14_areaSfxIdsD[];

/* Play the sound selected by the current area. */
void x14_PlayAreaSound2(void) {
    Sound_PlayGetChannel(x14_areaSfxIdsD[g_Area]);
}
