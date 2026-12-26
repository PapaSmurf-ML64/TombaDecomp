#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} X00Vertex;

#define VERTICES(o) ((X00Vertex *)&(o)->animSelect)

extern void *x00_subtypeAnims[];
extern s16 x00_subtypeBoxes[][4];

void x00_SpawnAnimPickupItem(Fix32 *);
void x00_UpdateSubtypeZeroObjPropagate(Obj *);
void x00_UpdateSubtypeZeroObjTwo(Obj *);
void x00_UpdateSubtypeZeroObjPropagate2(Obj *);
void x00_UpdateSubtypeZeroObjPropagate3(Obj *);
void x00_UpdateSubtypeZeroObjPropagate4(Obj *);

/* Set up the linked parts and select a movement handler by proximity and contact. */
void x00_SetUpLinkedPartsSelect(Obj *obj) {
    Fix32 pos[3];
    s16 *box;

    switch (obj->state) {
    case 0:
        obj->tpage = 12;
        if (obj->variant == 1) {
            if (g_MainEventPhaseB == 2) {
                obj->state = 3;
                break;
            }
            if (g_MainEventPhaseB == 1) {
                if (!obj->subtype) {
                    pos[0].h.i = obj->xRef->h.i;
                    pos[1].h.i = obj->y.h.i - 16;
                    pos[2].h.i = obj->xRef2->h.i;
                    x00_SpawnAnimPickupItem(pos);
                }
                obj->state = 3;
                break;
            }
        }
        obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->drawMode = 2;
        obj->anim = x00_subtypeAnims[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        box = x00_subtypeBoxes[obj->subtype];
        obj->boxHalfW = *box++;
        obj->boxW = *box++;
        obj->boxHalfH = *box++;
        obj->boxH = *box++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->onFlaggedCell = obj->hitFlag = obj->scriptControl = obj->brightness = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->originY = obj->y.h.i;
        obj->state++;
        switch (obj->subtype) {
        case 0:
            obj->limitY = 2;
            break;
        case 1:
            obj->limitY = -2;
            break;
        case 2:
            obj->limitY = -1;
            obj->active = 2;
            break;
        }
        break;
    case 1:
        obj->depth = g_Player.depth + obj->limitY;
        if (!Obj_DispatchIfVisible(obj)) break;
        if (!obj->substate) {
            if (obj->variant == 1) {
                s32 nearTarget;
                Obj *target = (Obj *)g_ActiveTargetObj;

                if (!target) nearTarget = 0;
                else if ((u16)(obj->xRef2->h.i - target->xRef2->h.i + 45) > 90) nearTarget = 0;
                else if ((u16)(obj->y.h.i - target->y.h.i + 126) > 252) nearTarget = 0;
                else nearTarget = (u16)(obj->xRef->h.i - target->xRef->h.i + 16) <= 32;
                if (nearTarget) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                    goto dispatch;
                }
            }
            {
                s32 nearPlayer;
                s16 dy;

                if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                    nearPlayer = 0;
                } else {
                    dy = sp_CameraY - obj->y.h.i;
                    if (dy >= -31 || (u16)(dy + 172) > 172) nearPlayer = 0;
                    else nearPlayer = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
                }
                if (nearPlayer) {
                    if (!(g_AbilityFlags & 2) && g_Player.active == 1) {
                        obj->substate = 1;
                        obj->substate2 = 0;
                    }
                } else if (obj->onFlaggedCell) {
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
            }
        }
dispatch:
        switch (obj->substate) {
        case 0: x00_UpdateSubtypeZeroObjPropagate(obj); break;
        case 1: x00_UpdateSubtypeZeroObjTwo(obj); break;
        case 2: x00_UpdateSubtypeZeroObjPropagate2(obj); break;
        case 3: x00_UpdateSubtypeZeroObjPropagate3(obj); break;
        case 4: x00_UpdateSubtypeZeroObjPropagate4(obj); break;
        }
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

void x00_SlowRevRotAccelIn(Obj *);
void x00_CopyParentsLowRotByte(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x00_UpdateSubtypeZeroObjPropagate(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x00_SlowRevRotAccelIn(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x00_CopyParentsLowRotByte(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Slow and reverse the rotation, then accelerate in the opposite direction. */
void x00_SlowRevRotAccelIn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX = 128;
        obj->velX2 = 4;
        obj->rot = 0;
        obj->velY2 = 0;
        obj->timer = 1 - obj->brightness;
        obj->substate2++;
        break;
    case 1:
        obj->velX -= obj->velX2;
        if (obj->timer) obj->velY2 -= obj->velX;
        else obj->velY2 += obj->velX;
        obj->rot = (u16)obj->velY2 >> 8;
        if (obj->velX <= 0) {
            obj->velX = 0;
            obj->substate2++;
        }
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) obj->velY2 += obj->velX;
        else obj->velY2 -= obj->velX;
        obj->rot = (u16)obj->velY2 >> 8;
        if (obj->velX >= 128) {
            obj->velX = 128;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x00_CopyParentsLowRotByte(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x00_StretchJumpingSpriteBounceAgain(Obj *);
void x00_FollowParentRotFirstPart(Obj *);
void x00_RotSecondPartPlaySfx(Obj *);

/* Update the subtype-zero object and its two distinct child parts. */
void x00_UpdateSubtypeZeroObjTwo(Obj *obj) {
    if (obj->subtype == 0) {
        Obj *part;

        x00_StretchJumpingSpriteBounceAgain(obj);
        part = obj->child;
        x00_FollowParentRotFirstPart(part);
        part->substate2 = obj->substate2;
        part = part->child;
        x00_RotSecondPartPlaySfx(part);
        part->substate2 = obj->substate2;
    }
}

/* Stretch the jumping sprite and bounce again when the player is in range. */
void x00_StretchJumpingSpriteBounceAgain(Obj *obj) {
    X00Vertex *a = &VERTICES(obj)[0];
    X00Vertex *b = &VERTICES(obj)[1];
    X00Vertex *c = &VERTICES(obj)[2];
    X00Vertex *d = &VERTICES(obj)[3];
    s16 dy;
    s32 nearPlayer;

    switch (obj->substate2) {
    case 0:
        obj->velY = -2048;
        obj->velY2 = 128;
        obj->rot = 0;
        obj->hitFlag = 0;
        obj->timer = 0;
        obj->timer2 = 0;
        a->x = -4;
        a->y = 0;
        a->z = 0;
        b->x = 4;
        b->y = 0;
        b->z = 0;
        c->x = -4;
        c->y = 32;
        c->z = 0;
        d->x = 4;
        d->y = 32;
        d->z = 0;
        obj->drawMode = 4;
        obj->substate2++;
        break;
    case 1:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        if (obj->hitFlag == 2) {
            obj->substate = 4;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        c->y -= obj->velY >> 9;
        d->y -= obj->velY >> 9;
        if (obj->velY >= 0) {
            obj->substate2 = 2;
            obj->timer = 0;
            obj->timer2 = 0;
            obj->velY = 0;
            obj->velY2 = 48;
            obj->anim = x00_subtypeAnims[3];
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 6) & 255;
            if (++obj->timer2 >= 4) obj->dirFlags = 3;
            break;
        case 3:
            obj->rot = (obj->rot - 6) & 255;
            if (--obj->timer2 < -3) obj->dirFlags = 1;
            break;
        }
        break;
    case 2:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        if (obj->hitFlag == 2) {
            obj->substate = 4;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        c->y -= obj->velY >> 10;
        d->y -= obj->velY >> 10;
        if (obj->velY >= 512) obj->anim = x00_subtypeAnims[obj->subtype];
        if (obj->originY - obj->y.h.i < 25) obj->substate2 = 3;
        break;
    case 3:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        if (obj->hitFlag == 2) {
            obj->substate = 4;
            obj->substate2 = 0;
            Sound_PlayGetChannel(44);
            break;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
            nearPlayer = 0;
        } else {
            dy = sp_CameraY - obj->y.h.i;
            if (dy >= -31 || (u16)(dy + 172) > 172) nearPlayer = 0;
            else nearPlayer = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
        }
        if (nearPlayer) {
            obj->velY = -1792;
            obj->velY2 = 128;
            obj->substate2 = 1;
            a->x = -4;
            a->y = 0;
            a->z = 0;
            b->x = 4;
            b->y = 0;
            b->z = 0;
            c->x = -4;
            c->y = 32;
            c->z = 0;
            d->x = 4;
            d->y = 32;
            d->z = 0;
        }
        if (obj->y.h.i >= obj->originY) {
            Obj *part = obj->child;

            obj->substate2++;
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

/* Follow the parent, rotate the first part and expand its bounds at rest. */
void x00_FollowParentRotFirstPart(Obj *obj) {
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
        if (obj->timer < 10) obj->rot = (obj->rot + 6) & 255;
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 255;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) obj->rot = 0;
            else obj->rot = (obj->rot - 6) & 255;
        }
        break;
    case 3:
        if (obj->parent->substate2 == 4) obj->scriptControl = 0;
        break;
    case 4:
        obj->rot = 0;
        obj->boxHalfH = 32;
        obj->boxH = 32;
        break;
    }
}

/* Rotate the second part and play a sound when it returns to zero. */
void x00_RotSecondPartPlaySfx(Obj *obj) {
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
        if (obj->timer < 10) obj->rot = (obj->rot - 6) & 255;
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 255;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) obj->rot = 0;
            else obj->rot = (obj->rot + 6) & 255;
            if (!obj->rot) Sound_PlayGetChannel(44);
        }
        break;
    case 3:
        break;
    case 4:
        obj->rot = 0;
        break;
    }
}

void x00_RevSwingSmallerStepsOn(Obj *);
void x00_CopyParentsLowRotByte2(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x00_UpdateSubtypeZeroObjPropagate2(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x00_RevSwingSmallerStepsOn(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x00_CopyParentsLowRotByte2(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Reverse the swing with smaller steps on successive turns. */
void x00_RevSwingSmallerStepsOn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
#ifdef VERSION_JP
        obj->timer = 1;
#else
        obj->timer = 2;
#endif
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
        if (obj->onFlaggedCell) obj->substate2 = 0;
#ifdef VERSION_JP
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX < 0) {
                if (obj->brightness) obj->timer++;
                obj->velX = -160 / obj->timer;
                obj->velX2 = 32 / obj->timer;
                obj->rot = 0;
                obj->substate2 = 2;
            }
        }
        if (obj->timer >= 5) obj->substate2 = 3;
#else
        if (obj->timer < 8) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX < 0) {
                if (obj->brightness) obj->timer++;
                obj->velX = -160 / (obj->timer >> 1);
                obj->velX2 = 32 / (obj->timer >> 1);
                obj->rot = 0;
                obj->substate2 = 2;
            }
        }
        if (obj->timer >= 8) obj->substate2 = 3;
#endif
        break;
    case 2:
        if (obj->onFlaggedCell) obj->substate2 = 0;
#ifdef VERSION_JP
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX > 0) {
                if (!obj->brightness) obj->timer++;
                obj->velX = 160 / obj->timer;
                obj->velX2 = -32 / obj->timer;
                obj->rot = 0;
                obj->substate2 = 1;
            }
        }
        if (obj->timer >= 5) obj->substate2 = 3;
#else
        if (obj->timer < 8) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX > 0) {
                if (!obj->brightness) obj->timer++;
                obj->velX = 160 / (obj->timer >> 1);
                obj->velX2 = -32 / (obj->timer >> 1);
                obj->rot = 0;
                obj->substate2 = 1;
            }
        }
        if (obj->timer >= 8) obj->substate2 = 3;
#endif
        break;
    case 3:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x00_CopyParentsLowRotByte2(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x00_SwingPlayerObjTogetherLowering(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x00_UpdateSubtypeZeroObjPropagate3(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x00_SwingPlayerObjTogetherLowering(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x00_SwingPlayerObjTogetherLowering(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Swing the player and object together before lowering the object to its start height. */
void x00_SwingPlayerObjTogetherLowering(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->rotY = 0;
            break;
        case 1:
            obj->rotY = 16;
            g_PlayerX = obj->xRef->h.i;
            g_PlayerY = *(s16 *)((u8 *)obj + 0x16) - 10;
            break;
        case 2:
            obj->rotY = -16;
            break;
        }
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->brightness = *(u8 *)&g_PlayerDirFlags & 1;
        /* Scalar stores preserve ordering against the facing read. */
        *(s16 *)((u8 *)obj + 0x80) = 1024;
        *(s16 *)((u8 *)obj + 0x7C) = 64;
        obj->substate2++;
        obj->timer2 = 0;
        obj->velY2 = 0;
        obj->timer = 1 - obj->brightness;
        break;
    case 1:
        /* Keep the speed tests after the player rotation stores. */
        obj->velX -= obj->velX2;
        if (obj->timer) obj->velY2 -= obj->velX;
        else obj->velY2 += obj->velX;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->velY2 >> 8) + obj->rotY) & 255;
        g_PlayerRotZ = obj->rot;
        if (*(s16 *)((u8 *)obj + 0x80) <= 0) {
            obj->velX = 0;
            obj->substate2++;
            if (obj->timer) obj->timer2++;
        }
        if (obj->timer2 >= 3) obj->substate2 = 3;
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) obj->velY2 += obj->velX;
        else obj->velY2 -= obj->velX;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->velY2 >> 8) + obj->rotY) & 255;
        g_PlayerRotZ = obj->rot;
        if (*(s16 *)((u8 *)obj + 0x80) >= 1024) {
            obj->velX = 1024;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
            if (!obj->timer) obj->timer2++;
        }
        if (obj->timer2 >= 3) obj->substate2 = 3;
        break;
    case 3:
        if (!g_HudHealth) {
            u8 *phase;

            obj->substate2 = 6;
            phase = &g_PlayerSubstate2;
            (*phase)++;
            break;
        }
        if (obj->subtype == 1) {
            u8 *phase = &g_PlayerSubstate2;

            (*phase)++;
            g_PlayerDirFlags = 1 - obj->brightness;
        }
        obj->substate2++;
        break;
    case 4:
        switch (obj->subtype) {
        case 0:
            obj->anim = x00_subtypeAnims[0];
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
            if (obj->subtype != 2) obj->active = 1;
        }
        break;
    case 6:
        break;
    }
}

void x00_SwingLinkedPartsLowerRot(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x00_UpdateSubtypeZeroObjPropagate4(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x00_SwingLinkedPartsLowerRot(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x00_SwingLinkedPartsLowerRot(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Swing the linked parts, lower them, then rotate the side parts and release. */
void x00_SwingLinkedPartsLowerRot(Obj *obj) {
    Fix32 pos[3];
    u8 phase;
    void *anim;
    /* Keep the direction in a0 and the phase in v1 through the setup stores. */
    register u8 direction asm("a0");

    switch (obj->substate2) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->rotY = 0;
            g_MainEventPhaseB = 1;
            break;
        case 1:
            /* Reset the base angle before loading the target. */
            *(s32 *)((u8 *)obj + 0x88) = 0;
            ((Obj *)g_ActiveTargetObj)->state = 3;
            break;
        case 2:
            obj->rotY = 0;
            break;
        }
        /* Preserve the phase read before clearing and reloading the direction. */
        phase = *(volatile u8 *)&obj->substate2;
        obj->brightness = 0;
        direction = *(volatile u8 *)&obj->brightness;
        *(s16 *)((u8 *)obj + 0x80) = 1024;
        *(s16 *)((u8 *)obj + 0x7C) = 64;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->timer2 = 0;
        obj->velY2 = 0;
        phase++;
        obj->timer = 1 - direction;
        obj->substate2 = phase;
        break;
    case 1:
        /* Keep the speed tests after the rotation stores. */
        obj->velX -= obj->velX2;
        if (obj->timer) obj->velY2 -= obj->velX;
        else obj->velY2 += obj->velX;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->velY2 >> 8) + obj->rotY) & 255;
        if (*(s16 *)((u8 *)obj + 0x80) <= 0) {
            obj->velX = 0;
            obj->substate2++;
            if (obj->timer) obj->timer2++;
        }
        if (obj->timer2 >= 3) obj->substate2 = 3;
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) obj->velY2 += obj->velX;
        else obj->velY2 -= obj->velX;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->velY2 >> 8) + obj->rotY) & 255;
        if (*(s16 *)((u8 *)obj + 0x80) >= 1024) {
            obj->velX = 1024;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
            if (!obj->timer) obj->timer2++;
        }
        if (obj->timer2 >= 3) obj->substate2 = 3;
        break;
    case 3:
        switch (obj->subtype) {
        case 0:
            anim = x00_subtypeAnims[0];
            obj->rot = 0;
            obj->drawMode = 2;
            obj->anim = anim;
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
    case 4:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->originY - 8) {
            obj->y.w = (obj->originY - 8) << 16;
            obj->timer = 20;
            obj->substate2++;
            if (obj->subtype == 1) {
                pos[0].h.i = obj->xRef->h.i;
                pos[1].h.i = obj->y.h.i - 16;
                pos[2].h.i = obj->xRef2->h.i;
                x00_SpawnAnimPickupItem(pos);
            }
        }
        break;
    case 5:
        switch (obj->subtype) {
        case 0:
            if (--obj->timer == -1) obj->state = 3;
            break;
        case 1:
            obj->rot = (obj->rot + 4) & 255;
            if (--obj->timer == -1) obj->state = 3;
            break;
        case 2:
            obj->rot = (obj->rot - 4) & 255;
            if (--obj->timer == -1) obj->state = 3;
            break;
        }
        break;
    }
}

/* Clear a VRAM slot and upload the selected texture and palette. */
void x00_UploadTexture(s16 index, s32 slot) {
    TileRect rect;

    rect.x = 448 + slot * 32;
    rect.y = 160;
    rect.w = 32;
    rect.h = 96;
    ClearImage(&rect, 0, 0, 0);
    Archive_Unpack(sp_SmallItemArchive, index, g_StreamRingBuf, 0xA001C0);
    Gfx_LoadTim(g_StreamRingBuf, (s16)(449 + slot * 32), 160, 224, 496);
}

extern void *x00_effectAnimG;
extern u16 x00_randActionTable[];

/* Choose the next action when the animation timer expires. */
void x00_ChooseNextActionAnimTimer(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        *(volatile s16 *)&obj->timer = 112;
        *(volatile u16 *)&obj->animSelect = 0;
        *(u16 *)&obj->actionId = 0;
        obj->anim = x00_effectAnimG;
        Anim_ReloadCountdown(obj);
        obj->substate3++;
        /* Fall through. */
    case 1:
        if (--obj->timer == 0) {
            s32 dx;
            s32 dy;
            u16 action = x00_randActionTable[Rand() & 15];

            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
    Anim_Tick(obj);
}

extern void *x00_effectAnimJ, *x00_effectAnimK;

/* Repeat animation six three times before choosing an action. */
void x00_RepeatAnimSixThreeTimes(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->timer = 138;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        if (--obj->timer2 == 0) {
            *(u16 *)&obj->actionId = 6;
            obj->anim = x00_effectAnimJ;
            Anim_ReloadCountdown(obj);
            obj->timer2 = 46;
        }
        if (--obj->timer == 0) {
            s32 dx;
            s32 dy;
            u16 action = x00_randActionTable[Rand() & 15];

            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
    Anim_Tick(obj);
}

/* Repeat animation seven with an optional sound at each restart. */
void x00_RepeatAnimSevenSfxRestart(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->timer = 138;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        if (--obj->timer2 == 0) {
            *(u16 *)&obj->actionId = 7;
            obj->anim = x00_effectAnimK;
            Anim_ReloadCountdown(obj);
            if (*(u16 *)((u8 *)obj + 0xCA)) Sound_PlayGetChannel(19);
            obj->timer2 = 46;
        }
        if (--obj->timer == 0) {
            s32 dx;
            s32 dy;
            u16 action = x00_randActionTable[Rand() & 15];

            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
    Anim_Tick(obj);
}

extern void *x00_effectAnimA, *x00_effectAnimD, *x00_effectAnimE;
extern s16 *x00_subtypeBoundsPtrs[], x00_randActionChoices[];
extern u8 g_MoveTableBounceA[];

typedef struct { Fix32 x, y, z; } X00Position;

#define FLAP_TIMER(obj) (*(u16 *)&(obj)->padBC[0])
#define START_X(obj) (*(s16 *)&(obj)->groundAttr)
#define START_Y(obj) (*(u16 *)&(obj)->padBF[1])
#define FLAP_DIR(obj) (*(u16 *)&(obj)->padC8[0])
#define AUDIBLE(obj) (*(u16 *)&(obj)->padC8[2])

/* Patrol, check for the player and fly back to the starting position. */
void x00_PatrolEnemy(Obj *obj) {
    SVec2 from, to;
    s16 dx, step;
    s16 *limits;
    s32 angle, next, dz;

    switch (obj->substate3) {
    case 0:
        if (obj->animSelect) {
            *(volatile s16 *)&obj->timer2 = 240;
            FLAP_TIMER(obj) = 1;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            /* Share the state write with the transition out of case 6. */
            next = 4;
            goto advance;
        } else {
            *(volatile s16 *)&obj->timer2 = 56;
            *(volatile u16 *)&obj->animSelect = 1;
            FLAP_TIMER(obj) = 1;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceA;
            obj->substate3++;
        }
        break;
    case 1:
        if (--obj->timer2 == 0) {
            obj->velY = obj->velX = 0;
            FLAP_TIMER(obj) = 1;
            obj->substate3++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        break;
    case 2:
        obj->y.w += obj->velY << 8;
        obj->velY -= 16;
        if (obj->velY <= -512 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i - 24)) {
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            FLAP_TIMER(obj) = 1;
            FLAP_DIR(obj) = 0;
            obj->substate3++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        break;
    case 3:
        obj->y.w += obj->velY << 8;
        obj->velY += 16;
        if (obj->velY >= 0 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i - 24)) {
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            FLAP_TIMER(obj) = 1;
            FLAP_DIR(obj) = 0;
            obj->timer2 = 240;
            obj->substate3++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        break;
    case 4:
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            FLAP_DIR(obj) ^= 1;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        if (--obj->timer2 == 0) {
            *(volatile s16 *)&obj->timer = 240;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate3 = 9;
        }
        if (obj->timer2 == 180 || obj->timer2 == 60) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (random = Rand() & 15) < 12) {
                    close = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (random = Rand() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->substate = 1;
                obj->substate3 = obj->substate2 = 0;
            } else {
                *(X00Position *)&obj->originX = *(X00Position *)&obj->x;
                switch (x00_randActionChoices[Rand() & 15]) {
                case 0: obj->dirFlags = 1; break;
                case 1: obj->dirFlags = 0; break;
                case 2:
                default: goto animate;
                }
                *(volatile u16 *)&obj->workC = ((Rand() & 1) << 5) + 32;
                FLAP_TIMER(obj) = 56;
                *(void *volatile *)&obj->moveTable = g_MoveTableBounceC;
                *(u16 *)&obj->actionId = 11;
                obj->anim = x00_effectAnimD;
                Anim_ReloadCountdown(obj);
                obj->timer2 = 180;
                obj->substate3++;
            }
        }
        break;
    case 5:
        step = obj->dirFlags ? -32 : 32;
        dx = ((obj->xRef->w - obj->originX) >> 16) + obj->workC;
        if (--obj->timer2 == 0 || (u16)dx > obj->workC * 2 ||
            Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i + 24)) {
            *(volatile s16 *)&obj->timer2 = 60;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        } else {
            limits = x00_subtypeBoundsPtrs[obj->subtype];
            if (obj->xRef->h.i < limits[0] || obj->xRef->h.i > limits[1]) {
                *(u16 *)&obj->actionId = 2;
                obj->anim = x00_effectAnimA;
                Anim_ReloadCountdown(obj);
                obj->substate3 = 9;
            }
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        break;
    case 6:
        if (--obj->timer2 == 0) {
            *(volatile s16 *)&obj->timer2 = 168;
            FLAP_TIMER(obj) = 1;
            *(void *volatile *)&obj->moveTable = g_MoveTableBounceM;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x00_effectAnimE;
            Anim_ReloadCountdown(obj);
            FLAP_DIR(obj) = 0;
            next = obj->substate3 + 1;
advance:
            obj->substate3 = next;
        }
        break;
    case 7:
        if (--obj->timer2 == 0) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (random = Rand() & 15) < 12) {
                    close = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (random = Rand() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->substate = 1;
                obj->substate3 = obj->substate2 = 0;
            } else {
                *(void *volatile *)&obj->moveTable = g_MoveTableBounceC;
                *(volatile u16 *)&obj->dirFlags = obj->dirFlags ^ 1;
                *(u16 *)&obj->actionId = 11;
                obj->anim = x00_effectAnimD;
                Anim_ReloadCountdown(obj);
                obj->substate3++;
            }
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            FLAP_DIR(obj) ^= 1;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x00_effectAnimE;
            Anim_ReloadCountdown(obj);
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        Obj_MoveYByTable(obj, FLAP_DIR(obj));
        break;
    case 8:
        step = obj->dirFlags ? -32 : 32;
        dx = ((obj->x.w - obj->originX) >> 16) + 4;
        if ((u16)dx < 8 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i + 24)) {
            *(volatile s16 *)&obj->timer2 = 60;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        break;
    case 9:
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = START_X(obj);
        to.y = START_Y(obj) - 56;
        if (from.x > to.x) obj->dirFlags = 1;
        else obj->dirFlags = 0;
        angle = (Math_AngleBetween(from, to) + 256) & 248;
        obj->xRef->w += Math_CosScale(angle, 512) << 8;
        obj->y.w += Math_SinScale(angle, 512) << 8;
        dz = (s16)(obj->xRef2->h.i % 90);

        if (dz >= 80) obj->xRef2->h.i += 90 - dz;
        if (dz <= 10) obj->xRef2->h.i -= dz;
        step = START_X(obj) - obj->xRef->h.i + 4;
        if ((u16)step < 8) {
            obj->xRef->h.i = START_X(obj);
            obj->timer = 180;
            obj->substate3++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        break;
    case 10:
        obj->y.w += ((START_Y(obj) << 16) - obj->y.w) >> 5;
        dz = (s16)(obj->xRef2->h.i % 90);

        if (dz >= 80) obj->xRef2->h.i += 90 - dz;
        if (dz <= 10) obj->xRef2->h.i -= dz;
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) Sound_PlayGetChannel(18);
        }
        if ((u16)(START_Y(obj) - obj->y.h.i + 4) < 8) {
            s32 dx, dy;
            u16 action;

            obj->animSelect = 0;
            action = x00_randActionTable[Rand() & 15];

            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        } else if (--obj->timer == 0) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        }
        break;
    default:
        return;
    }
animate:
    Anim_Tick(obj);
}

#undef FLAP_TIMER
#undef START_X
#undef START_Y
#undef FLAP_DIR
#undef AUDIBLE

extern void *x00_effectAnimL;

/* Repeat animation thirteen and choose the next action based on player distance. */
void x00_RepeatAnimThirteenChooseNext(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->timer = 168;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        if (--obj->timer2 == 0) {
            *(u16 *)&obj->actionId = 13;
            obj->anim = x00_effectAnimL;
            Anim_ReloadCountdown(obj);
            obj->timer2 = 84;
        }
        if (--obj->timer == 0) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (random = Rand() & 15) < 12) {
                    close = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (random = Rand() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
                u16 action = x00_randActionTable[Rand() & 15];
                obj->substate3 = 0;
                obj->substate2 = action;
            }
        }
        break;
    }
    Anim_Tick(obj);
}

extern void *x00_effectAnimM, *x00_effectAnimN, *x00_effectAnimF;
extern u16 x00_randTimerTable[];

/* Dive toward the player, carry them after contact, then release and rise. */
void x00_DiveTowardPlayerCarryContact(Obj *obj) {
    SVec2 from, to;
    s16 *limits;
    Obj *player;
    s16 dx;

    switch (obj->substate3) {
    case 0:
        if (obj->xRef->h.i >= g_PlayerXRef[1]) obj->dirFlags = 1;
        else obj->dirFlags = 0;
        *(u16 *)&obj->padC8[0] = obj->dirFlags;
        *(volatile s16 *)&obj->timer2 = 56;
        *(u16 *)&obj->actionId = 16;
        obj->anim = x00_effectAnimM;
        Anim_ReloadCountdown(obj);
        if (*(u16 *)&obj->padC8[2]) Sound_PlayGetChannel(19);
        obj->substate3++;
        break;
    case 1:
        if (--obj->timer2 == 0) {
            *(volatile s16 *)&obj->velY = -1024;
            *(volatile s16 *)&obj->timer2 = 56;
            *(volatile s16 *)&obj->velX = 0;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        }
        break;
    case 2:
        if (obj->velY >= 0) {
            obj->timer2 = 30;
            obj->substate3++;
        }
        obj->velY += 32;
        obj->y.w += obj->velY << 8;
        break;
    case 3:
        if (--obj->timer2 == 0) {
            from.x = obj->xRef->h.i;
            from.y = obj->y.h.i;
            to.x = g_PlayerXRef[1];
            to.y = g_PlayerY;
            *(u16 *)&obj->auxParamB = Math_AngleBetween(from, to) + 256;
            obj->workA = 0;
            obj->timer2 = 120;
            obj->scriptControl = 1;
            obj->substate3++;
        }
        break;
    case 4:
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = g_PlayerXRef[1];
        to.y = g_PlayerY;
        *(u16 *)&obj->auxParamB = Math_AngleBetween(from, to) + 256;
        obj->xRef->w += Math_CosScale(*(u16 *)&obj->auxParamB & 248, obj->workA) << 8;
        obj->y.w += Math_SinScale(*(u16 *)&obj->auxParamB & 248, obj->workA) << 8;
        if (obj->workA < 1024) obj->workA += 32;
        if (obj->scriptControl == 2) {
            *(u16 *)&obj->actionId = 18;
            obj->anim = x00_effectAnimN;
            Anim_ReloadCountdown(obj);
            obj->y.h.i -= 8;
            obj->timer2 = x00_randTimerTable[Rand() & 15];
            Sound_PlayGetChannel(20);
            obj->substate3++;
        } else if (--obj->timer2 == 0) {
            obj->scriptControl = 0;
            *(u16 *)&obj->actionId = 2;
            obj->anim = x00_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->velY = -1024;
            obj->timer = 30;
            obj->substate3 = 11;
        } else {
            s32 blocked;

            if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i + 24) ||
                Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i - 32, obj->y.h.i + 24)) blocked = 1;
            else blocked = 0;
            if (blocked) {
                obj->scriptControl = 0;
                *(u16 *)&obj->actionId = 2;
                obj->anim = x00_effectAnimA;
                Anim_ReloadCountdown(obj);
                obj->velY = -1024;
                obj->timer = 30;
                obj->substate3 = 11;
            } else {
                limits = x00_subtypeBoundsPtrs[obj->subtype];
                if (obj->xRef->h.i < limits[0] || obj->xRef->h.i > limits[1]) {
                    obj->scriptControl = 0;
                    *(u16 *)&obj->actionId = 2;
                    obj->anim = x00_effectAnimA;
                    Anim_ReloadCountdown(obj);
                    obj->velY = -1024;
                    obj->timer = 30;
                    obj->substate3 = 9;
                }
            }
        }
        break;
    case 5:
        if (--obj->timer2 == 0) {
            obj->velX2 = 0;
            obj->velY2 = -256;
            obj->timer2 = 96;
            obj->substate3 = 6;
        } else {
            dx = obj->xRef->h.i - g_PlayerXRef[1];
            if (dx) {
                if (dx < 0) g_PlayerXRef[1]--;
                else g_PlayerXRef[1]++;
            }
        }
        break;
    case 6:
        Obj_ApplyVelocity2(obj);
        player = &g_Player;
        g_PlayerXRef[1] = obj->xRef->h.i;
        g_PlayerY = obj->y.h.i + 40;
        if (g_PlayerSubstate3 == 1) {
            obj->scriptControl = 0;
            player->active = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            *(u16 *)&obj->actionId = 19;
            obj->anim = x00_effectAnimF;
            Anim_ReloadCountdown(obj);
            obj->substate3 = 8;
        } else if (--obj->timer2 == 0) {
            obj->scriptControl = 0;
            player->active = 2;
            g_PlayerDirFlags = 2;
            g_PlayerVelY2 = 0;
            g_PlayerState = 2;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 1;
            Contact_DecTimer98((u8 *)player, 1);
            *(u16 *)&obj->actionId = 19;
            obj->anim = x00_effectAnimF;
            Anim_ReloadCountdown(obj);
            obj->substate3 = 8;
        }
        break;
    case 8:
        obj->velY = -1024;
        obj->timer = 30;
        obj->substate3++;
        /* fall through */
    case 9:
        obj->y.w += obj->velY << 8;
        if (--obj->timer == 0) {
            obj->active = 1;
            obj->timer = 30;
            obj->substate3++;
        }
        break;
    case 10:
        if (--obj->timer == 0) {
            obj->substate2 = 3;
            obj->substate = 0;
            obj->substate3 = 0;
            obj->animSelect = 1;
        }
        break;
    case 11:
        obj->y.w += obj->velY << 8;
        if (--obj->timer == 0) {
            obj->timer = 30;
            obj->substate3 = 10;
        }
        break;
    }
    Anim_Tick(obj);
}

extern void *x00_effectAnimI, *x00_effectAnimC;

/* Initialize the bounds or reset the animation for the current action. */
void x00_InitBoundsResetAnimAction(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->boxHalfW = 20;
        obj->boxW = 40;
        obj->boxHalfH = 0;
        obj->boxH = 20;
        obj->depth = -7;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        Event_SetFlagAndSpawnMarker(0, 6);
        obj->substate2++;
        break;
    case 3:
        *(u16 *)&obj->actionId = 4;
        obj->anim = x00_effectAnimI;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
    case 4:
    case 7:
        *(u16 *)&obj->actionId = 5;
        obj->anim = x00_effectAnimC;
        Anim_ReloadCountdown(obj);
        break;
    }
}

extern void *x00_effectAnimH;

/* Dispatch flight and hit reactions, alternating texture buffers on each new frame. */
void x00_DispatchFlightHitReactsAlt(Obj *obj) {
    s16 step;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 20;
        obj->boxW = 40;
        obj->boxHalfH = 10;
        obj->boxH = 30;
        obj->active = 1;
        obj->tpage = 7;
        obj->renderFlags = 1;
        *(volatile s16 *)&obj->clut = GetClut(224, 496);
        obj->drawMode = 6;
        *(volatile s32 *)&obj->rotX = 0;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(u16 *)&obj->actionId = 2;
        obj->anim = x00_effectAnimA;
        Anim_ReloadCountdown(obj);
        obj->model = sp_ExtraSpriteModels[0];
        obj->moveTable = g_MoveTableBounceA;
        obj->timer = 1;
        obj->depth = -9;
        obj->clut2 = -1;
        obj->state++;
        obj->scriptControl = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
        obj->animSelect = 0;
        *(u16 *)&obj->auxParamA = 0;
        *(u16 *)&obj->padC8[2] = 0;
        *(s16 *)&obj->groundAttr = obj->xRef->h.i;
        *(s16 *)&obj->padBF[1] = obj->y.h.i;
        *(s16 *)&obj->padBF[3] = obj->xRef2->h.i;
        obj->scale = 4096;
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                switch (obj->substate2) {
                case 0: x00_ChooseNextActionAnimTimer(obj); break;
                case 1: x00_RepeatAnimSixThreeTimes(obj); break;
                case 2: x00_RepeatAnimSevenSfxRestart(obj); break;
                case 3: x00_PatrolEnemy(obj); break;
                case 4: x00_RepeatAnimThirteenChooseNext(obj); break;
                }
                break;
            case 1:
                x00_DiveTowardPlayerCarryContact(obj);
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->lastAnimIndex = obj->xRef->h.i;
            obj->pad9F[0] = 15;
        } else {
            s32 random = Rand() & 3;

            obj->xRef->h.i = (s16)(obj->lastAnimIndex - 2) + random;
            if (--obj->pad9F[0] == 0) {
                obj->contactState = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        if (Obj_DispatchIfVisible(obj)) *(u16 *)&obj->padC8[2] = 1;
        else *(u16 *)&obj->padC8[2] = 0;
        if (g_PlayerZRef[1] >= obj->xRef2->h.i) obj->clut = GetClut(224, 496);
        else obj->clut = GetClut(224, 497);
        break;
    case 2:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        switch (obj->substate) {
        case 0:
            switch (obj->substate2) {
            case 0:
                *(volatile s16 *)&obj->timer = 120;
                *(volatile s16 *)&obj->timer2 = 1;
                *(u16 *)&obj->actionId = 3;
                obj->anim = x00_effectAnimH;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceN;
                obj->substate2++;
                break;
            case 1:
                if (--obj->timer == 0) {
                    *(u16 *)&obj->actionId = 2;
                    obj->anim = x00_effectAnimA;
                    Anim_ReloadCountdown(obj);
                    obj->substate2++;
                }
#ifdef VERSION_JP
                step = obj->dirFlags ? -32 : 32;
#else
                step = obj->dirFlags ? -8 : 8;
#endif
                if (!Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i + 24)) {
                    Obj_MoveByTable(obj, 0);
                    obj->timer2++;
                }
                break;
            case 2:
                if (obj->animSelect) {
                    if (--obj->timer2 == 0) {
                        obj->active = 1;
                        obj->state = 1;
                        obj->substate = 0;
                        obj->substate2 = 3;
                        obj->substate3 = 0;
                    }
                    Obj_MoveByTable(obj, 1);
                } else if (--obj->timer2 == 0) {
                    obj->active = 1;
                    obj->state = 1;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    obj->substate3 = 0;
                }
                break;
            }
            if (Obj_DispatchIfVisible(obj)) {
                Anim_Tick(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 1:
            x00_InitBoundsResetAnimAction(obj);
            if (Obj_DispatchIfVisible(obj)) {
                Anim_Tick(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                obj->fixedDepth = 1;
                obj->depth = 4;
                *(volatile s16 *)&obj->velY = -1024;
                *(u32 *)&obj->moveTable = (u32)g_MoveTableBounceA;
                obj->substate2++;
                *(u16 *)&obj->actionId = 5;
                obj->anim = x00_effectAnimC;
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
                obj->velY += 64;
                if (obj->velY > 1024) obj->velY = 1024;
                obj->y.w += obj->velY << 8;
                break;
            }
            if (obj->dirFlags & 1) obj->rot = (obj->rot + 20) & 255;
            else obj->rot = (obj->rot - 20) & 255;
            if (!Obj_DispatchIfVisible(obj)) obj->state = 3;
            Anim_Tick(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
    if (*(u16 *)&obj->padC8[2] == 1 && obj->clut2 != *(u16 *)obj->anim) {
        obj->clut2 = *(u16 *)obj->anim;
        *(u16 *)&obj->auxParamA ^= 1;
        {
            s16 index = obj->clut2;
            s32 slot = *(u16 *)&obj->auxParamA;
            TileRect rect;
            /* Keep the decode destination in the third argument register.
               GCC otherwise saves its address across the call. */
            register u8 *pixels asm("a2");

            rect.x = 448 + slot * 32;
            rect.y = 160;
            rect.w = 32;
            rect.h = 96;
            ClearImage(&rect, 0, 0, 0);
            pixels = g_StreamRingBuf;
            Archive_Unpack(sp_SmallItemArchive, index, pixels, 0xA001C0);
            Gfx_LoadTim(g_StreamRingBuf, (s16)(449 + slot * 32), 160, 224, 496);
        }
    }
}

extern void *x00_actorVariantAnims[];
extern void (*x00_subtypeHandlersB[])(Obj *);
extern X00Vertex x00_quadVertsB[][4];

/* Initialize a four-vertex sprite and restore its shape after contact. */
void x00_InitFourVtxSpriteRestore(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->boxHalfW = 32;
        obj->boxW = 64;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->active = 1;
        if (!obj->variant) obj->active = 2;
        obj->tpage = 15;
        obj->renderFlags = 1;
        obj->clut = GetClut(144, 486);
        obj->anim = x00_actorVariantAnims[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->hitFlag = 0;
        obj->brightness = 0;
        obj->substate = 0;
        obj->state++;
        VERTICES(obj)[0] = x00_quadVertsB[obj->variant][0];
        VERTICES(obj)[1] = x00_quadVertsB[obj->variant][1];
        VERTICES(obj)[2] = x00_quadVertsB[obj->variant][2];
        VERTICES(obj)[3] = x00_quadVertsB[obj->variant][3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            x00_subtypeHandlersB[obj->subtype](obj);
        } else if (obj->substate) {
            VERTICES(obj)[0] = x00_quadVertsB[obj->variant][0];
            VERTICES(obj)[1] = x00_quadVertsB[obj->variant][1];
            VERTICES(obj)[2] = x00_quadVertsB[obj->variant][2];
            VERTICES(obj)[3] = x00_quadVertsB[obj->variant][3];
            obj->substate = 0;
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

/* Return immediately. */
void x00_Nop(void) {
}

/* Shift the linked vertices on contact and restore them over time. */
void x00_ShiftLinkedVtxOnContact(Obj *obj) {
    /* Block-local links keep the timer calculation in its original register. */
    switch (obj->substate) {
    case 0:
        if (obj->hitFlag) {
            obj->brightness = obj->hitFlag;
            obj->timer = 0;
            obj->substate++;
        }
        break;
    case 1:
        if (!obj->hitFlag) {
            obj->substate++;
        } else if (obj->timer < 32) {
            Obj *child, *parent;

            obj->timer += 4;
            child = obj->child;
            parent = obj->parent;
            if (obj->hitFlag == 2) {
                VERTICES(parent)[2].y++;
                VERTICES(obj)[0].y++;
                VERTICES(obj)[2].y++;
                VERTICES(child)[0].y++;
                VERTICES(child)[2].y++;
            } else if (obj->hitFlag == 3) {
                VERTICES(parent)[3].y++;
                VERTICES(obj)[1].y++;
                VERTICES(obj)[3].y++;
                VERTICES(child)[1].y++;
                VERTICES(child)[3].y++;
            }
        }
        break;
    case 2:
        obj->substate++;
        break;
    case 3:
        if (obj->timer) {
            Obj *child, *parent;

            if (--obj->timer & 3) break;
            child = obj->child;
            parent = obj->parent;
            if (obj->brightness == 2) {
                VERTICES(parent)[2].y--;
                VERTICES(obj)[0].y--;
                VERTICES(obj)[2].y--;
                VERTICES(child)[0].y--;
                VERTICES(child)[2].y--;
            } else if (obj->brightness == 3) {
                VERTICES(parent)[3].y--;
                VERTICES(obj)[1].y--;
                VERTICES(obj)[3].y--;
                VERTICES(child)[1].y--;
                VERTICES(child)[3].y--;
            }
        } else {
            obj->substate = 0;
        }
        break;
    }
}

/* Shift vertices like the linked part, omitting the child. */
void x00_ShiftVtxLikeLinkedPart(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->hitFlag) {
            obj->brightness = obj->hitFlag;
            obj->timer = 0;
            obj->substate++;
        }
        break;
    case 1:
        if (!obj->hitFlag) {
            obj->substate++;
        } else if (obj->timer < 32) {
            Obj *parent;

            obj->timer += 4;
            parent = obj->parent;
            if (obj->hitFlag == 2) {
                VERTICES(parent)[2].y++;
                VERTICES(obj)[0].y++;
                VERTICES(obj)[2].y++;
            } else if (obj->hitFlag == 3) {
                VERTICES(parent)[3].y++;
                VERTICES(obj)[1].y++;
                VERTICES(obj)[3].y++;
            }
        }
        break;
    case 2:
        obj->substate++;
        break;
    case 3:
        if (obj->timer) {
            Obj *parent;

            if (--obj->timer & 3) break;
            parent = obj->parent;
            if (obj->brightness == 2) {
                VERTICES(parent)[2].y--;
                VERTICES(obj)[0].y--;
                VERTICES(obj)[2].y--;
            } else if (obj->brightness == 3) {
                VERTICES(parent)[3].y--;
                VERTICES(obj)[1].y--;
                VERTICES(obj)[3].y--;
            }
        } else {
            obj->substate = 0;
        }
        break;
    }
}

extern void *x00_actorAnimsC[], *x00_effectAnimO, *x00_effectAnimB;

/* Face the player, wait or hop, and release past the area-zero boundary. */
void x00_FacePlayerWaitHopRelease(Obj *obj) {
    s16 near;
    s16 x;
    s32 origin;
    /* Copy each branch result before extending the probe coordinate into a1. */
    register s16 side asm("v0");
    /* Keep the proximity test in v1 alongside the timer decrement. */
    register s32 close asm("v1");

    near = (u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128;
    switch (obj->substate2) {
    case 0:
        obj->dirFlags = obj->xRef->h.i < g_PlayerXRef[1];
        if (Rand() & 1) {
            obj->anim = x00_effectAnimB;
            Anim_Step(obj, 1);
            obj->moveTable = g_MoveTableBounceB;
            obj->velY2 = -512;
            obj->substate2 = 2;
        } else {
            obj->anim = x00_effectAnimO;
            Anim_ReloadCountdown(obj);
            obj->timer = 64 >> (near * 5);
            obj->substate2 = 1;
        }
        break;
    case 1:
        Anim_Tick(obj);
        close = near;
        if (!--obj->timer || close) obj->substate2 = 0;
        break;
    case 2:
        Anim_Tick(obj);
        origin = obj->xRef->h.i;
        if (obj->dirFlags & 1) {
            side = origin - 8;
            x = side;
        } else {
            side = origin + 8;
            x = side;
        }
        if (!Coll_ProbeCeiling((u8 *)obj, x, obj->y.h.i, 0)) Obj_MoveXByFacingTable(obj);
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->anim = x00_effectAnimB;
            Anim_Step(obj, 4);
            obj->substate2 = 3;
        }
        goto boundary;
    case 3:
        origin = obj->xRef->h.i;
        if (obj->dirFlags & 1) {
            side = origin - 8;
            x = side;
        } else {
            side = origin + 8;
            x = side;
        }
        if (!Coll_ProbeCeiling((u8 *)obj, x, obj->y.h.i, 0)) Obj_MoveXByFacingTable(obj);
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
            obj->anim = x00_actorAnimsC[0];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 0;
        }
boundary:
        if (!obj->onFlaggedCell && obj->xRef->h.i >= 1183) {
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}
