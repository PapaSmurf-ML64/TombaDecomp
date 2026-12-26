#include "common.h"

/* Macros keep the speeds as constants. Plain blocks preserve the branch
   order here, where single-pass loops change GCC 2.7's scheduling. */
#ifdef VERSION_JP
#define PAD_DOWN 0x4000
#define STEER_BOUNCE(obj, right, left, neutral) \
    { \
        if (g_PadHeld[0] & 0x2000) { \
            (obj)->velX2 = (right); \
        } else if (g_PadHeld[0] & 0x8000) { \
            (obj)->velX2 = (left); \
        } else { \
            (obj)->velX2 = (neutral); \
        } \
    }
#else
#define PAD_DOWN 0x40
#define STEER_BOUNCE(obj, right, left, neutral) \
    { \
        if (g_PadHeld[0] & 0x20) { \
            (obj)->velX2 = (right); \
        } else if (g_PadHeld[0] & 0x80) { \
            (obj)->velX2 = (left); \
        } else { \
            (obj)->velX2 = (neutral); \
        } \
    }
#endif

/* Keep the signed edge for placement and its magnitude for the overlap test. */
#define BOUNCE_EXTENT(delta, edge, extent, farEdge) \
    { \
        (extent) = (edge); \
        if ((delta) < 0) { \
            (delta) = -(delta); \
            (edge) = -(edge); \
        } else { \
            (edge) = (farEdge); \
            (extent) = (edge); \
        } \
    }

/* Separate objects on flat and sloped surfaces and steer the bounce with the held buttons. */
void x10_ObjsOnFlatSlopeSurfaces(Obj *obj, Obj *other) {
    s16 dx, dy, x, y, width, height;
    s16 origin;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    x = other->boxHalfW + obj->boxHalfW;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + x) > other->boxW + obj->boxW) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    y = other->boxHalfH + obj->boxHalfH;
    if ((u16)(dy + y) > obj->boxH + other->boxH) {
        return;
    }
    switch (other->subtype) {
    case 0:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        BOUNCE_EXTENT(dy, y, height, (other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (width - dx < height - dy) {
            obj->xRef->h.i = other->xRef->h.i + x;
            if (x < 0) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        } else if (y <= 0) {
            obj->y.h.i = other->y.h.i + y;
            if (!(obj->groundState & 1)) {
                Sound_PlayGetChannel(160);
                obj->groundState = 1;
                obj->slopeAngle = 0;
                obj->y.h.frac = 0;
                if (obj->state == 1) {
                    if (obj->substate == 4 || obj->substate == 65) {
                        obj->substate = 65;
                    } else {
                        obj->substate = 63;
                    }
                    obj->substate2 = 0;
                    STEER_BOUNCE(obj, 640, -640, 0);
                    if (g_PadHeld[0] & PAD_DOWN) {
                        obj->velY2 = -1152;
                    } else {
                        obj->velY2 = -1664;
                    }
                }
                other->hitFlag = 1;
            }
        } else if (obj->groundState != 2) {
            obj->groundState = 2;
            obj->y.h.i = other->y.h.i + y;
            obj->slopeAngle = 0;
            obj->y.h.frac = 0;
            if (obj->state == 1) {
                obj->substate2 = 0;
                if (obj->substate == 4 || obj->substate == 65) {
                    obj->substate = 65;
                } else if (obj->substate == 10) {
                    obj->substate = 4;
                    obj->substate2 = 3;
                } else {
                    obj->substate = 63;
                }
                Sound_PlayGetChannel(160);
                obj->velY2 = 512;
            }
        }
        break;
    case 1:
    case 7:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        if ((u16)(width - dx) < 4) {
            obj->xRef->h.i = other->xRef->h.i + x;
            if (x < 0) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
            break;
        }
        if (obj->groundState & 1) {
            break;
        }
        origin = other->xRef->h.i - other->boxHalfW;
        dx = obj->xRef->h.i - origin;
        if (dx > 0) {
            x = dx * (other->boxHalfH + 8) / other->boxW;
        } else {
            x = 0;
        }
        if (other->y.h.i - x > obj->y.h.i + obj->boxHalfH) {
            break;
        }
        Sound_PlayGetChannel(161);
        obj->y.h.i = other->y.h.i - x - obj->boxHalfH;
        obj->groundState = 1;
        obj->slopeAngle = 0;
        obj->y.h.frac = 0;
        if (obj->state == 1) {
            if (obj->substate == 4 || obj->substate == 65) {
                obj->substate = 65;
            } else {
                obj->substate = 63;
            }
            obj->substate2 = 0;
            STEER_BOUNCE(obj, 384, -1024, -768);
            if (g_PadHeld[0] & PAD_DOWN) {
                obj->velY2 = -1408;
            } else {
                obj->velY2 = -1920;
            }
        }
        break;
    case 5:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        if ((u16)(width - dx) < 4) {
            obj->xRef->h.i = other->xRef->h.i + x;
            if (x < 0) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
            break;
        }
        if (obj->groundState & 1) {
            break;
        }
        dx = other->xRef->h.i + (other->boxW - other->boxHalfW) - obj->xRef->h.i;
        if (dx > 0) {
            x = dx * (other->boxHalfH + 8) / other->boxW;
        } else {
            x = 0;
        }
        if (other->y.h.i - x > obj->y.h.i + obj->boxHalfH) {
            break;
        }
        Sound_PlayGetChannel(159);
        obj->y.h.i = other->y.h.i - x - obj->boxHalfH;
        obj->groundState = 1;
        obj->slopeAngle = 0;
        obj->y.h.frac = 0;
        if (obj->state == 1) {
            if (obj->substate == 4 || obj->substate == 65) {
                obj->substate = 65;
            } else {
                obj->substate = 63;
            }
            obj->substate2 = 0;
            STEER_BOUNCE(obj, 768, -256, 512);
            if (g_PadHeld[0] & PAD_DOWN) {
                obj->velY2 = -1024;
            } else {
                obj->velY2 = -1536;
            }
        }
        break;
    case 2:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        if ((u16)(width - dx) < 4) {
            obj->xRef->h.i = other->xRef->h.i + x;
            if (x < 0) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        } else if (other->y.h.i < obj->y.h.i + 16) {
            dx = other->xRef->h.i + (other->boxW - other->boxHalfW) - obj->xRef->h.i;
            if (dx > 0) {
                x = dx * (other->boxH - other->boxHalfH) / other->boxW;
            } else {
                x = 0;
            }
            if (other->y.h.i + x < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
                break;
            }
            Sound_PlayGetChannel(159);
            obj->y.h.i = other->y.h.i + x + (obj->boxH - obj->boxHalfH);
            obj->groundState = 2;
            obj->slopeAngle = 0;
            obj->y.h.frac = 0;
            if (obj->state == 1) {
                obj->substate2 = 0;
                if (obj->substate == 4 || obj->substate == 65) {
                    obj->substate = 65;
                } else if (obj->substate == 10) {
                    obj->substate = 4;
                    obj->substate2 = 3;
                } else {
                    obj->substate = 63;
                }
                STEER_BOUNCE(obj, 768, -256, 512);
                obj->velY2 = 768;
            }
        } else {
            if (obj->groundState & 1) {
                break;
            }
            origin = other->xRef->h.i - other->boxHalfW;
            dx = obj->xRef->h.i - origin;
            if (dx > 0) {
                x = dx * (other->boxHalfH + 8) / other->boxW;
            } else {
                x = 0;
            }
            if (other->y.h.i - x > obj->y.h.i + obj->boxHalfH) {
                break;
            }
            Sound_PlayGetChannel(159);
            obj->y.h.i = other->y.h.i - x - obj->boxHalfH;
            obj->groundState = 1;
            obj->slopeAngle = 0;
            obj->y.h.frac = 0;
            if (obj->state == 1) {
                if (obj->substate == 4 || obj->substate == 65) {
                    obj->substate = 65;
                } else {
                    obj->substate = 63;
                }
                obj->substate2 = 0;
                STEER_BOUNCE(obj, 256, -768, -512);
                if (g_PadHeld[0] & PAD_DOWN) {
                    obj->velY2 = -1024;
                } else {
                    obj->velY2 = -1536;
                }
            }
        }
        break;
    case 6:
    case 8:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        BOUNCE_EXTENT(dy, y, height, (other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (width - dx < height - dy) {
            Sound_PlayGetChannel(160);
            obj->xRef->h.i = other->xRef->h.i + x;
            if (obj->groundState) {
                if (x < 0) {
                    obj->velX2 = -768;
                } else {
                    obj->velX2 = 768;
                }
            }
        } else if (y <= 0) {
            if (!(obj->groundState & 1)) {
                obj->y.h.i = other->y.h.i + y;
                obj->slopeAngle = 0;
                obj->y.h.frac = 0;
                obj->hitFlag = 1;
                obj->velY2 = 0;
                other->hitFlag = 1;
            }
        } else {
            obj->y.h.i = other->y.h.i + y;
            if (obj->velY2 < 0) {
                obj->velY2 = 0;
            }
        }
        break;
    case 12:
        BOUNCE_EXTENT(dx, x, width, (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW));
        if ((u16)(width - dx) < 4) {
            obj->xRef->h.i = other->xRef->h.i + x;
            if (x < 0) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        } else if (other->y.h.i < obj->y.h.i + 16) {
            origin = other->xRef->h.i - other->boxHalfW;
            dx = obj->xRef->h.i - origin;
            if (dx > 0) {
                x = dx * (other->boxH - other->boxHalfH) / other->boxW;
            } else {
                x = 0;
            }
            if (other->y.h.i + x < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
                break;
            }
            Sound_PlayGetChannel(160);
            obj->y.h.i = other->y.h.i + x + (obj->boxH - obj->boxHalfH);
            obj->groundState = 2;
            obj->slopeAngle = 0;
            obj->y.h.frac = 0;
            if (obj->state == 1) {
                obj->substate2 = 0;
                if (obj->substate == 4 || obj->substate == 65) {
                    obj->substate = 65;
                } else if (obj->substate == 10) {
                    obj->substate = 4;
                    obj->substate2 = 3;
                } else {
                    obj->substate = 63;
                }
                STEER_BOUNCE(obj, -768, 256, -512);
                obj->velY2 = 768;
            }
        } else {
            dx = other->xRef->h.i + (other->boxW - other->boxHalfW) - obj->xRef->h.i;
            if (dx > 0) {
                x = dx * (other->boxHalfH + 8) / other->boxW;
            } else {
                x = 0;
            }
            if (other->y.h.i - x > obj->y.h.i + obj->boxHalfH) {
                break;
            }
            obj->y.h.i = other->y.h.i - x - obj->boxHalfH;
            if (obj->groundState & 1) {
                break;
            }
            Sound_PlayGetChannel(160);
            obj->groundState = 1;
            obj->slopeAngle = 0;
            obj->y.h.frac = 0;
            if (obj->state == 1) {
                if (obj->substate == 4 || obj->substate == 65) {
                    obj->substate = 65;
                } else {
                    obj->substate = 63;
                }
                obj->substate2 = 0;
                STEER_BOUNCE(obj, 768, -256, 512);
                if (g_PadHeld[0] & PAD_DOWN) {
                    obj->velY2 = -1024;
                } else {
                    obj->velY2 = -1536;
                }
            }
        }
        break;
    }
}

#undef BOUNCE_EXTENT
#undef STEER_BOUNCE

/* Select a hit reaction by subtype, contact strength and the target's flags. */
void x10_SelectHitReactSubtypeContact(Obj *obj, Obj *other) {
    s32 hit;
    s32 type;

    if ((s16)Contact_TestBoxOverlapMirrored((u8 *)obj, (u8 *)other) == -1) {
        return;
    }
    if (other->subtype == 2) {
        if (Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other)) {
            other->limitY = obj->dirFlags & 1;
            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
    } else if (other->animSelect) {
        hit = Contact_MapReaction((u8 *)obj, (u8 *)other);
        if (hit) {
            if (hit >= 6) {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                other->dirFlags = ~obj->dirFlags & 1;
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
            } else if (other->groundState) {
                other->onFlaggedCell = 0;
                Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            } else {
                other->limitY = obj->dirFlags & 1;
                other->active = 3;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
            }
        }
    } else {
        other->limitY = obj->dirFlags & 1;
        Contact_UpdateTimerCheckClear((u8 *)obj, (u8 *)other);
        type = obj->type;
        if (type < 8) {
            if (type >= 5) {
                *(s16 *)obj->padA8 = 0x4FF;
            }
        }
        if (other->groundState && other->health) {
            other->onFlaggedCell = 0;
        }
    }
    sp_ScanCount = 0;
}

/* Link on a close hit or put one object into its recoil state. */
void x10_LinkOnCloseHitPut(Obj *obj, Obj *other) {
    s32 hit = Contact_ClassifyWithMargin(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    if (!other->animSelect && other->subtype < 2) {
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !(obj->active & 2) && !sp_ContactBlocked) {
#endif
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        return;
    }
    if (!other->groundState && other->subtype < 2 && other->state == 1) {
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !(obj->active & 2) && !sp_ContactBlocked) {
#endif
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        return;
    }
    switch (obj->actionId) {
    case 1:
        if ((s16)hit < 3) {
            other->active = 2;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
#ifdef VERSION_JP
            *(Obj **)((u8 *)obj + 0xD4) = other;
#else
            *(Obj **)obj->padE4 = other;
#endif
            obj->actionId = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !sp_ContactBlocked && !(obj->active & 2)) {
#endif
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->active != 3) {
            other->active = 3;
            other->limitY = obj->xRef->h.i > other->xRef->h.i;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
        break;
    }
}

/* Resolve side, top and bottom contacts with the linked parts. */
void x10_ResolveSideTopBottomContacts(Obj *obj, Obj *other) {
    s16 dy, height;
    s32 y;
    s16 width, dx;
    s16 originalX, offset;
    Obj *parent, *child;

    if (!other->subtype) {
#ifdef VERSION_JP
        if ((s16)Contact_PushOutSolidX((u8 *)obj, (u8 *)other) && !(obj->active & 2)) {
#else
        if ((s16)Contact_PushOutSolidX((u8 *)obj, (u8 *)other) && !(obj->active & 2) && !sp_ContactBlocked) {
#endif
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 2);
        }
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    width = other->boxHalfW + obj->boxHalfW;
    dx = obj->xRef->h.i - other->xRef->h.i;
    if ((u16)(dx + width) > other->boxW + obj->boxW) {
        return;
    }
    y = (u16)obj->y.h.i - (u16)other->y.h.i;
    height = y + ((u16)other->boxHalfH + (u16)obj->boxHalfH);
    dy = y;
    if ((u16)height > obj->boxH + other->boxH) {
        return;
    }
    originalX = dx;
    offset = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW);
        offset = width;
    }
    if ((u16)(offset - dx) < 5) {
        obj->xRef->h.i = other->xRef->h.i + width;
#ifdef VERSION_JP
        if (!(obj->active & 2)) {
#else
        if (!(obj->active & 2) && !sp_ContactBlocked) {
#endif
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 2);
        }
    } else if (dy <= 0) {
        if (obj->actionId == 2) {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
        } else if (!(obj->active & 2)) {
            if (other->scriptControl) {
#ifndef VERSION_JP
                if (!sp_ContactBlocked) {
#endif
                    parent = other->parent;
                    child = other->child;
                    other->scriptControl = 0;
                    other->hitFlag = 1;
                    parent->hitFlag = 1;
                    child->hitFlag = 1;
                    other->active = 2;
                    parent->active = 2;
                    child->active = 2;
                    obj->active = 2;
                    obj->state = 2;
                    obj->substate = 1;
                    obj->substate2 = 0;
                    Contact_DecTimer98((u8 *)obj, 4);
#ifndef VERSION_JP
                }
#endif
            } else {
                obj->active = 2;
                obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 2);
            }
        } else {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
            if (!obj->ceilingHitSide) {
                if (originalX >= 0) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 2;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
        if (!(obj->active & 2)) {
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 2);
        }
    }
}

/* Project the object onto a circular boundary and carry it along the upper arc. */
void x10_ProjectObjCircularBoundCarry(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    s16 dx, dy;
    s32 x, y, distance;
    s16 angle;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    {
        u16 x0 = obj->xRef->h.i;
        u16 x1 = other->xRef->h.i;
        register u16 b0 __asm__("$2") = other->boxHalfW;
        dx = x0 - x1;
        if ((u16)(b0 + dx) > other->boxW) {
            return;
        }
        x0 = obj->y.h.i;
        x1 = other->y.h.i;
        b0 = other->boxHalfH;
        dy = x0 - x1;
        if ((u16)(b0 + dy) > other->boxH) {
            return;
        }
    }
    x = (s16)dx;
    y = (s16)dy;
    distance = SquareRoot0((u32)(x * x) + (u32)(y * y));
    if (distance < other->boxHalfW) {
        angle = ratan2(y, x);
        obj->y.w = other->y.w + ((rsin(angle) * other->boxHalfW) << 4);
        obj->xRef->w = other->xRef->w + ((rcos(angle) * other->boxHalfW) << 4);
        other->hitFlag = 1;
        other->velX2 = dx;
        other->velY2 = dy;
        if (g_GameState.evilPigsDefeated & 0x40) {
            if (!(obj->groundState & 1)) {
                if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                    obj->xRef->w += other->velX << 7;
                    obj->slopeAngle = 0;
                    obj->y.h.frac = 0;
                    obj->hitFlag = 1;
                    obj->velY2 = 0;
                } else if (obj->velY2 < 0) {
                    obj->velY2 = 0;
                }
            }
        } else if (!(obj->groundState & 1) && obj->y.h.i < -955) {
            if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                obj->xRef->w += other->velX << 7;
                obj->slopeAngle = 0;
                obj->y.h.frac = 0;
                obj->hitFlag = 1;
                obj->velY2 = 0;
            }
        }
    }
#else
    s16 dx, dy;
    u16 bound;
    s32 x, y, distance;
    s16 angle;
    u16 coord, center;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    coord = obj->xRef->h.i;
    center = other->xRef->h.i;
    dx = coord - center;
    bound = other->boxHalfW + dx;
    if ((u16)bound >= other->boxW) {
        return;
    }
    coord = obj->y.h.i;
    center = other->y.h.i;
    dy = coord - center;
    bound = other->boxHalfH + dy;
    if ((u16)bound >= other->boxH) {
        return;
    }
    x = (s16)dx;
    y = (s16)dy;
    distance = SquareRoot0((u32)(x * x) + (u32)(y * y));
    if (y >= -7) {
        distance += 2;
    }
    if (distance < other->boxHalfW) {
        angle = ratan2(y, x);
        obj->y.w = other->y.w + ((rsin(angle) * other->boxHalfW) << 4);
        obj->xRef->w = other->xRef->w + ((rcos(angle) * other->boxHalfW) << 4);
        other->hitFlag = 1;
        other->velX2 = dx;
        other->velY2 = dy;
        if (g_GameState.evilPigsDefeated & 0x40) {
            if (!(obj->groundState & 1)) {
                if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                    if (other->velX > 0) {
                        if (obj->ceilingHitSide == 2) {
                            other->hitFlag = 0;
                            other->velX2 = 0;
                            other->velY2 = 0;
                            other->hitFlag = 0;
                            obj->slopeAngle = 0;
                            obj->y.h.frac = 0;
                            obj->hitFlag = 1;
                            obj->velY2 = 0;
                            return;
                        }
                    } else if (obj->ceilingHitSide == 3) {
                        other->hitFlag = 0;
                        other->velX2 = 0;
                        other->velY2 = 0;
                        other->hitFlag = 0;
                        obj->slopeAngle = 0;
                        obj->y.h.frac = 0;
                        obj->hitFlag = 1;
                        obj->velY2 = 0;
                        return;
                    }
                    obj->xRef->w += other->velX << 5;
                    obj->slopeAngle = 0;
                    obj->y.h.frac = 0;
                    obj->hitFlag = 1;
                    obj->velY2 = 0;
                } else if (obj->velY2 < 0) {
                    obj->velY2 = 0;
                }
            }
        } else if (!(obj->groundState & 1) && obj->y.h.i < -955) {
            if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                if (other->velX > 0) {
                    if (obj->ceilingHitSide == 2) {
                        other->hitFlag = 0;
                        other->velX2 = 0;
                        other->velY2 = 0;
                        other->hitFlag = 0;
                        obj->slopeAngle = 0;
                        obj->y.h.frac = 0;
                        obj->hitFlag = 1;
                        obj->velY2 = 0;
                        return;
                    }
                } else if (obj->ceilingHitSide == 3) {
                    other->hitFlag = 0;
                    other->velX2 = 0;
                    other->velY2 = 0;
                    other->hitFlag = 0;
                    obj->slopeAngle = 0;
                    obj->y.h.frac = 0;
                    obj->hitFlag = 1;
                    obj->velY2 = 0;
                    return;
                }
                obj->xRef->w += other->velX << 5;
                obj->slopeAngle = 0;
                obj->y.h.frac = 0;
                obj->hitFlag = 1;
                obj->velY2 = 0;
            }
        }
    }
#endif
}

/* Run the hit reaction when the object is within the target bounds and radius. */
void x10_RunHitReactObjTarget(Obj *obj, Obj *other) {
    if ((u16)((u16)obj->xRef2->h.i - (u16)other->xRef2->h.i + 45) < 91) {
        s32 dx = (u16)obj->xRef->h.i - (u16)other->xRef->h.i;

        if ((u16)(other->boxHalfW + dx) <= other->boxW) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->boxHalfH + dy) <= other->boxH) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance <= other->boxHalfW) {
                    Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
                }
            }
        }
    }
}

extern s32 Contact_SeparateMinAxisStateful(Obj *obj, Obj *other);

/* Clear the scratch counter when the object-pair check succeeds. */
void x10_ClearScratchCounterObjPair(Obj *obj, Obj *other) {
    if (Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

extern s16 x10_heightDistTable[];

/* Separate objects at a height-dependent offset and select the contact side. */
void x10_ObjsHeightDependentOffsetSelect(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s16 dx;
    s16 distance;
    s16 side;
    s16 *offset;
    s16 rise;
    s16 width;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->boxHalfH + (u16)obj->boxHalfH);
    if ((u16)distance > obj->boxH + other->boxH) {
        return;
    }
    height = -dy - 24;
    offset = x10_heightDistTable;
    rise = -dy;
    if (height < 0) {
        height = 0;
    }
    distance = offset[height >> 3];
    dx = obj->xRef->h.i - (other->xRef->h.i + distance);
    width = other->boxHalfW + obj->boxHalfW;
    if ((u16)(dx + width) > other->boxW + obj->boxW) {
        return;
    }
    if ((s16)dx < 0) {
        side = -width;
    } else {
        side = (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW);
    }
    height = other->boxHalfH + obj->boxHalfH;
    if ((u16)height - rise > 8) {
        obj->xRef->h.i = side + (other->xRef->h.i + distance);
        if (side < 0) {
            obj->ceilingHitSide = 2;
        } else {
            obj->ceilingHitSide = 3;
        }
    } else if (obj->groundState & 1) {
        obj->xRef->h.i = side + (other->xRef->h.i + distance);
    } else {
        obj->y.h.i = other->y.h.i - height;
        obj->y.h.frac = 0;
        obj->hitFlag = 1;
        other->hitFlag = 1;
        if (side >= 0) {
            obj->groundAttr = 8;
            obj->slopeAngle = 2;
        } else {
            obj->groundAttr = 9;
            obj->slopeAngle = -2;
        }
    }
}

/* Test the saved point against the outline and attach on the facing side. */
void x10_TestPtOutlineAttachOn(Obj *p, Obj *other) {
    /* Keep the object in a3 to free a0 for the horizontal coordinate. */
    register Obj *obj asm("a3") = p;
    s32 distance;
    s32 center;
    /* Keep the left extent in a2 and reuse v1 for the offset and width. */
    register s32 pos asm("v1");
    register u16 left asm("a2");
    s32 side;
    register s32 extent asm("v1");
    s32 dy;
    s16 height;
    s32 dx;
    u8 unused[8]; /* Preserve the original stack frame. */
    register s32 x asm("a0");

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    center = other->originY;
#ifdef VERSION_JP
    dy = *(u16 *)((u8 *)obj + 0xDA) - center;
#else
    dy = *(u16 *)(obj->padE4 + 6) - center;
#endif
    distance = dy + other->originZ;
    if ((u16)distance > other->originZ) {
        return;
    }
    height = -dy;
    distance = (u16)x10_heightDistTable[height >> 3];
    left = other->boxHalfW;
    x = (u16)other->xRef->h.i + distance;
#ifdef VERSION_JP
    dx = left + (*(u16 *)((u8 *)obj + 0xD8) - x);
#else
    dx = left + (*(u16 *)(obj->padE4 + 4) - x);
#endif
    pos = (s16)distance;
    other->originX = pos;
    extent = other->boxW;
    dx = (u16)dx;
    /* Preserve the width across the bounds test. */
    do {
        side = extent;
    } while (0);
    if (dx > extent) {
        return;
    }
    if (obj->dirFlags & 1) {
        side -= left;
    } else {
        side = -left;
    }
    obj->xRef->h.i = side + (other->xRef->h.i + distance);
    obj->contactState = 7;
    obj->workB = side;
    obj->workC = obj->y.h.i - other->y.h.i;
    obj->velY2 = 0;
    sp_ScanCount = 0;
    sp_ContactObj = other;
}

/* Check the height-dependent contact bounds and copy the facing bit on a hit. */
void x10_CheckHeightDependentContactBounds(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s32 distance;
    s16 dx;
    s16 *offset;

    if (other->active & 4) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->boxHalfH + (u16)obj->boxHalfH);
    if ((u16)distance > obj->boxH + other->boxH) {
        return;
    }
    height = -dy - 24;
    offset = x10_heightDistTable;
    if (height < 0) {
        height = 0;
    }
    distance = (u16)offset[height >> 3];
    dx = obj->xRef->h.i - (other->xRef->h.i + distance) +
         (other->boxHalfW + obj->boxHalfW);
    if ((u16)dx <= other->boxW + obj->boxW) {
        if (Contact_ApplyResponseA((u8 *)obj, (u8 *)other)) {
            other->dirFlags = obj->dirFlags & 1;
        }
        sp_ScanCount = 0;
    }
}

/* Test the rotating segment and separate objects along its narrower axis. */
s32 x10_TestRotSegObjsNarrower(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Keep both offsets in s5 and s4 across the trig calls. GCC otherwise
       swaps them with the angle and cosine. Widen into v1 after the calls
       so multiplication leaves the saved offsets intact. */
    register s16 dx __asm__("$21"), dy __asm__("$20");
    register s32 delta __asm__("$3");
    s16 rx, ry;
    s16 vx, vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX, otherY;
    s32 pad;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return 0;
    }
    rx = obj->xRef->h.i - other->xRef->h.i;
    ax = other->boxHalfW + rx;
    dx = rx;
    if ((u16)ax > other->boxW) {
        return 0;
    }
    ry = obj->y.h.i - other->y.h.i;
    ay = other->boxHalfW + ry;
    dy = ry;
    if ((u16)ay > other->boxW) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        /* fall through */
    case 0:
        vx = (rcos(angle) * other->boxHalfW) >> 12;
        vy = (rsin(angle) * other->boxHalfW) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        y = delta * vy / vx;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * vx / -vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
        pad = 4;
        otherY = other->y.h.i;
        if (obj->y.h.i < otherY - y) {
            if (otherY - (y + pad) > obj->y.h.i + obj->boxH - obj->boxHalfH) {
                return 3;
            }
            obj->y.h.i = otherY - (y + pad) - (obj->boxH - obj->boxHalfH);
            obj->hitFlag = 1;
        } else {
            if (otherY - (y - pad) < obj->y.h.i - obj->boxHalfH) {
                return 3;
            }
            obj->y.h.i = obj->boxHalfH + (otherY - (y - pad));
        }
    } else {
        pad = 12;
        otherX = other->xRef->h.i;
        if (otherX + x < obj->xRef->h.i) {
            if (otherX + (x + pad) < obj->xRef->h.i - obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = obj->boxHalfW + (otherX + (x + pad));
            obj->wallFlags = 3;
        } else {
            if (otherX + (x - pad) > obj->xRef->h.i + (obj->boxW - obj->boxHalfW)) {
                return 3;
            }
            obj->xRef->h.i = otherX + (x - pad) - (obj->boxW - obj->boxHalfW);
            obj->wallFlags = 2;
        }
    }
    /* The caller ignores the return value on contact. */
}

/* Test the rotating segment along both axes for subtypes one and two. */
void x10_TestRotSegAxesSubtypes(Obj *obj, Obj *other) {
    /* A byte view keeps the subtype argument separate from the switch load. */
    switch (((u8 *)other)[3]) {
    case 0:
        x10_TestRotSegObjsNarrower(obj, other, 0, other->originX);
        return;
    case 1:
    case 2:
        x10_TestRotSegObjsNarrower(obj, other, other->subtype, other->originX);
        x10_TestRotSegObjsNarrower(obj, other, 2, (other->originX + 0x400) & 0xFFF);
        return;
    }
    x10_TestRotSegObjsNarrower(obj, other, 2, other->originX);
}

/* Push the object out to the other object's radius and flag contact. */
void x10_PushObjOutObjsRad(Obj *obj, Obj *other) {
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) <= 90) {
        s32 dx = (u16)obj->xRef->h.i - (u16)other->xRef->h.i;

        if ((u16)(other->boxHalfW + dx) <= other->boxW) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->boxHalfH + dy) <= other->boxH) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance < other->boxHalfW) {
                    s16 angle = ratan2(y, x);
                    obj->y.w = other->y.w + ((rsin(angle) * other->boxHalfW) << 4);
                    obj->xRef->w = other->xRef->w + ((rcos(angle) * other->boxHalfW) << 4);
                    obj->hitFlag = 1;
                }
            }
        }
    }
}

extern s16 x10_subtypeBoundsB[][4];
void x10_UpdateSubtypeZeroObjPropagate(Obj *);
void x10_UpdateObjPropagateSubstateTwo(Obj *);

/* Set up the three linked parts, then choose their motion on proximity or contact. */
void x10_SetUpThreeLinkedParts(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s16 *bounds;
        s32 height;
        obj->tpage = 12;
        obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->drawMode = 2;
        obj->anim = x10_subtypeAnims[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        /* Fetch the bounds index independently of the animation and subtype switch. */
        bounds = x10_subtypeBoundsB[*(volatile u8 *)&obj->subtype];
        obj->boxHalfW = *bounds++;
        obj->boxW = *bounds++;
        obj->boxHalfH = *bounds++;
        obj->boxH = *bounds++;
        height = obj->y.h.i;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->brightness = 0;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->originY = height;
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
    }
    case 1:
        obj->depth = g_PlayerDepth + obj->limitY;
        Obj_DispatchIfVisible(obj);
        if (!obj->substate) {
            s16 dy;
            s32 inRange;
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                inRange = 0;
            } else {
                dy = sp_CameraY - obj->y.h.i;
                if (dy >= -31 || (u16)(dy + 172) > 172) {
                    inRange = 0;
                } else {
                    inRange = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
                }
            }
            if (inRange) {
                if (g_Player.active == 1) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            } else if (obj->onFlaggedCell) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
        }
        switch (obj->substate) {
        case 0: x10_UpdateSubtypeZeroObjPropagate(obj); break;
        case 1: x10_UpdateObjPropagateSubstateTwo(obj); break;
        case 2: x10_UpdateSubtypeZeroObjPropagate2(obj); break;
        case 3: x10_RunUpdateOnObjChild(obj); break;
        }
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

void x10_AltDirSwingSpeedReturns(Obj *);
void x10_CopyParentsLowRotByte(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x10_UpdateSubtypeZeroObjPropagate(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;
        x10_AltDirSwingSpeedReturns(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x10_CopyParentsLowRotByte(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Alternate the direction of the swing as its speed returns to the starting value. */
void x10_AltDirSwingSpeedReturns(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->velY2 = 0;
        obj->velX = 128;
        obj->velX2 = 4;
        obj->timer = 1 - obj->brightness;
        obj->substate2++;
        break;
    case 1:
        obj->velX -= obj->velX2;
        if (obj->timer) {
            obj->velY2 -= obj->velX;
        } else {
            obj->velY2 += obj->velX;
        }
        obj->rot = (obj->velY2 >> 8) & 255;
        if (obj->velX <= 0) {
            obj->velX = 0;
            obj->substate2++;
        }
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) {
            obj->velY2 += obj->velX;
        } else {
            obj->velY2 -= obj->velX;
        }
        obj->rot = (obj->velY2 >> 8) & 255;
        if (obj->velX >= 128) {
            obj->velX = 128;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x10_CopyParentsLowRotByte(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x10_RaiseLowerParentStretchingLower(Obj *);
void x10_RotFirstChildAdjustVert(Obj *);
void x10_RotSecondChildPlaySfx(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void x10_UpdateObjPropagateSubstateTwo(Obj *obj) {
    if (obj->subtype == 0) {
        Obj *part;

        x10_RaiseLowerParentStretchingLower(obj);
        part = obj->child;
        x10_RotFirstChildAdjustVert(part);
        part->substate2 = obj->substate2;
        part = part->child;
        x10_RotSecondChildPlaySfx(part);
        part->substate2 = obj->substate2;
    }
}
