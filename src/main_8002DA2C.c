#include "common.h"
extern u8 g_FogClearPhase, g_EvClearTheFog, g_HudHidden;
extern void Camera_ApproachY(u8 *);
typedef struct { u8 pad[0x6C]; s8 unk6C, unk6D, unk6E, unk6F; } TurnA;
extern s16 sp_CamRotY;
extern void Camera_ApproachX(u8 *);
extern void Camera_AdvanceY(u8 *);
extern u8 g_PoolD4b[];
extern void (*g_SceneObjHandlers[])(u8 *);

extern s32 g_PopupEffectActive;
extern u8 g_EffectAltAnim[], g_EffectDefaultAnim[];
extern void info2_AreaTrigger2(void);
extern void x11_AreaExits(void);
extern void info2_AreaTrigger3(void);
extern void x16_AreaExits(void);
extern void info2_AreaTrigger4(void);
extern void x17_AreaExits(void);
extern void x13_ClampPlayerCoords(void);
extern void x18_AreaExits(void);
extern void AreaOverlay_Entry(void);
extern void info2_AreaNpcSelect(void);
extern void info2_AreaTrigger0(void);
extern void x05_AreaUpdate(void);
extern void info2_AreaTrigger1(void);

/* Update the camera speed from the player's state and facing. */

extern u8 g_ModelListDirty, g_ModelListTransition;
extern s32 sp_ModelResTable;
extern void (*g_StageModelHandlers[])(u8 *, s32);

/* Run the stage callback when the area permits it and save the resulting flag. */
void Stage_RunAreaCallback(void)
{
    g_ModelListDirty = 0;
    switch (g_Stage) {
    case 5:
    case 8:
    case 11:
    case 16:
    case 17:
    case 19:
        return;
    case 13:
        if (g_Area != 0) return;
        break;
    case 2:
        if (g_Area != 3) return;
        break;
    case 6:
        if (g_Area >= 2) return;
        break;
    case 9:
        if (g_Area != 0 && g_Area != 6) return;
        break;
    case 18:
        if (g_Area != 1) return;
        break;
    case 0:
    default:
        break;
    }
    g_StageModelHandlers[g_Stage](g_ModelList, sp_ModelResTable);
    g_ModelListTransition = g_TransitionActive;
}

/* Empty stub. */
void Obj_NopStub1(void) {
}

/* Runs the update handler g_SceneObjHandlers[type] for each active entry of g_PoolD4b (45 entries of 0xD4 bytes), index kept in scratchpad sp_LoopIdx. */
void PoolD4b_Update(void) {
    u8 *p = g_PoolD4b;
    void (**tbl)(u8 *) = g_SceneObjHandlers;
    for (sp_LoopIdx = 0; sp_LoopIdx < 0x2D; sp_LoopIdx++, p += 0xD4) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

/* Empty stub. */
void Obj_NopStub2(void) {
}

typedef struct {
    u8 pad0[0xBC];
    u16 imageId, imageSlot;
    u16 secondId, secondSlot;
    s16 baseX, baseY;
    u16 targetX, targetY, unkCC;
    u16 flags, unkD0, sound;
} SpriteResources;

typedef union {
    Obj obj;
    PoolObj pool;
    SpriteResources res;
} SpriteObject;

void SpriteObj_AdvanceLaunchHover(Obj *obj);

/* Acquire sprite resources, update the object, then release its cell and pool slot. */
void SpriteObj_UpdateLifecycle(SpriteObject *sprite) {
    s32 state = sprite->obj.state;

    switch (state) {
    case 0: {
        s16 slot;
        s32 u, v, right, bottom;

        sprite->obj.drawMode = 20;
        sprite->obj.interactFlag = 1;
        sprite->res.secondSlot = SpriteCache_Acquire(sprite->res.secondId);
#ifdef VERSION_EU
        if (sprite->obj.active == 1) {
#endif
        slot = SpriteCache_Acquire(sprite->res.imageId);
        sprite->res.imageSlot = slot;
        u = g_SpriteUVTable[slot].u << 2;
        v = g_SpriteUVTable[slot].v << 8;
        right = u + g_SpriteUVTable[slot].w;
        bottom = v + (g_SpriteUVTable[slot].h << 8);
        sprite->obj.boxW = u | v;
        sprite->obj.boxH = v | right;
        sprite->obj.boxHalfW = u | bottom;
        sprite->obj.boxHalfH = right | bottom;
#ifdef VERSION_EU
        }
#endif
        sprite->obj.state++;
        break;
    }
    case 1:
        if (g_TransitionActive != 1) {
            SpriteObj_AdvanceLaunchHover(&sprite->obj);
        }
#ifdef VERSION_EU
        if (sprite->obj.active & 1) {
            sprite->obj.inView = 1;
            ObjList7_Push(sprite);
        }
#else
        sprite->obj.inView = 1;
        ObjList7_Push(sprite);
#endif
        break;
    case 2:
#ifdef VERSION_JP
        g_StageLayoutActive = 0;
        if (--g_SpriteUVTable[*(u16 *)((u8 *)sprite + 0xBE)].refCount == 0) {
            g_SpriteUVTable[sprite->res.imageSlot].itemId = -1;
        }
#elif defined(VERSION_EU)
        if (sprite->obj.active == 1) {
            if (--g_SpriteUVTable[sprite->res.imageSlot].refCount == 0) {
                g_SpriteUVTable[sprite->res.imageSlot].itemId = -1;
            }
        }
#else
        if (--g_SpriteUVTable[sprite->res.imageSlot].refCount == 0) {
            g_SpriteUVTable[sprite->res.imageSlot].itemId = -1;
        }
#endif
#ifdef VERSION_JP
        if (sprite->res.flags) {
            if (sprite->res.sound) {
                Audio_StartUncachedEntry(sprite->res.sound, 0, 3);
            }
            if (sprite->res.flags == 2) {
                return;
            }
            if (!sprite->res.unkD0 || sprite->res.flags == 3) {
                g_InputLocked = 0;
                g_EventLocked = 0;
                if (!g_Player.contactState || g_Player.actionId < 2) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                    g_Player.substate3 = 0;
                } else {
                    g_HudHidden = 0;
                }
            }
        }
#else
        if (g_PlayerControlMode != 3) {
            if (sprite->res.flags & 0x7FFF) {
                if (sprite->res.sound) {
                    Audio_StartUncachedEntry(sprite->res.sound, 0, 3);
                }
                if ((sprite->res.flags & 0x7FFF) == 2) {
                    return;
                }
                if (!sprite->res.unkD0 || (sprite->res.flags & 0x7FFF) == 3) {
                    g_InputLocked = 0;
                    g_EventLocked = 0;
                    /* Reload the flags after clearing the two interaction bytes. */
                    if ((*(volatile u16 *)&sprite->res.flags & 0x7FFF) != 4 &&
                        (!g_Player.contactState || g_Player.actionId < 2)) {
                        g_Player.state = 1;
                        g_Player.substate = 0;
                        g_Player.substate2 = 0;
                        g_Player.substate3 = 0;
                    } else {
                        g_HudHidden = 0;
                    }
                }
            }
            if ((sprite->res.flags & 0x8000) && (sprite->res.flags & 0x7FFF) != 2) {
                g_StageLayoutActive = 0;
            }
        }
#endif
        sprite->obj.state++;
        break;
    case 3:
        PoolD4b_Free(&sprite->pool);
        break;
    }
}

/* Advance the sprite through its launch, hover and exit phases. */
void SpriteObj_AdvanceLaunchHover(Obj *obj)
{
    s16 slot;
    s32 u, v, right, bottom;

    switch (obj->substate) {
    case 0:
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->substate++;
        break;
    case 1:
        if (--obj->timer == 0) {
#ifdef VERSION_EU
            if (obj->active == 1) {
                /* Keep pos/distance in v0/v1 so the two divisions keep EU0 schedule. */
                register s32 pos __asm__("v0");
                register s32 distance __asm__("v1");
                pos = obj->x.h.i - 160;
                distance = ((SpriteResources *)obj)->baseX;
                distance -= pos;
                distance <<= 8;
                obj->velX = distance / 30;
                pos = obj->y.h.i + 120;
                distance = ((SpriteResources *)obj)->baseY;
                distance -= pos;
                distance <<= 8;
                obj->velY = distance / 30;
            } else {
                obj->velX = 0;
                obj->velY = 0;
            }
#else
            s32 pos;
            /* Without v1 GCC schedules the second distance before the first division. */
            register s32 distance __asm__("v1");
            s32 scaled;
            pos = obj->x.h.i - 160;
            distance = ((SpriteResources *)obj)->baseX - pos;
            scaled = distance << 8;
            obj->velX = scaled / 30;
            pos = obj->y.h.i + 120;
            distance = ((SpriteResources *)obj)->baseY - pos;
            scaled = distance << 8;
            obj->velY = scaled / 30;
#endif
            obj->velY2 = -0x800;
            obj->timer = 30;
            obj->substate++;
        }
        break;
    case 2:
        obj->originX += obj->velX << 8;
        obj->originY += obj->velY << 8;
        obj->originY += obj->velY2 << 8;
        obj->velY2 += 0x88;
        if (--obj->timer == 0) {
            if (obj->subtype == 0) obj->timer = 180;
            else obj->timer = 90;
            obj->animSelect = 0;
            obj->workA = (Rand() & 3) + 3;
            obj->workB = 0;
            obj->workC = (Rand() & 7) + 3;
            obj->substate++;
        }
        break;
    case 3:
        if (obj->subtype == 0) {
            obj->originY = (*(u16 *)&((SpriteResources *)obj)->baseY + Math_SinScale(obj->animSelect, 4)) << 16;
        }
        obj->rot = Math_SinScale(obj->workB, 128);
        obj->animSelect += obj->workA;
        obj->workB += obj->workC;
        obj->animSelect &= 0xFF;
        obj->workB &= 0xFF;
        if (--obj->timer == 0) {
            obj->rot = 0;
            if (obj->subtype == 0) {
                obj->substate++;
            } else {
                obj->timer = 1;
                obj->substate = 5;
            }
        }
        break;
    case 4:
        obj->originX += 8 << 16;
        if (obj->originX > 320 << 16) obj->state++;
        break;
    case 5:
        if (--obj->timer == 0) {
            obj->timer = 30;
            obj->rotX = 0;
            obj->substate++;
        }
        break;
    case 6:
#ifndef VERSION_JP
#ifdef VERSION_EU
        obj->originX += ((((SpriteResources *)obj)->targetX << 16) - obj->originX) >> 2;
        obj->originY += ((((SpriteResources *)obj)->targetY << 16) - obj->originY) >> 2;
#else
        obj->originX += ((((SpriteResources *)obj)->targetX << 16) - obj->originX) >> 3;
        obj->originY += ((((SpriteResources *)obj)->targetY << 16) - obj->originY) >> 3;
#endif
#endif
        obj->rotX += 64;
        if (obj->rotX >= 0x400) {
            if (((SpriteResources *)obj)->unkCC < 128) {
                obj->state++;
            } else {
                slot = ((SpriteResources *)obj)->secondSlot;
                u = g_SpriteUVTable[slot].u << 2;
                v = g_SpriteUVTable[slot].v << 8;
                right = u + g_SpriteUVTable[slot].w;
                bottom = v + (g_SpriteUVTable[slot].h << 8);
                obj->boxW = u | v;
                obj->boxH = v | right;
                obj->boxHalfW = u | bottom;
                obj->boxHalfH = right | bottom;
                obj->rotX = 0xC00;
                obj->substate++;
#ifdef VERSION_EU
                obj->active = 1;
#endif
            }
        }
        break;
    case 7:
        obj->rotX += 64;
        if (obj->rotX == 0x1000) {
            obj->timer = (Rand() & 31) + 90;
            obj->substate++;
        }
        /* fall through */
    case 8:
        if (--obj->timer == 0) {
            obj->workA = (Rand() & 127) - 64;
            obj->workC = (Rand() & 127) - 64;
            obj->workB = (Rand() & 127) - 64;
            obj->velY2 = Rand() & 19;
            obj->substate++;
        }
        break;
    case 9:
        obj->rotX = (obj->rotX + obj->workA) & 0xFFF;
        obj->rotY = (obj->rotY + obj->workC) & 0xFFF;
        obj->rot = (obj->rot + (u16)obj->workB) & 0xFFF;
        obj->velY2 += 2;
        obj->originY += obj->velY2 << 12;
        if (obj->originY > 272 << 16) obj->state++;
        break;
    }
    obj->x.h.i = (obj->originX >> 16) + 160;
    obj->y.h.i = (obj->originY >> 16) - 120;
    obj->z.h.i = (obj->originZ >> 16);
}

#ifndef VERSION_JP
/* Empty stub. */
void Obj_NopStub3(void) {
}
#endif

/* If g_PopupEffectActive == 0, allocate an entry via Actor_AllocEffect and init it as type 0xD with param a0 at +0xC. */
void Effect_SpawnOverlaySprite(u8 a0) {
    u8 *e;
    if (g_PopupEffectActive == 0) {
        e = Actor_AllocEffect();
        if (e != NULL) {
            e[0] = 1;
            e[2] = OBJ_EFFECT_OVERLAY_SPRITE;
            e[0xC] = a0;
        }
    }
}

#ifndef VERSION_JP
/* Spawns a type-0xD child object of `src` (one depth layer in front), copying its position and variant. */
void Effect_SpawnOverlaySpriteChild(u8 *src) {
    u8 *o = Actor_AllocEffect();
    if (o != NULL) {
        o[0] = 1;
        o[2] = OBJ_EFFECT_OVERLAY_SPRITE;
        o[3] = 1;
        o[0xC] = src[2];
        o[0xF] = src[0xF] - 1;
        *(u8 **)(o + 0x90) = src;
        *(s16 *)(o + 0x12) = *(s16 *)(src + 0x12);
        *(s16 *)(o + 0x16) = *(s16 *)(src + 0x16);
        *(s16 *)(o + 0x1A) = *(s16 *)(src + 0x1A);
        *(s16 *)(o + 0xAC) = *(s16 *)(src + 0xAC);
    }
}
#endif

extern void *g_FollowDefaultAnim;
extern void **g_VariantEffectAnims[];

/* Update a type-0x0D sprite relative to its parent or the camera.
   Unhandled placements retain the incoming offset registers. Scalar writes
   through byte offsets preserve the order of model and camera reads. */
void Effect_UpdateOverlaySprite(Obj *obj, s32 dx, s32 dy)
{
    s32 state = obj->state;
    Obj *parent;

    switch (state) {
    case 0:
#ifndef VERSION_JP
        if (obj->subtype != 0) {
            *(s16 *)((u8 *)obj + 0x1E) = 20;
            obj->renderFlags = 1;
            obj->clut = 0x7ED7;
            obj->dirFlags = 0;
            *(void **)((u8 *)obj + 0x24) = g_FollowDefaultAnim;
            *(s32 *)((u8 *)obj + 0x3C) = sp_CommonEffectModel;
            obj->state++;
            *(s16 *)((u8 *)obj + 0x20) = 120;
            Anim_ReloadCountdown(obj);
        } else {
#endif
            g_PopupEffectActive = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 21;
            obj->depth = -9;
            /* Keep the separate clear before setting the facing bit. */
            *(volatile u16 *)&obj->dirFlags = 0;
            obj->dirFlags = 1;
            obj->renderFlags = 0;
            obj->drawMode = 0;
            obj->state++;
            *(void **)((u8 *)obj + 0x24) = *g_VariantEffectAnims[obj->variant];
            *(s32 *)((u8 *)obj + 0x3C) = sp_CommonEffectModel;
            *(s16 *)((u8 *)obj + 0x12) = sp_CameraX;
            *(s16 *)((u8 *)obj + 0x16) = sp_CameraY - 30;
            *(s16 *)((u8 *)obj + 0x1A) = sp_CameraZ;
            if (g_Stage == 2 && (g_Area == 0 || g_Area == 3)) {
                obj->velY = -0x3E0;
#ifndef VERSION_JP
                obj->depth = -18;
#endif
            } else {
                obj->velY = -0x380;
#ifndef VERSION_JP
                obj->depth = -9;
#endif
            }
            obj->timer = 120;
            obj->originY = 0;
            Anim_ReloadCountdown(obj);
            Sound_PlayGetChannel(26);
#ifndef VERSION_JP
        }
#endif
        break;
    case 1:
#ifndef VERSION_JP
        if (obj->subtype != 0) {
            parent = obj->parent;
            if (*(u16 *)&parent->state == 2) {
                switch (obj->variant) {
                case 0:
                    if (*(s16 *)&parent->actionId != 15) obj->state = 3;
                    dx = 0;
                    dy = -16;
                    break;
                case 2:
                    dx = 0;
                    dy = 0;
                    switch (parent->substate2) {
                    case 4:
                        dx = (parent->dirFlags & 1) ? -12 : 12;
                        dy = -16;
                        break;
                    case 5:
                    case 6:
                    case 7:
                        dy = -38;
                        break;
                    default:
                        obj->state = 3;
                        break;
                    }
                    break;
                case 8:
                    dx = 0;
                    dy = -32;
                    break;
                case 30:
                    dx = (parent->dirFlags & 1) ? -12 : 12;
                    dy = -28;
                    break;
                case 19:
                    dx = 0;
                    dy = -16;
                    break;
                case 56:
                    switch (parent->substate2) {
                    case 3:
                    case 4:
                    case 5:
                        dx = (parent->dirFlags & 1) ? -20 : 20;
                        dy = -16;
                        break;
                    case 6:
                        dx = (parent->dirFlags & 1) ? -12 : 12;
                        dy = -24;
                        break;
                    default:
                        obj->state = 3;
                        break;
                    }
                    break;
                }
                obj->xRef->h.i = parent->xRef->h.i + dx;
                *(s16 *)((u8 *)obj + 0x16) = parent->y.h.i + dy;
                *(s16 *)((u8 *)obj->xRef2 + 2) = parent->xRef2->h.i;
                if (!g_EventLocked) Anim_Tick(obj);
                if (obj->state == 1) Obj_DispatchIfVisible(obj);
            } else {
                obj->state = 3;
            }
        } else {
#endif
            obj->inView = 1;
            ObjList3_Push(obj);
            switch (obj->substate) {
            case 0:
                obj->velY += 32;
                if (obj->velY > 256) obj->substate++;
                obj->originY += obj->velY << 8;
                break;
            case 1:
                if (--obj->timer == -1) obj->state++;
                break;
            }
            *(s16 *)((u8 *)obj + 0x12) = sp_CameraX;
            *(s32 *)((u8 *)obj + 0x14) = sp_CameraY32 + obj->originY;
            *(s16 *)((u8 *)obj + 0x1A) = sp_CameraZ;
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        g_PopupEffectActive = 0;
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *g_SubtypeEffectAnims[], *g_SubtypeDefaultAnim;
extern u8 g_SubtypeSfxIds[];

/* Animate the subtype, positioning subtype 2 beside the player. */
void Obj_AnimateSubtypeNearPlayer(Obj *obj) {
    s32 offset;

    switch (obj->state) {
    case 0:
        obj->tpage = 21;
        if (obj->subtype == 0 || obj->subtype == 3) {
            obj->tpage = 20;
        }
        obj->renderFlags = 0;
        obj->depth = -30;
        obj->drawMode = 0;
        obj->dirFlags = 0;
        /* The scalar store keeps the model read after the animation write. */
        *(void **)((u8 *)obj + 0x24) = g_SubtypeEffectAnims[obj->subtype];
        obj->model = sp_CommonEffectModel;
        obj->state++;
        Anim_ReloadCountdown(obj);
        if (obj->subtype == 2) {
#ifdef VERSION_JP
            Sound_PlayGetChannel(g_SubtypeSfxIds[2]);
#else
            obj->renderFlags = 0x80;
            obj->tpage = 19;
            obj->anim = g_SubtypeDefaultAnim;
            Sound_PlayGetChannel(g_SubtypeSfxIds[obj->subtype]);
#endif
        }
        break;
    case 1:
        if (obj->subtype == 2) {
            obj->inView = 1;
            ObjList3_Push(obj);
            offset = 14;
            if (g_PlayerDirFlags & 1) {
                offset = -14;
            }
            /* Keep the player Y read after this X update. */
            *(s16 *)((u8 *)obj->xRef + 2) = g_PlayerXRef[1] + offset;
#ifdef VERSION_JP
            obj->y.h.i = g_PlayerY;
#else
            obj->y.h.i = g_PlayerY - 14;
#endif
            if (Anim_Tick(obj)) {
                obj->state++;
            }
        } else if (Obj_DispatchIfVisible(obj)) {
            if (Anim_Tick(obj)) {
                obj->state++;
            }
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Object init: set data pointer +0x24 to g_EffectAltAnim, call Anim_ReloadCountdown, set bytes 4/5/6 = 1/0/0. */
void Obj_InitAnim4C94(u8 *obj) {
    *(u8 **)(obj + 0x24) = g_EffectAltAnim;
    Anim_ReloadCountdown((Obj *)obj);
    obj[4] = 1;
    obj[5] = 0;
    obj[6] = 0;
}

/* Object init: set data pointer +0x24 to g_EffectDefaultAnim, call Anim_ReloadCountdown, set bytes 4/5/6 = 1/1/0. */
void Obj_InitAnim4C8C(u8 *obj) {
    *(u8 **)(obj + 0x24) = g_EffectDefaultAnim;
    Anim_ReloadCountdown((Obj *)obj);
    obj[4] = 1;
    obj[5] = 1;
    obj[6] = 0;
}
