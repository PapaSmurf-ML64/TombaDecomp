#include "common.h"

/* The swing animation index spans unkAC and unkAD. */
#define SWING_ANIM(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

extern u8 D_8009C62A;
extern void *D_80138C24;

/* Swing around the center angle and count the remaining half swings. */
void x03_SwingCenterAngleCountHalf(Obj *obj) {
    u8 delta;

    switch (obj->substate2) {
    case 0:
        delta = obj->unk38 - 64;
        obj->velX = 0x600;
        obj->velY = 7;
        obj->animIndex = obj->dirFlags + 2;
        obj->unk34 = ((u32)obj->unk38 << 8) & 0xFF00;
        obj->unkA = 2;
        if (delta == 0) {
            obj->substate2 = 2;
        } else if (delta > 128) {
            obj->substate2 = 1;
        } else {
            obj->substate2 = 2;
        }
        SWING_ANIM(obj) = 3;
        obj->anim = D_80138C24;
        Anim_ReloadCountdown(obj);
        return;
    case 1:
        obj->unk34 = (obj->unk34 + obj->velX) & 0xFFFF;
        if (obj->unk34 >= 0xC000) {
            break;
        }
        if (obj->unk34 > 0x4000) {
            if ((obj->velX -= 128) < 0x300) {
                obj->velX = 0x300;
                obj->substate2 = 3;
            }
        }
        break;
    case 2:
        obj->unk34 = (obj->unk34 - obj->velX) & 0xFFFF;
        if (obj->unk34 < 0x4000 && (obj->velX -= 128) < 0) {
            obj->substate2 = 6;
            obj->velX = 0;
        }
        break;
    case 3:
        obj->unk34 = (obj->unk34 + obj->velX) & 0xFFFF;
        if (obj->unk34 > 0x4000 && (obj->velX -= 128) < 0) {
            obj->velX = 0;
        }
        if (obj->unk34 > 0x5000) {
            obj->unk34 = 0x5000;
            obj->substate2++;
            obj->velY--;
            if (obj->subtype & 4) {
                if (obj->subtype & 1) {
                    goto checkSwings;
                }
            }
        }
        break;
    case 4:
        obj->unk34 = (obj->unk34 - obj->velX) & 0xFFFF;
        if (obj->unk34 <= 0x4000) {
            obj->substate2++;
            if (!(obj->subtype & 4) && obj->velY <= 0) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
        } else if ((obj->velX += 128) > 0x600) {
            obj->velX = 0x600;
        }
        break;
    case 5:
        obj->unk34 = (obj->unk34 - obj->velX) & 0xFFFF;
        if (obj->unk34 < 0x4000 && (obj->velX -= 128) < 0) {
            obj->velX = 0;
        }
        if (obj->unk34 < 0x3000) {
            obj->unk34 = 0x3000;
            obj->substate2++;
            obj->velY--;
            if (obj->subtype & 4) {
                if (!(obj->subtype & 1)) {
                    goto checkSwings;
                }
            }
        }
        break;
checkSwings:
        if (obj->velY <= 0) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    case 6:
        obj->unk34 = (obj->unk34 + obj->velX) & 0xFFFF;
        if (obj->unk34 < 0x4000) {
            if ((obj->velX += 128) > 0x600) {
                obj->velX = 0x600;
            }
        } else {
            obj->substate2 = 3;
            if (!(obj->subtype & 4) && obj->velY <= 0) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
        }
        break;
    default:
        return;
    }
    obj->unk38 = ((u8 *)&obj->unk34)[1];
}

extern void *D_80138C28;

/* Wind up, swing and launch the player in the chosen direction. */
void x03_WindUpSwingLaunchPlayer(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if (obj->variant & 2) {
            obj->unk34 = ((obj->variant & 1) << 6) + 32;
        } else {
            obj->unk34 = (obj->subtype & 1) << 7;
        }
        if (obj->unk34 > 64) {
            obj->velX = -4;
        } else {
            obj->velX = 4;
        }
        obj->substate2++;
        break;
    case 1:
        obj->unk38 = (obj->unk38 + obj->velX) & 255;
        if (obj->velX < 0) {
            if (obj->unk38 < 16) {
                obj->unk38 = 16;
                obj->timer = 30;
                obj->velX = 8;
                obj->substate2++;
            }
        } else if (obj->unk38 > 112) {
            obj->unk38 = 112;
            obj->timer = 30;
            obj->velX = -8;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            if (obj->unk34 > 64) {
                obj->substate2 = 3;
            } else {
                obj->substate2 = 4;
            }
        }
        break;
    case 3:
        obj->unk38 = (obj->unk38 + obj->velX) & 255;
        if (obj->unk38 > obj->unk34) {
            obj->unk38 = obj->unk34;
            obj->timer = 8;
            obj->substate2 = 5;
        }
        break;
    case 4:
        obj->unk38 += obj->velX;
        if (obj->unk38 < obj->unk34) {
            obj->unk38 = obj->unk34;
            obj->timer = 8;
            obj->substate2 = 5;
        }
        break;
    case 5:
        /* Store the launch delay before advancing the swing animation. */
        *(volatile s16 *)&obj->timer = 2;
        obj->substate2++;
        SWING_ANIM(obj) = 4;
        obj->anim = D_80138C28;
        Anim_ReloadCountdown(obj);
        break;
    case 6:
        if (!obj->timer) {
            Sound_PlayGetChannel(114);
            player->active = 1;
            player->timer = 18;
            player->unk9C = 1;
            player->state = 1;
            player->substate = 52;
            player->substate2 = 1;
            player->xRef->h.i = obj->xRef->h.i;
            player->y.h.i = obj->y.h.i;
            if (obj->variant & 2) {
                player->dirFlags = obj->variant & 1;
                player->velY2 = -512;
                player->y.h.i -= 48;
                if (obj->variant & 1) {
                    player->xRef->h.i -= 48;
                    player->velX2 = -1024;
                } else {
                    player->xRef->h.i += 48;
                    player->velX2 = 1024;
                }
            } else {
                player->dirFlags = obj->subtype & 1;
                player->velY2 = 0;
                if (obj->subtype & 1) {
                    player->xRef->h.i -= 56;
                    player->velX2 = -1024;
                } else {
                    player->xRef->h.i += 56;
                    player->velX2 = 1024;
                }
            }
            obj->substate2++;
        } else {
            obj->timer--;
        }
        /* fall through */
    case 7:
        if (Anim_Tick(obj)) {
            obj->animIndex = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *D_80138C30;
extern s16 D_8007B8B8, D_8007B8BA;

/* Move the player toward the paired object or a fixed destination. */
void x03_MovePlayerTowardPairedObj(Obj *obj) {
    Obj *target = obj->parent;
    Obj *player = &g_Player;
    s32 dx, dy, dz;
    s16 *x;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->velX = 2048;
        if (obj->variant & 4) {
            obj->substate2 = 2;
        } else {
            /* Keep the angle and Y changes ahead of the animation load. */
            target->substate = 7;
            *(volatile s32 *)&target->unk38 = 64;
            target->substate2 = 0;
            target->unkA = 0;
            *(volatile s16 *)&target->y.h.i = target->y.h.i + 48;
            SWING_ANIM(target) = 6;
            target->anim = D_80138C30;
            Anim_ReloadCountdown(target);
        }
        break;
    case 1:
        obj->unkB0 = Math_Atan2(target->xRef->h.i - D_800A53D8[1], target->y.h.i - g_PlayerY) & 255;
        dy = (obj->velX * D_8007D788[obj->unkB0]) >> 12;
        dx = (obj->velX * D_8007DB88[obj->unkB0]) >> 12;
        dz = target->xRef2->h.i - D_800A53DC[1];
        if (dz) {
            if (dz > 0) {
                if ((D_800A53DC[1] += 4) > target->xRef2->h.i) {
                    g_Player.xRef2->h.i = target->xRef2->h.i;
                }
            } else if ((D_800A53DC[1] -= 4) < target->xRef2->h.i) {
                g_Player.xRef2->h.i = target->xRef2->h.i;
            }
        }
        player->xRef->w += dx * 256;
        player->y.w += dy * 256;
        dx = player->xRef->h.i - target->xRef->h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        obj->velX = 1024;
        dx = player->y.h.i - target->y.h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        target->substate2 = 1;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        player->xRef->h.i = target->xRef->h.i;
        player->y.h.i = target->y.h.i;
        player->xRef2->h.i = target->xRef2->h.i;
        obj->unkA = 2;
        obj->y.h.i -= 48;
        break;
    case 2:
        x = &D_8007B8B8;
        obj->unkB0 = Math_Atan2(*x - D_800A53D8[1], D_8007B8BA - g_PlayerY) & 255;
        dy = (obj->velX * D_8007D788[obj->unkB0]) >> 12;
        dx = (obj->velX * D_8007DB88[obj->unkB0]) >> 12;
        g_Player.xRef->w += dx * 256;
        g_Player.y.w += dy * 256;
        dx = D_800A53D8[1] - *x + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Reduce speed before checking the vertical distance. */
        *(volatile s16 *)&obj->velX = 1024;
        dx = g_PlayerY - D_8007B8BA + 16;
        if ((u16)dx > 32) {
            break;
        }
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        D_8009C62A = 1;
        g_Player.xRef->h.i = 2963;
        g_Player.y.h.i = -1156;
        obj->unkA = 2;
        obj->y.h.i -= 48;
        break;
    }
}

/* Bring the player to the swing and resume swinging after the catch. */
void x03_BringPlayerSwingResumeSwinging(Obj *obj) {
    Obj *player = &g_Player;
    s32 dx, dy;
    s32 y;

    switch (obj->substate2) {
    case 0:
        if (D_8009C62A == 2) {
            obj->velX = 2048;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            player->active = 5;
            D_800A539C = 5;
            D_800A5399 = 0;
            D_800A539D = 64;
            obj->substate2++;
        }
        break;
    case 1:
        /* Finish both movement products before fetching the X pointer in v0
           for the range test. GCC otherwise reorders the Y update. */
        do {
            obj->unkB0 = Math_Atan2(obj->xRef->h.i - D_800A53D8[1], obj->y.h.i - g_PlayerY) & 255;
            dx = (obj->velX * D_8007DB88[obj->unkB0]) >> 12;
            dy = (obj->velX * D_8007D788[obj->unkB0]) >> 12;
            *(s32 *)D_800A53D8 += dx * 256;
            y = D_800A53AC + dy * 256;
        } while (0);
        {
            Fix32 *target;
            register s16 *x __asm__("v0");
            do {
                x = D_800A53D8;
                D_800A53AC = y;
            } while (0);
            target = obj->xRef;
            dx = x[1] - target->h.i + 16;
        }
        if ((u16)dx > 32) {
            break;
        }
        /* Slow down before testing the vertical distance. */
        *(volatile s16 *)&obj->velX = 1024;
        dx = g_PlayerY - obj->y.h.i + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Separate the state and position stores. Binding the source to v0
           keeps each swing axis load ahead of the player's axis load. */
        do {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            player->active = 2;
        } while (0);
        do {
            register Fix32 *src __asm__("v0") = obj->xRef;
            D_800A53D8[1] = src->h.i;
            g_PlayerY = obj->y.h.i;
        } while (0);
        {
            register Fix32 *src __asm__("v0") = obj->xRef2;
            D_800A53DC[1] = src->h.i;
        }
        obj->substate2++;
        break;
    case 2:
        if (Anim_Tick(obj)) {
            D_8009C62A = 0;
            obj->substate = 3;
            obj->substate2 = 0;
            SWING_ANIM(obj) = 3;
            /* Finish the lift before fetching the animation. */
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
            obj->anim = D_80138C24;
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

extern void *D_80138C2C;
void x03_IdleFacePlayerEntersRange(Obj *obj);
void x03_TrackPlayerStartPullingOn(Obj *obj);
void x03_PullPlayerInMoveForward(Obj *obj);

/* Dispatch the swing states and turn the sprite to follow the swing. */
void x03_DispatchSwingStatesTurnSprite(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_IdleFacePlayerEntersRange(obj);
        break;
    case 1:
        x03_TrackPlayerStartPullingOn(obj);
        break;
    case 2:
        x03_PullPlayerInMoveForward(obj);
        break;
    case 3:
        x03_SwingCenterAngleCountHalf(obj);
        break;
    case 4:
        x03_WindUpSwingLaunchPlayer(obj);
        break;
    case 5:
        switch (obj->substate2) {
        case 0:
            /* Preserve store order while switching to animation 5. */
            *(volatile s16 *)&obj->timer = 15;
            *(volatile s32 *)&obj->unk38 = 64;
            SWING_ANIM(obj) = 5;
            *(volatile s16 *)&obj->animIndex = 0;
            obj->unkA = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            obj->substate2++;
            obj->anim = D_80138C2C;
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            if (obj->timer) {
                obj->timer--;
            } else if (Anim_Tick(obj)) {
                obj->substate2++;
                g_PlayerY++;
            }
            break;
        case 2:
            obj->substate2 = 0;
            obj->substate++;
            break;
        }
        break;
    case 6:
        x03_MovePlayerTowardPairedObj(obj);
        break;
    }
    if (obj->animIndex & 2) {
        if (obj->animIndex & 1) {
            obj->rot = (obj->unk38 + 128) & 255;
        } else {
            obj->rot = obj->unk38;
        }
    } else if ((u8)(obj->unk38 - 64) < 128) {
        obj->dirFlags = 1;
        obj->rot = (obj->unk38 + 128) & 255;
    } else {
        obj->dirFlags = 0;
        obj->rot = obj->unk38;
    }
}

/* Dispatch the receiving swing and resume swinging after the catch. */
void x03_DispatchReceivingSwingResumeSwinging(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_IdleFacePlayerEntersRange(obj);
        break;
    case 1:
        x03_TrackPlayerStartPullingOn(obj);
        break;
    case 2:
        x03_PullPlayerInMoveForward(obj);
        break;
    case 3:
        x03_SwingCenterAngleCountHalf(obj);
        break;
    case 4:
        x03_WindUpSwingLaunchPlayer(obj);
        break;
    case 7:
        switch (obj->substate2) {
        case 0:
            break;
        case 1:
            if (Anim_Tick(obj)) {
                g_PlayerY--;
                obj->substate = 3;
                obj->substate2 = 0;
                SWING_ANIM(obj) = 3;
                /* Finish the lift before loading the new script. */
                *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
                obj->anim = D_80138C24;
                Anim_ReloadCountdown(obj);
            }
            break;
        }
        break;
    case 8:
        x03_BringPlayerSwingResumeSwinging(obj);
        break;
    }
    if (obj->animIndex & 2) {
        if (obj->animIndex & 1) {
            obj->rot = (obj->unk38 + 128) & 255;
        } else {
            obj->rot = obj->unk38;
        }
    } else if ((u8)(obj->unk38 - 64) < 128) {
        obj->dirFlags = 1;
        obj->rot = (obj->unk38 + 128) & 255;
    } else {
        obj->dirFlags = 0;
        obj->rot = obj->unk38;
    }
}

/* Set up the swing and its child, then dispatch by the swing direction flag. */
void x03_SetUpSwingChildDispatch(Obj *obj) {
    Obj *child;
    s32 side;
    volatile Obj *init;
    Fix32 *x;
    u16 y;

    switch (obj->state) {
    case 0:
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unkB0 = 0;
        obj->unkA6 = 0;
        obj->unkA7 = 0;
        obj->unk1E = 14;
        obj->model = D_1F8002DC[1];
        obj->depth = -12;
        obj->unkD = 1;
        obj->unk8 = 0x7C90;
        if (obj->subtype & 1) {
            obj->unk38 = 128;
        } else {
            obj->unk38 = 0;
        }
        /* Read the starting coordinates on either side of the state change. */
        init = obj;
        y = init->y.h.i;
        init->state = obj->state + 1;
        x = init->xRef;
        init->unk84 = 0;
        init->unk88 = 0;
        init->rot = 0;
        init->unk69 = 0;
        init->animIndex = 0;
        obj->unk30 = x->h.i;
        obj->animSelect = y;
        child = Actor_AllocEffect();
        if (child) {
            child->active = 2;
            child->type = OBJ_EFFECT_X03_PARENT_ROCK;
            child->unkA = 2;
            child->unk84 = 0;
            child->unk88 = 0;
            child->rot = 0;
            child->x.h.i = obj->x.h.i;
            child->y.h.i = obj->y.h.i + 40;
            child->z.h.i = obj->z.h.i;
            child->unk30 = obj->xRef->h.i * 65536;
            child->unk34 = child->y.h.i * 65536;
            child->parent = obj;
        }
        if ((obj->variant & 8) && D_8009C62A) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            /* Set the angle and Y position before starting the catch. */
            obj->substate = 8;
            *(volatile s32 *)&obj->unk38 = 64;
            obj->substate2 = 0;
            obj->unkA = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            SWING_ANIM(obj) = 6;
            obj->anim = D_80138C30;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        side = obj->subtype & 4;
        switch (side != 0) {
        case 0:
            x03_DispatchSwingStatesTurnSprite(obj);
            break;
        case 1:
            x03_DispatchReceivingSwingResumeSwinging(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 D_80134DD8[];
extern void *D_80138C34[];

/* Pick a frame from the parent angle and rock the parent about its starting position. */
void x03_PickFrameParentAngleRock(Obj *obj) {
    Obj *parent;
    s32 frame;
    s32 x;
    s32 start;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk1E = 14;
        obj->model = D_1F8002DC[1];
        obj->depth = -9;
        obj->unkD = 1;
        obj->unk8 = 0x7C90;
        obj->velX = 4;
        obj->dirFlags = 0;
        break;
    case 1:
        parent = obj->parent;
        if (SWING_ANIM(parent) >= 5) {
            break;
        }
        obj->inView = parent->inView;
        if (!obj->inView) {
            break;
        }
        obj->substate2 = 0;
        frame = *(u8 *)&parent->unk38;
        frame = D_80134DD8[frame >> 3];
        SWING_ANIM(obj) = frame;
        obj->anim = D_80138C34[frame];
        Anim_ReloadCountdown(obj);
        switch (obj->substate) {
        case 0:
            obj->velX = 64;
            obj->substate++;
            break;
        case 1:
            if ((obj->velX += 4) == 128) {
                obj->substate++;
            }
            break;
        case 2:
            if ((obj->velX -= 4) == 0) {
                obj->substate--;
            }
            break;
        }
        obj->rot = (4 - (obj->velX >> 4)) & 255;
        if (SWING_ANIM(parent) != 2) {
            obj->velY2 = D_8007D788[(obj->rot + 64) & 255] * 4;
            x = D_8007DB88[(obj->rot + 64) & 255];
            x *= 4;
            start = obj->unk30;
            obj->velX2 = x;
            x = (s16)x;
            x *= 256;
            start += x;
            parent->xRef->w = start;
            parent->y.w = obj->unk34 + obj->velY2 * 256;
        }
        ObjList3_Push(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#undef SWING_ANIM

/* Check player overlap while the event is active and the player can interact. */
s32 x03_CheckPlayerOverlapEventPlayer(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || g_Player.active == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->xRef->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((g_PlayerY - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

extern u8 D_8009BCA6, D_8009C276;

/* Run the timed transition and activate two linked objects at full scale. */
void x03_RunTimedTransActivateTwo(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->xRef)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->animIndex += 128;
        if (obj->animIndex > 4096) {
            child = obj->child;
            obj->animIndex = 4096;
            obj->timer = 30;
            obj->active = 1;
            obj->substate2++;
            child->scriptControl = 1;
            child = child->child;
            child->scriptControl = 1;
        }
        obj->animStartFrame = obj->animIndex;
        obj->unk78 = obj->animIndex;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            D_800A38BB = 6;
            D_8009C276 = 1;
        }
        break;
    }
}

/* Hold the player on contact, grow the object and start the stage transition. */
void x03_HoldPlayerOnContactGrow(Obj *obj) {
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        if (obj->inView && x03_CheckPlayerOverlapEventPlayer(obj)) {
            obj->substate2++;
            g_Player.active = 2;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            /* Keep both position reads after the transition flag writes. */
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            D_1F800190 = y;
            obj->timer = 10;
            D_1F80018C = x;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            g_Player.active = 5;
            g_Player.state = 5;
            D_8009BCA6 = 0;
            g_Player.inView = 0;
            g_Player.substate = 64;
            obj->timer = 20;
            obj->substate2++;
            D_8009C0FC = 14;
            D_8009C0FE = 6;
            D_8009C108 = 0;
        }
        break;
    case 2:
        if (obj->timer == 0) {
            g_GameState.unk3D = 3;
            g_GameState.unk4 = 1;
#ifndef VERSION_JP
            D_1F8003D1 = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer--;
        }
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
            obj->substate2++;
        }
        obj->animStartFrame = obj->animIndex;
        obj->unk78 = obj->animIndex;
        break;
    case 3:
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
        }
        obj->animStartFrame = obj->animIndex;
        obj->unk78 = obj->animIndex;
        if (g_GameState.unk3D == 1) {
            /* Set the task state before writing the six transition flags. */
            volatile STask *task = sp_CurThread;

            task->exitRequest = 7;
            task->step = 0;
            D_8009D6DD = 0xFF;
            D_8009D6DE = 0xFF;
            D_8009D6DF = 0xFF;
            D_8009E3ED = 0xFF;
            D_8009E3EE = 0xFF;
            D_8009E3EF = 0xFF;
        }
        break;
    }
}

extern u8 D_8009C437;
extern u16 D_80134DF8[];
extern s16 D_80134E38[];

/* Initialize the transition objects and update either the parent or a scaled child. */
void x03_InitTransObjsUpdateParent(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    s32 initial, scale, x, y;

    switch (obj->state) {
    case 0:
        if (!D_8009C437 || (D_8009C62B & 8)) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->unkA = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, D_80134DF8);
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 24;
            obj->unk72 = 50;
        } else {
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 14;
            obj->unk72 = 54;
        }
        obj->unk84 = 0;
        initial = D_80134E38[obj->variant];
        /* Keep both writes before the progress flag read. */
        *(volatile s32 *)&obj->rot = 0;
        *(volatile s32 *)&obj->unk88 = initial;
        if (!D_8009C276) {
            obj->substate = 0;
            scale = 2048;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            scale = 4096;
        }
        obj->animIndex = scale;
        obj->animStartFrame = scale;
        obj->unk78 = scale;
        break;
    case 1:
        if (obj->variant) {
            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            /* Reload the stored scale for both position offsets. */
            *(volatile s16 *)&obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->unk78 = parent->unk78;
            x = ((Fix32 *)&obj->unk30)->h.i * obj->animIndex;
            y = ((Fix32 *)&obj->unk34)->h.i * obj->animIndex;
            obj->xRef->w = parent->xRef->w + (x * 16);
            obj->y.w = parent->y.w + (y * 16);
            obj->inView = 1;
            ObjList4_Push(obj);
            switch (obj->substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate++;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    if ((obj->unk88 -= 32) < -1592) {
                        obj->unk88 = -1592;
                        obj->substate++;
                    }
                } else if ((obj->unk88 += 32) > 1592) {
                    obj->unk88 = 1592;
                    obj->substate++;
                }
                break;
            case 2:
                obj->active = 1;
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0:
                {
                    s32 inRange;
                    {
                        if (!D_8009BCA2) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        if ((u16)(obj->xRef->h.i - D_1F800176) > 300) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        inRange = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                    }
                rangeChecked:
                    if (inRange) {
                        obj->substate++;
                    }
                }
                break;
            case 1:
                x03_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x03_HoldPlayerOnContactGrow(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Return immediately. */
void x03_Nop(void) {
}

extern Obj *D_8009E454;
extern u8 D_8009C12B;

/* Select the object's starting state from the current area and progress. */
void x03_SelectObjsStartingStateArea(Obj *obj) {
    s32 area = g_GameState.area;
    u8 *trigger;

    D_8009E454 = NULL;
    if ((area == 1 || area == 5) && D_8009BCEA == 1) {
        obj->state = 5;
        obj->substate = 9;
    }
    area = g_GameState.area;
    if ((area == 0 || area == 4) && D_8009C12B != 0xFF && D_8009BCEA == 4) {
        D_8009BCA2 = 1;
#ifdef VERSION_JP
        *(s32 *)((u8 *)obj + 0x60) = 1;
        obj->active = 1;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->unk7 = 0;
#else
        D_8009C618 = 0;
        obj->active = 1;
        obj->state = 1;
        obj->substate = 2;
        obj->substate2 = 3;
        obj->unk7 = 0;
#endif
    }
    trigger = &D_8009C62A;
    if (*trigger == 1) {
        obj->active = 5;
        obj->state = 5;
        obj->substate = 0x40;
        obj->inView = 0;
        D_8009BCA2 = 1;
        *trigger = 2;
    }
}
