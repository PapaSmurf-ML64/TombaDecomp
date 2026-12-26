#include "common.h"

extern u8 g_MoveTableBounceF[];
extern void *x09_effectAnim, *x09_effectAnimB;

/* Dive along a wave, and wait while the player is near before diving again. */
void x09_DiveWaveWaitPlayerNear(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;
    s16 landed;

    switch (obj->substate2) {
    case 0:
        /* Keep the first three stores in order and on the saved register. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceF;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s16 *)&obj->velY = 0x100;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_effectAnim;
        Anim_ReloadCountdown(obj);
        Sound_PlayGetChannel(0x97);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= (g_CosTable256[*(u8 *)&obj->rotY] * obj->velY) >> 4;
        landed = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        if (hit && landed) {
            obj->timer = 12;
            obj->substate2 = 4;
            break;
        }
        obj->rotY = (obj->rotY + 1) & 0xFF;
        if (obj->rotY >= 0xC0) {
            Sound_PlayGetChannel(0x97);
            obj->rotY = 0;
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->inView == 0) {
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        if ((((u16)obj->xRef->h.i - (u16)g_PlayerXRef[1] + 0x60) & 0xFFFF) >= 0xC1) {
            obj->substate2--;
        } else {
            obj->substate2++;
        }
        break;
    case 3:
        if (g_Player.active != 1 || g_PlayerActionId >= 2) {
            obj->substate2 = 1;
        } else {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->timer = 16;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    }
}

extern void *x09_motionAnimB;

/* Swim beside the carrier object at 0xA8; while it signals, follow its moves, else switch to mode 4 or back to mode 0. */
void x09_SwimBesideCarrierObjA8(Obj *obj) {
    s32 mode;
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing, offset;
    Obj *carrier;
    s16 dyc;
    s16 dyo;
    s16 dxc;
    s16 dxo;

    switch (obj->substate2) {
    case 0:
        /* Volatile keeps these three stores first and in order. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceC;
        *(volatile s16 *)&obj->velY = 0x180;
        *(volatile s16 *)&obj->velY2 = -24;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_effectAnimB;
        Anim_ReloadCountdown(obj);
        obj->originX = (*(Obj **)obj->padA8)->xRef->h.i;
        obj->originY = (*(Obj **)obj->padA8)->y.h.i;
        break;
    case 1:
        obj->substate2++;
        obj->timer = 0;
        if ((s16)(sp_CameraX - obj->xRef->h.i) >= 0) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
    case 2:
        Anim_Tick(obj);
        if (((u16)(obj->xRef->h.i - sp_ViewLeft - 0x30)) < 0x110) {
            Obj_MoveXByTable(obj, obj->dirFlags);
            flags = obj->wallFlags;
            dir = obj->dirFlags;
            if ((flags & 2) && dir == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->dirFlags = 1 - obj->dirFlags;
            }
            obj->y.w += obj->velY << 8;
            if (obj->velY > -0x180) {
                obj->velY += obj->velY2;
            }
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        } else {
            *(s16 *)&obj->actionId = 4;
            obj->substate2++;
            obj->anim = x09_motionAnimB;
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceF;
        }
        break;
    case 3:
        Obj_MoveXByTable(obj, obj->dirFlags);
#ifndef VERSION_EU
        obj->y.w += obj->velY << 8;
#endif
        {
            u8 flags = obj->wallFlags;
            u16 dir = obj->dirFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
#ifdef VERSION_EU
        obj->y.w += obj->velY << 8;
#endif
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 4:
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_effectAnim;
        Anim_ReloadCountdown(obj);
        obj->velY = 0x100;
        obj->rotY = 0;
        obj->dirFlags = 1 - obj->dirFlags;
        Sound_PlayGetChannel(0x97);
        break;
    case 5:
        Anim_Tick(obj);
        obj->y.w += (g_CosTable256[obj->rotY] * obj->velY) >> 4;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        obj->rotY = (obj->rotY + 2) & 0xFF;
        break;
    }

    {
        Obj *signal = *(Obj **)obj->padA8;

        if (*(u16 *)((u8 *)signal + 4) == 0x102) {
            mode = -1;
            goto checkMode;
        }
        if (*(u16 *)((u8 *)signal + 4) == 0x202) {
            if ((s16)(signal->xRef->h.i - obj->xRef->h.i) < 0) {
                if (signal->dirFlags & 1) {
away:
                    mode = -2;
                    goto checkMode;
                }
                mode = 1;
                goto checkMode;
            }
            if (!(signal->dirFlags & 1)) {
                goto away;
            }
            mode = 1;
            goto checkMode;
        }
        mode = 0;
    }
checkMode:
    switch (mode) {
    case -2:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case -1:
        carrier = *(Obj **)obj->padA8;
        dyc = carrier->y.h.i - obj->originY;
        dyo = obj->y.h.i - carrier->y.h.i;
        dxc = carrier->xRef->h.i - obj->originX;
        dxo = obj->xRef->h.i - carrier->xRef->h.i;
        if (dxo > 0 && dxc > 0) {
            obj->xRef->h.i += dxc >> 1;
        } else if (dxo < 0 && dxc < 0) {
            obj->xRef->h.i += dxc >> 1;
        }
        if (dyo >= -0x4F) {
            obj->y.h.i -= dyc >> 1;
        } else {
            obj->y.h.i += dyc >> 1;
        }
        {
            u8 flags = obj->wallFlags;
            u16 dir = obj->dirFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        obj->originX = (*(Obj **)obj->padA8)->xRef->h.i;
        obj->originY = (*(Obj **)obj->padA8)->y.h.i;
        break;
    case 0:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        obj->substate = 4;
        obj->substate2 = 0;
        break;
    }
}

extern void *x09_motionAnimI, *x09_motionAnimJ, *x09_motionAnimK, *x09_motionAnimL;
extern void *x09_motionChildAnims[];

/* Approach the camera point and grab, lift and release the player on contact. */
void x09_ApproachCamPtGrabLift(Obj *obj) {
    u8 flags;
    u16 dir;
    s16 facing, offset;
    SVec2 start, target;
    /* Keep the player step address in v0 for both release paths. */
    register u8 *step asm("v0");
    s16 *py;
    Obj *carrier;
    Obj *child;
    s32 hit;
    s16 landed;

    switch (obj->substate2) {
    case 0:
        carrier = *(Obj **)obj->padA8;
        if (*(u16 *)&carrier->state == 0x301 || carrier->state == 2) {
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        obj->substate2++;
        start.x = obj->xRef->h.i;
        start.y = obj->y.h.i;
        target.x = sp_CameraX;
        target.y = sp_CameraY - 64;
        obj->rotY = Math_AngleBetween(start, target);
        if ((u32)(obj->rotY - 65) < 128) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        /* Commit speed, timer and animation index before loading the animation. */
        *(volatile s16 *)&obj->velX = 0x180;
        *(volatile s16 *)&obj->timer = 180;
        *(volatile s16 *)&obj->actionId = 0;
        obj->anim = x09_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += (g_CosTable256[*(u8 *)&obj->rotY] * obj->velX) >> 4;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += (g_SinTable[*(u8 *)&obj->rotY] * obj->velX) >> 4;
        landed = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 32);
        if (hit || landed) {
            obj->substate2 = 10;
            obj->dirFlags = 1 - obj->dirFlags;
            break;
        }
        if (--obj->timer == -1) {
            obj->substate2 = 10;
            break;
        }
        if ((((u16)obj->xRef->h.i - (u16)g_PlayerXRef[1] + 8) & 0xFFFF) <= 16) {
            *(s16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x09_motionAnimI;
            Anim_ReloadCountdown(obj);
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 2;
                child->type = OBJ_ENEMY_X09_MAIN_ACTOR;
                child->subtype = obj->subtype;
                child->variant = 1;
                child->drawMode = 0;
                child->depth = obj->depth;
                child->state = obj->state;
                child->substate = obj->substate;
                child->substate2 = obj->substate2;
                child->tpage = obj->tpage;
                child->renderFlags = 1;
                child->clut = obj->clut;
                child->model = obj->model;
                *(s16 *)&child->actionId = 0;
                child->anim = x09_motionChildAnims[*(s16 *)&obj->actionId];
                Anim_ReloadCountdown(child);
                child->dirFlags = obj->dirFlags;
                child->xRef->w = obj->xRef->w;
                child->y.w = obj->y.w;
                child->xRef2->w = obj->xRef2->w;
                child->boxHalfW = 16;
                child->boxW = 32;
                child->boxHalfH = 0;
                child->boxH = 32;
                child->parent = obj;
            }
            obj->boxHalfW = 16;
            obj->boxW = 32;
            obj->boxHalfH = 16;
            obj->boxH = 48;
            obj->scriptControl = 1;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->scriptControl == 2) {
            obj->substate2++;
            break;
        }
        obj->y.h.i += 2;
        if ((s16)Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 32) || obj->hitFlag) {
            obj->substate2 = 10;
            obj->scriptControl = 0;
            obj->hitFlag = 0;
        }
        break;
    case 3:
        *(s16 *)&obj->actionId = 1;
        obj->substate2++;
        obj->anim = x09_motionAnimJ;
        Anim_ReloadCountdown(obj);
        Sound_PlayGetChannel(0x9B);
        break;
    case 4:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 5:
        *(s16 *)&obj->actionId = 2;
        obj->substate2++;
        obj->anim = x09_motionAnimK;
        Anim_ReloadCountdown(obj);
        break;
    case 6:
        if (Anim_Tick(obj)) {
            obj->timer = 32;
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(obj);
        obj->y.h.i -= 2;
        py = &g_PlayerY;
        *py -= 2;
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 8: {
        s32 radius;
        s32 width;

        /* A single pass loads the radius before the width. */
        do {
            radius = 16;
        } while (0);
        width = 32;

        /* Keep the width and height stores ahead of the offsets and animation index. */
        *(volatile s16 *)&obj->boxW = width;
        *(volatile s16 *)&obj->boxH = width;
        *(volatile s16 *)&obj->boxHalfW = radius;
        *(volatile s16 *)&obj->boxHalfH = radius;
        *(volatile s16 *)&obj->actionId = 3;
        obj->substate2++;
        obj->anim = x09_motionAnimL;
        Anim_ReloadCountdown(obj);
        obj->timer = radius;
        break;
    }
    case 9:
        if (--obj->timer == -1) {
            step = &g_PlayerSubstate2;
            (*step)++;
            g_PlayerDirFlags = obj->dirFlags;
            obj->scriptControl = 0;
        }
        if (Anim_Tick(obj)) {
            *(s16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 10:
        obj->active = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        break;
    }
    if (!g_HudHealth && obj->scriptControl == 2) {
        step = &g_PlayerSubstate2;
        (*step)++;
        g_PlayerDirFlags = obj->dirFlags;
        obj->scriptControl = 0;
    }
}

extern void *x09_motionAnimM, *x09_motionAnimN;

/* Follow the parent and select or advance the current animation. */
void x09_FollowParentSelectAdvanceAnim(Obj *obj) {
    obj->xRef->w = obj->parent->xRef->w;
    obj->y.w = obj->parent->y.w;
    obj->xRef2->w = obj->parent->xRef2->w;
    switch (obj->substate2) {
    case 3:
        *(s16 *)&obj->actionId = 1;
        obj->substate2++;
        obj->depth++;
        obj->anim = x09_motionAnimM;
        Anim_ReloadCountdown(obj);
        break;
    case 5:
        *(s16 *)&obj->actionId = 2;
        obj->anim = x09_motionAnimN;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
    case 4:
    case 6:
    case 7:
        Anim_Tick(obj);
        break;
    default:
        obj->state = 3;
        break;
    }
}

/* Hop up or down toward the parent's height, then walk along the floor for a while. */
void x09_HopUpDownTowardParents(Obj *obj) {
    s16 facing;
    s16 offset;
    u8 flags;
    u16 dir;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        *(s16 *)&obj->actionId = 0;
        obj->anim = x09_effectAnimB;
        Anim_ReloadCountdown(obj);
        if ((*(Obj **)((u8 *)obj + 0xA8))->y.h.i > obj->y.h.i) {
            obj->animIndex = 0;
        } else {
            obj->animIndex = 1;
        }
        obj->velY = 0x200;
        obj->velY2 = -8;
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->animIndex == 0) {
            obj->y.w -= obj->velY << 8;
        } else {
            obj->y.w += obj->velY << 8;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        obj->velY += obj->velY2;
        if (obj->velY <= 0) {
            /* Keep the timer store first. */
            *(volatile s16 *)&obj->timer = 24;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceF;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
#ifdef VERSION_EU
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
#endif
        if (obj->animIndex == 0) {
            obj->y.w -= obj->velY << 8;
        } else {
            obj->y.w += obj->velY << 8;
        }
        if (obj->velY >= -0x200) {
            obj->velY += obj->velY2;
        }
#ifndef VERSION_EU
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
#endif
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_PlayerActionId;

/* Dive along a wave, turn toward the parent when close, and pace back and forth otherwise. */
void x09_DiveWaveTurnTowardParent(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;
    Obj *parent;
    u16 x;
    u32 behind;
    s16 landed;
    s32 edge;

    switch (obj->substate2) {
    case 0:
        /* Keep the first three stores in order and on the saved register. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceF;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s16 *)&obj->velY = 0x100;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_effectAnim;
        Anim_ReloadCountdown(obj);
        Sound_PlayGetChannel(0x97);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= (g_CosTable256[*(u8 *)&obj->rotY] * obj->velY) >> 4;
        landed = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        if (hit && landed) {
            obj->timer = 12;
            obj->substate2 = 6;
            break;
        }
        obj->rotY = (obj->rotY + 1) & 0xFF;
        if (obj->rotY >= 0xC0) {
            obj->rotY = 0;
            obj->substate2++;
            Sound_PlayGetChannel(0x97);
        }
        break;
    case 2:
        if (obj->inView == 0) {
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        parent = *(Obj **)((u8 *)obj + 0xA8);
        x = obj->xRef->h.i;
        if (((x - (u16)parent->xRef->h.i + 0x80) & 0xFFFF) < 0x101) {
            edge = (s16)x - 0xA0;
            behind = sp_ViewLeft - edge < 0;
            if (obj->dirFlags == parent->dirFlags) {
                if (obj->dirFlags != behind) {
                    obj->dirFlags = 1 - obj->dirFlags;
                }
                obj->substate2++;
            } else if (obj->dirFlags == behind) {
                obj->substate2++;
            } else {
                obj->substate2--;
            }
        } else if (parent->substate2 == 3) {
            obj->substate2 = 1;
        } else {
            obj->substate2 = 5;
        }
        break;
    case 3:
        obj->moveTable = g_MoveTableBounceF;
        obj->velY = -0x100;
        obj->velY2 = 2;
        obj->substate2++;
        /* Fall through. */
    case 4:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += obj->velY << 8;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        obj->velY += obj->velY2;
        if (obj->velY >= 0x100) {
            obj->substate2 = 0;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    case 5:
        if (g_Player.active != 1 || g_PlayerActionId >= 2) {
            obj->substate2 = 1;
        } else {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    case 6:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->timer = 16;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    }
}

/* Lunge forward, recoil on contact, then pause and turn around. */
void x09_LungeForwardRecoilOnContact(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing, offset;
    void *animation;
    /* The bounce and pause paths share a store through a0. Keep the timer in v1 to leave v0 for the substate. */
    register Obj *target __asm__("a0");
    register s16 wait __asm__("v1");

    switch (obj->substate2) {
    case 0:
        obj->active = 3;
        obj->substate2++;
        if (obj->dirFlags) {
            obj->velX = -0x280;
            obj->velX2 = 0x200;
        } else {
            obj->velX = 0x280;
            obj->velX2 = -0x200;
        }
        /* Keep the timer and speed stores before their animation loads. */
        *(volatile s16 *)&obj->timer = 32;
        *(s16 *)&obj->actionId = 0;
        obj->anim = x09_effectAnimB;
        Anim_ReloadCountdown(obj);
        obj->drawMode = 0;
        obj->rot = 0;
        obj->displayHealth = 0;
        Sound_PlayGetChannel(156);
        break;
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->substate2 = 3;
            obj->velY = 0x200;
            obj->velY2 = -16;
            obj->timer = 0;
            *(s16 *)&obj->actionId = 4;
            *(volatile s16 *)&obj->velX = obj->velX + obj->velX2;
            animation = x09_motionAnimB;
            goto animate;
        } else {
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 48);
            if (--obj->timer == -1) {
                obj->substate2++;
                *(s16 *)&obj->actionId = 4;
                obj->anim = x09_motionAnimB;
                Anim_ReloadCountdown(obj);
                obj->velX += obj->velX2;
            }
        }
        break;
    case 2:
        obj->xRef->w += obj->velX << 8;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (!hit) {
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 48);
        }
        if (Anim_Tick(obj)) obj->substate2 = 4;
        break;
    case 3:
        if (Anim_Tick(obj)) {
            *(s16 *)&obj->actionId = 0;
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
        }
        obj->xRef->w -= obj->velX << 8;
        {
            u8 flags = obj->wallFlags;
            u16 dir = obj->dirFlags;
            s16 facing;
            s16 offset;

            if (!(flags & 2) || dir != (flags & 1)) {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
        }
        obj->y.w -= obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY <= -0x200) obj->substate2 = 4;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 48);
        break;
    case 4:
        wait = 32;
        *(volatile s16 *)&obj->timer = wait;
        obj->substate2++;
        *(s16 *)&obj->actionId = 0;
        animation = x09_effectAnim;
animate:
        target = obj;
        target->anim = animation;
        Anim_ReloadCountdown(target);
        break;
    case 5:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->active = 1;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    }
}

extern void *x09_motionAnimG, *x09_motionAnimC;

/* Roll along the ground while spinning, turn at walls, then hop up and land back in the idle state. */
void x09_RollGroundSpinningTurnWalls(Obj *obj) {
    s32 hit;
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;

    switch (obj->substate2) {
    case 0:
        obj->brightness = 1;
        obj->active = 4;
        obj->displayHealth = 1;
        obj->substate2++;
        if (obj->dirFlags) {
            obj->velX = -0x300;
            obj->velX2 = 16;
        } else {
            obj->velX = 0x300;
            obj->velX2 = -16;
        }
        /* Volatile keeps these stores ahead of the animation load. */
        *(volatile s16 *)&obj->timer = 28;
        obj->drawMode = 2;
        *(volatile s32 *)&obj->rot = 0;
        *(s16 *)&obj->actionId = 0;
        obj->anim = x09_motionAnimG;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        obj->xRef->w += obj->velX << 8;
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 20) & 0xFF;
        } else {
            obj->rot = (obj->rot - 20) & 0xFF;
        }
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->substate2 = 3;
            obj->dirFlags = 1 - obj->dirFlags;
            break;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        break;
    case 2:
        obj->xRef->w += obj->velX << 8;
        if (obj->velX != 0) {
            obj->velX += obj->velX2;
        } else {
            obj->displayHealth = 0;
        }
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 10) & 0xFF;
        } else {
            obj->rot = (obj->rot - 10) & 0xFF;
        }
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (hit) {
            obj->substate2 = 3;
            obj->dirFlags = 1 - obj->dirFlags;
        } else {
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        }
        if (obj->rot == 0) {
            obj->substate2 = 5;
            obj->drawMode = 0;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x09_motionAnimC;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        obj->velY = 0x200;
        obj->velY2 = -16;
        obj->timer = 0;
        obj->rot = 0;
        obj->substate2++;
        if (obj->dirFlags) {
            obj->velX = -0x100;
        } else {
            obj->velX = 0x100;
        }
        obj->brightness = 0;
        obj->displayHealth = 0;
    case 4:
        obj->xRef->w += obj->velX << 8;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if (!(flags & 2) || dir != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w -= obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 8) & 0xFF;
        } else {
            obj->rot = (obj->rot - 8) & 0xFF;
        }
        if (obj->velY < -0x1FF) {
            obj->substate2 = 5;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x09_motionAnimC;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            *(volatile s32 *)&obj->rot = 0;
            obj->drawMode = 0;
            *(volatile s16 *)&obj->timer = 32;
            *(s16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x09_effectAnim;
            Anim_ReloadCountdown(obj);
            obj->displayHealth = 0;
        }
        break;
    case 6:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        flags = obj->wallFlags;
        dir = obj->dirFlags;
        if ((flags & 2) && dir == (flags & 1)) {
            hit = 1;
        } else {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        if (!hit) {
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        }
        if (--obj->timer == -1) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->active = 1;
            obj->brightness = 0;
            obj->depth -= 2;
        }
        break;
    }
}

extern void *x09_motionAnimE;

/* Drift in the current until released, then return to the idle state. */
void x09_DriftInReleasedReturnIdle(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->depth = g_Player.depth + 1;
        if (obj->dirFlags) {
            obj->velX = -0x100;
        } else {
            obj->velX = 0x100;
        }
        /* Keep these stores in order ahead of the animation load. */
        *(volatile s16 *)&obj->velY = 0x100;
        *(volatile s32 *)&obj->rotX = 0;
        *(volatile s32 *)&obj->rotY = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(s16 *)&obj->actionId = 0;
        obj->anim = x09_motionAnimE;
        Anim_ReloadCountdown(obj);
        obj->displayHealth = 0;
        break;
    case 1:
        {
            u8 flags;

            obj->originX = (g_CosTable256[*(u8 *)&obj->rotX] * obj->velX) >> 4;
            obj->xRef->w += obj->originX;
            obj->rotX = (obj->rotX + 1) & 0xFF;
            if (((Fix32 *)&obj->originX)->h.i > 0) {
                flags = obj->wallFlags;
                if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                    Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 0x30, 1);
                }
            } else {
                flags = obj->wallFlags;
                if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                    Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 0x30, 0);
                }
            }
            obj->y.w = obj->y.w + ((g_SinTable[*(u8 *)&obj->rotY] * obj->velY) >> 4) + 0x8000;
            obj->rotY = (obj->rotY + 3) & 0xFF;
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
            Anim_Tick(obj);
        }
        if (obj->eventFlag == 0) {
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 2:
        {
            u8 flags;

            obj->originX = (g_CosTable256[*(u8 *)&obj->rotX] * obj->velX) >> 4;
            obj->xRef->w += obj->originX;
            obj->rotX = (obj->rotX + 1) & 0xFF;
            if (((Fix32 *)&obj->originX)->h.i > 0) {
                flags = obj->wallFlags;
                if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                    Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 0x30, 1);
                }
            } else {
                flags = obj->wallFlags;
                if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
                    Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 0x30, 0);
                }
            }
            obj->y.w = obj->y.w + ((g_SinTable[*(u8 *)&obj->rotY] * obj->velY) >> 4) + 0x8000;
            obj->rotY = (obj->rotY + 3) & 0xFF;
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
            Anim_Tick(obj);
        }
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        if (obj->eventFlag) {
            obj->substate2 = 1;
        }
        break;
    case 3:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->active = 1;
        obj->depth -= 2;
        break;
    }
}

#ifndef VERSION_JP
extern u8 g_EvMonsterHunt;

/* Wait for the timed event or mirror the linked object's progress. */
s32 x09_WaitTimedEventMirrorLinked(Obj *obj) {
    if (obj->subtype == 0) {
        switch (obj->substate3) {
        case 0:
            if (g_EvMonsterHunt == 0xFF) {
                obj->substate3 = 3;
            } else {
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_GameState.hudHidden = 1;
                obj->timer = 300;
                obj->substate3++;
                Audio_InvalidateAndRestart(37, 0);
            }
            return 0;
        case 1:
            if (--obj->timer == -1) obj->substate3++;
            return 0;
        case 2:
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
            obj->substate3++;
            return 0;
        case 3:
            return 1;
        }
        /* The original defines a result only for substates 0 through 3. */
    } else {
        obj->substate3 = (*(Obj **)((u8 *)obj + 0xA8))->substate3;
        return obj->substate3 == 3;
    }
}
#else
extern u8 g_EvMonsterHunt;
#endif

extern u8 g_InvRiseAndShinePowder, g_X09EventFlagA, g_X09MotionPhase;
extern void *x09_motionAnimD, *x09_motionAnimH;

/* Knocked away: bounce off walls and the floor a few times, then rise while spinning; on the last hit, wait and spawn object 0x8A or 12 (Probably: the reward). */
void x09_KnockedBounceOffWallsFloor(Obj *obj) {
    u8 flags;
    u16 dir;
    s16 facing;
    s16 offset;

    switch (obj->substate2) {
    case 0:
        obj->active = 4;
        obj->substate2++;
        if (--obj->health == 0) {
            obj->active = 2;
        }
        *(s16 *)&obj->actionId = 0;
        obj->anim = x09_motionAnimD;
        Anim_ReloadCountdown(obj);
        if (obj->brightness) {
            (*(Obj **)obj->padA8)->dirFlags = 1 - obj->dirFlags;
            obj->brightness = 0;
            obj->displayHealth = 0;
            Sound_PlayGetChannel(0x9D);
        }
        if (obj->dirFlags) {
            obj->velX = 0x180;
            obj->velX2 = 0x80;
            obj->animIndex = 0;
        } else {
            obj->velX = -0x180;
            obj->velX2 = 0x80;
            obj->animIndex = 1;
        }
        obj->velY = -0x400;
        obj->velY2 = 32;
        obj->drawMode = 0;
        break;
    case 1:
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->xRef->w += obj->velX << 8;
            flags = obj->wallFlags;
            dir = obj->animIndex;
            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->animIndex = 1 - obj->animIndex;
                speed = -obj->velX;
                obj->velX = speed;
                if ((s16)speed < 0) {
                    obj->velX += obj->velX2;
                } else {
                    obj->velX -= obj->velX2;
                }
            }
        }
        obj->y.w += obj->velY << 8;
        if (obj->velY < 0x400) {
            obj->velY += obj->velY2;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x30);
        if (Anim_Tick(obj)) {
            *(s16 *)&obj->actionId = 1;
            obj->anim = x09_motionAnimH;
            Anim_ReloadCountdown(obj);
            if (obj->health == 0) {
#ifdef VERSION_JP
                Audio_InvalidateAndRestart(37, 0);
                if (!(g_EvilPigsDefeated & 1)) {
                    if (obj->subtype == 0) {
                        Obj_SpawnVelMode3(0x8A, 0, (s32)&obj->x, 0, 0);
                        g_X09MotionPhase = 1;
                    }
                } else {
                    if (obj->subtype == 0) {
                        Obj_SpawnVelMode3(12, 0, (s32)&obj->x, 0, 0);
                        g_X09MotionPhase = 2;
                    }
                }
#endif
                obj->substate2 = 10;
                obj->fixedDepth = 1;
                obj->depth = 100;
                break;
            }
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->xRef->w += obj->velX << 8;
            flags = obj->wallFlags;
            dir = obj->animIndex;
            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->animIndex = 1 - obj->animIndex;
                speed = -obj->velX;
                obj->velX = speed;
                if ((s16)speed < 0) {
                    obj->velX += obj->velX2;
                } else {
                    obj->velX -= obj->velX2;
                }
            }
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY > 0x400) {
            obj->velY = 0x400;
        }
        if (obj->velY > 0 && Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x10)) {
            obj->velY = -0x400;
            obj->velY2 = 32;
            if (obj->velX < 0) {
                obj->velX += obj->velX2;
            } else {
                obj->velX -= obj->velX2;
            }
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->xRef->w += obj->velX << 8;
            flags = obj->wallFlags;
            dir = obj->animIndex;
            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->animIndex = 1 - obj->animIndex;
                speed = -obj->velX;
                obj->velX = speed;
                if ((s16)speed < 0) {
                    obj->velX += obj->velX2;
                } else {
                    obj->velX -= obj->velX2;
                }
            }
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY > 0x400) {
            obj->velY = 0x400;
        }
        if (obj->velY > 0 && Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x10)) {
            obj->velY = -0x300;
            obj->velY2 = 32;
            if (obj->velX < 0) {
                obj->velX += obj->velX2;
            } else {
                obj->velX -= obj->velX2;
            }
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        {
            u8 flags;
            u16 dir;
            s16 facing;
            s16 offset;
            s32 hit;
            s32 speed;

            obj->xRef->w += obj->velX << 8;
            flags = obj->wallFlags;
            dir = obj->animIndex;
            if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                hit = 1;
            } else {
                facing = dir;
                offset = 16;
                if (facing) {
                    offset = -16;
                }
                hit = (s16)Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
            }
            if (hit) {
                obj->animIndex = 1 - obj->animIndex;
                speed = -obj->velX;
                obj->velX = speed;
                if ((s16)speed < 0) {
                    obj->velX += obj->velX2;
                } else {
                    obj->velX -= obj->velX2;
                }
            }
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY > 0x400) {
            obj->velY = 0x400;
        }
        if (obj->velY > 0 && Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 0x10)) {
            obj->substate2++;
        }
        break;
    case 5:
        *(volatile s16 *)&obj->timer = 32;
        obj->drawMode = 2;
        *(volatile s32 *)&obj->rot = 0x80;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x09_motionAnimD;
        Anim_ReloadCountdown(obj);
    case 6:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        flags = obj->wallFlags;
        dir = obj->animIndex;
        if (!(flags & 2) || obj->dirFlags != (flags & 1)) {
            facing = dir;
            offset = 16;
            if (facing) {
                offset = -16;
            }
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 0x30, facing);
        }
        obj->y.w += -0x18000;
        obj->rot -= 4;
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 7:
        *(volatile s32 *)&obj->rot = 0;
        obj->drawMode = 0;
        *(s16 *)&obj->actionId = 1;
        obj->substate2++;
        obj->anim = x09_motionAnimC;
        Anim_ReloadCountdown(obj);
        break;
    case 8:
        obj->y.w += -0x8000;
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 9:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->active = 1;
        obj->fixedDepth = 0;
        obj->depth = 0;
        break;
#ifdef VERSION_JP
    case 10:
#else
    case 10:
        if (x09_WaitTimedEventMirrorLinked(obj)) {
            if (obj->subtype == 0) {
                if (!(g_EvilPigsDefeated & 1)) {
                    Obj_SpawnVelMode3(0x8A, 0, (s32)&obj->x, 0, 0);
                    g_X09MotionPhase = 1;
                } else {
                    Obj_SpawnVelMode3(12, 0, (s32)&obj->x, 0, 0);
                    g_X09MotionPhase = 2;
                }
            }
            obj->substate2++;
        }
        break;
    case 11:
#endif
        if (obj->inView == 0) {
            obj->state = 3;
            break;
        }
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY > 0x400) {
            obj->velY = 0x400;
        }
        break;
    }
}

extern u16 g_InvTearJar;

/* Spawn available pickups or initialize the linked sprite for this event. */
void x09_SpawnAvailablePickupsInitLinked(Obj *obj) {
    Fix32 pos[3];
    Obj *linked;

    if (!(g_EvilPigsDefeated & 1)) {
        if (g_EvMonsterHunt == 0xFF) {
            if (!g_InvRiseAndShinePowder && !g_X09EventFlagA && !obj->subtype) {
                pos[0].h.i = 0xD90;
                pos[1].h.i = -0x244;
                pos[2].h.i = 0xB9A;
                Obj_SpawnVelMode3(0x8A, 0, (s32)pos, 0, 0);
            }
            obj->state = 3;
            return;
        }
        obj->clut = 0x78D2;
    } else {
        if (!g_InvRiseAndShinePowder && !g_X09EventFlagA && !obj->subtype) {
            pos[0].h.i = 0xD90;
            pos[1].h.i = -0x244;
            pos[2].h.i = 0xB9A;
            Obj_SpawnVelMode3(0x8A, 0, (s32)pos, 0, 0);
        }
        if (g_X09MotionPhase == 2) {
            if (!g_InvTearJar && !g_X01EventPhaseB && !obj->subtype) {
                pos[0].h.i = 0xBB8;
                pos[1].h.i = -0x276;
                pos[2].h.i = 0xB9A;
                Obj_SpawnVelMode3(12, 0, (s32)pos, 0, 0);
            }
            obj->state = 3;
            return;
        }
        obj->clut = 0x7912;
    }
    obj->depth = -9;
    obj->renderFlags = 1;
    obj->tpage = 4;
    obj->state++;
    obj->limitY = obj->brightness;
    obj->model = sp_TexSlots[10];
    obj->anim = x09_effectAnim;
    *(s16 *)&obj->actionId = 0;
    Anim_ReloadCountdown(obj);
    obj->boxHalfW = 16;
    obj->boxW = 32;
    obj->boxHalfH = 16;
    obj->boxH = 32;
    obj->eventFlag = 0;
    obj->hitFlag = 0;
    obj->displayHealth = 0;
    obj->health = 3;
    obj->brightness = 0;
    obj->scriptControl = 0;
    linked = obj->parent;
    if (!linked) linked = obj->child;
    *(Obj **)((u8 *)obj + 0xA8) = linked;
}

extern u8 g_DepthLayerCur;
extern void *x09_motionAnimF;
void x09_AimNearerScreenEdgeFly(Obj *obj);
void x09_SwimBesideCarrierObjA8(Obj *obj);
void x09_RollGroundSpinningTurnWalls(Obj *obj);
void x09_KnockedBounceOffWallsFloor(Obj *obj);

/* Main state machine: spawn, run the ground states, take hits and knockback, then free the object. */
void x09_MainStateMachineSpawnRun(Obj *obj) {
    s32 rnd;

    switch (obj->state) {
    case 0:
        x09_SpawnAvailablePickupsInitLinked(obj);
        break;
    case 1:
        if (g_EventLocked != 0 && obj->scriptControl != 2) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (g_DepthLayerCur == 0x20) {
            break;
        }
        if (obj->contactState == 0) {
            switch (obj->substate) {
            case 0:
                if (obj->variant) goto stop;
                Obj_DispatchIfVisible(obj);
                x09_AimNearerScreenEdgeFly(obj);
                break;
            case 1:
                if (obj->variant) goto stop;
                Obj_DispatchIfVisible(obj);
                x09_DiveWaveWaitPlayerNear(obj);
                break;
            case 2:
                if (obj->variant) goto stop;
                Obj_DispatchIfVisible(obj);
                x09_SwimBesideCarrierObjA8(obj);
                break;
            case 3:
                if (obj->variant == 0) {
                    Obj_DispatchIfVisible(obj);
                    x09_ApproachCamPtGrabLift(obj);
                } else {
                    Obj_DispatchIfVisible(obj);
                    x09_FollowParentSelectAdvanceAnim(obj);
                }
                break;
            case 4:
                if (obj->variant) goto stop;
                Obj_DispatchIfVisible(obj);
                x09_HopUpDownTowardParents(obj);
                break;
            case 5:
                if (obj->variant) goto stop;
                Obj_DispatchIfVisible(obj);
                x09_DiveWaveTurnTowardParent(obj);
                break;
            stop:
                obj->state = 3;
                break;
            }
        } else if (obj->variant == 0) {
            /* Shake: byte 0x9F counts down the frames, unkD2 keeps the resting x. */
            Obj_DispatchIfVisible(obj);
            if (((u8 *)obj)[0x9F] == 0) {
                obj->lastAnimIndex = obj->xRef->h.i;
                ((u8 *)obj)[0x9F] = 15;
            } else {
                rnd = Rand() & 3;
                obj->xRef->h.i = (s16)(obj->lastAnimIndex - 2) + rnd;
                if (--((u8 *)obj)[0x9F] == 0) {
                    obj->contactState = 0;
                    obj->xRef->h.i = obj->lastAnimIndex;
                }
            }
        } else {
            goto copy;
        }
        if (obj->variant == 0) {
            /* The word at 0xA8 points to a record whose halfword at +4 is a hit kind. */
            if (*(u16 *)(*(u8 **)&obj->padA8 + 4) == 0x102 && obj->substate != 2) {
                obj->state = 1;
                obj->substate = 2;
                obj->substate2 = 0;
            }
            if (obj->eventFlag == 1) {
                obj->state = 2;
                obj->substate = 4;
                obj->substate2 = 0;
                obj->active = 3;
            }
        } else {
        copy:
            if (obj->state != 3) {
                obj->state = obj->parent->state;
            }
            obj->substate = obj->parent->substate;
            obj->substate2 = obj->parent->substate2;
        }
        obj->wallFlags = 0;
        break;
    case 2:
        obj->scriptControl = 0;
        if (g_DepthLayerCur == 0x20) {
            break;
        }
        if (obj->eventFlag == 1 && (u8)(obj->substate - 4) >= 2) {
            obj->substate = 4;
            obj->substate2 = 0;
        }
        switch (obj->substate) {
        case 0:
            if (obj->variant) goto stop2;
            Obj_DispatchIfVisible(obj);
            x09_LungeForwardRecoilOnContact(obj);
            break;
        case 1:
            if (obj->variant) goto stop2;
            Obj_DispatchIfVisible(obj);
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                *(s16 *)&obj->actionId = 0;
                obj->anim = x09_motionAnimF;
                obj->depth = g_Player.depth + 1;
                obj->drawMode = 0;
                obj->rot = 0;
                Anim_ReloadCountdown(obj);
                obj->active = 2;
                Sound_PlayGetChannel(0x9C);
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 2:
            if (obj->variant) goto stop2;
            Obj_DispatchIfVisible(obj);
            x09_RollGroundSpinningTurnWalls(obj);
            break;
        case 4:
            if (obj->variant) goto stop2;
            Obj_DispatchIfVisible(obj);
            x09_DriftInReleasedReturnIdle(obj);
            break;
        case 5:
            if (obj->variant) goto stop2;
            Obj_DispatchIfVisible(obj);
            x09_KnockedBounceOffWallsFloor(obj);
            break;
        stop2:
            obj->state = 3;
            break;
        }
        obj->wallFlags = 0;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x09_motionAnimsA[];

/* Move a sprite upward while its sideways speed falls to zero, then expire it. */
void x09_MoveSpriteUpwardSidewaysSpeed(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->tpage = 11;
        obj->renderFlags = 0x81;
        obj->clut = GetClut(288, 495);
        obj->model = sp_TexSlots[8];
        obj->anim = x09_motionAnimsA[0];
        obj->drawMode = 2;
        obj->boxHalfW = 2;
        obj->boxW = 4;
        obj->boxHalfH = 8;
        obj->boxH = 12;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate++;
            obj->velY = 128;
            obj->velX = 256;
            obj->velX2 = 8;
            obj->timer = 60;
            break;
        case 1:
            obj->y.w += obj->velY << 8;
            if (obj->subtype == 0) {
                obj->xRef->w += obj->velX << 8;
                obj->rot -= 2;
            } else {
                obj->xRef->w -= obj->velX << 8;
                obj->rot += 2;
            }
            obj->velX -= obj->velX2;
            if (obj->velX == 0) {
                obj->velY = 384;
                obj->substate++;
            }
            obj->timer--;
            break;
        case 2:
            obj->y.w += obj->velY << 8;
            if (--obj->timer == -1) obj->state = 3;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SAnimSet x09_animSets[];

/* Select the animation and its starting frame. */
void x09_SelectAnimStartingFrame(Obj *obj, s16 animation, s16 frame) {
    obj->anim = x09_animSets[obj->subtype].anims[animation];
    Anim_Step(obj, frame);
}

/* Start the animation and move left until the object becomes inactive. */
void x09_StartAnimMoveLeftObj(Obj *obj) {
    Fix32 *x;
    u8 subtype;
    u8 phase;
    s32 dx;
    s32 dy;

    switch (obj->substate2) {
    case 0:
        subtype = obj->subtype;
        obj->dirFlags = 1;
        obj->anim = x09_animSets[subtype].anims[24];
        Anim_ReloadCountdown(obj);
        phase = obj->substate2;
        obj->velX2 = -256;
        obj->velY2 = 0;
        obj->substate2 = phase + 1;
        /* Fall through. */
    case 1:
        Anim_Tick(obj);
        x = obj->xRef;
        dx = obj->velX2 * 256;
        x->w += dx;
        dy = obj->velY2 * 256;
        obj->y.w += dy;
        if (obj->inView == 0) {
            obj->substate2 = 2;
        }
        break;
    case 2:
        obj->state = 2;
        break;
    }
}

extern u8 g_EvTearsFromAFlower;

/* Run the dialogue interaction and restore the object's saved facing. */
void x09_RunDialogInteractRestoreObjs(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            u8 facing;

            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->anim = x09_animSets[obj->subtype].anims[32];
            Anim_Step(obj, 0);
            facing = obj->onFlaggedCell;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = facing & 1;
            if (!g_EvTearsFromAFlower) {
                obj->parent = Text_CreateDefault(2, 6, &pos);
            } else {
                obj->parent = Text_CreateDefault(2, 7, &pos);
            }
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x09_animSets[obj->subtype].anims[24];
            Anim_ReloadCountdown(obj);
            /* Set the default delay before the progress flag is read. */
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvTearsFromAFlower) {
                Audio_StartUncachedEntry(0x28, 0, 0);
                obj->timer = 200;
            }
            g_PlayerMoveSpeed = 0;
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9: {
        s16 facing;

        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

extern u8 g_EvTearsFromAFlower;

/* Move the sprite between its patrol bounds and advance on contact. */
void x09_Patrol(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 1;
        obj->anim = x09_animSets[subtype].anims[24];
        Anim_ReloadCountdown(obj);
        state = obj->substate2;
        obj->velX2 = -256;
        obj->velY2 = 0;
        obj->substate2 = state + 1;
        /* Fall through. */
    }
    case 1: {
        Fix32 *position;

        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += 0x60000;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        position = obj->xRef;
        obj->hitFlag = 0;
        if (position->h.i < 1800) {
            obj->substate2 = 2;
        }
        break;
    }
    case 2: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 0;
        obj->anim = x09_animSets[subtype].anims[24];
        Anim_ReloadCountdown(obj);
        state = obj->substate2;
        obj->velX2 = 256;
        obj->velY2 = 0;
        obj->substate2 = state + 1;
        break;
    }
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += 0x60000;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        if (obj->xRef->h.i > 1920) {
            obj->substate2 = 0;
        }
        break;
    }
    if (obj->onFlaggedCell != 0) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
    if (g_EvTearsFromAFlower == 0xFF && obj->inView == 0) {
        obj->state = 3;
    }
}

/* Push the player back from the sprite's side while near it, and run the walk-in or the patrol and dialogue states. */
void x09_PushPlayerBackSpritesSide(Obj *obj) {
    if (obj->variant == 0) {
        if ((obj->active & 8) && g_GameplayActive && (u16)(obj->y.h.i - g_PlayerY + 0x80) < 0x100) {
            if (obj->dirFlags & 1) {
                if (obj->xRef->h.i - obj->boxHalfW < g_PlayerXRef[1]) {
                    g_PlayerXRef[1] = obj->xRef->h.i - obj->boxHalfW;
                }
            } else {
                if (g_PlayerXRef[1] < obj->xRef->h.i + (obj->boxW - obj->boxHalfW)) {
                    g_PlayerXRef[1] = obj->xRef->h.i + (obj->boxW - obj->boxHalfW);
                }
            }
        }
        switch (obj->substate) {
        case 0:
            Anim_Tick(obj);
            break;
        case 1:
            switch (obj->substate2) {
            case 0: {
                u8 subtype = obj->subtype;
                u8 state;

                obj->dirFlags = 1;
                obj->anim = x09_animSets[subtype].anims[24];
                Anim_ReloadCountdown(obj);
                state = obj->substate2;
                obj->velX2 = -256;
                obj->velY2 = 0;
                obj->substate2 = state + 1;
                /* Fall through. */
            }
            case 1: {
                Fix32 *position;
                s32 dx;
                s32 dy;

                Anim_Tick(obj);
                position = obj->xRef;
                dx = obj->velX2 * 256;
                position->w += dx;
                dy = obj->velY2 * 256;
                obj->y.w += dy;
                if (obj->inView == 0) {
                    obj->substate2 = 2;
                }
                break;
            }
            case 2:
                obj->state = 2;
                break;
            }
            break;
        }
    } else {
        switch (obj->substate) {
        case 0:
            x09_Patrol(obj);
            break;
        case 1:
            x09_RunDialogInteractRestoreObjs(obj);
            break;
        }
    }
}

extern SBoxAttr x09_objBoxes[];

/* Initialize collision bounds, model and animation from the subtype table. */
void x09_InitCollBoundsModelAnim(Obj *obj) {
    obj->boxHalfW = x09_objBoxes[obj->subtype].box[0];
    obj->boxW = x09_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = x09_objBoxes[obj->subtype].box[2];
    obj->boxH = x09_objBoxes[obj->subtype].box[3];
    obj->tpage = x09_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[x09_objBoxes[obj->subtype].idx];
    obj->anim = x09_objBoxes[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->active = 10;
    obj->renderFlags = 1;
    obj->clut = 0x7C12;
    obj->rot = 0;
    obj->drawMode = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}
void x09_PushPlayerBackSpritesSide(Obj *);

/* Initialize, update, advance, or release the object. */
void x09_InitUpdateAdvanceReleaseObj(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        x09_InitCollBoundsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x09_PushPlayerBackSpritesSide(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x09_motionAnimA, *x09_motionAnimO;

/* Wait for the player in range, then run the grab cutscene that carries the player away. */
void x09_WaitPlayerInRangeRun(Obj *obj) {
    Obj *player = &g_Player;
    u32 model;
    void *anim;

    switch (obj->state) {
    case 0:
        if (g_EvICantSwim == 0 || g_PlayerX < 0x280) {
            obj->state = 3;
            break;
        }
#ifdef VERSION_JP
        {
            register u32 model_jp asm("a1") = sp_AuxSpriteModel2;
            register void *anim_jp asm("v1") = x09_motionAnimA;

            obj->tpage = 13;
            obj->renderFlags = 1;
            obj->clut = 0x7809;
            obj->drawMode = 2;
            obj->depth = 5;
            obj->dirFlags = 1;
            obj->boxHalfW = 16;
            obj->boxW = 32;
            obj->boxHalfH = 24;
            obj->boxH = 48;
            obj->onFlaggedCell = 0;
            obj->active = 3;
            obj->model = model_jp;
            obj->anim = anim_jp;
        }
#else
        model = sp_AuxSpriteModel2;
        anim = x09_motionAnimA;
        obj->tpage = 13;
        obj->drawMode = 2;
        obj->depth = 5;
        obj->dirFlags = 1;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 24;
        obj->boxH = 48;
        obj->renderFlags = 0;
        obj->onFlaggedCell = 0;
        obj->active = 3;
        obj->model = model;
        obj->anim = anim;
#endif
        Anim_ReloadCountdown(obj);
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        obj->inView = 1;
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (player->x.h.i < obj->x.h.i + 16) {
                player->x.h.i = obj->x.h.i + 16;
            }
            if (obj->onFlaggedCell) {
                obj->onFlaggedCell = 0;
                player->state = 5;
                player->substate = 0;
                player->substate2 = 0;
                g_InputLocked = 1;
                obj->anim = x09_motionAnimO;
                Anim_ReloadCountdown(obj);
                obj->parent = Text_CreateAtPos(3, 1, 100, 156);
                obj->substate++;
            }
            break;
        case 1:
            if (obj->parent->state >= 2) {
                obj->parent->state++;
                player->dirFlags = 1;
                g_PlayerWork[9] = 5;
                player->groundState = 1;
                player->velX2 = -0x400;
                player->state = 6;
                player->hitFlag = 0;
                player->moveSpeed = 0;
                player->velX = 0;
                player->velY = 0;
                player->velY2 = 0;
                player->substate = 4;
                player->substate2 = 0;
                obj->timer2 = 30;
                obj->substate++;
            }
            break;
        case 2:
            if (--obj->timer2 == 0) {
                obj->velX2 = -0x200;
                obj->velY2 = -0x180;
                obj->dirFlags = 0;
                obj->timer2 = 50;
                obj->substate++;
            }
            break;
        case 3:
            obj->x.w += obj->velX2 << 8;
            obj->y.w += obj->velY2 << 8;
            if (obj->velY2 < 0x100) {
                obj->velY2 += 16;
            }
            if (--obj->timer2 == 0) {
                obj->substate++;
            }
            break;
        case 4:
            obj->x.h.i = player->x.h.i + 32;
            obj->y.h.i = player->y.h.i - 8;
            if (player->state == 6) {
                obj->substate++;
            }
            break;
        case 5:
            if (player->x.h.i < 0xEE) {
                obj->state++;
            }
            break;
        }
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Enter state 1 and clear both substates. */
void x09_EnterState1ClearSubstates(Obj *obj) {
    obj->state = 1;
    obj->substate = 0;
    obj->substate2 = 0;
}

extern u8 g_PlayerHitFlag;

/* Start the area event, then move the player along X and Z. */
void x09_StartAreaEventMovePlayer(Obj *obj) {
    u16 *flags;
    u8 *active;

    switch (obj->substate) {
    case 0:
        flags = &g_PlayerDirFlags;
        g_EventLocked = 1;
        g_InputLocked = 1;
        *flags = 1;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_PlayerInView = 1;
        common_StartAnimAtFrame((u8 *)flags - 0x2E, 2, 0);
        g_PlayerHitFlag = 0;
        g_Player.depth = -8;
        obj->substate++;
        /* fall through */
    case 1:
        active = &g_PlayerHitFlag;
        if (*active) {
            g_PlayerState = 5;
            g_PlayerSubstate = 100;
            g_PlayerSubstate2 = 0;
            g_PlayerY = -464;
            common_StartAnimAtFrame(active - 0x69, 2, 0);
            obj->substate++;
        }
        break;
    case 2:
        *(s32 *)g_PlayerXRef -= 65536;
        if (g_PlayerXRef[1] < 4200) {
            g_PlayerXRef[1] = 4200;
            common_StartAnimAtFrame(&g_Player, 44, 0);
            obj->substate++;
        }
        break;
    case 3:
        *(s32 *)g_PlayerZRef -= 65536;
        break;
    }
}

/* Check player mode and position before starting the area event. */
s32 x09_CheckPlayerModePosStarting(void) {
    if (g_GameplayActive == 0 || g_GameState.paused != 0) {
        goto fail;
    }
    if (g_PlayerHitFlag == 0 && g_PlayerAltClutFlag == 0) {
        goto fail;
    }
    if ((u32)((u16)g_PlayerXRef[1] - 0x1034) >= 200) {
        goto fail;
    }
    if (g_PlayerY < -464) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

/* Set the object state to 3. */
void x09_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Start the area event when the player meets its conditions, or finish the task. */
void x09_StartAreaEventPlayerMeets(Obj *obj) {
    s32 valid;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        if (g_GameplayActive == 0 || g_GameState.paused != 0) {
            goto fail;
        }
        if (g_PlayerHitFlag == 0 && g_PlayerAltClutFlag == 0) {
            goto fail;
        }
        if ((u32)((u16)g_PlayerXRef[1] - 0x1034) >= 200) {
            goto fail;
        }
        if (g_PlayerY < -464) {
            goto fail;
        }
        valid = 1;
        goto check;
fail:
        valid = 0;
check:
        if (valid) {
            x09_StartAreaEventMovePlayer(obj);
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

typedef struct {
    s16 flags;
    u16 unk2;
    u16 animation;
    s16 unk6, unk8, unkA, unkC;
    u16 unkE;
    s16 unk10;
    s16 x, y, z;
    s16 subtype, variant;
} X09Spawn;

extern X09Spawn x09_spawnEntries[];
extern u8 g_EvWorldsGreatestPout;

/* Spawn the area list and set each registered actor's state from progress flags. */
void x09_SpawnAreaListSetRegistered(Obj *parent) {
    X09Spawn *entry;
    Obj *obj;
    s16 i;
    u8 *flags;
    s32 active;
    s32 end;

    i = 0;
    entry = x09_spawnEntries;
    if (entry->flags == 0xFF) return;
    active = 3;
    end = 0xFF;
    flags = &g_EvTearsFromAFlower;
    for (; entry->flags != end; entry = &x09_spawnEntries[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            Obj *child = Actor_AllocProp();
            if (child != NULL) {
                child->active = 1;
                child->type = OBJ_PROP_UNUSED_1A;
                child->drawMode = 0x10;
                child->dirFlags = entry->unk2;
                child->subtype = entry->subtype;
                child->variant = entry->variant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj != NULL) {
                /* Keep this comparison constant inside the loop. Otherwise GCC hoists it into s5. */
                register s32 one __asm__("v0");

                obj->active = active;
                obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                obj->drawMode = 0;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->animation;
                obj->workB = entry->unk10;
                obj->workC = entry->unkE;
                obj->animIndex = entry->unk6;
                obj->animStartFrame = entry->unk8;
                obj->limitX = entry->unkA;
                obj->limitY = entry->unkC;
                obj->parent = parent;
                g_ScriptObjSlots[i] = obj;
                if (!obj->workC && g_EvWorldsGreatestPout == end) obj->state = 2;
                one = 1;
                if (obj->workC == one) {
                    if (flags[0] == end) obj->state = active;
                    if (flags[-2] != end) obj->state = active;
                }
            }
        }
    }
}

extern u8 g_EvWorldsGreatestSmile;

/* Cutscene: freeze the player, spawn effects (Text_CreateDefault) and play the first slot's animations by story flags, then release the player. */
void x09_CutsceneFreezePlayerSpawnEffects(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    SPos pos;
    u8 state;

    switch (obj->substate2) {
    case 0:
        if (g_EvWorldsGreatestPout == 0xFF) {
            obj->state = 3;
        }
        obj->substate2++;
        break;
    case 1:
        if (first->onFlaggedCell == 0) {
            break;
        }
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_Player.state = 5;
        g_Player.substate = 100;
        g_Player.substate2 = 0;
#ifndef VERSION_JP
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
#endif
        obj->substate2++;
        if (g_EvWorldsGreatestSmile == 1 && g_MushroomEffect == 1) {
            Sound_PlayGetChannel(0x20);
            common_SetHudAnimAndLatch(&g_Player, 0x28, 0);
            obj->clut = 120;
            obj->substate2 = 4;
        }
        if (g_EvWorldsGreatestSmile == 0xFF) {
            obj->substate2 = 6;
            if (g_EvWorldsGreatestPout == 1 && g_MushroomEffect == 2) {
                Sound_Play(0x25, 0x28);
                common_SetHudAnimAndLatch(&g_Player, 0x29, 0);
                obj->clut = 120;
                obj->substate2 = 8;
            }
        }
        break;
    case 2:
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 0, &pos);
        x09_SelectAnimStartingFrame(first, 0x20, 0);
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
        obj->substate2++;
        break;
    case 3:
        if (first->parent->state != 2) {
            break;
        }
        first->parent->state = 3;
        /* Volatile keeps this store ahead of the flag test. */
        *(volatile s16 *)&obj->clut = 1;
        if (g_EvWorldsGreatestSmile == 0) {
#ifdef VERSION_JP
            obj->clut = 200;
#else
            obj->clut = 250;
#endif
            Audio_StartUncachedEntry(0xAF, 0, 0);
        }
        obj->substate2 = 20;
        if (g_MushroomEffect == 1) {
            Sound_PlayGetChannel(0x20);
            common_SetHudAnimAndLatch(&g_Player, 0x28, 0);
            obj->clut = 200;
            obj->substate2 = 18;
        }
        x09_SelectAnimStartingFrame(first, 0x14, 0);
        break;
    case 4:
        if (--obj->clut > 0) {
            break;
        }
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 1, &pos);
        x09_SelectAnimStartingFrame(first, 0x20, 0);
        obj->substate2++;
        break;
    case 5:
        if (first->parent->state != 2) {
            break;
        }
        first->parent->state = 3;
        Audio_InvalidateAndRestart(0xAF, 0);
#ifdef VERSION_JP
        obj->clut = 200;
#else
        obj->clut = 300;
#endif
        obj->substate2 = 20;
        x09_SelectAnimStartingFrame(first, 0x14, 0);
        break;
    case 6:
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 2, &pos);
        x09_SelectAnimStartingFrame(first, 0x20, 0);
        obj->substate2++;
        break;
    case 7:
        state = first->parent->state;
        if (state != 2) {
            break;
        }
        first->parent->state = 3;
        *(volatile s16 *)&obj->clut = 1;
        if (g_EvWorldsGreatestPout == 0) {
#ifdef VERSION_JP
            obj->clut = 200;
#else
            obj->clut = 250;
#endif
            Audio_StartUncachedEntry(0xB0, 0, 0);
        }
        obj->substate2 = 20;
        if (g_MushroomEffect == state) {
            Sound_Play(0x25, 0x28);
            common_SetHudAnimAndLatch(&g_Player, 0x29, 0);
            obj->clut = 200;
            obj->substate2 = 19;
        }
        x09_SelectAnimStartingFrame(first, 0x14, 0);
        break;
    case 8:
        if (--obj->clut > 0) {
            break;
        }
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 3, &pos);
        obj->substate2++;
        x09_SelectAnimStartingFrame(first, 0x20, 0);
        break;
    case 9:
        if (first->parent->state != 2) {
            break;
        }
        first->parent->state = 3;
        Audio_InvalidateAndRestart(0xB0, 0);
        obj->clut = 120;
        obj->substate2++;
        x09_SelectAnimStartingFrame(first, 0x14, 0);
        break;
    case 10:
        if (--obj->clut > 0) {
            break;
        }
        first->active = 2;
        first->substate = 1;
        first->substate2 = 0;
        obj->clut = 80;
        obj->substate2++;
        break;
    case 11:
        if (--obj->clut > 0) {
            break;
        }
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 4, &pos);
        first->dirFlags = 0;
        first->substate = 0;
        first->substate2 = 0;
        x09_SelectAnimStartingFrame(first, 0x20, 0);
        obj->substate2++;
        break;
    case 12:
        if (first->parent->state != 2) {
            break;
        }
        first->parent->state = 3;
        obj->clut = 200;
        first->substate = 1;
        first->substate2 = 0;
        obj->substate2++;
        break;
    case 13:
        if (--obj->clut > 0) {
            break;
        }
        obj->clut = 1;
        obj->substate2 = 20;
        break;
    case 18:
        if (--obj->clut > 0) {
            break;
        }
#ifndef VERSION_JP
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
        obj->clut = 100;
#endif
        obj->substate2 = 4;
        break;
    case 19:
        if (--obj->clut > 0) {
            break;
        }
#ifndef VERSION_JP
        common_SetHudAnimAndLatch(&g_Player, 0, 0);
        obj->clut = 100;
#endif
        obj->substate2 = 8;
        break;
    case 20:
        if (--obj->clut > 0) {
            break;
        }
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_HudHidden = 0;
        g_PlayerMoveSpeed = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        first->onFlaggedCell = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 21:
        g_PlayerDirFlags = first->xRef->h.i < g_PlayerXRef[1];
        if (first->inView == 0) {
            g_Player.state = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            g_PlayerMoveSpeed = 0;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            first->state = 3;
            obj->state = 3;
        }
        break;
    }
}

void x09_CutsceneFreezePlayerSpawnEffects(Obj *obj);

/* Run the object update. */
void x09_RunObjUpdate(Obj *obj) {
    x09_CutsceneFreezePlayerSpawnEffects(obj);
}

/* Set the object state to 3. */
void x09_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize, update, close, or release the object according to its state. */
void x09_InitUpdateCloseReleaseObj(Obj *obj) {
    switch (obj->state) {
    case 0:
        x09_SpawnAreaListSetRegistered(obj);
        obj->state++;
        break;
    case 1:
        x09_CutsceneFreezePlayerSpawnEffects(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
