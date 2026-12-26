#include "common.h"

/* Follow the parent and spin a triangle as its edge extends and retracts. */
void x14_FollowParentSpinTriEdge(Obj *obj) {
    Obj *parent = obj->parent;
    GteSVec *a = (GteSVec *)&obj->animSelect;
    GteSVec *b = a + 1;
    GteMatrix *matrix = (GteMatrix *)parent->pad48;

    obj->xRef->h.i = parent->xRef->h.i + matrix->t[0];
    obj->y.h.i = parent->y.h.i + matrix->t[1];
    obj->xRef2->h.i = parent->xRef2->h.i + matrix->t[2];
    obj->dirFlags = (obj->dirFlags + 1) & 0xFF;
    obj->rot = obj->dirFlags << 4;
    switch (obj->substate) {
    case 0:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 1:
        a->y -= 4;
        b->y -= 4;
        if (a->y <= obj->animStartFrame) {
            obj->timer = 64;
            obj->substate++;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 3:
        if (a->y < 0) {
            a->y += 4;
            b->y += 4;
        }
        obj->originX -= 4;
        if (obj->originX <= 0) {
            obj->originX = 0;
            obj->substate++;
        }
        break;
    case 4:
        obj->state = 3;
        break;
    }
    Obj_DispatchIfVisible(obj);
}

/* Spawn two groups of twelve effects at staggered angles. */
void x14_SpawnTwoGroupsTwelveEffects(s16 subtype, s16 x, s16 y, s16 z) {
    Obj *child;
    s32 i;
    s32 delay;

    for (i = 0; i < 24; i++) {
        child = Actor_AllocEffect();
        if (child) {
            child->active = 1;
            child->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
            child->subtype = subtype;
            child->variant = i;
            child->drawMode = 21;
            child->xRef->h.i = x;
            child->originX = x;
            child->y.h.i = y;
            child->originY = y;
            child->xRef2->h.i = z;
            child->originZ = z;
            if (i < 12) {
                child->dirFlags = (i * 30) & 0xFF;
            } else {
                child->dirFlags = ((i - 12) * 30 + 15) & 0xFF;
            }
            child->rotX = 0;
            child->rotY = 0;
            child->rot = (u8)child->dirFlags << 4;
            /* The signed local preserves the arithmetic shift. */
            delay = Rand() & 31;
            child->timer = (delay >> 1) + 1;
        }
    }
}

/* Extend the four vertices three times, rotating between cycles. */
void x14_ExtendFourVtxThreeTimes(Obj *obj) {
    GteSVec *a = (GteSVec *)&obj->animSelect;
    GteSVec *b = a + 1;
    GteSVec *c = a + 2;
    GteSVec *d = a + 3;

    switch (obj->substate) {
    case 0:
        if (--obj->timer == -1) {
            obj->animIndex = 0;
            obj->animStartFrame = 64;
            obj->limitX = 64;
            obj->limitY = 240;
            a->x = 0;
            a->y = 0;
            a->z = 0;
            b->x = 2;
            b->y = 0;
            b->z = 0;
            c->x = -2;
            c->y = 0;
            c->z = 0;
            d->x = 0;
            d->y = 0;
            d->z = 0;
            obj->substate++;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
        case 4:
        case 8:
            obj->timer = 11;
            obj->substate2++;
            break;
        case 1:
        case 5:
        case 9:
            if (--obj->timer == -1) {
                obj->timer = 4;
                obj->substate2++;
            }
            a->y -= 6;
            b->y -= 5;
            c->y -= 5;
            d->y -= 3;
            break;
        case 2:
        case 6:
        case 10:
            if (--obj->timer == -1) {
                obj->substate2++;
            }
            a->y -= 6;
            b->y -= 5;
            c->y -= 5;
            d->y -= 3;
            obj->animStartFrame -= 24;
            obj->limitX -= 24;
            obj->limitY -= 64;
            if (obj->animStartFrame < 0) {
                obj->animStartFrame = 0;
            }
            if (obj->limitX < 0) {
                obj->limitX = 0;
            }
            if (obj->limitY < 0) {
                obj->limitY = 0;
            }
            break;
        case 3:
        case 7:
            obj->animStartFrame = 64;
            obj->limitX = 64;
            obj->limitY = 240;
            obj->substate2++;
            obj->dirFlags = (obj->dirFlags + 12) & 0xFF;
            obj->rot = obj->dirFlags << 4;
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            break;
        case 11:
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            obj->state = 3;
            break;
        }
        Obj_DispatchIfVisible(obj);
        break;
    }
}

/* Retract the four vertices twice, rotating between cycles. */
void x14_RetractFourVtxTwiceRot(Obj *obj) {
    GteSVec *a = (GteSVec *)&obj->animSelect;
    GteSVec *b = a + 1;
    GteSVec *c = a + 2;
    GteSVec *d = a + 3;

    switch (obj->substate) {
    case 0:
        if (--obj->timer == -1) {
            obj->animIndex = 0;
            obj->animStartFrame = 0;
            obj->limitX = 0;
            obj->limitY = 0;
            a->x = 0;
            a->y = -90;
            a->z = 0;
            b->x = 2;
            b->y = -75;
            b->z = 0;
            c->x = -2;
            c->y = -75;
            c->z = 0;
            d->x = 0;
            d->y = -45;
            d->z = 0;
            obj->substate++;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
        case 4:
            obj->timer = 4;
            obj->substate2++;
            break;
        case 1:
        case 5:
            if (--obj->timer == -1) {
                obj->timer = 11;
                obj->substate2++;
            }
            a->y += 6;
            b->y += 5;
            c->y += 5;
            d->y += 3;
            obj->animStartFrame += 24;
            obj->limitX += 24;
            obj->limitY += 64;
            if (obj->animStartFrame > 64) {
                obj->animStartFrame = 64;
            }
            if (obj->limitX > 64) {
                obj->limitX = 64;
            }
            if (obj->limitY > 240) {
                obj->limitY = 240;
            }
            break;
        case 2:
        case 6:
            if (--obj->timer == -1) {
                obj->substate2++;
            }
            a->y += 6;
            b->y += 5;
            c->y += 5;
            d->y += 3;
            break;
        case 3:
        case 7:
            obj->animStartFrame = 0;
            obj->limitX = 0;
            obj->limitY = 0;
            obj->substate2++;
            obj->dirFlags = (obj->dirFlags + 12) & 0xFF;
            obj->rot = obj->dirFlags << 4;
            a->y = -90;
            b->y = -75;
            c->y = -75;
            d->y = -45;
            break;
        case 8:
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            obj->state = 3;
            break;
        }
        Obj_DispatchIfVisible(obj);
        break;
    }
}

/* Spawn a type 0x61 object with subtype 3 and a 32-tick timer. */
void x14_SpawnBossPairedBurstSub3(s16 x, s16 y, s16 z) {
    Obj *obj = Actor_AllocEffect();

    if (obj) {
        obj->active = 1;
        obj->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
        obj->subtype = 3;
        obj->xRef->h.i = x;
        obj->y.h.i = y;
        obj->xRef2->h.i = z;
        obj->timer = 32;
    }
}

/* Initialize a rotated triangle and move its vertices while the timer runs. */
void x14_InitRotTriMoveVtx(Obj *obj) {
    GteSVec *vertices = (GteSVec *)&obj->animSelect;

    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->timer = 16;
        obj->dirFlags = (Rand() & 127) + 64;
        obj->rotX = 0;
        obj->rotY = 0;
        vertices[0].x = -2;
        vertices[0].y = 48;
        vertices[0].z = 0;
        vertices[1].x = 2;
        vertices[1].y = 48;
        vertices[1].z = 0;
        vertices[2].x = 0;
        vertices[2].y = 0;
        vertices[2].z = 0;
        obj->animIndex = 0;
        obj->animStartFrame = 0;
        obj->limitX = 240;
        obj->rot = (u8)obj->dirFlags << 4;
        *(s16 *)&obj->actionId = Rand() & 3;
        if (*(s16 *)&obj->actionId == 3) {
            *(s16 *)&obj->actionId = 0;
        }
        break;
    case 1:
        if ((obj->timer & 3) == 0) {
            Obj_DispatchIfVisible(obj);
        }
        if (--obj->timer == -1) {
            obj->state = 3;
        }
        vertices[0].y += 2;
        vertices[1].y += 2;
        vertices[2].y += 2;
        break;
    }
}

extern s16 sp_ViewZ[];

/* Spawn a type-0x61 object near the camera position. */
void x14_SpawnBossPairedBurst(void) {
    Obj *obj = Actor_AllocEffect();

    if (obj != NULL) {
        Fix32 *x = obj->xRef;
        Fix32 *z;
        s16 y;

        obj->active = 1;
        obj->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
        obj->subtype = 5;
        x->h.i = sp_ViewLeft;
        y = sp_ViewY[0];
        z = obj->xRef2;
        obj->y.h.i = y - 0x104;
        z->h.i = sp_ViewZ[0];
    }
}

typedef struct { s16 z[4]; } X14Depths;
typedef struct { s16 x[8]; } X14Offsets;

extern X14Depths x14_leafFallDepths;
extern X14Offsets x14_leafFallOffsets;

/* Offset a falling model and spin it until it leaves the screen. */
void x14_OffsetFallingModelSpinLeaves(Obj *obj) {
    X14Depths depths = x14_leafFallDepths;
    X14Offsets offsets = x14_leafFallOffsets;
    u8 state = obj->substate;
    /* Keep the model base in v1 and the depth in v0. Reusing a0 for the
       offset and Z pointer keeps the model sum before the Z load. */
    register u8 *volatile *base __asm__("v1");
    register s16 depth __asm__("v0");
    register Fix32 *z __asm__("a0");
    register u32 offset __asm__("a0");
    u8 *file;
    u8 *model;

    switch (state) {
    case 0:
        base = &sp_ModelFile;
        obj->substate = state + 1;
        /* The model offset and model pointer use separate loads of the base. */
        file = *base;
        model = *base;
        offset = *(u32 *)(file + 8);
        model += offset;
        obj->interactFlag = 1;
        obj->velY = 0x600;
        depth = obj->variant & 3;
        /* Preserve the Z loads and the rotation resets before storing the model. */
        z = *(Fix32 *volatile *)&obj->xRef2;
        depth = *(volatile s16 *)&depths.z[depth];
        *(volatile s32 *)&obj->rotX = 0;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(u8 **)((u8 *)obj + 0xA0) = model;
        z->h.i += depth;
        obj->xRef->h.i += offsets.x[Rand() & 7];
        break;
    case 1:
        obj->y.w += obj->velY << 8;
        if (Obj_DispatchIfVisible(obj)) obj->substate++;
        break;
    case 2:
        obj->y.w += obj->velY << 8;
        switch (obj->variant & 1) {
        case 0:
            obj->rotX += 64;
            obj->rot += 32;
            break;
        case 1:
            obj->rotX += 32;
            obj->rot += 64;
            break;
        }
        if (!Obj_DispatchIfVisible(obj)) obj->state = 3;
        break;
    }
}
