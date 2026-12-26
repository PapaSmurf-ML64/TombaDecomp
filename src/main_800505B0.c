#include "common.h"
#include "gte_macros.h"

extern s32 sp_RenderVerts;
void SetShadeTex(void *, s32);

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
} ScreenQuad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    u8 x, y;
} ScreenPart;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} WinPolyFT4;

s32 Contact_PushOutSolidX(u8 *, u8 *);
void Player_DrawSprite(void *);
void info_DrawRotatedPortraitParts(void *);
void info2_DrawRotatedPortraitParts(void *);
void info3_DrawRotatedPortraitParts(void *);
extern s16 g_HudFlashTimer;
void Hud_Draw(u8 *);
extern s16 sp_ObjList5SavedCount, sp_ObjList5Count;
extern void **sp_ObjList5, **sp_ObjList5Saved, **sp_ObjList4, **sp_ObjList7, **sp_ObjList7Saved;
extern s16 sp_ObjList4Count, sp_ObjList7SavedCount, sp_ObjList7Count;
extern s16 sp_ObjList2Count;
extern void **sp_ObjList2;
void x00_OnOverlapUpdateLinkedObjs(void *, void *);
typedef struct {
    u8 unk0[3];
    u8 count;
    u8 *models[1];
} ModelList;
void SetTransMatrix(void *);
void Model_RenderStatic(void *, void *, void *, s32);
void x09_SubmitModelPrims(void *, void *);
void Model_RenderAnimated(void *, void *, void *, void *, s32);
typedef struct {
    s16 x, y;
} Pos16;
void Hud_DrawCounterDigits(void *, s32, s32);
void Hud_DrawDigitBackdrop(void *, s32, s32);
void Hud_DrawHealthSegments(void *, s32, s32, s32);
void Hud_DrawSpriteWithTPage(void *, s32, s32);
void Hud_DrawItemSlot(void *, s32, s32, s32, s32);
extern s16 g_HudOutfitItemIds[];
extern u8 g_HudGaugeTimers[];
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} SprtPrim; /* PsyQ SPRT */
typedef struct {
    s16 unk0;
    s16 off;
} SprFrameRef;
typedef struct {
    s32 x, y, z;
} Vec3W;
void Model_RenderStaticLit(void *, void *);
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} TilePrim;
typedef struct {
    s32 pad[2];
    s16 r[4];
    s16 m;
} LocalC258;
void Text_DrawListFiltered(s32);

extern s32 sp_DrawScale;

/* Adjust the render mode and scale for eligible stages and camera axes. */
/* Decrement the s16 timer at +0x98 by a1, clamping at 0. */
void Contact_DecTimer98(u8 *p, u8 a1) {
    if (*(s16 *)(p + 0x98) != 0) {
        *(s16 *)(p + 0x98) -= a1;
        if (*(s16 *)(p + 0x98) <= 0) {
            *(s16 *)(p + 0x98) = 0;
        }
    }
}

/* Classify a contact, updating the source and recording eligible targets. */
u32 Contact_ClassifyAndRecord(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s32 result; /* The source kind must be 0, 1 or 4 through 10. */
    s32 *contact;

    switch (a->type) {
    case 0:
        result = 1;
        a->active = 2;
        a->actionFlag = 0;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 1:
        result = 0;
        a->actionFlag = 0;
        a->active = 2;
        a->state = 2;
        a->substate = 0;
        a->substate2 = 0;
        break;
    case 10:
        result = 7;
        a->scriptControl = 1;
        a->active = 2;
        break;
    case 4:
        result = 0;
        a->active = 2;
        a->state = 2;
        a->actionFlag = 0;
        a->substate = 1;
        a->substate2 = 0;
        break;
    case 5:
    case 6:
    case 7:
        result = a->type - 1;
        a->scriptControl = 1;
        a->active = 2;
        if ((b->dispatchList & 0x7F) == 4) {
            S16(a, 0xA8) = 0x4FF;
        }
        break;
    case 8:
        result = 2;
        contact = &g_PlayerAttachObj;
        b->onFlaggedCell = 0;
        *contact = 0;
        a->actionFlag = 0;
        a->active = 2;
        if (S16(a, 0xA8) > 0x500) {
            S16(a, 0xA8) = 0x4FF;
        }
        if ((b->dispatchList & 0x7F) == 4) {
            switch (b->type) {
            case 0x24:
                g_PlayerAttachObj = (s32)b;
                b->onFlaggedCell = 1;
                a->hitFlag = 1;
                a->x.h.i = b->x.h.i;
                a->y.h.i = b->y.h.i + 18;
                break;
            case 2:
            case 4:
            case 5:
            case 0x1D:
                g_PlayerAttachObj = (s32)b;
                /* fall through */
            case 3:
            case 6:
            case 11:
            case 0x39:
                b->onFlaggedCell = 1;
                a->hitFlag = 1;
                if (a->y.h.i < b->y.h.i) {
                    a->y.h.i = b->y.h.i + 4;
                }
                break;
            default:
                a->hitFlag = 0;
                break;
            }
        } else if ((b->dispatchList & 0x7F) == 2) {
            switch (b->type) {
            case 0x38:
                if (!b->subtype) {
                    a->hitFlag = 0;
                    break;
                }
                *contact = (s32)b;
                a->x.h.i = b->x.h.i;
                a->y.h.i = b->y.h.i + 8;
                /* fall through */
            case 0xE:
                b->onFlaggedCell = 1;
                a->hitFlag = 1;
                break;
            default:
                a->hitFlag = 0;
                break;
            }
        } else {
            a->hitFlag = 0;
        }
        break;
    case 9:
        result = 3;
        g_PlayerAttachObj = 0;
        a->actionFlag = 0;
        a->active = 2;
        if (S16(a, 0xA8) > 0x500) {
            S16(a, 0xA8) = 0x4FF;
        }
        if ((b->dispatchList & 0x7F) == 4) {
            switch (b->type) {
            case 0x24:
            case 2:
            case 4:
            case 5:
            case 0x1D:
                g_PlayerAttachObj = (s32)b;
                /* fall through */
            case 3:
            case 6:
            case 11:
            case 0x39:
                b->onFlaggedCell = 1;
                a->hitFlag = 1;
                if (a->y.h.i < b->y.h.i) {
                    a->y.h.i = b->y.h.i + 4;
                }
                break;
            default:
                a->hitFlag = 0;
                break;
            }
        } else if ((b->dispatchList & 0x7F) == 2) {
            switch (b->type) {
            case 0xE:
                b->onFlaggedCell = 1;
                a->hitFlag = 1;
                break;
            default:
                a->hitFlag = 0;
                break;
            }
        } else {
            a->hitFlag = 0;
        }
        break;
    }
    if (a->type != 1 && a->health == 2) {
        result += 6;
    }
    return result;
}

/* Apply a contact response and suppress the effect for kind 13. */
s32 Contact_ApplyResponseA(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 7:
        result = 1;
        break;
    case 4:
    case 5:
    case 10:
        result = 1;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 0:
    case 3:
    case 9:
        result = 2;
        break;
    case 13:
        b[0x68] = 0;
        result = -1;
        break;
    case 6:
    case 11:
    case 12:
        result = 2;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }

    if (result < 0) {
        result = 0;
    } else {
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    }
    return result;
}

/* Map each of the fourteen contact kinds to a reaction code. */
s32 Contact_MapReaction(u8 *a, u8 *b) {
    s32 result;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 4:
        result = 1;
        break;
    case 5:
        result = 2;
        break;
    case 7:
    case 10:
        result = 3;
        break;
    case 11:
        result = 4;
        break;
    case 3:
    case 6:
    case 9:
    case 12:
        result = 5;
        break;
    case 0:
        result = 6;
        break;
    case 13:
        result = 7;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel(6);
        break;
    }
    return result;
}

/* Select a contact reaction and skip the effect for kind 13 on type 4. */
s32 Contact_ApplyResponseB(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        result = 1;
        break;
    case 13:
        if ((b[0x1C] & 0x7F) == 4) {
            b[0x68] = 0;
            return result;
        }
        /* fall through */
    case 0:
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
        result = 2;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }
    Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
    Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    return result;
}

/* Select a contact reaction, effect and sound, leaving kind 0 silent. */
s32 Contact_ApplyReactionWithSfx(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 0:
        result = 2;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
        result = 2;
        /* fall through */
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        Sound_PlayGetChannel(7);
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel(6);
        break;
    }
    return result;
}

/* Reset the target timer on reaction 2 and play the contact effect. */
s32 Contact_ResetTimerOnReact2(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 0:
        result = 2;
        S16(b, 0x98) = 0;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        Sound_PlayGetChannel(7);
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
        result = 2;
        Sound_PlayGetChannel(7);
        S16(b, 0x98) = 0;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel(6);
        break;
    }
    return result;
}

/* Reduce or clear the target timer according to the contact kind. */
s32 Contact_AdjustTargetTimer(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 4:
        Sound_PlayGetChannel(7);
        if (S16(b, 0x98)) {
            S16(b, 0x98)--;
        }
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        b[0x68] = 0;
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel(6);
        break;
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        Sound_PlayGetChannel(7);
        S16(b, 0x98) = 0;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 5:
        Sound_PlayGetChannel(7);
        S16(b, 0x98) -= 2;
        if (S16(b, 0x98) < 0) {
            S16(b, 0x98) = 0;
        }
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 0:
        S16(b, 0x98) = 0;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    }
    return result;
}

/* Update the contact timer and return 2 when kinds 0, 9 or 12 clear it. */
s32 Contact_UpdateTimerCheckClear(u8 *a, u8 *b) {
    s32 result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 9:
    case 12:
        Sound_PlayGetChannel(7);
        /* fall through */
    case 0:
        result = 2;
        S16(b, 0x98) = 0;
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 1:
    case 4:
    case 5:
        Sound_PlayGetChannel(6);
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        b[0x68] = 0;
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel(6);
        break;
    case 3:
    case 6:
    case 7:
    case 10:
    case 13:
        Sound_PlayGetChannel(7);
        if (S16(b, 0x98)) {
            S16(b, 0x98)--;
        }
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    case 11:
        Sound_PlayGetChannel(7);
        S16(b, 0x98) -= 2;
        if (S16(b, 0x98) < 0) {
            S16(b, 0x98) = 0;
        }
        Effect_Spawn(0, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        break;
    }
    return result;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 Contact_TestBoxOverlapA(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Resolve a box hit horizontally or put the source on the upper edge. */
s16 Contact_ResolveHorizOrTop(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height, top;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfH + a->boxHalfH;
    if ((u16)(dy + height) > a->boxH + b->boxH) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = (b->boxH - b->boxHalfH) + (a->boxH - a->boxHalfH);
        y = height;
    }
    if (x - dx < y - dy || height > 0) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->ceilingHitSide = width < 0 ? 2 : 3;
        return 2;
    }
    if (a->groundState & 1) {
        return 0;
    }
    a->slopeAngle = 0;
    top = b->y.h.i - (b->boxHalfH + a->boxHalfH);
    a->y.h.frac = 0;
    a->hitFlag = 1;
    a->velY2 = 0;
    a->y.h.i = top;
    b->hitFlag = 1;
    return 1;
}

/* Separate an overlapping pair along the axis with less penetration. */
s16 Contact_SeparateMinAxis(void *source, void *target) {
    Obj *a = source;
    Obj *b = target;
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfH + a->boxHalfH;
    if ((u16)(dy + height) > a->boxH + b->boxH) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = (b->boxH - b->boxHalfH) + (a->boxH - a->boxHalfH);
        y = height;
    }
    if (x - dx < y - dy) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->ceilingHitSide = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->groundState & 1) {
            return 0;
        }
        a->y.h.i = b->y.h.i + height;
        a->slopeAngle = 0;
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->velY2 = 0;
        b->hitFlag = 1;
        return 1;
    }
    a->y.h.i = b->y.h.i + height;
    if (a->velY2 < 0) {
        a->velY2 = 0;
    }
    return 3;
}

/* Return the side of least overlap, or -1 when the boxes do not meet. */
s32 Coll_ClassifyBox(Obj *a, Obj *b) {
    s16 dx, dy, x, y;
    s16 bx, ax, bw, aw;
    s16 width, height;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return -1;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfH + a->boxHalfH;
    if ((u16)(dy + height) > a->boxH + b->boxH) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = (bw - bx) + (aw - ax);
    }
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (b->boxH - b->boxHalfH) + (a->boxH - a->boxHalfH);
    }
    if (width - dx < height - dy) {
        return x >= 0;
    }
    if (y <= 0) {
        return 3;
    }
    return 2;
}

/* Classify a contact using the target facing and the source's extra X margin. */
s32 Contact_ClassifyWithMargin(Obj *a, Obj *b) {
    s16 dx, dy, x, y;
    s16 bx, bw, width, height;
    s16 margin, depth;

    margin = a->xRef2->h.i - b->xRef2->h.i + 45;
    if ((u16)margin >= 91) {
        return -1;
    }
    if (b->dirFlags & 1) {
        bx = b->boxW - b->boxHalfW;
    } else {
        bx = b->boxHalfW;
    }
    margin = a->actionId == 1;
    width = margin + (bx + a->boxHalfW);
    dx = a->xRef->h.i - b->xRef->h.i;
    bw = b->boxW;
    if ((u16)(dx + width) > bw + a->boxW + margin * 2) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfH + a->boxHalfH;
    if ((u16)(dy + height) > a->boxH + b->boxH) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        if (b->dirFlags & 1) {
            bx = b->boxHalfW;
        } else {
            bx = bw - b->boxHalfW;
        }
        width = margin + (bx + (a->boxW - a->boxHalfW));
    }
    depth = width - dx;
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (a->boxH - a->boxHalfH) + (b->boxH - b->boxHalfH);
    }
    dy = height - dy;
    if (y <= 5) {
        if (depth < dy) {
            return x >= 0;
        }
        return 2;
    }
    if (depth >= dy) {
        return 3;
    }
    return x >= 0;
}

/* Prioritize shallow upper-edge contacts before checking the sides. */
s32 Contact_ClassifyTopFirst(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height;
    u16 test;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfH + a->boxHalfH;
    test = dy + height;
    if (test > a->boxH + b->boxH) {
        return 0;
    }
    /* Keep this shallow contact test separate from the full overlap test. */
    if ((u16)(height - (s16)-dy) < 12) {
        if (a->groundState & 1) {
            return 0;
        }
        a->slopeAngle = 0;
        goto upperEdge;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->ceilingHitSide = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->groundState & 1) {
            return 0;
        }
        a->slopeAngle = 0;
upperEdge:
        /* Bind all three loads so the source height stays after the contact reset. */
        {
            register u32 targetHeight __asm__("v0") = (u16)b->boxHalfH;
            register u32 targetY __asm__("v1") = (u16)b->y.h.i;
            register u32 sourceHeight __asm__("a0") = (u16)a->boxHalfH;
            top = targetY - (targetHeight + sourceHeight);
        }
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->velY2 = 0;
        a->y.h.i = top;
        b->hitFlag = 3;
        if (a->groundState & 2) {
            b->hitFlag = 1;
        }
        return 1;
    }
    a->y.h.i = b->y.h.i + ((b->boxH - b->boxHalfH) + (a->boxH - a->boxHalfH));
    if (a->velY2 < 0) {
        a->velY2 = 0;
    }
    return 3;
}

/* Separate side contacts and choose a horizontal impulse on upper-edge hits. */
s32 Contact_SeparateSideOrTopImpulse(Obj *a, Obj *b) {
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 by, ay, bh, ah;
    s16 width, height;
    u16 test;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    test = dy + (b->boxHalfH + a->boxHalfH);
    if (test > a->boxH + b->boxH) {
        return 0;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->ceilingHitSide = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->groundState & 1) {
            a->xRef->h.i = b->xRef->h.i + width;
            return 2;
        }
        top = b->y.h.i - (b->boxHalfH + a->boxHalfH);
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->y.h.i = top;
        b->hitFlag = 1;
        if (originalX >= 0) {
            a->groundAttr = 8;
            a->slopeAngle = 2;
        } else {
            a->groundAttr = 9;
            a->slopeAngle = -2;
        }
        return 1;
    }
    bh = b->boxH;
    by = b->boxHalfH;
    ah = a->boxH;
    ay = a->boxHalfH;
    if ((bh - by) + (ah - ay) - dy < 5) {
        height = (bh - by) + (ah - ay);
        a->y.h.i = b->y.h.i + height;
        if (a->velY2 < 0) {
            a->velY2 = 0;
            b->hitFlag = 1;
            if (b->type == 5) {
                b->hitFlag = 4;
            }
        }
        return 3;
    }
    a->xRef->h.i = b->xRef->h.i + width;
    a->ceilingHitSide = width < 0 ? 2 : 3;
    return 2;
}

/* Overlap test of a against solid b; on contact pushes a out along x to b's left or right edge,
 * sets a+0xA6 to the side (2 = left, 3 = right) and returns 2; returns 0 if no contact. */
s32 Contact_PushOutSolidX(u8 *a, u8 *b) {
    s32 pad[1];
    u16 bw, aw, sw;
    u16 dx;
    s16 be, ae;
    s16 d;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    bw = A16(b, 0x6C);
    aw = A16(a, 0x6C);
    sw = bw + aw;
    be = S16(b, 0x6E);
    ae = S16(a, 0x6E);
    if ((u16)(dx + sw) > be + ae) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dx < 0) {
        d = -sw;
    } else {
        d = (be - bw) + (ae - aw);
    }
    A16(PTR(a, 0x40), 2) = A16(PTR(b, 0x40), 2) + d;
    a[0xA6] = d < 0 ? 2 : 3;
    return 2;
}

/* Overlap of a against platform b along z: if a is at/below b's front (dz <= 0) and a's flag
 * 0x9C bit0 is clear, snaps a to b's near z edge, clears a's z-velocity fields (+0x14, +0x7E, +0xB0),
 * marks both +0x69 and returns 1; if a is beyond, pushes a to b's far edge, clamps +0x7E >= 0 and
 * returns 3. Returns 0 if no overlap. */
s32 Contact_SnapNearEdgeZ(u8 *a, u8 *b) {
    s32 pad[1];
    u16 dz, bd, ad, bz;
    s16 be, ae;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    dz = A16(a, 0x16) - A16(b, 0x16);
    bz = A16(b, 0x16);
    bd = A16(b, 0x70);
    ad = A16(a, 0x70);
    be = S16(b, 0x72);
    ae = S16(a, 0x72);
    if ((u16)(dz + (bd + ad)) > ae + be) {
        return 0;
    }
    if ((s16)dz <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        S16(a, 0xB0) = 0;
        dz = A16(b, 0x16) - (A16(b, 0x70) + A16(a, 0x70));
        S16(a, 0x14) = 0;
        a[0x69] = 1;
        S16(a, 0x7E) = 0;
        A16(a, 0x16) = dz;
        b[0x69] = 1;
        return 1;
    }
    A16(a, 0x16) = bz + ((be - bd) + (ae - ad));
    if (S16(a, 0x7E) < 0) {
        S16(a, 0x7E) = 0;
    }
    return 3;
}

extern s16 g_VariantOffsetsA[][2];

/* Shift the target by its subtype offsets and resolve contact in a wider, shorter box. */
void Contact_ResolveShiftedSubtype(Obj *a, Obj *b) {
    s16 *offset;
    s16 offX, offY;
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 width;
    u16 test;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return;
    }
    offset = g_VariantOffsetsA[b->variant];
    offX = *offset++;
    offY = *offset;
    dx = a->xRef->h.i - (b->xRef->h.i + offX);
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax + 8;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > (bw + 16) + aw) {
        return;
    }
    dy = a->y.h.i - (b->y.h.i + offY);
    test = dy - 8 + (b->boxHalfH + a->boxHalfH);
    if (test > a->boxH + b->boxH - 16) {
        return;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx + 8) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = width + (b->xRef->h.i + offX);
        return;
    }
    if (dy < 5) {
        if (a->groundState & 1) {
            return;
        }
        top = (s16)(b->y.h.i + offY + 8) - (b->boxHalfH + a->boxHalfH);
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->y.h.i = top;
        b->hitFlag = 1;
        if (originalX >= 0) {
            a->groundAttr = 8;
            a->slopeAngle = 2;
        } else {
            a->groundAttr = 9;
            a->slopeAngle = -2;
        }
        return;
    }
    a->y.h.i = b->y.h.i + offY + ((b->boxH - b->boxHalfH) + (a->boxH - a->boxHalfH));
    if (a->velY2 < 0) {
        a->velY2 = 0;
    }
}

/* Clears b+0x69, then on overlap: unless b's type (+2) is 0x26 set a+0xA0 = 4; set b+0x69 = 1. */
void Contact_TestMarkNonNpc(u8 *a, u8 *b) {
    s16 hit;

    b[0x69] = 0;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        if (b[2] != 0x26) {
            a[0xA0] = 4;
        }
        b[0x69] = 1;
    }
}

/* Clear b's contact flag, then set both objects' contact state if they overlap. */
void Contact_TestSetBothFlags(u8 *a, u8 *b) {
    s16 hit;

    b[0x69] = 0;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        a[0xA8] = 3;
        a[0xA0] = 1;
        b[0x69] = 1;
    }
}

/* Wrapper for Contact_ResolveHorizOrTop. */
void Contact_ResolveHorizOrTopWrap(void *a0, void *a1) {
    Contact_ResolveHorizOrTop(a0, a1);
}

/* Collision handler: if Coll_ClassifyBox reports 3 and a is in state 1, grab b (b->state=2) and set a state 2 with link a+0xE4=b. */
void Contact_GrabOnClassify3(u8 *a0, u8 *a1) {
    s16 r = Coll_ClassifyBox((Obj *)a0, (Obj *)a1);
    if (r != -1 && r == 3 && a0[0xAC] == 1) {
        a1[0] = 2;
        a1[4] = 2;
        a1[5] = 0;
        a1[6] = 0;
        a1[0x69] = 0;
        *(u8 **)OBJ_PAD_E4((Obj *)a0) = a1;
        a0[0xAC] = 2;
    }
}

/* Overlap test between a and b (same box test as Contact_TestBoxOverlapC); on hit sets a+0x6A=1 and puts b into state 4/2. Probably: b was hit or collected. */
void Contact_TestSetScriptControl(u8 *a, u8 *b) {
    s16 hit;

#ifdef VERSION_EU
    if (b[2] == 11 && A16(b, 0xB4) == 1) {
        return;
    }
#endif
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        a[0x6A] = 1;
        b[0] = 4;
        b[4] = 2;
        b[5] = 0;
        b[6] = 0;
    }
}

/* Classify a hit by X side for a shallow overlap or by Y side otherwise. */
s32 Contact_ClassifyShallowXOrY(u8 *first, u8 *second) {
    Obj *a = (Obj *)first;
    Obj *b = (Obj *)second;
    s16 dx, dy, x, width;
    u16 test;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return -1;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    width = b->boxHalfW + a->boxHalfW;
    if ((u16)(dx + width) > b->boxW + a->boxW) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    test = dy + (b->boxHalfH + a->boxHalfH);
    if (test > a->boxH + b->boxH) {
        return -1;
    }
    sp_ScanCount = 0;
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = (b->boxW - b->boxHalfW) + (a->boxW - a->boxHalfW);
    }
    if ((u16)(width - dx) < 4) {
        return x >= 0;
    }
    if (dy <= 0) {
        return 3;
    }
    return 2;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). On overlap clears sp_ScanCount and returns 1 if a is right of b (else 0); -1 if no overlap. */
s32 Contact_TestBoxOverlapB(u8 *a, u8 *b) {
    s32 dx;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) <= S16(a, 0x72) + S16(b, 0x72)) {
        sp_ScanCount = 0;
        return (s16)dx >= 0;
    }
    return -1;
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap, -1 otherwise. */
s32 Contact_TestBoxOverlapC(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return -1;
    }
    return 1;
}

/* Box overlap test like Contact_TestBoxOverlapC, but if b's flag bit (+0x2E & 1) is set b's x offset is
 * mirrored (0x6E-0x6C). Returns 1 on overlap, -1 otherwise. */
s32 Contact_TestBoxOverlapMirrored(u8 *a, u8 *b) {
    u16 ox;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return -1;
    }
    if (A16(b, 0x2E) & 1) {
        ox = A16(b, 0x6E) - A16(b, 0x6C);
    } else {
        ox = A16(b, 0x6C);
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (ox + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return -1;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return -1;
    }
    return 1;
}

/* Apply the contact response after shifting the box by the subtype offsets. */
void Contact_ApplyShiftedResponse(u8 *a, u8 *b) {
    s16 *offset;
    s16 x, y;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 45) >= 91) {
        return;
    }
    offset = g_VariantOffsetsA[b[0xC]];
    x = *offset++;
    y = *offset;
    if ((u16)(A16(PTR(a, 0x40), 2) - (A16(PTR(b, 0x40), 2) + x) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return;
    }
    if ((u16)(A16(a, 0x16) - (A16(b, 0x16) + y) - 4 + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72) - 4) {
        return;
    }
    {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (Contact_ClassifyAndRecord(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
    }
    sp_ScanCount = 0;
}

/* Set the target facing and contact byte after a successful side hit. */
void Contact_ApplySideHitFacing(u8 *a, u8 *b) {
    s32 result;
    s32 contact;
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            sp_ScanCount = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("s3") = 1;

                side = right;
            }
        }
    }

    if (side < 0) {
        return;
    }
    result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 4:
    case 5:
    case 7:
    case 10:
        result = 1;
        break;
    case 13:
        if ((b[0x1C] & 0x7F) == 4) {
            b[0x68] = 0;
            contact = result;
            goto setFacing;
        }
        /* fall through */
    case 0:
    case 3:
    case 6:
    case 9:
    case 11:
    case 12:
        result = 2;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x68] = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }
    Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
    Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    contact = result;
setFacing:
    if (contact && a[2] != 10) {
        b[0x68] = S16(a, 0x98);
        S16(b, 0x2E) = side & 1;
    }
}

/* Apply the contact reaction and update the target facing or placement. */
void Contact_ApplyReactionAndPlace(Obj *a, Obj *b) {
    s32 placed;
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = -1;
    } else {
        hit = 1;
    }
    if (hit < 0) {
        return;
    }
    Contact_ApplyReactionWithSfx((u8 *)a, (u8 *)b);
    if (a->type == 10) {
        return;
    }
    if ((u8)(a->type - 5) < 3) {
        Obj *effect = Actor_AllocEffect();

        if (effect) {
            effect->active = 2;
            effect->type = OBJ_EFFECT_CHILD_FOLLOW;
            effect->parent = a;
            effect->child = b;
            b->active = 5;
            b->xRef->h.i = a->xRef->h.i + ((sp_ScanCount & 3) << 2);
            b->y.h.i = a->y.h.i;
            b->xRef2->h.i = a->xRef2->h.i;
            placed = 1;
        } else {
            placed = 0;
        }
        if (placed) {
            sp_ScanCount = 0;
            return;
        }
    }
    b->onFlaggedCell = 1;
    if (a->type == 1) {
        b->dirFlags = a->dirFlags & 1;
    } else if (a->dirFlags < 6) {
        b->dirFlags = a->dirFlags & 1;
    } else {
        b->dirFlags = 2;
    }
    sp_ScanCount = 0;
}

void x03_ActivateSecondObjOnOverlap(u8 *, u8 *);

/* Select the target state on contact, with a separate handler for stage 3, ID 4. */
void Contact_SelectTargetState(u8 *a, u8 *b) {
    s16 hit;

    if (g_Stage == 3 && b[3] == 4) {
        x03_ActivateSecondObjOnOverlap(a, b);
        return;
    }
    do {
        u16 ox;

        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
            hit = -1;
            break;
        }
        if (A16(b, 0x2E) & 1) {
            ox = A16(b, 0x6E) - A16(b, 0x6C);
        } else {
            ox = A16(b, 0x6C);
        }
        if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (ox + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + A16(a, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            hit = -1;
            break;
        }
        hit = 1;
    } while (0);
    if (hit != -1) {
        S16(b, 0x7A) = A16(a, 0x2E) & 1;
        switch (Contact_ResetTimerOnReact2(a, b)) {
        case 0:
            break;
        case 1:
            b[0] = 3;
            b[4] = 2;
            b[5] = 0;
            b[6] = 0;
            break;
        default:
            common_SpawnStageScoreDisplay(500, S16(b, 0x12), S16(b, 0x16), S16(b, 0x1A));
            b[0] = 2;
            A16(b, 0x2E) = 1 - (A16(a, 0x2E) & 1);
            b[4] = 2;
            b[5] = 2;
            b[6] = 0;
            break;
        }
        sp_ScanCount = 0;
    }
}

/* Apply a contact when the side test finds an overlap. */
void Contact_ApplyOnSideOverlap(u8 *a, u8 *b) {
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            sp_ScanCount = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("v0") = 1;

                side = right;
            }
        }
    }
    if (side >= 0) {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (Contact_ClassifyAndRecord(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
    }
}

/* Apply a box contact and stop the scan on overlap. */
void Contact_ApplyBoxAndStop(u8 *a, u8 *b) {
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = -1;
    } else {
        hit = 1;
    }
    if (hit >= 0) {
        s32 result = 1;

        b[0x68] = 1;
        b[0x9E] = 0;
        switch (Contact_ClassifyAndRecord(a, b)) {
        case 1:
        case 7:
            result = 1;
            break;
        case 4:
        case 5:
        case 10:
            result = 1;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 0:
        case 3:
        case 9:
            result = 2;
            break;
        case 13:
            b[0x68] = 0;
            result = -1;
            break;
        case 6:
        case 11:
        case 12:
            result = 2;
            a[0x6A] = 1;
            a[0] = 2;
            S16(a, 0xA8) = 0x4FF;
            break;
        case 2:
        case 8:
            result = 0;
            b[0x9E] = 1;
            b[0x9F] = 0;
            break;
        }

        if (result < 0) {
            result = 0;
        } else {
            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
        }
        sp_ScanCount = 0;
    }
}

void x00_SetContactReactObjMode(Obj *, Obj *);
void x01_LinkContactedObjApplyHit(Obj *, Obj *);
void x03_SkipSubtype4MarkObj(Obj *, Obj *);
void x04_SetContactReactObjMode(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageA(Obj *a, Obj *b) {
    switch (g_Stage) {
    case 0:
        x00_SetContactReactObjMode(a, b);
        break;
    case 1:
        x01_LinkContactedObjApplyHit(a, b);
        break;
    case 3:
        x03_SkipSubtype4MarkObj(a, b);
        break;
    case 4:
        x04_SetContactReactObjMode(a, b);
        break;
    }
}

/* Propagate a side hit to the other two members of the linked group. */
void Contact_PropagateSideHitGroup(u8 *a, u8 *b) {
    u8 *first, *second;
    s32 result;
    s16 side;
    s32 dx;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        side = -1;
    } else {
        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            side = -1;
        } else {
            sp_ScanCount = 0;
            if ((s16)dx < 0) {
                side = 0;
            } else {
                /* Keep the sign branch and its shared side result. */
                register s32 right __asm__("s3") = 1;

                side = right;
            }
        }
    }

    if (side < 0) {
        return;
    }
    result = 1;

    b[0x68] = 1;
    b[0x9E] = 0;
    switch (Contact_ClassifyAndRecord(a, b)) {
    case 1:
    case 7:
        result = 1;
        break;
    case 4:
    case 5:
    case 10:
        result = 1;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 0:
    case 3:
    case 9:
        result = 2;
        break;
    case 13:
        b[0x68] = 0;
        result = -1;
        break;
    case 6:
    case 11:
    case 12:
        result = 2;
        a[0x6A] = 1;
        a[0] = 2;
        S16(a, 0xA8) = 0x4FF;
        break;
    case 2:
    case 8:
        result = 0;
        b[0x9E] = 1;
        b[0x9F] = 0;
        break;
    }

    if (result < 0) {
        result = 0;
    } else {
        Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
        Sound_PlayGetChannel((b[0x1C] & 0x7F) == 4 ? 6 : 7);
    }
    if (result) {
        /* The group selector must be 0 or 1. */
        switch (b[3]) {
        case 0:
            first = PTR(b, 0x94);
            second = PTR(first, 0x94);
            break;
        case 1:
            first = PTR(b, 0x90);
            second = PTR(b, 0x94);
            break;
        }
        b[0x68] = side | 2;
        first[0x68] = side | 2;
        second[0x68] = side | 2;
    }
}

void x00_ResolveContactLinkedGroupIncluding(Obj *, Obj *);
void x04_PairOnContactActivateLinked(Obj *, Obj *);
void x10_ResolveSideTopBottomContacts(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageB(Obj *a, Obj *b) {
    switch (g_Stage) {
    case 0:
        x00_ResolveContactLinkedGroupIncluding(a, b);
        break;
    case 4:
        x04_PairOnContactActivateLinked(a, b);
        break;
    case 10:
        x10_ResolveSideTopBottomContacts(a, b);
        break;
    }
}

/* Collision handler: like Contact_GrabOnClassify3 using Contact_ResolveHorizOrTop; also clears sp_ScanCount on any hit. */
void Contact_GrabAndClearHitFlag(u8 *a0, u8 *a1) {
    s16 r = Contact_ResolveHorizOrTop(a0, a1);
    if (r != 0) {
        if (a0[0xAC] == 1 && r == 1) {
            a1[0] = 2;
            a1[4] = 2;
            a1[5] = 1;
            a1[6] = 0;
            a1[0x69] = 0;
            *(u8 **)OBJ_PAD_E4((Obj *)a0) = a1;
            a0[0xAC] = 2;
        }
        sp_ScanCount = 0;
    }
}

/* Advance the second object on overlap or on an eligible contact. */
void Contact_AdvanceTargetOnOverlap(u8 *a, u8 *b) {
    if (b[0] & 2) {
        s16 hit;

        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
            (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
            hit = 0;
        } else {
            hit = 1;
        }
        if (hit) {
            b[0] = 2;
            b[4] = 2;
            b[5] = 7;
        }
    } else {
        s16 contact = Contact_SeparateMinAxis(a, b);

        if (contact != 0 && contact == 1 && a[0xAC] == 1 && b[0] != 3) {
            b[0] = 6;
            b[4] = 2;
            b[5] = 0;
            *(u8 **)OBJ_PAD_E4((Obj *)a) = b;
            a[0xAC] = 2;
            Effect_Spawn(2, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
            sp_ScanCount = 0;
        }
    }
}

/* Handle subtype 50 by overlap alone, or resolve a box hit and update the source. */
void Contact_HandleSubtype50OrBox(u8 *a, u8 *b) {
    s16 contact;

    if (a[0x9E] || a[0xC8]) {
        return;
    }
    if (b[0xC] == 50) {
        if (g_EvMasterOfTheSkies == 0xFF &&
            (u16)(A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2) + (A16(a, 0x6C) + A16(b, 0x6C))) <= S16(a, 0x6E) + S16(b, 0x6E) &&
            (u16)(A16(a, 0x16) - A16(b, 0x16) + (A16(a, 0x70) + A16(b, 0x70))) <= S16(a, 0x72) + S16(b, 0x72)) {
            a[0xA0] = 1;
            a[0xA8] = 9;
        }
        return;
    }
    contact = Contact_SeparateMinAxis(a, b);
    if (contact) {
        if (a[0xA6] & 2) {
            a[0xA6] += 2;
        }
        if (contact == 1) {
            if (b[0] & 4) {
                if (a[0xAC] == 1) {
                    b[0] = 2;
                    b[4] = 2;
                    b[5] = 0;
                    b[6] = 0;
                    b[0x69] = 0;
                    *(u8 **)OBJ_PAD_E4((Obj *)a) = b;
                    a[0xAC] = 2;
                    Effect_Spawn(2, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                }
                sp_ScanCount = 0;
            } else if (S16(PTR(a, 0x40), 2) > S16(PTR(b, 0x40), 2)) {
                a[0xBE] = 8;
                S16(a, 0xB0) = 2;
            } else {
                a[0xBE] = 9;
                S16(a, 0xB0) = -2;
            }
        }
    }
}

void x00_ContactClassifyTopIfNoChild(Obj *, Obj *);
void x03_ContactClassifyTopIfNoChild(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageC(Obj *a, Obj *b) {
    if (g_Stage == 0) {
        x00_ContactClassifyTopIfNoChild(a, b);
    } else {
        x03_ContactClassifyTopIfNoChild(a, b);
    }
}

void x00_RunContactReactUpdateFacing(Obj *, Obj *);
void x03_RunHitReactSetSecond(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageD(Obj *a, Obj *b) {
    if (g_Stage == 0) {
        x00_RunContactReactUpdateFacing(a, b);
    } else {
        x03_RunHitReactSetSecond(a, b);
    }
}

void x00_MarkContactOverlapSubtypeOne(Obj *, Obj *);
void x03_SelectContactCodeObjsSubtype(Obj *, Obj *);
void x04_SelectContactReactOverlapSubtype(Obj *, Obj *);
void x09_SetFirstObjsReactFields(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageE(Obj *a, Obj *b) {
    switch (g_Stage) {
    case 0:
        x00_MarkContactOverlapSubtypeOne(a, b);
        break;
    case 3:
        x03_SelectContactCodeObjsSubtype(a, b);
        break;
    case 4:
        x04_SelectContactReactOverlapSubtype(a, b);
        break;
    case 9:
        x09_SetFirstObjsReactFields(a, b);
        break;
    }
}

void x01_StartMarkedHitReactFirst(Obj *, Obj *);
void x10_OnContactResetLinkObj(Obj *, Obj *);

/* Forward a contact pair to the current stage handler. */
void Contact_ForwardToStageF(Obj *a, Obj *b) {
    if (g_Stage == 1) {
        x01_StartMarkedHitReactFirst(a, b);
    } else {
        x10_OnContactResetLinkObj(a, b);
    }
}

/* Call Contact_SeparateMinAxis; on result 1 push a->0x40 position by b->0x80 << 8. */
void Contact_SeparateAndCarryX(u8 *a0, u8 *a1) {
    a1[0x69] = 0;
    if (Contact_SeparateMinAxis(a0, a1) == 1) {
        **(s32 **)(a0 + 0x40) += *(s16 *)(a1 + 0x80) << 8;
    }
}

/* Wrapper for Contact_SeparateMinAxis. */
void Contact_SeparateMinAxisWrap(void *a0, void *a1) {
    Contact_SeparateMinAxis(a0, a1);
}

#ifndef VERSION_JP
/* Resolve vertical overlap, allowing up to eight units before a lower-edge correction. */
s32 Contact_ResolveVerticalOverlap(u8 *a, u8 *b) {
    s32 pad[1]; /* Preserve the collision handler's stack frame. */
    s32 delta;
    /* Keep the Y difference separate from the second height across the overlap test. */
    register u32 dy __asm__("a1");
    u16 top, bd, ad, by;
    s16 be, ae;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) +
              (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    {
        register u32 y __asm__("v0") = A16(a, 0x16);
        dy = y - A16(b, 0x16);
    }
    by = A16(b, 0x16);
    bd = A16(b, 0x70);
    ad = A16(a, 0x70);
    be = S16(b, 0x72);
    ae = S16(a, 0x72);
    {
        register s32 test __asm__("v1") = bd + ad;
        if ((u16)(dy + test) > ae + be) {
            return 0;
        }
    }
    {
        register s32 shifted __asm__("v0") = dy << 16;
        delta = shifted >> 16;
    }
    if (delta <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        S16(a, 0xB0) = 0;
        top = A16(b, 0x16) - (A16(b, 0x70) + A16(a, 0x70));
        S16(a, 0x14) = 0;
        a[0x69] = 1;
        S16(a, 0x7E) = 0;
        A16(a, 0x16) = top;
        b[0x69] = 1;
        return 1;
    }
    if (!a[0x9C]) {
        return 0;
    }
    if (delta < 9) {
        return 3;
    }
    A16(a, 0x16) = by + ((be - bd) + (ae - ad));
    if (S16(a, 0x7E) < 0) {
        S16(a, 0x7E) = 0;
    }
    return 3;
}

/* Dispatch interaction by b[0xC] type: 3 -> Contact_ResolveVerticalOverlap (conditional), 4 -> Contact_PushOutSolidX, else Contact_SeparateMinAxis. */
void Contact_DispatchByVariant(u8 *a0, u8 *a1) {
    switch (a1[0xC]) {
    case 3:
        if (g_Stage == 1 || (g_EvilPigsDefeated & 0x40)) {
            Contact_ResolveVerticalOverlap(a0, a1);
        }
        break;
    case 4:
        Contact_PushOutSolidX(a0, a1);
        break;
    default:
        Contact_SeparateMinAxis(a0, a1);
        break;
    }
}
#endif

/* Scan active source objects against targets selected by the source kind. */
void Contact_ScanSources(void) {
    s16 count = sp_ObjList1Count;
    Obj **outer = (Obj **)sp_ObjList1;
    Obj **inner;
    Obj *a, *b;
    s32 mode;

    if (!sp_ObjList5Count) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->active & 1) || !a->actionFlag) {
            continue;
        }
        inner = (Obj **)sp_ObjList5;
        mode = a->type >= 5 && a->type <= 7;
        sp_ScanCount = sp_ObjList5Count;
        while (sp_ScanCount) {
            b = *inner++;
            sp_ScanCount--;
            switch (mode) {
            case 0:
                if ((b->active & 1) && (b->subtype == 0 || b->subtype == 2)) {
                    Contact_ApplyReactionAndPlace(a, b);
                }
                break;
            case 1:
                if (b->active != 5 && (b->active & 3)) {
                    Contact_ApplyReactionAndPlace(a, b);
                }
                break;
            }
        }
    }
}

void x14_OnOverlapRunContactReact(u8 *, u8 *);
void x14_RunHitReactClearScratch(u8 *, u8 *);
void x14_ResetSecondObjOnContact(Obj *, Obj *);
void x10_OnHitStartReactFace(Obj *, Obj *);
void x04_ApplyReactSubtractingTwoHp(Obj *, Obj *);
void x03_SelectHitStateFacingSecond(Obj *, Obj *);
void x04_RunHitReactOnOverlap(u8 *, u8 *);
void x03_ChooseHitReactVariantRev(Obj *, Obj *);
void x10_SelectHitReactSubtypeContact(Obj *, Obj *);
void x09_SelectContactRespSpawnType(Obj *, Obj *);
void x09_ApplyContactReactRestorePlayer(Obj *, Obj *);
void x00_ApplyTypeSpecificContactChanges(Obj *, Obj *);
void x01_PropagateHitRespLinkedPieces(Obj *, Obj *);
void x00_ActivateSecondObjOnOverlap(Obj *, Obj *);
void x00_ApplyContactRespTurnTarget(Obj *, Obj *);
void x00_EmitTypeSpecificEffectOn(Obj *, Obj *);
void x01_ResetScriptCtrlOnContact(Obj *, Obj *);
void x01_RespondHitReducingCounterStarting(Obj *, Obj *);

/* Dispatch active target contacts by type for each enabled source. */
void Contact_DispatchActiveTargets(void) {
    s16 count = sp_ObjList1Count;
    Obj **outer = (Obj **)sp_ObjList1;
    Obj **inner;
    Obj *a, *b;

    if (!sp_ObjList2Count) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->active & 1) || !a->actionFlag) {
            continue;
        }
        inner = (Obj **)sp_ObjList2;
        sp_ScanCount = sp_ObjList2Count;
        while (sp_ScanCount) {
            b = *inner++;
            sp_ScanCount--;
            if (!(b->active & 1)) {
                continue;
            }
            switch (b->type) {
            case 0:
                x01_ResetScriptCtrlOnContact(a, b);
                break;
            case 1:
                x00_ApplyTypeSpecificContactChanges(a, b);
                break;
            case 2:
                Contact_SelectTargetState((u8 *)a, (u8 *)b);
                break;
            case 10:
                x09_SelectContactRespSpawnType(a, b);
                break;
            case 11:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 4:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 14:
                Contact_ApplyOnSideOverlap((u8 *)a, (u8 *)b);
                break;
            case 18:
                x00_ActivateSecondObjOnOverlap(a, b);
                break;
            case 6:
                x00_EmitTypeSpecificEffectOn(a, b);
                break;
            case 7:
                Contact_PropagateSideHitGroup((u8 *)a, (u8 *)b);
                break;
            case 8:
                x00_ApplyContactRespTurnTarget(a, b);
                break;
            case 30:
                x04_ApplyReactSubtractingTwoHp(a, b);
                break;
            case 16:
            case 26:
            case 28:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 39:
                x10_OnHitStartReactFace(a, b);
                break;
            case 17:
                x01_RespondHitReducingCounterStarting(a, b);
                break;
            case 19:
                x01_PropagateHitRespLinkedPieces(a, b);
                break;
            case 33:
                x09_ApplyContactReactRestorePlayer(a, b);
                break;
            case 40:
                x03_ChooseHitReactVariantRev(a, b);
                break;
            case 41:
                x04_RunHitReactOnOverlap((u8 *)a, (u8 *)b);
                break;
            case 56:
                x03_SelectHitStateFacingSecond(a, b);
                break;
            case 58:
                x10_SelectHitReactSubtypeContact(a, b);
                break;
            case 59:
            case 60:
            case 61:
            case 62:
            case 63:
            case 64:
            case 65:
            case 66:
                x14_ResetSecondObjOnContact(a, b);
                break;
            case 71:
                x14_OnOverlapRunContactReact((u8 *)a, (u8 *)b);
                break;
            case 79:
                x14_RunHitReactClearScratch((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

void x10_RunHitReactClearScratch(u8 *, u8 *);
void x03_RunHitReactClearScratch(Obj *, Obj *);
void x04_SelectSfxEffectSuccessfulContact(Obj *, Obj *);
void x03_RunHitReactClearScratch2(Obj *, Obj *);
void x04_ContactOverlapBApplyResponse(u8 *, u8 *);
void x10_TryQuarterTurnCheckFirst(Obj *, Obj *);
void x10_ContactOverlapBApplyResponse(u8 *, u8 *);
void x03_ContactOverlapBApplyResponse(u8 *, u8 *);
void x09_ProbeOverlapObjMarkContact(Obj *, Obj *);
void x10_RunHitReactObjTarget(Obj *, Obj *);
void x10_CheckHeightDependentContactBounds(Obj *, Obj *);
void x01_RetryFailedCheckPerpendicularAngle(Obj *, Obj *);
void x01_RunHitReactOnSuccessful(u8 *, u8 *);
void x01_RunHitReactOnSuccessful2(u8 *, u8 *);
void x01_CheckHeightDependentContactProfile(Obj *, Obj *);
void x00_OnHitCopyFacingFrame(Obj *, Obj *);
void x01_RecordReactStrengthChooseAffected(Obj *, Obj *);
void x01_ContactOverlapBApplyResponse(u8 *, u8 *);

/* Dispatch contact pairs against the active targets in the second queue. */
void Contact_DispatchQueue2Pairs(void) {
    s16 count = sp_ObjList1Count;
    Obj **outer = (Obj **)sp_ObjList1;
    Obj **inner;
    Obj *a, *b;

    if (!sp_ObjList4Count) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->active & 1) || !a->actionFlag) {
            continue;
        }
        inner = (Obj **)sp_ObjList4;
        sp_ScanCount = sp_ObjList4Count;
        while (sp_ScanCount) {
            b = *inner++;
            sp_ScanCount--;
            if (!(b->active & 1)) {
                continue;
            }
            switch (b->type) {
            case 0:
                Contact_ApplySideHitFacing((u8 *)a, (u8 *)b);
                break;
            case 1:
                x00_OnHitCopyFacingFrame(a, b);
                break;
            case 2:
                x00_RunContactReactUpdateFacing(a, b);
                break;
            case 3:
                Contact_ApplyShiftedResponse((u8 *)a, (u8 *)b);
                break;
            case 4:
                if (g_Stage == 0) {
                    x00_RunContactReactUpdateFacing(a, b);
                } else {
                    x03_RunHitReactSetSecond(a, b);
                }
                break;
            case 5:
                x01_RecordReactStrengthChooseAffected(a, b);
                break;
            case 11:
            case 12:
                x01_RunHitReactOnSuccessful((u8 *)a, (u8 *)b);
                break;
            case 6:
            case 66:
            case 67:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 10:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 20:
                x01_RetryFailedCheckPerpendicularAngle(a, b);
                break;
            case 21:
                x01_CheckHeightDependentContactProfile(a, b);
                break;
            case 15:
                {
                    s16 side;
                    s32 dx;

                    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
                        side = -1;
                    } else {
                        dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
                        if ((u16)(dx + (A16(b, 0x6C) + A16(a, 0x6C))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                            (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                            side = -1;
                        } else {
                            sp_ScanCount = 0;
                            if ((s16)dx < 0) {
                                side = 0;
                            } else {
                                /* Keep the sign branch and its shared side result. */
                                register s32 right __asm__("v0") = 1;

                                side = right;
                            }
                        }
                    }
                    if (side >= 0) {
                        s32 result = 1;

                        b->onFlaggedCell = 1;
                        b->contactState = 0;
                        switch (Contact_ClassifyAndRecord(a, b)) {
                        case 1:
                        case 7:
                            result = 1;
                            break;
                        case 4:
                        case 5:
                        case 10:
                            result = 1;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 0:
                        case 3:
                        case 9:
                            result = 2;
                            break;
                        case 13:
                            b->onFlaggedCell = 0;
                            result = -1;
                            break;
                        case 6:
                        case 11:
                        case 12:
                            result = 2;
                            a->scriptControl = 1;
                            a->active = 2;
                            S16(a, 0xA8) = 0x4FF;
                            break;
                        case 2:
                        case 8:
                            result = 0;
                            b->contactState = 1;
                            ((u8 *)b)[0x9F] = 0;
                            break;
                        }
                        if (result >= 0) {
                            Effect_Spawn(1, S16(a, 0x12), S16(a, 0x16), S16(a, 0x1A));
                            if ((((u8 *)b)[0x1C] & 0x7F) == 4) {
                                Sound_PlayGetChannel(6);
                            } else {
                                Sound_PlayGetChannel(7);
                            }
                        }
                    }
                }
                break;
            case 28:
                x09_ProbeOverlapObjMarkContact(a, b);
                break;
            case 29:
                x10_RunHitReactClearScratch((u8 *)a, (u8 *)b);
                break;
            case 35:
                x01_ContactOverlapBApplyResponse((u8 *)a, (u8 *)b);
                break;
            case 40:
                x10_ContactOverlapBApplyResponse((u8 *)a, (u8 *)b);
                break;
            case 31:
                x04_ContactOverlapBApplyResponse((u8 *)a, (u8 *)b);
                break;
            case 46:
                x03_ContactOverlapBApplyResponse((u8 *)a, (u8 *)b);
                break;
            case 47:
                x01_RunHitReactOnSuccessful2((u8 *)a, (u8 *)b);
                break;
            case 36:
                x03_RunHitReactClearScratch(a, b);
                break;
            case 34:
                x03_RunHitReactClearScratch2(a, b);
                break;
            case 51:
                x10_RunHitReactObjTarget(a, b);
                break;
            case 52:
                x10_TryQuarterTurnCheckFirst(a, b);
                break;
            case 57:
                Contact_ApplyBoxAndStop((u8 *)a, (u8 *)b);
                break;
            case 49:
                x10_CheckHeightDependentContactBounds(a, b);
                break;
            case 30:
                x04_SelectSfxEffectSuccessfulContact(a, b);
                break;
            }
        }
    }
}

void x14_GateDirHitRespOn(Obj *, Obj *);
void x14_SelectContactRespObjsRel(Obj *, Obj *);
void x10_SetEventFlagObjPair(Obj *, Obj *);
void x10_ContactSeparateSideOrTop(Obj *, Obj *);
void x10_ProcessAnglePerpendicularSubtypesOne(Obj *, Obj *);
void x03_ContactSeparateSideOrTop(Obj *, Obj *);
void x04_FirstObjsLeadingEdgePassing(Obj *, Obj *);
void x03_ContactSeparateMinAxis(Obj *, Obj *);
void x04_ApplySecondObjsVelContact(Obj *, Obj *);
void x04_RunObjPairHandlerClearing(Obj *, Obj *);
void x10_ObjsOnFlatSlopeSurfaces(Obj *, Obj *);
void x09_ProbeSidesOverlapPlatFollow(Obj *, Obj *);
void x10_ProjectObjCircularBoundCarry(Obj *, Obj *);
void x10_ObjsHeightDependentOffsetSelect(Obj *, Obj *);
void x01_SetFirstObjsStateSecond(u8 *, u8 *);
void x01_UseOriginalAngleAddPerpendicular(Obj *, Obj *);
void x00_ChooseContactTestVariantNotify(Obj *, Obj *);
void x00_SelectObjPairHandlerOn(Obj *, Obj *);
void x00_ContactSeparateMinAxis(Obj *, Obj *);
void x00_ContactSeparateMinAxis2(Obj *, Obj *);
void x00_SelectSecondObjsFacingContact(Obj *, Obj *);
void x00_ContactSeparateSideOrTop(Obj *, Obj *);
void x01_RunObjPairHandlerSecond(Obj *, Obj *);
void x01_RunObjPairHandlerSecond2(Obj *, Obj *);
void x01_OnContactFaceObjStart(Obj *, Obj *);
void x01_SideHitsAdjustVertPos(Obj *, Obj *);
void x00_HandleSlopeContactCopyLow(Obj *, Obj *);
void x01_RunObjPairHandlerClearing(Obj *, Obj *);
void x01_CopyContactByteOnColl(u8 *, u8 *);

/* Dispatch player contacts in the target queue at sp_ObjList4. */
void Contact_DispatchPlayerQueue224(Obj *a) {
    Obj **inner = (Obj **)sp_ObjList4;
    Obj *b;

    sp_ScanCount = sp_ObjList4Count;
    while (sp_ScanCount) {
        b = *inner++;
        sp_ScanCount--;
        if (!(b->active & 1)) {
            continue;
        }
        switch (b->type) {
        case 0:
            Contact_ResolveHorizOrTop(a, b);
            break;
        case 1:
            x00_SelectObjPairHandlerOn(a, b);
            break;
        case 2:
            x00_SelectSecondObjsFacingContact(a, b);
            break;
        case 3:
            Contact_ResolveShiftedSubtype(a, b);
            break;
        case 4:
            if (g_Stage == 0) {
                x00_ContactClassifyTopIfNoChild(a, b);
            } else {
                x03_ContactClassifyTopIfNoChild(a, b);
            }
            break;
        case 5:
            x01_RunObjPairHandlerSecond(a, b);
            break;
        case 6:
            x00_HandleSlopeContactCopyLow(a, b);
            break;
        case 7:
            switch (g_Stage) {
            case 0:
                x00_MarkContactOverlapSubtypeOne(a, b);
                break;
            case 3:
                x03_SelectContactCodeObjsSubtype(a, b);
                break;
            case 4:
                x04_SelectContactReactOverlapSubtype(a, b);
                break;
            case 9:
                x09_SetFirstObjsReactFields(a, b);
                break;
            }
            break;
        case 9:
            x00_ChooseContactTestVariantNotify(a, b);
            break;
        case 10:
            x00_ContactSeparateSideOrTop(a, b);
            break;
        case 11:
            Contact_SnapNearEdgeZ((u8 *)a, (u8 *)b);
            break;
        case 12:
            x01_RunObjPairHandlerSecond2(a, b);
            break;
        case 20:
            x01_UseOriginalAngleAddPerpendicular(a, b);
            break;
        case 21:
            x01_OnContactFaceObjStart(a, b);
            break;
        case 14:
            x01_SideHitsAdjustVertPos(a, b);
            break;
        case 15:
            x01_RunObjPairHandlerClearing(a, b);
            break;
        case 23:
            x00_ContactSeparateMinAxis(a, b);
            break;
        case 24:
            x00_ContactSeparateMinAxis2(a, b);
            break;
        case 18:
#ifndef VERSION_JP
            x01_SetFirstObjsStateSecond((u8 *)a, (u8 *)b);
            break;
#endif
        case 26:
            {
                s16 hit;

                b->hitFlag = 0;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    if (b->type != 38) {
                        ((u8 *)a)[0xA0] = 4;
                    }
                    b->hitFlag = 1;
                }
            }
            break;
        case 28:
            x09_ProbeSidesOverlapPlatFollow(a, b);
            break;
        case 29:
            x10_ContactSeparateSideOrTop(a, b);
            break;
        case 35:
            x01_CopyContactByteOnColl((u8 *)a, (u8 *)b);
            break;
        case 40:
            x10_ObjsOnFlatSlopeSurfaces(a, b);
            break;
        case 37:
            x04_RunObjPairHandlerClearing(a, b);
            break;
        case 38:
            {
                s16 hit;

                b->hitFlag = 0;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    if (b->type != 38) {
                        ((u8 *)a)[0xA0] = 4;
                    }
                    b->hitFlag = 1;
                }
            }
            break;
        case 31:
            x04_ApplySecondObjsVelContact(a, b);
            break;
        case 56: {
            s16 hit;

            b->hitFlag = 0;

            if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E) ||
                (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (hit) {
                ((u8 *)a)[0xA8] = 3;
                ((u8 *)a)[0xA0] = 1;
                b->hitFlag = 1;
            }
            break;
        }
        case 36:
            x03_ContactSeparateSideOrTop(a, b);
            break;
        case 34:
            x03_ContactSeparateMinAxis(a, b);
            break;
        case 51:
            x10_ProjectObjCircularBoundCarry(a, b);
            break;
        case 52:
            x10_ProcessAnglePerpendicularSubtypesOne(a, b);
            break;
        case 59:
            x10_SetEventFlagObjPair(a, b);
            break;
        case 49:
            x10_ObjsHeightDependentOffsetSelect(a, b);
            break;
        case 66:
            x14_SelectContactRespObjsRel(a, b);
            break;
        case 67:
            x14_GateDirHitRespOn(a, b);
            break;
        case 50:
        case 68:
            {
                b->hitFlag = 0;
                if (Contact_SeparateMinAxis((u8 *)a, (u8 *)b) == 1) {
                    a->xRef->w += b->velX << 8;
                }
            }
            break;
        case 69:
#ifdef VERSION_JP
            Contact_SeparateMinAxis((u8 *)a, (u8 *)b);
#else
            {
                switch (b->variant) {
                case 3:
                    if (g_Stage == 1 || (g_EvilPigsDefeated & 0x40)) {
                        Contact_ResolveVerticalOverlap((u8 *)a, (u8 *)b);
                    }
                    break;
                case 4:
                    Contact_PushOutSolidX((u8 *)a, (u8 *)b);
                    break;
                default:
                    Contact_SeparateMinAxis((u8 *)a, (u8 *)b);
                    break;
                }
            }
#endif
            break;
        case 30:
            x04_FirstObjsLeadingEdgePassing(a, b);
            break;
        }
    }
}

void x14_StartHitReactOrientFirst(Obj *, Obj *);
void x14_ApplyHitReactObjSecond(Obj *, Obj *);
void x14_ApplyAreaSpecificContactReact(Obj *, Obj *);
void x14_SelectContactTestAreaSubtype(Obj *, Obj *);
void x14_ChooseScriptedNormalReactContact(Obj *, Obj *);
void x14_TriggerNonzeroSubtypeObjOn(u8 *, u8 *);
void x14_StartHitReactResetObjs(Obj *, Obj *);
void x14_ChooseContactReactClearScript(Obj *, Obj *);
void x14_LinkSecondObjSelectContact(Obj *, Obj *);
void x10_LinkSecondObjOnClose(Obj *, Obj *);
void x06_TriggerContactReactDecLinked(Obj *, Obj *);
void x03_StartContactReactObjsOverlap(Obj *, Obj *);
void x04_LinkHitObjSpawnEffect(Obj *, Obj *);
void x03_LinkObjOnContactFacing(Obj *, Obj *);
void x04_StartMarkedReactOnSuccessful(Obj *, Obj *);
void x03_MarkSecondObjSpawnEffect(Obj *, Obj *);
void x03_StartHitReactNeitherObj(Obj *, Obj *);
void x03_SetTimedReactMotionContact(Obj *, Obj *);
void x03_LinkSecondObjContactResult(Obj *, Obj *);
void x09_LinkObjsTriggerContactEffect(Obj *, Obj *);
void x10_LinkOnCloseHitPut(Obj *, Obj *);
void x09_SetContactSideAttachObj(Obj *, Obj *);
void x09_SelectContactRespModeSide(Obj *, Obj *);
void x09_SelectContactReactClearScratchpad(Obj *, Obj *);
void x01_SetSecondObjsHitState(Obj *, Obj *);
void x01_SetHitStateStartSubtype(Obj *, Obj *);
void x01_StoreObjPairCheckSucceeded(u8 *, u8 *);
void x00_OnContactReduceMagnitudeValues(Obj *, Obj *);
void x00_LinkTargetStartContactReact(Obj *, Obj *);
void x00_LinkAffectedObjAdvanceObjs(Obj *, Obj *);
void x00_UpdateCollFlagsStartEffect(Obj *, Obj *);
void x00_OverlapObjsFlagSideHit(Obj *, Obj *);
void x01_LinkContactedObjTriggerReact(Obj *, Obj *);
void x00_LinkTargetUpdatePlayerObj(Obj *, Obj *);
void x01_PropagateContactReleaseInDirections(Obj *, Obj *);
void x00_RecordSideContactTwoColl(Obj *, Obj *);
void x01_HandleContactSelectSideLinking(Obj *, Obj *);
void x01_HandleContactTriggerEventB1(Obj *, Obj *);
void x01_SetContactReactCopyScript(Obj *, Obj *);

/* Dispatch player contacts in the target queue at sp_ObjList2 when enabled. */
void Contact_DispatchPlayerQueue21C(Obj *a) {
    Obj **inner;
    Obj *b;

    if (!g_GameplayActive) {
        return;
    }
    inner = (Obj **)sp_ObjList2;
    sp_ScanCount = sp_ObjList2Count;
    while (sp_ScanCount) {
        b = *inner++;
        sp_ScanCount--;
        if (!(b->active & 1)) {
            continue;
        }
        switch (b->type) {
        case 0:
            x01_LinkContactedObjTriggerReact(a, b);
            break;
        case 1:
            x00_OnContactReduceMagnitudeValues(a, b);
            break;
        case 2:
            switch (g_Stage) {
            case 0:
                x00_SetContactReactObjMode(a, b);
                break;
            case 1:
                x01_LinkContactedObjApplyHit(a, b);
                break;
            case 3:
                x03_SkipSubtype4MarkObj(a, b);
                break;
            case 4:
                x04_SetContactReactObjMode(a, b);
                break;
            }
            break;
        /* Separate cases let GCC hoist the state value shared by both paths. */
        case 4:
            {
                s16 r = Contact_ResolveHorizOrTop((u8 *)a, (u8 *)b);
                if (r != 0) {
                    if (a->actionId == 1 && r == 1) {
                        b->active = 2;
                        b->state = 2;
                        b->substate = 1;
                        b->substate2 = 0;
                        b->hitFlag = 0;
                        *(Obj **)OBJ_PAD_E4(a) = b;
                        a->actionId = 2;
                    }
                    sp_ScanCount = 0;
                }
            }
            break;
        case 27:
            {
                s16 r = Contact_ResolveHorizOrTop((u8 *)a, (u8 *)b);
                if (r != 0) {
                    if (a->actionId == 1 && r == 1) {
                        b->active = 2;
                        b->state = 2;
                        b->substate = 1;
                        b->substate2 = 0;
                        b->hitFlag = 0;
                        *(Obj **)OBJ_PAD_E4(a) = b;
                        a->actionId = 2;
                    }
                    sp_ScanCount = 0;
                }
            }
            break;
        case 3:
        case 18:
            x00_LinkAffectedObjAdvanceObjs(a, b);
            break;
        case 6:
            x00_OverlapObjsFlagSideHit(a, b);
            break;
        case 7:
            switch (g_Stage) {
            case 0:
                x00_ResolveContactLinkedGroupIncluding(a, b);
                break;
            case 4:
                x04_PairOnContactActivateLinked(a, b);
                break;
            case 10:
                x10_ResolveSideTopBottomContacts(a, b);
                break;
            }
            break;
        case 8:
            x00_LinkTargetUpdatePlayerObj(a, b);
            break;
        case 31:
            if (g_Stage == 1) {
                x01_StartMarkedHitReactFirst(a, b);
            } else {
                x10_OnContactResetLinkObj(a, b);
            }
            break;
        case 9:
            x00_RecordSideContactTwoColl(a, b);
            break;
        case 10:
            x09_SetContactSideAttachObj(a, b);
            break;
        case 11:
            x01_HandleContactSelectSideLinking(a, b);
            break;
        case 14:
            Contact_AdvanceTargetOnOverlap((u8 *)a, (u8 *)b);
            break;
        case 15:
            x01_HandleContactTriggerEventB1(a, b);
            break;
        case 17:
            x01_SetContactReactCopyScript(a, b);
            break;
        case 21:
            x00_UpdateCollFlagsStartEffect(a, b);
            break;
        case 19:
            x01_PropagateContactReleaseInDirections(a, b);
            break;
        case 26:
            x09_LinkObjsTriggerContactEffect(a, b);
            break;
        case 28:
            x09_SelectContactReactClearScratchpad(a, b);
            break;
        case 23:
            x01_SetHitStateStartSubtype(a, b);
            break;
        case 22:
            x01_SetSecondObjsHitState(a, b);
            break;
        case 29:
            x03_SetTimedReactMotionContact(a, b);
            break;
        case 30:
            x04_LinkHitObjSpawnEffect(a, b);
            break;
        case 33:
            x09_SelectContactRespModeSide(a, b);
            break;
        case 34:
            x01_StoreObjPairCheckSucceeded((u8 *)a, (u8 *)b);
            break;
        case 40:
            x03_LinkSecondObjContactResult(a, b);
            break;
        case 41:
            x04_StartMarkedReactOnSuccessful(a, b);
            break;
        case 43:
            x00_LinkTargetStartContactReact(a, b);
            break;
        case 36:
            x03_StartHitReactNeitherObj(a, b);
            break;
        case 55:
            x03_MarkSecondObjSpawnEffect(a, b);
            break;
        case 56:
            x03_LinkObjOnContactFacing(a, b);
            break;
        case 57:
            x03_StartContactReactObjsOverlap(a, b);
            break;
        case 58:
            x10_LinkOnCloseHitPut(a, b);
            break;
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
            x14_LinkSecondObjSelectContact(a, b);
            break;
        case 67:
            x14_ChooseContactReactClearScript(a, b);
            break;
        case 70:
            x14_StartHitReactOrientFirst(a, b);
            break;
        case 71:
            x14_ApplyAreaSpecificContactReact(a, b);
            break;
        case 72:
            x14_SelectContactTestAreaSubtype(a, b);
            break;
        case 73:
            x14_ChooseScriptedNormalReactContact(a, b);
            break;
        case 75:
            x14_TriggerNonzeroSubtypeObjOn((u8 *)a, (u8 *)b);
            break;
        case 24:
        case 35:
        case 50:
        case 78:
        case 85:
        case 88:
        case 89:
        case 90:
            Contact_HandleSubtype50OrBox((u8 *)a, (u8 *)b);
            break;
        case 79:
            x14_StartHitReactResetObjs(a, b);
            break;
        case 80:
            x14_ApplyHitReactObjSecond(a, b);
            break;
        case 83:
            x06_TriggerContactReactDecLinked(a, b);
            break;
        case 39:
            x10_LinkSecondObjOnClose(a, b);
            break;
        case 87:
            Contact_SeparateMinAxis(a, b);
            break;
        }
    }
}

/* Update queued objects that overlap the supplied object. */
void Contact_UpdateOverlappingQueued(u8 *obj) {
#ifdef VERSION_JP
    if (*(u8 *)&g_GameState == 0) {
#else
    if (*(u8 *)&g_GameState == 0 && g_PlayerControlMode != 3) {
#endif
        void **entry = sp_ObjList5;

        sp_ScanCount = sp_ObjList5Count;
        while (sp_ScanCount != 0) {
            u8 *other = *entry++;
#ifndef VERSION_EU
            s16 hit;
#endif

            --sp_ScanCount;
            if (!(other[0] & 3)) {
                continue;
            }
#ifdef VERSION_EU
            Contact_TestSetScriptControl(obj, other);
#else
            if ((u16)(A16(PTR(obj, 0x44), 2) - A16(PTR(other, 0x44), 2) + 0x2D) >= 0x5B ||
                (u16)((A16(PTR(obj, 0x40), 2) - A16(PTR(other, 0x40), 2)) + (A16(obj, 0x6C) + A16(other, 0x6C))) > S16(obj, 0x6E) + S16(other, 0x6E) ||
                (u16)((A16(obj, 0x16) - A16(other, 0x16)) + (A16(obj, 0x70) + A16(other, 0x70))) > S16(obj, 0x72) + S16(other, 0x72)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (hit) {
                obj[0x6A] = 1;
                other[0] = 4;
                other[4] = 2;
                other[5] = 0;
                other[6] = 0;
            }
#endif
        }
    }
}

extern s16 g_CommonAnimBounds[][4];
void x06_RunPlayerUpdateRoutines(void);
void Contact_Stage0Area1Kind7(void);
void Contact_ScanPairs(void);
void Contact_DispatchEligibleSources(void);
void x00_ResolveContactSlopeFloorLower(Obj *);
void Contact_ScanSources(void);
void Contact_TestQueue2AgainstTargets(void);

#ifdef VERSION_EU
#define CHECK_ITEM_QUEUE(obj)                                           \
    do {                                                                \
        if (*(u8 *)&g_GameState == 0 && g_PlayerControlMode != 3) {               \
            void **entry = sp_ObjList5;                                  \
            sp_ScanCount = sp_ObjList5Count;                                    \
            while (sp_ScanCount != 0) {                                   \
                u8 *other = *entry++;                                   \
                --sp_ScanCount;                                           \
                if (!(other[0] & 3)) {                                  \
                    continue;                                           \
                }                                                       \
                Contact_TestSetScriptControl((u8 *)(obj), other);                      \
            }                                                           \
        }                                                               \
    } while (0)
#endif

/* Load the player's frame bounds and run the object contact passes. */
void Contact_RunPlayerPasses(void) {
    Obj *player;
    s16 *bounds;

#ifndef VERSION_JP
    if (sp_ContactFlag) {
        return;
    }
#endif
    if (*(s32 *)&g_Stage == 6) {
        x06_RunPlayerUpdateRoutines();
        return;
    }
    bounds = g_CommonAnimBounds[g_PlayerAnim[1]];
    g_PlayerBoxHalfW = *bounds++;
    g_PlayerBoxW = *bounds++;
    g_PlayerBoxHalfH = *bounds++;
    g_PlayerBoxH = *bounds++;
    Contact_Stage0Area1Kind7();
    Contact_ScanPairs();
    Contact_DispatchEligibleSources();
    player = &g_Player;
    switch (player->active) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 7:
        switch (player->contactState) {
        case 0:
        case 5:
        case 6:
            Contact_DispatchPlayerQueue224(player);
            break;
        }
#ifdef VERSION_EU
        CHECK_ITEM_QUEUE(player);
#else
        Contact_UpdateOverlappingQueued((u8 *)player);
#endif
        if (!(g_EventLocked | g_InputLocked)) {
            Contact_DispatchPlayerQueue21C(player);
#ifdef VERSION_JP
            if (sp_CurThread->exitRequest == 1 &&
                player->y.h.i > g_CamBoundMaxY + 152) {
#else
            if (!sp_ContactBlocked && sp_CurThread->exitRequest == 1 && g_PlayerControlMode != 3 &&
#ifdef VERSION_EU
                player->y.h.i > g_CamBoundMaxY + 160) {
#else
                player->y.h.i > g_CamBoundMaxY + 152) {
#endif
#endif
                player->active = 5;
                player->state = 2;
                player->substate = 3;
                player->substate2 = 0;
            }
        }
        break;
    case 4:
    case 6:
#ifdef VERSION_EU
        CHECK_ITEM_QUEUE(player);
#else
        Contact_UpdateOverlappingQueued((u8 *)player);
#endif
        if (!(g_EventLocked | g_InputLocked)) {
#ifdef VERSION_JP
            if (sp_CurThread->exitRequest == 1 &&
                player->y.h.i > g_CamBoundMaxY + 152) {
#else
            if (!sp_ContactBlocked && sp_CurThread->exitRequest == 1 && g_PlayerControlMode != 3 &&
#ifdef VERSION_EU
                player->y.h.i > g_CamBoundMaxY + 160) {
#else
                player->y.h.i > g_CamBoundMaxY + 152) {
#endif
#endif
                player->active = 5;
                player->state = 2;
                player->substate = 3;
                player->substate2 = 0;
            }
        }
        break;
    }
    if (!(g_EventLocked | g_InputLocked) && !g_Stage && g_Area == 2) {
        x00_ResolveContactSlopeFloorLower(player);
    }
    Contact_DispatchActiveTargets();
    Contact_ScanSources();
    Contact_DispatchQueue2Pairs();
    Contact_TestQueue2AgainstTargets();
}
#ifdef VERSION_EU
#undef CHECK_ITEM_QUEUE
#endif

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 Contact_TestBoxOverlapD(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Resolve a shallow side hit or place the source on the upper edge. */
s32 Contact_ResolveShallowSideOrTop(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    aw = a->boxW;
    ax = a->boxHalfW;
    bx = b->boxHalfW;
    width = bx + (aw - ax);
    bw = b->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->boxH;
    height = b->boxHalfH + (ah - a->boxHalfH);
    if ((u16)(dy + height) > ah + b->boxH) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->wallFlags = width < 0 ? 2 : 3;
        return 2;
    }
    if (a->groundState & 1) {
        return 0;
    }
    top = b->y.h.i - (b->boxHalfH + (a->boxH - a->boxHalfH));
    a->y.h.frac = 0;
    a->hitFlag = 1;
    a->y.h.i = top;
    return 1;
}

/* Prefer the upper edge for a shallow hit before checking the other sides. */
s32 Contact_PreferTopForShallowHit(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah, sourceY, targetY;
    u16 test;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    aw = a->boxW;
    ax = a->boxHalfW;
    bx = b->boxHalfW;
    width = bx + (aw - ax);
    bw = b->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    sourceY = a->y.h.i;
    targetY = b->y.h.i;
    dy = sourceY - targetY;
    ah = a->boxH;
    height = b->boxHalfH + (ah - a->boxHalfH);
    test = dy + height;
    if (test > ah + b->boxH) {
        return 0;
    }
    /* A signed halfword for the rise keeps this test separate from the overlap check. */
    if ((u16)(height - (s16)-dy) < 12) {
        a->y.h.i = targetY - height;
        a->y.h.frac = 0;
        a->hitFlag = 1;
        return 1;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->wallFlags = width < 0 ? 2 : 3;
        return 2;
    }
    if (dy <= 0) {
        if (a->groundState & 1) {
            return 0;
        }
        top = b->y.h.i - (b->boxHalfH + (a->boxH - a->boxHalfH));
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->dispatchList == 2 && *(u16 *)&a->state == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + (a->boxHalfH + (b->boxH - b->boxHalfH));
    return 3;
}

/* Separate a hit along the axis with less overlap, subject to the source state. */
s32 Contact_SeparateMinAxisStateful(Obj *a, Obj *b) {
    s16 dx, dy, x, y, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    aw = a->boxW;
    ax = a->boxHalfW;
    bx = b->boxHalfW;
    width = bx + (aw - ax);
    bw = b->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->boxH;
    height = b->boxHalfH + (ah - a->boxHalfH);
    if ((u16)(dy + height) > ah + b->boxH) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = a->boxHalfH + (b->boxH - b->boxHalfH);
        y = height;
    }
    if (x - dx < y - dy) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->wallFlags = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->groundState & 1) {
            return 0;
        }
        top = b->y.h.i + height;
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->dispatchList == 2 && *(u16 *)&a->state == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + height;
    return 3;
}

/* Apply a one-unit outward X step when placing the source on the upper edge. */
s32 Contact_PlaceTopStepOutX(Obj *a, Obj *b) {
    s16 dx, dy, x, y, top;
    s16 bx, ax, bw, aw;
    s16 width, height, ah;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    aw = a->boxW;
    ax = a->boxHalfW;
    bx = b->boxHalfW;
    width = bx + (aw - ax);
    bw = b->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->boxH;
    height = b->boxHalfH + (ah - a->boxHalfH);
    if ((u16)(dy + height) > ah + b->boxH) {
        return 0;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = ax + (bw - bx);
        x = width;
    }
    y = height;
    if (dy < 0) {
        dy = -dy;
        height = -height;
    } else {
        height = a->boxHalfH + (b->boxH - b->boxHalfH);
        y = height;
    }
    if (x - dx < y - dy) {
        a->xRef->h.i = b->xRef->h.i + width;
        a->wallFlags = width < 0 ? 2 : 3;
        return 2;
    }
    if (height <= 0) {
        if (a->groundState & 1) {
            return 0;
        }
        if (width < 0) {
            a->xRef->h.i--;
        } else {
            a->xRef->h.i++;
        }
        top = b->y.h.i + height;
        a->y.h.frac = 0;
        a->hitFlag = 1;
        a->y.h.i = top;
        return 1;
    }
    if (a->dispatchList == 2 && *(u16 *)&a->state == 0x102) {
        return 0;
    }
    a->y.h.i = b->y.h.i + height;
    return 3;
}

/* Push-out variant of Contact_PushOutSolidX where a's x extent is (0x6E - 0x6C) (like Contact_SetOnFlaggedOneSided);
 * side stored in a+0x9D. Returns 2 on contact, 0 otherwise. */
s32 Contact_PushOutMirroredX(u8 *a, u8 *b) {
    s8 pad[1];
    u16 aw, bw, sw;
    u16 dx;
    u16 ae;
    s16 be;
    s16 d;
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    dx = A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2);
    aw = A16(a, 0x6C);
    bw = A16(b, 0x6C);
    sw = bw + (A16(a, 0x6E) - aw);
    be = S16(b, 0x6E);
    if ((u16)(dx + sw) > be + S16(a, 0x6E)) {
        return 0;
    }
    ae = A16(a, 0x72);
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (u16)(ae - A16(a, 0x70)))) > (s16)ae + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dx < 0) {
        d = -sw;
    } else {
        d = aw + (be - bw);
    }
    A16(PTR(a, 0x40), 2) = A16(PTR(b, 0x40), 2) + d;
    a[0x9D] = d < 0 ? 2 : 3;
    return 2;
}

/* Resolve depth overlap on either side and report the applied contact. */
s32 Contact_ResolveDepthOverlap(u8 *a, u8 *b) {
    s32 x_offset, z_offset;
    s32 dz;
    u16 bz;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if (A16(a, 0x2E) & 1) {
        x_offset = A16(a, 0x6C);
    } else {
        x_offset = A16(a, 0x6E) - A16(a, 0x6C);
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + x_offset)) > S16(b, 0x6E) + S16(a, 0x6E)) {
        return 0;
    }
    dz = A16(a, 0x16) - (bz = A16(b, 0x16));
    z_offset = A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70));
    if ((u16)(dz + z_offset) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    if ((s16)dz <= 0) {
        if (a[0x9C] & 1) {
            return 0;
        }
        A16(a, 0x16) = bz - z_offset;
        A16(a, 0x14) = 0;
        a[0x69] = 1;
        return 1;
    }
    if (a[0x1C] == 2 && A16(a, 4) == 0x102) {
        return 0;
    }
    A16(a, 0x16) = A16(b, 0x16) + (A16(a, 0x70) + (A16(b, 0x72) - A16(b, 0x70)));
    return 3;
}

/* Transfer the source flag on shallow side hits and stop the scan on upper hits. */
void Contact_TransferFlagShallowSide(Obj *a, Obj *b) {
    s16 dx, dy, x, top;
    s16 ax, aw, ah;
    s16 width, height;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return;
    }
    if (a->dirFlags & 1) {
        ax = a->boxHalfW;
    } else {
        ax = a->boxW - a->boxHalfW;
    }
    width = b->boxHalfW + ax;
    dx = a->xRef->h.i - b->xRef->h.i;
    aw = a->boxW;
    if ((u16)(dx + width) > b->boxW + aw) {
        return;
    }
    dy = a->y.h.i - b->y.h.i;
    ah = a->boxH;
    height = b->boxHalfH + (ah - a->boxHalfH);
    if ((u16)(dy + height) > ah + b->boxH) {
        return;
    }
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        if (a->dirFlags & 1) {
            ax = aw - a->boxHalfW;
        } else {
            ax = a->boxHalfW;
        }
        width = ax + (b->boxW - b->boxHalfW);
        x = width;
    }
    if ((u16)(x - dx) < 9) {
        if (a->onFlaggedCell) {
            b->onFlaggedCell = a->onFlaggedCell;
            b->dirFlags = a->dirFlags & 1;
            a->onFlaggedCell = 0;
        }
        a->xRef->h.i = b->xRef->h.i + width;
        if (width < 0) {
            a->wallFlags = 2;
        } else {
            a->wallFlags = 3;
        }
        return;
    }
    if (a->groundState & 1) {
        return;
    }
    top = b->y.h.i - (b->boxHalfH + (a->boxH - a->boxHalfH));
    sp_ScanCount = 0;
    a->y.h.frac = 0;
    a->hitFlag = 1;
    a->y.h.i = top;
    if (a->dispatchList == 2) {
        switch (a->type) {
        case 2:
            b->hitFlag = 2;
            break;
        case 0x22:
            a->active = 2;
            a->substate = 5;
            break;
        }
    }
}

/* If a is type 0x22/0x2C and overlaps b (using b sizes only), reset a state to 2 and increment b counter at +6. */
void Contact_HandlePlatformOrDrift(u8 *a, u8 *b) {
    if (a[2] == 0x22 || a[2] == 0x2C) {
        if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) < 0x5B &&
            (u16)(A16(b, 0x6C) + (A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2))) <= S16(b, 0x6E) &&
            (u16)(A16(b, 0x70) + (A16(a, 0x16) - A16(b, 0x16))) <= S16(b, 0x72)) {
            a[0] = 2;
            a[4] = 2;
            a[5] = 0;
            a[6] = 0;
            b[6]++;
        }
    }
}

void x00_SelectObjPairHandlerType(Obj *, Obj *);
void x03_SelectObjPairHandlerType(Obj *, Obj *);

/* Forward the pair to the stage-specific contact handler. */
void Contact_ForwardToStageG(Obj *a, Obj *b) {
    switch (g_Stage) {
    case 0:
        x00_SelectObjPairHandlerType(a, b);
        break;
    case 3:
        x03_SelectObjPairHandlerType(a, b);
        break;
    }
}

void x00_ClearScratchCounterOnSuccessful2(Obj *, Obj *);
void x03_ClearScratchCounterOnSuccessful(Obj *, Obj *);

/* Forward the pair to the stage-specific contact handler. */
void Contact_ForwardToStageH(Obj *a, Obj *b) {
    switch (g_Stage) {
    case 0:
        x00_ClearScratchCounterOnSuccessful2(a, b);
        break;
    case 3:
        x03_ClearScratchCounterOnSuccessful(a, b);
        break;
    }
}

/* Set b+0x68 when the one-sided box overlaps. */
void Contact_SetOnFlaggedOneSided(u8 *a, u8 *b) {
    s16 hit;

    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
        (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E) ||
        (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
        hit = 0;
    } else {
        hit = 1;
    }
    if (hit) {
        b[0x68] = 1;
    }
}

extern u8 g_CollTypeMaskB[];
void x09_RunObjPairCheckExcept(Obj *, Obj *);
void x09_MoveObjsReactStep5(Obj *, Obj *);

/* Scan queued object pairs and dispatch contact handlers by target kind. */
void Contact_ScanPairs(void) {
    s16 count = sp_ObjList2Count;
    Obj **outer = (Obj **)sp_ObjList2;
    Obj **inner;
    Obj *a, *b;

    while (count != 0) {
        a = *outer++;
        count--;
        if (a->active == 2 || !g_CollTypeMaskB[a->type]) {
            continue;
        }
        inner = (Obj **)sp_ObjList2;
        sp_ScanCount = sp_ObjList2Count;
        while (sp_ScanCount != 0) {
            b = *inner++;
            sp_ScanCount--;
            if (b->active == 2) {
                continue;
            }
            switch (b->type) {
            case 4:
                if ((s16)Contact_ResolveShallowSideOrTop(a, b)) {
                    sp_ScanCount = 0;
                }
                break;
            case 6:
                if ((s16)Contact_PushOutMirroredX((u8 *)a, (u8 *)b)) {
                    sp_ScanCount = 0;
                }
                break;
            case 7:
                if ((s16)Contact_PlaceTopStepOutX(a, b)) {
                    sp_ScanCount = 0;
                }
                break;
            case 0xE:
            case 0x10:
                if ((s16)Contact_SeparateMinAxisStateful(a, b)) {
                    sp_ScanCount = 0;
                }
                break;
            case 0x1C:
                x09_RunObjPairCheckExcept(a, b);
                break;
            case 0x21:
                x09_MoveObjsReactStep5(a, b);
                break;
            }
        }
    }
}

/* Bounding-box overlap test between two objects (Y within +-45 via 0x44->+2, X via 0x40->+2 and half-widths 0x6C/0x6E, Z via 0x16 and 0x70/0x72). Returns 1 on overlap. */
s32 Contact_TestBoxOverlapE(u8 *a, u8 *b) {
    if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B) {
        return 0;
    }
    if ((u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(a, 0x6C) + A16(b, 0x6C))) > S16(a, 0x6E) + S16(b, 0x6E)) {
        return 0;
    }
    if ((u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(a, 0x70) + A16(b, 0x70))) > S16(a, 0x72) + S16(b, 0x72)) {
        return 0;
    }
    return 1;
}

/* Stage 0, area 1 only: for every active kind-7 object (type nonzero, +0xC == 1, +0x69 clear) in the
 * sp_ObjList2 list, finds the first active kind-11 object in the sp_ObjList5 queue and runs the stage
 * overlay handler x00_OnOverlapUpdateLinkedObjs on the pair. sp_ScanCount is used as the inner loop counter. */
void Contact_Stage0Area1Kind7(void) {
    s16 n;
    u8 **p;
    u8 **q;
    u8 *o;
    u8 *e;
    if (*(s32 *)&g_Stage == 0x10000) {
    n = sp_ObjList2Count;
    p = (u8 **)sp_ObjList2;
    while (n != 0) {
        o = *p++;
        n--;
        if ((o[0] & 3) && o[2] == 7 && o[3] != 0 && o[0xC] == 1 && o[0x69] == 0) {
            q = (u8 **)sp_ObjList5;
            sp_ScanCount = sp_ObjList5Count;
            while (sp_ScanCount != 0) {
                e = *q;
                sp_ScanCount--;
                q++;
                if ((e[0] & 3) && e[2] == 11) {
                    x00_OnOverlapUpdateLinkedObjs(o, e);
                    break;
                }
            }
        }
    }
    }
}

extern u8 g_CollTypeMaskA[];
void x00_TransferFacingPendingHitLinked(Obj *, Obj *);
void x00_ClearScratchCounterOnSuccessful(Obj *, Obj *);
void x00_ResolveSubtypeTwoCollLeft(Obj *, Obj *);
void x00_ContactStatefulClearScratch(Obj *, Obj *);
void x01_ClearScratchCounterOnSuccessful2(Obj *, Obj *);
void x01_UseOriginalAngleAddPerpendicular2(Obj *, Obj *);
void x09_CarryObjPlatDisplacementSuccessful(Obj *, Obj *);
void x01_AdvanceObjsPlaySfxOn(Obj *, Obj *);
void x01_ClearScratchCounterOnSuccessful(Obj *, Obj *);
void x10_ClearScratchCounterObjPair(Obj *, Obj *);
void x04_MoveFirstObjSecondObjs(Obj *, Obj *);
void x03_ContactStatefulClearScratch(Obj *, Obj *);
void x14_OnOverlapSwitchFirstObj(Obj *, Obj *);
void x10_TestRotSegAxesSubtypes(Obj *, Obj *);
void x10_PushObjOutObjsRad(Obj *, Obj *);
void x04_ClearScratchCounterOnSuccessful(u8 *, u8 *);

/* Dispatch eligible source objects to active contact targets. */
void Contact_DispatchEligibleSources(void) {
    s16 count = sp_ObjList2Count;
    Obj **outer = (Obj **)sp_ObjList2;
    Obj **inner;
    Obj *a, *b;

    if (!sp_ObjList4Count) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (a->active == 2 || !g_CollTypeMaskA[a->type]) {
            continue;
        }
        inner = (Obj **)sp_ObjList4;
        sp_ScanCount = sp_ObjList4Count;
        while (sp_ScanCount) {
            b = *inner++;
            sp_ScanCount--;
            if (!(b->active & 1)) {
                continue;
            }
            switch (b->type) {
            case 0:
                Contact_TransferFlagShallowSide(a, b);
                break;
            case 1:
                x00_TransferFacingPendingHitLinked(a, b);
                break;
            case 2:
                x00_ClearScratchCounterOnSuccessful(a, b);
                break;
            case 4:
                switch (g_Stage) {
                case 0:
                    x00_SelectObjPairHandlerType(a, b);
                    break;
                case 3:
                    x03_SelectObjPairHandlerType(a, b);
                    break;
                }
                break;
            case 6:
                x00_ResolveSubtypeTwoCollLeft(a, b);
                break;
            case 0xA:
                x00_ContactStatefulClearScratch(a, b);
                break;
            case 0xF:
                x01_ClearScratchCounterOnSuccessful2(a, b);
                break;
            case 0x14:
                x01_UseOriginalAngleAddPerpendicular2(a, b);
                break;
            case 0x1C:
                x09_CarryObjPlatDisplacementSuccessful(a, b);
                break;
            case 0x20:
                if ((a->type == 0x22 || a->type == 0x2C) &&
                    (u16)(a->xRef2->h.i - b->xRef2->h.i + 45) <= 90 &&
                    (u16)(a->xRef->h.i - b->xRef->h.i + b->boxHalfW) <= b->boxW &&
                    (u16)(a->y.h.i - b->y.h.i + b->boxHalfH) <= b->boxH) {
                    a->active = 2;
                    a->state = 2;
                    a->substate = 0;
                    a->substate2 = 0;
                    b->substate2++;
                }
                break;
            case 0x21:
                x01_AdvanceObjsPlaySfxOn(a, b);
                break;
            case 0x23:
                x01_ClearScratchCounterOnSuccessful(a, b);
                break;
            case 0x28:
                x10_ClearScratchCounterObjPair(a, b);
                break;
            case 0x1F:
                x04_MoveFirstObjSecondObjs(a, b);
                break;
            case 0x22:
                x03_ContactStatefulClearScratch(a, b);
                break;
            case 0x42:
            case 0x43:
                x14_OnOverlapSwitchFirstObj(a, b);
                break;
            case 0x34:
                x10_TestRotSegAxesSubtypes(a, b);
                break;
            case 0x33:
                x10_PushObjOutObjsRad(a, b);
                break;
            case 0x1E:
                x04_ClearScratchCounterOnSuccessful((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

/* Test active objects in the second queue against the contact targets. */
void Contact_TestQueue2AgainstTargets(void) {
    s16 count = sp_ObjList5Count;
    Obj **outer = (Obj **)sp_ObjList5;
    Obj **inner;
    Obj *a, *b;

    if (!sp_ObjList4Count) {
        return;
    }
    while (count) {
        a = *outer++;
        count--;
        if (!(a->active & 1)) {
            continue;
        }
        inner = (Obj **)sp_ObjList4;
        sp_ScanCount = sp_ObjList4Count;
        while (sp_ScanCount) {
            b = *inner++;
            sp_ScanCount--;
            if (!(b->active & 1)) {
                continue;
            }
            switch (b->type) {
            case 0:
                Contact_TransferFlagShallowSide(a, b);
                break;
            case 1:
                x00_TransferFacingPendingHitLinked(a, b);
                break;
            case 2:
                x00_ClearScratchCounterOnSuccessful(a, b);
                break;
            case 4:
                switch (g_Stage) {
                case 0:
                    x00_ClearScratchCounterOnSuccessful2(a, b);
                    break;
                case 3:
                    x03_ClearScratchCounterOnSuccessful(a, b);
                    break;
                }
                break;
            case 6:
                x00_ResolveSubtypeTwoCollLeft(a, b);
                break;
            case 0xF:
                x01_ClearScratchCounterOnSuccessful2(a, b);
                break;
            case 0x14:
                x01_UseOriginalAngleAddPerpendicular2(a, b);
                break;
            case 0x1C:
                x09_CarryObjPlatDisplacementSuccessful(a, b);
                break;
            case 0x23:
                x01_ClearScratchCounterOnSuccessful(a, b);
                break;
            case 0x28:
                x10_ClearScratchCounterObjPair(a, b);
                break;
            case 0x1F:
                x04_MoveFirstObjSecondObjs(a, b);
                break;
            case 0x22:
                x03_ContactStatefulClearScratch(a, b);
                break;
            case 0x1B: {
                s16 hit;

                if ((u16)(A16(PTR(a, 0x44), 2) - A16(PTR(b, 0x44), 2) + 0x2D) >= 0x5B ||
                    (u16)((A16(PTR(a, 0x40), 2) - A16(PTR(b, 0x40), 2)) + (A16(b, 0x6C) + (A16(a, 0x6E) - A16(a, 0x6C)))) > S16(b, 0x6E) + S16(a, 0x6E) ||
                    (u16)((A16(a, 0x16) - A16(b, 0x16)) + (A16(b, 0x70) + (A16(a, 0x72) - A16(a, 0x70)))) > S16(a, 0x72) + S16(b, 0x72)) {
                    hit = 0;
                } else {
                    hit = 1;
                }
                if (hit) {
                    b->onFlaggedCell = 1;
                }
                break;
            }
            case 0x34:
                x10_TestRotSegAxesSubtypes(a, b);
                break;
            case 0x33:
                x10_PushObjOutObjsRad(a, b);
                break;
            case 0x1E:
                x04_ClearScratchCounterOnSuccessful((u8 *)a, (u8 *)b);
                break;
            }
        }
    }
}

/* Dispatch to a stage-overlay routine depending on g_Stage (probably current stage/area id). */
void Stage_DispatchContactOverlay(void) {
    switch (g_Stage) {
    case 0:
        x00_DispatchSubtypeMoveHandlersShake();
        break;
    case 1:
        x01_DispatchObjBehaviorShakeBriefly();
        break;
    case 3:
        x03_InitObjDispatchMoveHit();
        break;
    case 4:
        x04_InitActorDispatchVisActions();
        break;
    }
}
