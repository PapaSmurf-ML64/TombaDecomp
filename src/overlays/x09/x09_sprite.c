#include "common.h"

extern void *x09_variantAnims[];

/* Select the sprite by subtype, then animate it relative to the camera. */
void x09_SelectSpriteSubtypeAnimRel(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->clut = GetClut(128, 511);
        if (obj->subtype == 5) {
            obj->drawMode = 0;
        } else {
            obj->drawMode = 7;
        }
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 3:
        case 4:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->z.h.i = 200;
            obj->depth = 2;
            obj->anim = x09_variantAnims[obj->variant];
            break;
        case 5:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->z.h.i = -100;
            obj->depth = 2;
            obj->anim = x09_variantAnims[obj->variant];
            break;
        case 6:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->z.h.i = 200;
            /* Read g_InvNavyEvilPigBag after the depth store via the game-state array. */
            if (!g_GameState.invNavyEvilPigBag) {
                obj->originX = 76;
            } else {
                obj->originX = 152;
            }
            obj->depth = 2;
            obj->anim = x09_variantAnims[obj->variant];
            break;
        case 7:
        case 8:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->z.h.i = 200;
            obj->depth = 2;
            obj->anim = x09_variantAnims[obj->variant];
            break;
        case 9:
            obj->renderFlags = 1;
            obj->tpage = 14;
            obj->z.h.i = 100;
            obj->depth = -18;
            obj->clut = GetClut(128, 510);
            obj->anim = x09_variantAnims[obj->variant];
            break;
        }
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype == 5) {
            Obj_DispatchIfVisible(obj);
        } else {
            obj->inView = 1;
            /* Keep the Y camera load after the X store. */
            *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
            obj->y.h.i = obj->originY - sp_ViewBottom;
            ObjList3_Push(obj);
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

typedef struct {
    u8 layer;
    u8 pad;
    s16 attribute;
    u16 clutX, clutY;
    void **animations;
} X09SpriteType;

extern X09SpriteType x09_spriteTypes[];

/* Set up a sprite, then draw and animate it relative to the camera. */
void x09_SetUpSpriteDrawAnim(Obj *obj) {
    u8 state = obj->state;
    X09SpriteType *type;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->dirFlags = 1;
        obj->renderFlags = 1;
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        type = &x09_spriteTypes[obj->subtype];
        obj->tpage = type->attribute;
        obj->clut = GetClut(type->clutX, type->clutY);
        obj->depth = type->layer;
        obj->anim = type->animations[obj->variant];
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->inView = 1;
        /* Keep the Y camera load after the X store. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

typedef struct {
    s16 x, y, z;
    s16 pad;
} X09PathPoint;

typedef struct {
    s16 segment;
    s16 speed;
    s16 azimuth;
    s16 pitch;
    s32 remaining;
    s32 length;
} X09PathState;

extern X09PathPoint x09_railPoints[];

/* Advance past completed path segments and calculate the active segment angles. */
void x09_PathAdvance(Obj *obj) {
    X09PathState *path = (X09PathState *)&obj->animSelect;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 length;

    for (;;) {
        s32 index = path->segment;

        dx = x09_railPoints[index + 1].x - x09_railPoints[index].x;
        dz = x09_railPoints[index + 1].z - x09_railPoints[index].z;
        dy = x09_railPoints[index + 1].y - x09_railPoints[index].y;
        length = SquareRoot0(dx * dx + dz * dz);
        if (length != 0) {
            path->length = length * 256;
            if (path->remaining < path->length) {
                break;
            }
            path->remaining -= path->length;
        }
        path->segment++;
    }
    path->pitch = ratan2(dy, length);
    path->azimuth = ratan2(dz, dx);
}

/* Position the object and player along the current path segment. */
void x09_PathPlace(Obj *obj) {
    X09PathState *path = (X09PathState *)&obj->animSelect;
    /* Keep the Y offset separate from the path index during scheduling. */
    register s32 dy __asm__("$3");

    obj->originZ = (rsin(path->azimuth) * path->remaining) >> 20;
    obj->originX = (rcos(path->azimuth) * path->remaining) >> 20;
    obj->originY = (rsin(path->pitch) * path->remaining) >> 20;
    obj->x.h.i = x09_railPoints[path->segment].x + obj->originX;
    dy = obj->originY - 8;
    obj->y.h.i = x09_railPoints[path->segment].y + dy;
    obj->z.h.i = x09_railPoints[path->segment].z + obj->originZ;
    g_Player.x.h.i = obj->x.h.i;
    g_Player.y.h.i = obj->y.h.i;
    g_Player.z.h.i = obj->z.h.i;
}

extern u8 g_CameraWork[];
/* Scratchpad copy of the object position. A struct keeps each store after its load. */
extern struct { s32 x, y, z; } sp_CamPosX32;
extern s16 sp_ObjList5SavedCount;
extern Obj **sp_ObjList5Saved;

/* Move along the path by mode, then turn the object and the g_CameraWork angles toward the path. */
void x09_PathMove(Obj *obj) {
    s32 *cam = (s32 *)g_CameraWork;
    X09PathState *path = (X09PathState *)&obj->animSelect;
    s32 cur;
    s32 next;
    s16 diff; /* The 16-bit difference and its int copy give the original register use. */
    s32 d;
    s32 n;
    Obj **list;
    Obj *other;

    switch (obj->substate) {
    case 0:
        obj->substate++;
        path->speed = 0x400;
        path->segment = 2;
        path->remaining = 0;
        obj->x.h.i = x09_railPoints[2].x;
        obj->y.h.i = x09_railPoints[path->segment].y - 8;
        obj->z.h.i = x09_railPoints[path->segment].z;
        x09_PathAdvance(obj);
        break;
    found:
        other->active = 6;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        goto advance;
    case 1:
        path->speed += 0x20;
        if (path->speed > 0xC00) {
            path->speed = 0xC00;
        }
        path->remaining += path->speed;
        if ((u32)path->length < (u32)path->remaining) {
            path->remaining -= path->length;
            path->segment++;
            x09_PathAdvance(obj);
        }
        x09_PathPlace(obj);
        if (path->segment >= 0x66) {
            n = sp_ObjList5SavedCount;
            list = sp_ObjList5Saved;
            if (n == 0) {
                goto advance;
            }
        scan:
            other = *list++;
            n--;
            if (other->active & 3) {
                goto found;
            }
            if (n) {
                goto scan;
            }
        advance:
            obj->substate++;
        }
        break;
    case 2:
        path->speed += 0x20;
        if (path->speed > 0xC00) {
            path->speed = 0xC00;
        }
        path->remaining += path->speed;
        if ((u32)path->length < (u32)path->remaining) {
            path->remaining -= path->length;
            path->segment++;
            x09_PathAdvance(obj);
        }
        x09_PathPlace(obj);
        if (path->segment >= 0x6C) {
            obj->substate++;
            g_GameState.areaTransitionState = 3;
            g_NextStage = 9;
            g_GameState.cameraTransitionFlag = 0;
            g_NextArea = 0;
            g_NextEntry = 2;
        }
        break;
    case 3:
        if (path->segment < 0x77) {
            path->remaining += path->speed;
            if ((u32)path->length < (u32)path->remaining) {
                path->remaining -= path->length;
                path->segment++;
                x09_PathAdvance(obj);
            }
            x09_PathPlace(obj);
        }
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
    g_Player.active = 5;
    sp_CamPosX32.x = obj->x.w;
    sp_CamPosX32.y = obj->y.w;
    sp_CamPosX32.z = obj->z.w;

    cur = obj->rot;
    diff = (path->pitch - cur) & 0xFFF;
    d = diff;
    if (d == 0) {
        next = cur & 0xFFF;
    } else {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                next = cur + 0x10;
            } else if (d < 0x10) {
                next = cur + 1;
            } else {
                next = cur + 4;
            }
        } else if (d <= 0xFE0) {
            next = cur - 0x10;
        } else if (d <= 0xFF0) {
            next = cur - 4;
        } else {
            next = cur - 1;
        }
        next &= 0xFFF;
    }
    obj->rot = next;

    cur = obj->rotY;
    diff = (path->azimuth - cur) & 0xFFF;
    d = diff;
    if (d == 0) {
        next = cur & 0xFFF;
    } else {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                next = cur + 0x10;
            } else if (d < 0x10) {
                next = cur + 1;
            } else {
                next = cur + 4;
            }
        } else if (d <= 0xFE0) {
            next = cur - 0x10;
        } else if (d <= 0xFF0) {
            next = cur - 4;
        } else {
            next = cur - 1;
        }
        next &= 0xFFF;
    }
    obj->rotY = next;

    cur = cam[9];
    diff = (obj->rotY - cur) & 0xFFF;
    d = diff;
    if (d != 0) {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                cam[9] = cur + 8;
            } else if (d < 8) {
                cam[9] = cur + 1;
            } else {
                cam[9] = cur + 2;
            }
        } else if (d <= 0xFE0) {
            cam[9] = cur - 8;
        } else if (d <= 0xFF8) {
            cam[9] = cur - 2;
        } else {
            cam[9] = cur - 1;
        }
        cam[9] &= 0xFFF;
    }
    cam[9] &= 0xFFF;

    cur = cam[8];
    diff = (obj->rot - cur) & 0xFFF;
    d = diff;
    if (d != 0) {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                cam[8] = cur + 8;
            } else if (d < 8) {
                cam[8] = cur + 1;
            } else {
                cam[8] = cur + 2;
            }
        } else if (d <= 0xFE0) {
            cam[8] = cur - 8;
        } else if (d <= 0xFF8) {
            cam[8] = cur - 2;
        } else {
            cam[8] = cur - 1;
        }
        cam[8] &= 0xFFF;
    }
    cam[8] &= 0xFFF;
}

extern void *x09_clutImagesA[], *x09_clutImagesB[], *x09_spriteAnimB;

/* Save the initial coordinates, load two palette rows, then update the sprite. */
void x09_SaveInitCoordsLoadTwo(Obj *obj) {
    switch (obj->state) {
    case 0:
        g_Player.active = 5;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->drawMode = 0;
        obj->depth = 0;
        obj->dirFlags = 0;
        obj->auxWork32 = obj->x.h.i;
        *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
        obj->scale = obj->z.h.i;
        /* Index g_MouseFormActive through the flag table to keep the load after the saves. */
        if (g_EventFlags2[0x62]) {
            Gfx_LoadImageXYWH(x09_clutImagesA[4], 144, 496, 16, 1);
            Gfx_LoadImageXYWH(x09_clutImagesB[4], 144, 497, 16, 1);
#ifndef VERSION_JP
        } else if (g_PsychicFishActive) {
            Gfx_LoadImageXYWH(x09_clutImagesA[4], 144, 496, 16, 1);
            Gfx_LoadImageXYWH(x09_clutImagesB[4], 144, 497, 16, 1);
#endif
        } else {
            Gfx_LoadImageXYWH(x09_clutImagesA[g_PlayerOutfit], 144, 496, 16, 1);
            Gfx_LoadImageXYWH(x09_clutImagesB[g_EquippedPants], 144, 497, 16, 1);
        }
        obj->tpage = 1;
        obj->renderFlags = 0x80;
        obj->state++;
        obj->model = sp_TexSlots[6];
        obj->anim = x09_spriteAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        x09_PathMove(obj);
        Anim_Tick(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Attach below an active type-10 object within range of the player. */
s32 x09_AttachStageEffectInRange(Obj *obj) {
    Obj **list = (Obj **)sp_VisList;
    Obj *player = &g_Player;
    Obj *other;

    sp_ScanCount = sp_VisListCount;
    if (sp_ScanCount == 0) goto done;
    /* Keep the type test in the loop and separate from the subtype mask. */
next:
    other = *list++;
    sp_ScanCount--;
    if ((other->active & 1) && *((u8 *)other + 2) == 10 && !(other->subtype & 0x80) &&
        (u16)(player->xRef2->h.i - other->xRef2->h.i + 45) <= 90 &&
        (u16)(player->xRef->h.i - other->xRef->h.i + 96) <= 192 &&
        (u16)(player->y.h.i - other->y.h.i + 64) <= 128) {
        obj->x.h.i = other->x.h.i;
        obj->y.h.i = other->y.h.i - 16;
        obj->z.h.i = other->z.h.i;
        obj->parent = other;
        return 1;
    }
    if (sp_ScanCount) goto next;
done:
    return 0;
}

extern void *x09_spriteAnimsA[];

/* Follow a nearby target, flag it after a delay, then clear the event. */
void x09_FollowTargetFlagDelayClear(Obj *obj) {
    u8 state = obj->state;
    Obj *target;

    switch (state) {
    case 0:
        obj->state++;
        obj->depth = -11;
        obj->tpage = 11;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[3];
        obj->anim = x09_spriteAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (g_ItemUseActive && g_ActiveItemId == 0x75 && x09_AttachStageEffectInRange(obj)) {
                obj->timer = 30;
                obj->substate++;
            }
            break;
        case 1:
            target = obj->parent;
            obj->x.h.i = target->x.h.i;
            obj->y.h.i = target->y.h.i - 16;
            obj->z.h.i = target->z.h.i;
            Anim_Tick(obj);
            if (--obj->timer == -1) {
                obj->substate++;
#ifndef VERSION_JP
                target->active = 2;
#endif
                target->substate = 8;
                target->substate2 = 0;
                target->subtype |= 0x80;
                obj->timer = 100;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            Anim_Tick(obj);
            if (--obj->timer == -1) {
                obj->substate = 0;
#ifdef VERSION_JP
                g_HudHidden = 0;
#endif
                g_EventLocked = 0;
                g_InputLocked = 0;
                g_ItemUseActive = 0;
            }
            Obj_DispatchIfVisible(obj);
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Start and advance the rotation sequence when the player is in range. */
void x09_RotationSequence(Obj *obj) {
    u8 phase = obj->substate2;

    switch (phase) {
    case 0:
        if ((u16)(obj->xRef->h.i - sp_CameraX + 32) < 65 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) < 97) {
            s32 mode = g_PlayerAreaFlag;

            if (mode == 1) {
                break;
            }
            if (mode == 2) {
                obj->substate2 = phase + 1;
                obj->velY2 = 0;
            } else if (g_GameplayActive == 0) {
                obj->substate2 = 3;
                obj->rotY = 0xA00;
            }
        }
        break;
    case 1: {
        s32 angle = ((u32)obj->rotY - 32) & 0xFFF;

        obj->rotY = angle;
        if (angle <= 0xA00) {
            obj->substate2++;
        }
        break;
    }
    case 2:
        break;
    case 3: {
        s32 angle = ((u32)obj->rotY + 32) & 0xFFF;

        obj->rotY = angle;
        if (angle == 0) {
            obj->substate2 = 0;
        }
        break;
    }
    }
}


/* Update the paired rotating objects and synchronize their phases. */
void x09_UpdatePairedRotObjsSync(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    case 1: {
        s32 subtype;

        Obj_DispatchIfVisible(obj);
        subtype = obj->subtype;
        if (subtype == 0) {
            goto primary;
        }
        if (subtype == state) {
            goto paired;
        }
        break;
    primary:
        x09_RotationSequence(obj);
        break;
    paired: {
        s32 phase = obj->substate2;
        s32 angle;

        switch (phase) {
        case 0: {
            u8 next = obj->parent->substate2;

            obj->substate2 = next;
            if (next == 3) {
                obj->rotY = 0x600;
            }
            break;
        }
        case 1:
            angle = ((u32)obj->rotY + 32) & 0xFFF;
            obj->rotY = angle;
            if (angle >= 0x600) {
                obj->substate2++;
            }
            break;
        case 2:
            break;
        case 3:
            angle = ((u32)obj->rotY - 32) & 0xFFF;
            obj->rotY = angle;
            if (angle == 0) {
                obj->substate2 = 0;
            }
            break;
        }
        break;
    }
    }
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern s16 x09_subtypeBoxes[][4];
void x09_MapObjsSubtypeChildOffset(Obj *);
void x09_ApplyParentMatrix(Obj *);

/* Load subtype bounds, save the initial position and update the object's range. */
void x09_LoadSubtypeBoundsSaveInit(Obj *obj) {
    u8 state = obj->state;
    u8 step;
    s16 range;

    switch (state) {
    case 0:
        step = obj->substate;
        switch (step) {
        case 0:
            obj->substate = step + 1;
            obj->boxHalfW = x09_subtypeBoxes[obj->subtype][0];
            obj->boxW = x09_subtypeBoxes[obj->subtype][1];
            obj->boxHalfH = x09_subtypeBoxes[obj->subtype][2];
            obj->boxH = x09_subtypeBoxes[obj->subtype][3];
            break;
        case 1:
            obj->state++;
            obj->substate = 0;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->auxWork32 = obj->x.h.i;
            *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
            obj->scale = obj->z.h.i;
            x09_MapObjsSubtypeChildOffset(obj);
            break;
        }
        break;
    case 1:
        if (g_GameState.depthLayerCur == 32 || g_GameplayActive != 1) {
            x09_ApplyParentMatrix(obj);
            range = obj->boxW - obj->boxHalfW;
            if (range < obj->boxHalfW) range = obj->boxHalfW + 16;
            Obj_DispatchIfVisibleMargin(obj, range);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
