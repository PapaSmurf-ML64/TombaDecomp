#include "common.h"

extern void *x10_subtypeAnims[];
extern void *x10_actorAnimsB[];

/* Raise and lower the parent, stretching its lower corners and testing for a bounce. */
void x10_RaiseLowerParentStretchingLower(Obj *obj) {
    s32 bounce;
    GteSVec *tl = (GteSVec *)((u8 *)obj + 0xB4);
    GteSVec *tr = (GteSVec *)((u8 *)obj + 0xBC);
    GteSVec *bl = (GteSVec *)((u8 *)obj + 0xC4);
    GteSVec *br = (GteSVec *)((u8 *)obj + 0xCC);
    Obj *part;

    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->hitFlag = 0;
        obj->timer = 0;
        obj->timer2 = 0;
        obj->velY = -2048;
        obj->velY2 = 128;
        tl->x = -4;
        tl->y = 0;
        tl->z = 0;
        tr->x = 4;
        tr->y = 0;
        tr->z = 0;
        bl->x = -4;
        bl->y = 32;
        bl->z = 0;
        br->x = 4;
        br->y = 32;
        br->z = 0;
        obj->drawMode = 4;
        obj->substate2++;
        break;
    case 1:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(174);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        bl->y -= obj->velY >> 9;
        br->y -= obj->velY >> 9;
        if (obj->velY >= 0) {
            obj->substate2 = 2;
            obj->timer = 0;
            obj->timer2 = 0;
            obj->velY = 0;
            obj->velY2 = 48;
            obj->anim = x10_subtypeAnims[3];
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 6) & 255;
            if (++obj->timer2 >= 4) {
                obj->dirFlags = 3;
            }
            break;
        case 3:
            obj->rot = (obj->rot - 6) & 255;
            if (--obj->timer2 <= -4) {
                obj->dirFlags = 1;
            }
            break;
        }
        break;
    case 2:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(174);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        bl->y -= obj->velY >> 10;
        br->y -= obj->velY >> 10;
        if (obj->velY >= 512) {
            obj->anim = x10_subtypeAnims[obj->subtype];
        }
        if (obj->originY - obj->y.h.i <= 24) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(174);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        {
            s16 dy;
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                bounce = 0;
            } else {
                dy = sp_CameraY - obj->y.h.i;
                if (dy >= -31 || (u16)(dy + 172) > 172) {
                    bounce = 0;
                } else {
                    bounce = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
                }
            }
        }
        if (bounce) {
            obj->velY = -1792;
            obj->velY2 = 128;
            obj->substate2 = 1;
            tl->x = -4;
            tl->y = 0;
            tl->z = 0;
            tr->x = 4;
            tr->y = 0;
            tr->z = 0;
            bl->x = -4;
            bl->y = 32;
            bl->z = 0;
            br->x = 4;
            br->y = 32;
            br->z = 0;
        }
        if (obj->y.h.i >= obj->originY) {
            obj->substate2++;
            part = obj->child;
            part->scriptControl = 0;
            part = part->child;
            part->scriptControl = 0;
        }
        break;
    case 4:
        obj->y.w = obj->originY << 16;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->drawMode = 2;
        break;
    }
}

/* Rotate the first child and adjust its vertical bounds. */
void x10_RotFirstChildAdjustVert(Obj *obj) {
    obj->y.w = obj->parent->y.w;
    switch (obj->substate2) {
    case 0:
        obj->rot = *(u8 *)&obj->parent->rot;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer2;
        obj->scriptControl = 1;
        obj->boxHalfH = 10;
        obj->boxH = 10;
        break;
    case 1:
        obj->scriptControl = 1;
        obj->boxHalfH = 10;
        obj->boxH = 10;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer2;
        obj->dirFlags = obj->parent->dirFlags;
        if (obj->timer < 10) {
            obj->rot = (obj->rot + 6) & 0xFF;
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 0xFF;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 0xFF;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) {
                obj->rot = 0;
            } else {
                obj->rot = (obj->rot - 6) & 0xFF;
            }
        }
        break;
    case 3:
        if (obj->parent->substate2 == 4) {
            obj->scriptControl = 0;
        }
        break;
    case 4:
        obj->rot = 0;
        obj->boxHalfH = 32;
        obj->boxH = 32;
        break;
    }
}

/* Rotate the second child and play sound 174 when it returns to zero. */
void x10_RotSecondChildPlaySfx(Obj *obj) {
    obj->y.w = obj->parent->y.w;
    switch (obj->substate2) {
    case 0:
        obj->rot = *(u8 *)&obj->parent->rot;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer;
        break;
    case 1:
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer;
        obj->dirFlags = obj->parent->dirFlags;
        if (obj->timer < 10) {
            obj->rot = (obj->rot - 6) & 0xFF;
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 0xFF;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 0xFF;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) {
                obj->rot = 0;
            } else {
                obj->rot = (obj->rot + 6) & 0xFF;
            }
            if (!obj->rot) {
                Sound_PlayGetChannel(174);
            }
        }
        break;
    case 3:
        break;
    case 4:
        obj->rot = 0;
        break;
    }
}

void x10_SwingBackForthSmallerSpeed(Obj *);
void x10_CopyParentsLowRotByte2(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x10_UpdateSubtypeZeroObjPropagate2(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;
        x10_SwingBackForthSmallerSpeed(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x10_CopyParentsLowRotByte2(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Swing back and forth with progressively smaller speed and acceleration. */
void x10_SwingBackForthSmallerSpeed(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->timer = 1;
        obj->brightness = obj->onFlaggedCell & 1;
        if (obj->brightness) {
            obj->velX = 160;
            obj->velX2 = -32;
            obj->substate2 = 1;
        } else {
            obj->velX = -160;
            obj->velX2 = 32;
            obj->substate2 = 2;
        }
        obj->onFlaggedCell = 0;
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 0xFF;
            obj->velX += obj->velX2;
            if (obj->velX < 0) {
                if (obj->brightness) {
                    obj->timer++;
                }
                obj->velX = -160 / obj->timer;
                obj->velX2 = 32 / obj->timer;
                obj->rot = 0;
                obj->substate2 = 2;
            }
        }
        if (obj->timer >= 5) {
            obj->substate2 = 3;
        }
        break;
    case 2:
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 0xFF;
            obj->velX += obj->velX2;
            if (obj->velX > 0) {
                if (!obj->brightness) {
                    obj->timer++;
                }
                obj->velX = 160 / obj->timer;
                obj->velX2 = -32 / obj->timer;
                obj->rot = 0;
                obj->substate2 = 1;
            }
        }
        if (obj->timer >= 5) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x10_CopyParentsLowRotByte2(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x10_SwingPlayerThreePartsLower(Obj *);

/* Run the same update on the object and both child parts. */
void x10_RunUpdateOnObjChild(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x10_SwingPlayerThreePartsLower(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x10_SwingPlayerThreePartsLower(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Swing the player with the three parts and lower them back to their starting height. */
void x10_SwingPlayerThreePartsLower(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->rotY = 0;
            break;
        case 1:
            obj->rotY = 16;
            g_Player.x.h.i = obj->xRef->h.i;
            g_Player.y.h.i = obj->y.h.i - 10;
            break;
        case 2:
            obj->rotY = -16;
            break;
        }
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->brightness = g_Player.dirFlags & 1;
        obj->velX = 1024;
        obj->velX2 = 64;
        obj->substate2++;
        obj->timer = 1 - obj->brightness;
        obj->timer2 = 0;
        obj->velY2 = 0;
        break;
    case 1:
        obj->velX -= obj->velX2;
        if (obj->timer) {
            obj->velY2 -= obj->velX;
        } else {
            obj->velY2 += obj->velX;
        }
        obj->rot = ((obj->velY2 >> 8) + obj->rotY) & 0xFF;
        g_Player.rot = obj->rot;
        if (obj->velX <= 0) {
            obj->velX = 0;
            obj->substate2++;
            if (obj->timer) {
                obj->timer2++;
            }
        }
        if (obj->timer2 >= 3) {
            obj->substate2 = 3;
        }
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) {
            obj->velY2 += obj->velX;
        } else {
            obj->velY2 -= obj->velX;
        }
        obj->rot = ((obj->velY2 >> 8) + obj->rotY) & 0xFF;
        g_Player.rot = obj->rot;
        if (obj->velX >= 1024) {
            obj->velX = 1024;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
            if (!obj->timer) {
                obj->timer2++;
            }
        }
        if (obj->timer2 >= 3) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (!g_HudHealth) {
            obj->substate2 = 6;
            g_Player.substate2++;
        } else {
            if (obj->subtype == 1) {
                g_Player.substate2++;
                g_Player.dirFlags = 1 - obj->brightness;
            }
            obj->substate2++;
        }
        break;
    case 4:
        switch (obj->subtype) {
        case 0:
            obj->anim = x10_subtypeAnims[0];
            obj->rot = 0;
            obj->drawMode = 2;
            break;
        case 1:
            obj->rot = 0;
            obj->scriptControl = 0;
            obj->boxHalfH = 32;
            obj->boxH = 32;
            break;
        case 2:
            obj->rot = 0;
            break;
        }
        obj->substate2++;
        break;
    case 5:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->originY) {
            obj->y.w = obj->originY << 16;
            obj->substate = 0;
            obj->substate2 = 0;
            if (obj->subtype != 2) {
                obj->active = 1;
            }
        }
        break;
    }
}

/* Initialize the three subtypes and save each child's offset from the parent. */
void x10_InitThreeSubtypesSaveChilds(Obj *obj) {
    Obj *parent;

    obj->boxHalfW = 10;
    obj->boxW = 20;
    obj->boxHalfH = 10;
    obj->boxH = 20;
    obj->renderFlags = 1;
    obj->clut = 0x7F10;
    obj->drawMode = 0;
    obj->depth = -10;
    obj->dirFlags = Rand() & 1;
    obj->tpage = 14;
    obj->rotX = 0;
    {
        s32 model = sp_StageSpriteModels[0];
        void *anim = x10_actorAnimsB[0];
        obj->model = model;
        obj->anim = anim;
    }
    Anim_ReloadCountdown(obj);
    switch (obj->subtype) {
    case 0:
        obj->active = 1;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->depth = -4;
        break;
    case 1:
        obj->dispatchList |= 0x80;
        {
            u8 *count = &g_LeafButterflyDelivered;
            (*count)++;
        }
        parent = obj->parent;
        obj->active = 2;
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
        obj->originX = obj->xRef->w - parent->xRef->w;
        obj->originY = obj->y.w - parent->y.w;
        break;
    case 2:
        parent = obj->parent;
        obj->active = 2;
        obj->state = 2;
        obj->substate = 4;
        obj->substate2 = 0;
        obj->dispatchList |= 0x80;
        obj->originX = obj->xRef->w - parent->xRef->w;
        obj->originY = obj->y.w - parent->y.w;
        break;
    }
}

/* Move along a wave, pause at the end of each run and reverse direction. */
void x10_MoveWavePauseEndRun(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->timer = 4;
        if (obj->dirFlags) {
            obj->velX = -256;
        } else {
            obj->velX = 256;
        }
        obj->velY2 = 0;
        obj->velX2 = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += (g_SinTable[obj->rotX] * obj->velX >> 4);
        obj->y.w -= 0x8000;
        obj->rotX = (obj->rotX + 2) & 255;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16, (s16)obj->dirFlags);
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8);
        if (!obj->rotX && --obj->timer == -1) {
            obj->timer = 8;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->velX = -obj->velX;
            obj->dirFlags = 1 - obj->dirFlags;
            obj->substate2 = 0;
        }
        break;
    }
    if (!obj->inView) {
        s32 visible;

        if ((u16)(obj->y.h.i - sp_CameraY + 176) > 352) {
            visible = 0;
        } else {
            visible = (u16)(obj->xRef->h.i - sp_CameraX + 300) <= 600;
        }
        if (!visible) {
            obj->active = 2;
            obj->state = 3;
            g_GameState.spawnCount--;
        }
    }
}

#ifndef VERSION_JP
/* Start player event 13 and release the event flags after 250 ticks. */
void x10_StartPlayerEvent13Release(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->depth = -7;
        obj->anim = x10_actorAnimsB[1];
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        obj->substate2++;
        obj->dispatchList |= 0x80;
        break;
    case 1:
        if (g_LeafButterflyDelivered == 1 && !g_InvLeafButterfly && !g_EvLeafButterflies) {
            u16 *facing = &g_Player.dirFlags;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->dirFlags = *facing & 1;
            common_SetHudAnimAndLatch(&g_Player, 13, 0);
            g_Player.rot = 0;
            g_Player.xRef->h.i = obj->xRef->h.i;
            obj->y.h.i = g_Player.y.h.i + 8;
            Audio_StartUncachedEntry(178, 0, 0);
            obj->timer = 250;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->substate2 = 1;
        }
        break;
    }
}
#endif

/* Move upward between the parent's sides, then save the new relative position. */
void x10_MoveUpwardParentsSidesSave(Obj *obj) {
    Obj *parent = obj->parent;
    s16 edge;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags = g_Player.dirFlags & 1;
        edge = parent->xRef->h.i - parent->boxHalfW;
        if (obj->xRef->h.i < edge) {
            obj->xRef->h.i = edge;
            obj->dirFlags = 0;
        }
        edge = parent->xRef->h.i + parent->boxHalfW;
        if (obj->xRef->h.i > edge) {
            obj->xRef->h.i = edge;
            obj->dirFlags = 1;
        }
        obj->velX = Rand() & 15;
        if (obj->dirFlags & 1) {
            obj->velX = -obj->velX;
        }
        obj->velX2 = 0;
        obj->velY2 = 0;
        Inventory_Remove(16, 1);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        edge = obj->xRef->h.i - (parent->xRef->h.i - parent->boxHalfW);
        if ((u16)edge > parent->boxW) {
            obj->velX = -obj->velX;
        }
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velX2 += obj->velX;
        obj->velY2 -= 16;
        obj->rotX = (obj->rotX + 2) & 255;
        edge = parent->y.h.i - parent->boxHalfH;
        if (obj->y.h.i < edge) {
            /* The event flag is cleared twice, on either side of the unk7 write. */
            u8 *lock = &g_GameState.eventLock;
            g_GameState.lockMode = 0;
            *lock = 0;
            g_GameState.inputLocked = 0;
            *lock = 0;
            obj->y.h.i = edge;
            obj->originX = obj->xRef->w - parent->xRef->w;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate = 4;
            obj->substate2 = 0;
        }
        break;
    }
}

extern s16 x10_animVelTable[][2];

/* Select a motion pattern and constrain it to the parent bounds. */
void x10_SelectMotionPatternConstrainParent(Obj *obj) {
    u8 pad[8]; /* Preserve the 0xD0-byte stack frame. */
    /* Keep the substate and table offset separate while advancing both. */
    register u8 step __asm__("v1");
    register s32 offset __asm__("v0");
    s16 *field;
    /* The timer paths reuse v0 and v1 for position reads after advancing the state. */
    register s32 delta __asm__("v0");
    register Fix32 *coord __asm__("v1");
    register s32 currentY __asm__("v1");
    register u8 substate __asm__("v0");
    Obj *parent = obj->parent;
    s32 x = parent->xRef->w;
    s32 y = parent->y.w;
    register s16 (*motion)[2] __asm__("a0");

    switch (obj->substate2) {
    case 0:
        switch (Rand() & 3) {
        case 0: obj->substate2 = 1; break;
        case 1: obj->substate2 = 1; break;
        case 2: obj->substate2 = 5; break;
        case 3: obj->substate2 = 7; break;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        break;
    case 1:
        obj->dirFlags = Rand() & 1;
        obj->animIndex = Rand() & 3;
        obj->velX2 = x10_animVelTable[obj->animIndex][0];
        motion = x10_animVelTable;
        if (obj->dirFlags & 1) {
            obj->velX2 = -obj->velX2;
        }
        do {
            step = obj->substate2;
            offset = obj->animIndex;
            step++;
            offset *= 4;
        } while (0);
        /* Advance to the second halfword before adding the row offset. */
        field = (s16 *)motion;
        field++;
        obj->velY2 = *(s16 *)((u32)field + offset);
        obj->timer = 200;
        obj->rotX = 0;
        obj->rot = 0;
        obj->substate2 = step;
        /* fall through */
    case 2:
        Anim_Tick(obj);
        if ((u16)(obj->xRef->h.i - (parent->xRef->h.i - parent->boxHalfW)) > parent->boxW) {
            obj->dirFlags ^= 1;
            obj->velX2 = -obj->velX2;
        }
        obj->originX += obj->velX2 << 8;
        obj->xRef->w = obj->originX + x;
        obj->rotX = (obj->rotX + 2) & 255;
        obj->y.w = obj->originY + y + (Math_SinScale(obj->rotX, obj->velY2) << 8);
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 3:
        /* In cases 3, 5 and 7, isolate the substate read from the timer store
         * to keep the following position loads in order. */
        do {
            obj->dirFlags = Rand() & 1;
        } while (0);
        do { substate = obj->substate2; } while (0);
        do { obj->timer = 60; } while (0);
        do {
            coord = obj->xRef;
            obj->substate2 = substate + 1;
        } while (0);
        do {
            delta = obj->originX;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->velX = 0;
            obj->velY = 0;
        } while (0);
        coord->w = delta + x;
        obj->y.w = obj->originY + y;
        break;
    case 4:
        Anim_Tick(obj);
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 5:
        do {
            obj->dirFlags = Rand() & 1;
            obj->velY2 = 768;
        } while (0);
        do { substate = obj->substate2; } while (0);
        do { obj->timer = 40; } while (0);
        do {
            coord = obj->xRef;
            obj->substate2 = substate + 1;
        } while (0);
        do {
            delta = obj->originX;
            obj->velX2 = 0;
            obj->velX = 0;
            obj->velY = 0;
        } while (0);
        coord->w = delta + x;
        obj->y.w = obj->originY + y;
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate2 = 0;
        }
        break;
    case 6:
        Anim_Tick(obj);
        obj->originY += obj->velY2 << 8;
        obj->velY2 -= 32;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 7:
        do {
            obj->dirFlags = Rand() & 1;
            obj->velY2 = -768;
        } while (0);
        do { substate = obj->substate2; } while (0);
        do { obj->timer = 40; } while (0);
        do {
            currentY = obj->y.h.i;
            obj->velX2 = 0;
            obj->velX = 0;
            obj->velY = 0;
        } while (0);
        obj->substate2 = substate + 1;
        if (currentY > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate2 = 0;
        }
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        break;
    case 8:
        Anim_Tick(obj);
        obj->originY += obj->velY2 << 8;
        obj->velY2 += 32;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (obj->velY2 > 0) {
            obj->velY2 = 0;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    }
}

void x10_SelectMotionPatternConstrainParent(Obj *);

/* Dispatch the wave movement, player event and parent-relative motion states. */
void x10_DispatchWaveMovePlayerEvent(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_InitThreeSubtypesSaveChilds(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->substate == 0) {
            x10_MoveWavePauseEndRun(obj);
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
#ifdef VERSION_JP
            if (obj->substate2 == 0) {
                obj->depth = -7;
                obj->anim = x10_actorAnimsB[1];
                Anim_ReloadCountdown(obj);
                obj->rot = 0;
                obj->substate2++;
                obj->dispatchList |= 0x80;
            }
#else
            x10_StartPlayerEvent13Release(obj);
#endif
            break;
        case 1:
        case 2:
            if (obj->substate2 == 0) {
                obj->anim = x10_actorAnimsB[1];
                Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
                if (g_LeafButterflyDelivered == 1 && !g_InvLeafButterfly) {
                    Audio_StartUncachedEntry(178, 0, 0);
                }
#endif
                g_SpawnedType1FCount--;
                Inventory_Add(16, 1, 1);
                if (g_Stage == 1) {
                    g_LeafButterflySpawned++;
                } else {
                    g_LeafButterflyHintCount++;
                }
                obj->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        case 3:
            x10_MoveUpwardParentsSidesSave(obj);
            break;
        case 4:
            x10_SelectMotionPatternConstrainParent(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
