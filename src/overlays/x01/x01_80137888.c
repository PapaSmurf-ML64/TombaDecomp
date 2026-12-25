#include "common.h"

extern s16 x01_spawnPositions[][3];
extern void *x01_actorAnimsB[];

/* Probably: update the falling and turning platform and carry the player on contact. */
void x01_UpdateFallingTurningPlatCarry(Obj *obj) {
    u8 state = obj->state;
    s32 angle, dx, dy;
    s32 z, resetZ;
    /* Keep the first animation load ahead of the rotation stores. */
    register void *animation asm("v0");
    void *resetAnimation;

    switch (state) {
    case 0:
        obj->active = 2;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->brightness = 1;
        obj->x.w = x01_spawnPositions[obj->variant][2] * 65536;
        obj->y.w = x01_spawnPositions[obj->variant][1] * 65536;
        z = x01_spawnPositions[obj->variant][0];
        obj->tpage = 7;
        obj->depth = -9;
        obj->renderFlags = 128;
        animation = x01_actorAnimsB[0];
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->z.w = z * 65536;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        obj->timer = (Rand() & 0xFF) + 1;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (--obj->timer == 0) {
                obj->anim = x01_actorAnimsB[1];
                Anim_ReloadCountdown(obj);
                obj->scriptControl = 0;
                obj->active = 1;
                obj->substate++;
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->anim = x01_actorAnimsB[5];
                obj->y.h.i += 24;
                Anim_ReloadCountdown(obj);
                obj->velY2 = 0;
                obj->rot = 0;
                obj->substate++;
            }
            break;
        case 2:
            if (obj->velY2 < 0x600) {
                obj->velY2 += 32;
            }
            Obj_ApplyVelY2(obj);
            if (obj->scriptControl && !g_Player.hitFlag && g_PlayerActionId < 2 &&
                g_Player.groundState && (u32)(g_PlayerContactState - 5) >= 2) {
                g_PlayerY32 += obj->velY2 * 256;
            }
            if (obj->hitFlag) {
                obj->anim = x01_actorAnimsB[2];
                Anim_ReloadCountdown(obj);
                obj->hitFlag = 0;
                obj->substate++;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                obj->rot = 0;
                obj->active = 2;
                obj->anim = x01_actorAnimsB[6];
                Anim_ReloadCountdown(obj);
                obj->velY2 = 0;
                obj->substate = 6;
            }
            break;
        case 3:
            if (obj->hitFlag) {
                obj->hitFlag = 0;
                if (((obj->rot + 64) & 0xFF) > 128U) {
                    obj->anim = x01_actorAnimsB[4];
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 4;
                    obj->substate++;
                }
                angle = (obj->rot + 4) & 0x7F;
                if ((u32)angle < 8) {
                    if (obj->scriptControl) {
                        if (Anim_Tick(obj)) {
                            obj->anim = x01_actorAnimsB[9];
                            Anim_ReloadCountdown(obj);
                        }
                    } else {
                        obj->anim = x01_actorAnimsB[2];
                    }
                } else {
                    angle = obj->rot;
                    if (angle < 128) {
                        angle += 128;
                        obj->dirFlags = 1;
                    } else {
                        obj->dirFlags = 0;
                    }
                    angle &= 255;
                    dx = -Math_SinScale((obj->rot * 2) & 0x7E, 0x300);
                    dy = -Math_SinScale(obj->rot & 0x7F, 0x400);
                    obj->xRef->w += (g_CosTable256[angle] * dx) >> 4;
                    obj->y.w += (g_SinTable256[angle] * dy) >> 4;
                    if (obj->scriptControl) {
                        if ((u32)(g_PlayerContactState - 5) >= 2) {
                            g_Player.xRef->w += (g_CosTable256[angle] * dx) >> 4;
                            g_PlayerY32 += (g_SinTable256[angle] * dy) >> 4;
                        }
                        if (Anim_Tick(obj)) {
                            obj->anim = x01_actorAnimsB[10];
                            Anim_ReloadCountdown(obj);
                        }
                    } else {
                        obj->anim = x01_actorAnimsB[3];
                    }
                    obj->y.h.i += 2;
                }
                Anim_ReloadCountdown(obj);
            } else {
                obj->anim = x01_actorAnimsB[4];
                Anim_ReloadCountdown(obj);
                obj->timer2 = 4;
                obj->substate++;
            }
            break;
        case 4:
            if (--obj->timer2 == 0) {
                obj->anim = x01_actorAnimsB[5];
                Anim_ReloadCountdown(obj);
                obj->scriptControl = 0;
                obj->velY2 = 0;
                obj->rot = 0;
                obj->substate = 2;
            }
            break;
        case 5:
            obj->rot = 0;
            obj->active = 2;
            obj->anim = x01_actorAnimsB[6];
            Anim_ReloadCountdown(obj);
            obj->velY2 = 0;
            obj->substate++;
        case 6:
            if (Anim_Tick(obj)) {
                obj->x.w = x01_spawnPositions[obj->variant][2] * 65536;
                obj->y.w = x01_spawnPositions[obj->variant][1] * 65536;
                resetZ = x01_spawnPositions[obj->variant][0];
                resetAnimation = x01_actorAnimsB[0];
                obj->rot = 0;
                obj->anim = resetAnimation;
                obj->z.w = resetZ * 65536;
                Anim_ReloadCountdown(obj);
                obj->timer = (Rand() & 0xFF) + 1;
                obj->substate = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Initialize the sprite and advance its state when the animation ends. */
void x01_InitSpriteAdvanceStateAnim(u8 *obj) {
    u8 state = obj[4];

    switch (state) {
    case 0:
        obj[0] = 2;
        *(s16 *)(obj + 0x1E) = 7;
        ((s8 *)obj)[0xF] = -9;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        obj[0xD] = 128;
        *(s32 *)(obj + 0x3C) = sp_StageSpriteModels[0];
        *(void **)(obj + 0x24) = x01_actorAnimsB[7];
        Anim_ReloadCountdown((Obj *)obj);
        goto advance;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (Anim_Tick(obj)) {
        advance:
            obj[4]++;
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        Actor_FreeEnemy((Obj *)obj);
        break;
    }
}

/* Probably: update the platform or its animation-only variant. */
void x01_UpdatePlatAnimVariant(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        x01_UpdateFallingTurningPlatCarry(obj);
        break;
    case 1: {
        u8 state = obj->state;

        switch (state) {
        case 0:
            obj->active = 2;
            obj->tpage = 7;
            obj->depth = -9;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->renderFlags = 128;
            obj->model = sp_StageSpriteModels[0];
            obj->anim = x01_actorAnimsB[7];
            Anim_ReloadCountdown(obj);
            goto advance;
        case 1:
            Obj_DispatchIfVisible(obj);
            if (Anim_Tick(obj)) {
            advance:
                obj->state++;
            }
            break;
        case 2:
            obj->state = state + 1;
            break;
        case 3:
            Actor_FreeEnemy(obj);
            break;
        }
        break;
    }
    }
}
