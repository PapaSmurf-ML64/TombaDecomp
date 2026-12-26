#include "common.h"

s16 Coll_ProbeSideB(u8 *, s16, s16);
extern void *x04_actorAnimsB[];
extern u16 x04_randActionTable[];

extern Pair16 g_MoveTableBounceA[], g_MoveTableBounceM[];
extern s16 x04_randStateTable[];

/* Ascend, patrol around the starting position, then approach the saved landing point. */
void x04_AscendPatrolStartingPosApproach(Obj *obj) {
    SVec2 from, to;
    s16 offset, range;
    u16 angle;
    s32 dy;

    switch (obj->substate3) {
    case 0:
        if (obj->animSelect) {
            obj->timer2 = 240;
            *(u16 *)obj->padBC = 1;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
            obj->substate3 = 4;
        } else {
            obj->timer2 = 48;
            obj->animSelect = 1;
            *(u16 *)obj->padBC = 1;
            *(u16 *)((u8 *)obj + 0xAC) = 22;
            obj->anim = x04_actorAnimsB[22];
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceA;
            obj->substate3++;
        }
        break;
    case 1:
        if (!--obj->timer2) {
            *(u16 *)obj->padBC = 1;
            obj->velX = 0;
            obj->velY = 0;
#ifndef VERSION_JP
            obj->timer2 = 0;
#endif
            *(u16 *)((u8 *)obj + 0xAC) = 23;
            obj->anim = x04_actorAnimsB[23];
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        break;
    case 2:
        obj->y.w += obj->velY * 256;
        obj->velY -= 16;
#ifndef VERSION_JP
        obj->timer2++;
#endif
        if (obj->velY <= -512 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i - 24)) {
            *(u16 *)obj->padBC = 1;
            obj->substate3++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        break;
    case 3:
        obj->y.w += obj->velY * 256;
        obj->velY += 16;
#ifndef VERSION_JP
        obj->timer2++;
#endif
        if (obj->velY >= 0 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i - 24)) {
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
            *(u16 *)obj->padBC = 1;
#ifdef VERSION_JP
            obj->timer2 = 240;
#else
            obj->timer2 = 240 - obj->timer2 % 40;
#endif
            obj->substate3++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        break;
    case 4:
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 56;
#ifdef VERSION_JP
            *(u16 *)&obj->auxParamB ^= 1;
#endif
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        if (!--obj->timer2) {
            obj->timer = 240;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
            if (obj->clut2 < obj->xRef->h.i) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
#endif
            obj->substate3 = 9;
        }
        if (obj->timer2 == 180 || obj->timer2 == 60) {
            s16 near;
            s32 dy, trigger;

            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (s16)(Rand() & 15) < 12) {
                    near = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (s16)(Rand() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
#ifdef VERSION_JP
                obj->originX = obj->x.w;
                obj->originY = obj->y.w;
                *(volatile s32 *)&obj->originZ = obj->z.w;
#else
                obj->originX = obj->x.h.i;
                obj->originY = obj->y.h.i;
                obj->originZ = obj->z.h.i;
#endif
                switch (x04_randStateTable[Rand() & 15]) {
                case 0:
                    obj->dirFlags = 1;
                    obj->workC = (Rand() & 1) * 32 + 32;
                    *(u16 *)obj->padBC = 56;
                    obj->moveTable = g_MoveTableBounceC;
                    *(u16 *)((u8 *)obj + 0xAC) = 6;
                    obj->anim = x04_actorAnimsB[6];
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 180;
                    obj->substate3++;
                    break;
                case 1:
                    obj->dirFlags = 0;
                    obj->workC = (Rand() & 1) * 32 + 32;
                    *(u16 *)obj->padBC = 56;
                    obj->moveTable = g_MoveTableBounceC;
                    *(u16 *)((u8 *)obj + 0xAC) = 6;
                    obj->anim = x04_actorAnimsB[6];
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 180;
                    obj->substate3++;
                    break;
                case 2:
                    break;
                }
            }
        }
        break;
    case 5: {
#ifdef VERSION_JP
        offset = obj->dirFlags ? -32 : 32;
        range = ((obj->xRef->w - obj->originX) >> 16) + obj->workC;
        if (!--obj->timer2 || (u16)range > obj->workC * 2 ||
            Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 24)) {
            obj->timer2 = 40;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
#else
        u16 current;
        s32 start;
        u16 radius;

        /* Loading the radius on each axis path keeps one shared subtraction. */
        offset = obj->dirFlags ? -32 : 32;
        if (*(s16 *)&sp_FadeTarget) {
            start = obj->originZ;
            current = obj->z.h.i;
            radius = obj->workC;
        } else {
            start = obj->originX;
            current = obj->x.h.i;
            radius = obj->workC;
        }
        range = radius + (current - start);
        if (!--obj->timer2 || (u16)range < obj->workC * 2 ||
            *(u16 *)&obj->padBF[1] != *(s16 *)&sp_FadeTarget ||
            Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 24)) {
            obj->timer2 = 40;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
            obj->substate3++;
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
#endif
        break;
    }
    case 6:
        if (!--obj->timer2) {
            obj->timer2 = 120;
            *(u16 *)obj->padBC = 1;
            obj->moveTable = g_MoveTableBounceM;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
            *(u16 *)&obj->auxParamB = 0;
#endif
            obj->substate3++;
        }
        break;
    case 7:
        if (!--obj->timer2) {
            s16 near;
            s32 dy, trigger;

            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (s16)(Rand() & 15) < 12) {
                    near = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (s16)(Rand() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
                obj->moveTable = g_MoveTableBounceC;
                obj->dirFlags ^= 1;
                *(u16 *)((u8 *)obj + 0xAC) = 6;
                obj->anim = x04_actorAnimsB[6];
                Anim_ReloadCountdown(obj);
                obj->substate3++;
            }
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            *(u16 *)&obj->auxParamB ^= 1;
            *(u16 *)((u8 *)obj + 0xAC) = 7;
            obj->anim = x04_actorAnimsB[7];
            Anim_ReloadCountdown(obj);
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        Obj_MoveYByTable(obj, *(u16 *)&obj->auxParamB);
        break;
    case 8: {
        s16 dx;

        offset = obj->dirFlags ? -32 : 32;
#ifdef VERSION_JP
        dx = (obj->x.w - obj->originX) >> 16;
#else
        if (*(s16 *)&sp_FadeTarget) {
            dx = obj->z.h.i - obj->originZ;
        } else {
            dx = obj->x.h.i - obj->originX;
        }
#endif
        range = dx + 4;
        if ((u16)range < 8 || Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 24)) {
            obj->timer2 = 60;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
            Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
            if (obj->clut2 < obj->xRef->h.i) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
#endif
            obj->substate3++;
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        break;
    }
    case 9: {
#ifdef VERSION_JP
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = obj->clut2;
        to.y = *(u16 *)&obj->auxParamA - 56;
        if (from.x > to.x) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        angle = (Math_AngleBetween(from, to) + 256) & 0xF8;
        obj->xRef->w += Math_CosScale(angle, 512) * 256;
        obj->y.w += Math_SinScale(angle, 512) * 256;
        offset = obj->clut2 - obj->xRef->h.i + 4;
        if ((u16)offset < 8) {
            obj->xRef->h.i = obj->clut2;
            obj->timer = 300;
            obj->substate3++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
#else
        s16 dx;

        if (!*(s16 *)&sp_FadeTarget) {
            dx = obj->clut2 - obj->xRef->h.i;
        } else {
            dx = *(u16 *)obj->padC8 - obj->xRef->h.i;
        }
        offset = dx + 8;
        if ((u16)offset < 16) {
            obj->timer = 300;
            obj->substate3++;
        } else {
            from.x = obj->xRef->h.i;
            if (!*(s16 *)&sp_FadeTarget) {
                to.x = obj->clut2;
            } else {
                to.x = *(u16 *)obj->padC8;
            }
            from.y = obj->y.h.i;
            to.y = *(u16 *)&obj->auxParamA - 56;
            if (from.x > to.x) {
                obj->dirFlags = 1;
                obj->xRef->h.i -= 2;
            } else {
                obj->dirFlags = 0;
                obj->xRef->h.i += 2;
            }
            angle = Math_AngleBetween(from, to) + 256;
            obj->y.w += Math_SinScale(angle & 0xF8, 512) * 256;
            if (!--*(u16 *)obj->padBC) {
                *(u16 *)obj->padBC = 40;
                if (*(u16 *)&obj->padC8[2]) {
                    Sound_PlayGetChannel(18);
                }
            }
        }
#endif
        break;
    }
    case 10:
        obj->y.w += ((*(u16 *)&obj->auxParamA << 16) - obj->y.w) >> 6;
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                Sound_PlayGetChannel(18);
            }
        }
        if ((u16)(*(u16 *)&obj->auxParamA - obj->y.h.i + 2) < 4) {
            if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 24))) {
                obj->animSelect = 0;
                obj->substate2 = x04_randActionTable[Rand() & 15];
                obj->substate3 = 0;
                if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                    dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                    if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (u16)dy < 248) {
                        obj->substate2 = 4;
                        obj->substate3 = 0;
                    }
                }
            } else {
                obj->substate2 = 3;
                obj->substate3 = 0;
            }
        } else if (!--obj->timer) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        }
        break;
    }
}

extern void *x04_motionAnimA, *x04_motionAnimB;

/* Restart the animation on a timer and choose the next action by player distance. */
void x04_RestartAnimOnTimerChoose(Obj *obj) {
    s16 near;
    s32 trigger;
    s32 dy;

    switch (obj->substate3) {
    case 0:
        obj->timer = obj->animSelect ? 160 : 200;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* Fall through. */
    case 1:
        if (!--obj->timer2) {
            /* Store the animation number before reading the table. */
            if (!obj->animSelect) {
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                obj->anim = x04_motionAnimA;
                Anim_ReloadCountdown(obj);
                obj->timer2 = 50;
            } else {
                *(u16 *)((u8 *)obj + 0xAC) = 7;
                obj->anim = x04_motionAnimB;
                Anim_ReloadCountdown(obj);
                obj->timer2 = 40;
            }
        }
        if (!--obj->timer) {
            if (obj->xRef2->h.i != g_PlayerZRef[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 64) < 128 && (s16)(Rand() & 15) < 12) {
                    near = 1;
                } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 128) < 256 && (s16)(Rand() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
                u16 action = x04_randActionTable[Rand() & 15];
                obj->substate3 = 0;
                obj->substate2 = action;
            }
        }
        break;
    }
}

/* Rise, accelerate toward the player, then rebound and return to action 3. */
void x04_RiseAccelTowardPlayerRebound(Obj *obj) {
    s32 blocked;
    SVec2 from, to;

    switch (obj->substate3) {
    case 0:
        if (obj->xRef->h.i >= g_PlayerXRef[1]) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        *(u16 *)((u8 *)obj + 0xCC) = obj->dirFlags;
        obj->timer2 = 56;
        *(u16 *)((u8 *)obj + 0xAC) = 20;
        obj->anim = x04_actorAnimsB[20];
        Anim_ReloadCountdown(obj);
        if (*(u16 *)&obj->padC8[2]) {
            Sound_PlayGetChannel(19);
        }
        obj->substate3++;
        break;
    case 1:
        if (!--obj->timer2) {
            obj->velY = -1024;
            obj->timer2 = 56;
            obj->velX = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_actorAnimsB[1];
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
        obj->y.w += obj->velY * 256;
        break;
    case 3:
        if (!--obj->timer2) {
            obj->timer2 = 120;
            obj->workA = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 13;
            obj->anim = x04_actorAnimsB[13];
            Anim_ReloadCountdown(obj);
            from.x = obj->xRef->h.i;
            from.y = obj->y.h.i;
            to.x = g_PlayerXRef[1];
            to.y = g_PlayerY;
            *(u16 *)&obj->groundAttr = Math_AngleBetween(from, to) + 256;
            if (obj->xRef->h.i >= g_PlayerXRef[1]) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            obj->substate3++;
        }
        break;
    case 4:
        obj->xRef->w += Math_CosScale(*(u16 *)&obj->groundAttr & 0xF8, obj->workA) * 256;
        obj->y.w += Math_SinScale(*(u16 *)&obj->groundAttr & 0xF8, obj->workA) * 256;
        if (obj->workA < 1024) {
            obj->workA += 32;
        }
        if (--obj->timer2) {
            if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i + 24) ||
                Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked
#ifndef VERSION_JP
                && *(u16 *)&obj->padBF[1] == *(s16 *)&sp_FadeTarget
#endif
            ) {
                break;
            }
        }
#ifndef VERSION_JP
        if (*(u16 *)&obj->padBF[1] != *(s16 *)&sp_FadeTarget) {
            obj->velX = 0;
        } else
#endif
        if (!obj->dirFlags) {
            obj->velX = 768;
        } else {
            obj->velX = -768;
        }
        obj->velY = -1024;
        obj->timer = 30;
        *(u16 *)((u8 *)obj + 0xAC) = 14;
        obj->anim = x04_actorAnimsB[14];
        Anim_ReloadCountdown(obj);
        obj->substate3++;
        break;
    case 5:
        obj->xRef->w += obj->velX * 256;
        obj->y.w += obj->velY * 256;
        if (--obj->timer) {
#ifdef VERSION_JP
            break;
#else
            if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i + 24) ||
                Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked && *(u16 *)&obj->padBF[1] == *(s16 *)&sp_FadeTarget) {
                break;
            }
#endif
        }
        obj->active = 1;
        obj->timer = 1;
        obj->substate3++;
        break;
    case 6:
        if (--obj->timer) {
#ifdef VERSION_JP
            break;
#else
            if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i + 24) ||
                Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked && *(u16 *)&obj->padBF[1] == *(s16 *)&sp_FadeTarget) {
                break;
            }
#endif
        }
#ifdef VERSION_JP
        if (obj->clut2 < obj->xRef->h.i) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = 1;
        }
#else
        if (!*(s16 *)&sp_FadeTarget) {
            if (obj->clut2 < obj->xRef->h.i) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
        } else {
            if (*(u16 *)obj->padC8 < obj->xRef->h.i) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
        }
#endif
        obj->substate = 0;
        obj->substate2 = 3;
        obj->substate3 = 0;
        obj->animSelect = 1;
        break;
    }
}

extern void *x04_motionAnimC;

/* Initialize the bounds or restart animation 24 in the active substates. */
void x04_InitBoundsRestartAnim24(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->boxHalfW = 20;
        obj->boxW = 40;
        obj->boxHalfH = 0;
        obj->boxH = 20;
        obj->depth = -7;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        Event_SetFlagAndSpawnMarker(2, 6);
        obj->substate2++;
        break;
    /* Explicit idle cases retain the eight-entry switch table. */
    case 1:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 4:
    case 7:
        *(u16 *)((u8 *)obj + 0xAC) = 24;
        obj->anim = x04_motionAnimC;
        Anim_ReloadCountdown(obj);
        break;
    }
}

void x04_StartAnim10SelectNext(Obj *obj);
void x04_RestartAnim46UpdatesAction(Obj *obj);
void x04_RestartAnim1146Updates(Obj *obj);

/* Dispatch the current action and ease toward one of two depths. */
void x04_DispatchActionEaseTowardOne(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        x04_StartAnim10SelectNext(obj);
        if (!Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 24))) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        }
        break;
    case 1:
        x04_RestartAnim46UpdatesAction(obj);
        if (!Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 24))) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        }
        break;
    case 2:
        x04_RestartAnim1146Updates(obj);
        if (!Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 24))) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        }
        break;
    case 3:
        x04_AscendPatrolStartingPosApproach(obj);
        break;
    case 4:
        x04_RestartAnimOnTimerChoose(obj);
        break;
    }
#ifdef VERSION_JP
    if (*(s16 *)&sp_FadeTarget) {
        if (obj->clut2 != obj->xRef2->h.i) {
            obj->xRef2->h.i += (obj->clut2 - obj->xRef2->h.i) >> 4;
        }
    } else {
        if (*(u16 *)obj->padC8 != obj->xRef2->h.i) {
            obj->xRef2->h.i += (*(u16 *)obj->padC8 - obj->xRef2->h.i) >> 4;
        }
    }
#else
    if (!*(s16 *)&sp_FadeTarget) {
        u16 target = *(u16 *)obj->padC8;
        s32 step;

        if (target != obj->xRef2->h.i) {
            step = (target - obj->xRef2->h.i) >> 4;
            if ((u32)(step + 1) < 3) {
                obj->xRef2->h.i = target;
            } else {
                obj->xRef2->h.i += step;
            }
        }
    } else {
        u16 target = obj->clut2;
        s32 step;

        if (target != obj->xRef2->h.i) {
            step = (target - obj->xRef2->h.i) >> 4;
            if ((u32)(step + 1) < 3) {
                obj->xRef2->h.i = target;
            } else {
                obj->xRef2->h.i += step;
            }
        }
    }
#endif
}

extern Pair16 g_MoveTableBounceN[];
s32 x04_UseDepthRange90540(Obj *);

/* Initialize the actor and dispatch patrol, attack, reaction and falling states. */
void x04_InitActorDispatchPatrolAttack(Obj *obj) {
    s32 dx;
    s32 model;
    u16 x, y, z, axis;
    s32 offset;

    switch (obj->state) {
    case 0:
        obj->health = 4;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 10;
        obj->boxH = 30;
        obj->active = 1;
        obj->tpage = 1;
        obj->renderFlags = 1;
        obj->clut = GetClut(224, 496);
        obj->drawMode = 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        *(u16 *)((u8 *)obj + 0xAC) = 21;
        obj->anim = x04_actorAnimsB[21];
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        model = sp_ExtraSpriteModels[0];
        obj->moveTable = g_MoveTableBounceA;
        obj->depth = -9;
        obj->state++;
        obj->timer = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
        obj->animSelect = 0;
        obj->model = model;
        obj->clut2 = obj->xRef->h.i;
        *(u16 *)&obj->auxParamA = obj->y.h.i;
        *(u16 *)obj->padC8 = obj->xRef2->h.i;
        *(u16 *)&obj->padC8[2] = 0;
        obj->scale = 4096;
#else
        model = sp_ExtraSpriteModels[0];
        y = obj->y.h.i;
        z = obj->z.h.i;
        /* The byte-pointer casts keep the motion table and scale stores in order. */
        *(void **)(u8 *)&obj->moveTable = g_MoveTableBounceA;
        obj->depth = -9;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
        obj->state++;
        axis = sp_FadeTarget;
        x = obj->x.h.i;
        obj->timer = 1;
        obj->animSelect = 0;
        *(u16 *)&obj->padC8[2] = 0;
        *(s32 *)(u8 *)&obj->scale = 4096;
        obj->model = model;
        obj->clut2 = x;
        *(u16 *)&obj->auxParamA = y;
        *(u16 *)obj->padC8 = z;
        *(u16 *)&obj->padBF[1] = axis;
#endif
        break;
    case 1:
        if (g_EventLocked) {
            x04_UseDepthRange90540(obj);
            break;
        }
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                x04_DispatchActionEaseTowardOne(obj);
                break;
            case 1:
                x04_RiseAccelTowardPlayerRebound(obj);
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->lastAnimIndex = obj->xRef->h.i;
            obj->pad9F[0] = 15;
        } else {
            dx = Rand() & 3;
            obj->xRef->h.i = (s16)(obj->lastAnimIndex - 2) + dx;
            if (!--obj->pad9F[0]) {
                obj->contactState = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        if (x04_UseDepthRange90540(obj)) {
            Anim_Tick(obj);
            *(u16 *)&obj->padC8[2] = 1;
        } else {
            *(u16 *)&obj->padC8[2] = 0;
        }
        if (g_PlayerZRef[1] >= obj->xRef2->h.i) {
            obj->clut = GetClut(224, 496);
        } else {
            obj->clut = GetClut(224, 498);
        }
#ifndef VERSION_JP
        *(u16 *)&obj->padBF[1] = sp_FadeTarget;
#endif
        break;
    case 2:
        if (g_EventLocked) {
            x04_UseDepthRange90540(obj);
            break;
        }
        switch (obj->substate) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->timer = 120;
                obj->timer2 = 1;
                *(u16 *)((u8 *)obj + 0xAC) = 16;
                obj->anim = x04_actorAnimsB[16];
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceN;
                obj->substate2++;
                break;
            case 1:
                if (!--obj->timer) {
                    *(u16 *)((u8 *)obj + 0xAC) = 23;
                    obj->anim = x04_actorAnimsB[23];
                    Anim_ReloadCountdown(obj);
                    obj->substate2++;
                }
                offset = obj->dirFlags ? -16 : 16;
                if (!Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i + 24)) {
                    Obj_MoveByTable(obj, 0);
                    obj->timer2++;
                }
                break;
            case 2:
                if (obj->animSelect) {
                    if (!--obj->timer2) {
                        obj->active = 1;
                        obj->state = 1;
                        obj->substate = 0;
                        obj->substate2 = 3;
                        obj->substate3 = 0;
                    }
                    Obj_MoveByTable(obj, 1);
                } else if (!--obj->timer2) {
                    obj->active = 1;
                    obj->state = 1;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    obj->substate3 = 0;
                }
                break;
            }
            if (x04_UseDepthRange90540(obj)) {
                Anim_Tick(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 1:
            x04_InitBoundsRestartAnim24(obj);
            if (x04_UseDepthRange90540(obj)) {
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
                obj->velY = -1024;
                obj->moveTable = g_MoveTableBounceA;
                obj->substate2++;
                *(u16 *)((u8 *)obj + 0xAC) = 24;
                obj->anim = x04_actorAnimsB[24];
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                Obj_MoveXByTable(obj, (u16)(1 - obj->dirFlags));
                obj->velY += 64;
                if (obj->velY > 1024) {
                    obj->velY = 1024;
                }
                obj->y.w += obj->velY * 256;
                break;
            }
            if (obj->dirFlags & 1) {
                obj->rot = (obj->rot + 20) & 255;
            } else {
                obj->rot = (obj->rot - 20) & 255;
            }
            if (!x04_UseDepthRange90540(obj)) {
                obj->state = 3;
            }
            Anim_Tick(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Read the selected progress flag bit (flag IDs are nonnegative). */
s32 x04_GetProgressBit(s32 flag) {
    s32 index = flag / 8;
    s32 shift = flag % 8;
    return g_FlowerCollectBits[index] & (1U << shift);
}

/* Set the selected progress bit in the flag table. */
void x04_SetProgressBit(s32 flag) {
    s32 index = flag / 8 + 0x58;
    s32 shift = flag % 8;
    g_EventFlags2[index] = g_EventFlags2[index] | (1U << shift);
}
