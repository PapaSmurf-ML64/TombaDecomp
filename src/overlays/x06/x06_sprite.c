#include "common.h"

extern u8 g_X06AreaFlagA;
extern void *x06_spriteAnimsA[], *x06_spriteAnimsB[];

void x06_SpawnClockDigitList(s16 index, s16 x, s16 y);

/* Run the start countdown and handle the finish, retry and exit sequences. */
void x06_RaceCountdown(Obj *obj) {
    Obj *task = g_StageTaskObj;

    switch (obj->state) {
    case 0:
        obj->z.h.i = 0x1F00;
        obj->tpage = 3;
        obj->depth = 10;
        /* Write the facing flag before advancing the state. */
        *(volatile u16 *)&obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->variant = 3;
        obj->state++;
        {
            u32 base = sp_CommonSpriteModel;
            void *anim = x06_spriteAnimsA[0];

            obj->model = base;
            obj->anim = anim;
        }
        Anim_ReloadCountdown(obj);
        g_HudHidden = 1;
        g_GameState.bossIntroFlag = 1;
        obj->originX = Sound_PlayGetChannel(253);
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 160);
        switch (obj->substate) {
        case 0:
            if (g_GameplayActive && sp_CameraX >= 375) {
                g_GameState.bossIntroFlag = 0;
                Sound_SendCommand1000(obj->originX);
                Sound_PlayGetChannel(254);
                obj->timer = 30;
                obj->substate++;
                if (g_X06AreaFlagA == 1) {
                    obj->substate = 5;
                }
            }
            break;
        case 1:
        case 6:
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 2:
            obj->substate++;
            obj->parent = Text_CreateDefault(2, 0, &obj->x);
            g_X06AreaFlagA = 1;
            obj->anim = x06_spriteAnimsB[0];
            Anim_ReloadCountdown(obj);
            break;
        case 3:
        case 8:
            Anim_Tick(obj);
            if (obj->parent->state == 2) {
                obj->parent->state = 3;
                obj->substate++;
            }
            break;
        case 4:
            Audio_StartUncachedEntry(121, 0, 0);
            obj->substate = 6;
            obj->timer = 350;
            break;
        case 5:
            obj->timer = 40;
            obj->substate++;
            break;
        case 7:
            obj->substate++;
            obj->parent = Text_CreateDefault(2, 1, &obj->x);
            obj->anim = x06_spriteAnimsB[0];
            Anim_ReloadCountdown(obj);
            break;
        case 9:
            obj->substate++;
            obj->anim = x06_spriteAnimsA[0];
            Anim_ReloadCountdown(obj);
            break;
        case 10:
            x06_SpawnClockDigitList(obj->variant, 160, 80);
            Sound_PlayGetChannel(obj->variant == 0 ? 256 : 255);
            obj->timer = 60;
            obj->substate++;
            break;
        case 11:
            if (--obj->timer == 0) {
                if (obj->variant == 0) {
                    Sound_PlayGetChannel(252);
                    obj->substate++;
                } else {
                    obj->variant--;
                    obj->substate--;
                }
            }
            break;
        case 12:
            g_GameState.bossIntroFlag = 4;
            obj->timer = 20;
            obj->substate++;
            break;
        case 13:
            if (--obj->timer == -1) {
                obj->substate++;
                obj->originX = Sound_PlayGetChannel(253);
            }
            break;
        case 14:
            obj->substate = 0;
            obj->state++;
            break;
        }
        break;
    case 2:
        Obj_DispatchIfVisibleMargin(obj, 160);
        switch (obj->substate) {
        case 0:
            if (task->animTimer > 192) {
                x06_SpawnClockDigitList(4, 100, 120);
                obj->state = 3;
            } else if (g_EventLocked == 1) {
                Sound_SendCommand1000(obj->originX);
                Sound_PlayGetChannel(254);
                obj->substate++;
            }
            break;
        case 1:
            Seq_PrepareStage(1);
            Sound_PlayGetChannel(257);
            Text_AllocObject(37, 2);
            if (--g_GameState.hudHealth == 0) {
                obj->substate = 8;
                obj->timer = 60;
            } else {
                obj->timer = 60;
                obj->substate++;
            }
            break;
        case 2:
            if (--obj->timer == -1) {
                obj->substate++;
                Text_CreateAtPos(2, 11, 160, 110);
                obj->timer = 70;
            }
            break;
        case 3:
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 4:
#ifdef VERSION_JP
            if (sp_PadPressed & 0x20) {
                obj->substate = 6;
                Sound_Play(10, 10);
            } else if (sp_PadPressed & 0x40) {
#else
            if (sp_PadPressed & 0x4000) {
                obj->substate = 6;
                Sound_Play(10, 10);
            } else if (sp_PadPressed & 0x2000) {
#endif
                Sound_Play(27, 28);
                obj->substate++;
                g_NextArea = 4;
                g_NextEntry = 1;
                g_NextStage = 0;
                g_CameraTransitionFlag = 0;
                g_GameState.areaTransitionState = 3;
            }
            break;
        case 5:
            if (g_GameState.areaTransitionState == 1) {
                sp_CurThread->exitRequest = 7;
                sp_CurThread->step = 0;
            }
            break;
        case 6:
            Seq_PrepareStage(1);
            g_CameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
            break;
        case 7:
            if (g_GameState.areaTransitionState == 1) {
                /* Keep these writes ahead of the stage and area loads. */
                do {
                    sp_CurThread->exitRequest = 0;
#ifdef VERSION_JP
                    sp_CurThread->step = 3;
#else
                    sp_CurThread->step = 5;
#endif
                } while (0);
                g_LoadedStage = g_Stage;
                g_LoadedArea = g_Area;
                g_AreaEntry = 0;
                g_NextEntry = 0;
                g_LoadedEntry = 0;
                g_KeepBgmOnEntry = 0;
                g_BgColorR0 = 0;
                g_BgColorG0 = 0;
                g_BgColorB0 = 0;
                g_BgColorR1 = 0;
                g_BgColorG1 = 0;
                g_BgColorB1 = 0;
            }
            break;
        case 8:
            if (--obj->timer == -1) {
                Seq_PlaySecondary(3);
                obj->timer = 90;
                obj->substate++;
            }
            break;
        case 9:
            if (--obj->timer == -1) {
                g_GameState.paused = 2;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern s16 g_MotocrossLastTime;
extern void *x06_spriteVariantAnims[], *x06_spriteVariantAnimsB[], *x06_spriteVariantAnimsC[];

/* Display a timed glyph, selecting a digit or separator for the race clock. */
void x06_ClockDigit(Obj *obj) {
    s16 frames;
    s16 digit;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->drawMode = 7;
        obj->renderFlags = 0;
        obj->tpage = 7;
        obj->depth = 0;
        obj->model = sp_StageSpriteModels[0];
        switch (obj->subtype) {
        case 0:
        case 1:
        case 2:
        case 3:
            obj->timer = 50;
            break;
        case 5:
            obj->anim = x06_spriteVariantAnimsB[obj->variant];
            Anim_ReloadCountdown(obj);
            obj->timer = 120;
            break;
        case 6:
            obj->anim = x06_spriteVariantAnimsC[obj->variant];
            Anim_ReloadCountdown(obj);
            /* Fall through. */
        case 4:
            obj->timer = 120;
            break;
        }
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (--obj->timer == 0) {
                obj->state++;
            }
            obj->anim = x06_spriteVariantAnims[obj->variant];
            Anim_ReloadCountdown(obj);
            break;
        case 4:
            frames = g_MotocrossLastTime;
            /* The spawn list for group 4 supplies only 0-4 and 10-11. */
            switch (obj->variant) {
            case 0:
                digit = frames / 3600;
                digit %= 10;
                break;
            case 1:
                digit = frames / 60;
                digit %= 60;
                digit /= 10;
                digit %= 10;
                break;
            case 2:
                digit = frames / 60;
                digit %= 60;
                digit %= 10;
                break;
            case 3:
                digit = frames % 60;
                digit = digit * 100 / 60;
                digit /= 10;
                digit %= 10;
                break;
            case 4:
                digit = frames % 60;
                digit = digit * 100 / 60;
                digit %= 10;
                break;
            case 10:
            case 11:
                digit = obj->variant;
                break;
            }
            obj->anim = x06_spriteVariantAnims[digit];
            if (--obj->timer == 0) {
                obj->state++;
            }
            Anim_ReloadCountdown(obj);
            break;
        case 5:
        case 6:
            if (--obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        Anim_Tick(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

typedef struct {
    s16 variant, x, y, pad;
} X06Spawn;

extern X06Spawn *x06_spawnLists[];

/* Spawn type 0x56 objects at the offsets in the selected list. */
void x06_SpawnClockDigitList(s16 index, s16 x, s16 y) {
    X06Spawn *entry = x06_spawnLists[index];

    for (; entry->variant != -1; entry++) {
        Obj *obj = Actor_AllocEffect();

        if (obj != NULL) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_RACE_CLOCK_DIGIT;
            obj->xRef->w = (x + entry->x) << 16;
            obj->y.w = (y + entry->y) << 16;
            obj->xRef2->w = 0;
            obj->subtype = index;
            obj->variant = entry->variant;
        }
    }
}

typedef struct {
    s16 x, y, z, mode;
} X06Point;

typedef struct {
    s16 state, speed, heading, slope;
    s32 progress, length, total;
    s16 unk14, unk16, unk18, unk1A, active, elapsed;
} X06Path;

/* Skip spent or zero-length segments, then compute slope and heading. */
void x06_PathAdvanceSegment(Obj *obj) {
    X06Path *path = (X06Path *)&obj->animSelect;
    s32 dx, dy, dz, distance;

    for (;;) {
        /* Keep the table in v1 and both indexed addresses in a0 and a1.
           The byte offset mask spans all u16 indices and prevents folding. */
        register X06Point *ahead asm("a0");
        register X06Point *point asm("a1");
        register X06Point *base asm("v1") = *(X06Point **)obj->padA8;
        s32 index = obj->animTimer;

        ahead = base + index;
        point = (X06Point *)((u8 *)base + ((index << 3) & 0x7FFFF));
        dx = ahead[1].x - point->x;
        dz = ahead[1].z - point->z;
        dy = ahead[1].y - point->y;
        distance = SquareRoot0(dx * dx + dz * dz);
        if (distance) {
            path->length = distance << 8;
            if (path->progress < path->length) break;
            path->progress -= path->length;
        }
        obj->animTimer++;
    }
    path->slope = ratan2(dy, distance);
    obj->animStartFrame = dy;
    path->heading = ratan2(dz, dx);
}

/* Advance the path and search backward for the previous nonempty segment on reversal. */
void x06_PathAddSpeed(Obj *obj) {
    X06Path *path = (X06Path *)&obj->animSelect;
    s32 dx, dy, dz, distance;

    path->progress += path->speed;
    if ((u32)path->progress <= (u32)path->length) return;
    if (path->progress < 0) {
        X06Path *segment = path;

        if (!obj->animTimer) {
            path->progress = 0;
            return;
        }
        segment->total -= path->length;
        /* Reload the index after adjusting the cumulative distance. */
        obj->animTimer = *(volatile u16 *)&obj->animTimer - 1;
        for (;;) {
            /* Keep the table in v1 and both indexed addresses in a0 and a1.
               The byte offset mask spans all u16 indices and prevents folding. */
            register X06Point *ahead asm("a0");
            register X06Point *point asm("a1");
            register X06Point *base asm("v1") = *(X06Point **)obj->padA8;
            s32 index = obj->animTimer;

            ahead = base + index;
            point = (X06Point *)((u8 *)base + ((index << 3) & 0x7FFFF));
            dx = ahead[1].x - point->x;
            dz = ahead[1].z - point->z;
            dy = ahead[1].y - point->y;
            distance = SquareRoot0(dx * dx + dz * dz);
            if (distance) {
                segment->length = distance << 8;
                segment->progress += segment->length;
                if (segment->progress >= 0) break;
            }
            obj->animTimer--;
        }
        segment->slope = ratan2(dy, distance);
        segment->heading = ratan2(dz, dx);
    } else {
        path->progress -= path->length;
        obj->animTimer++;
        x06_PathAdvanceSegment(obj);
        path->total += path->length;
    }
}

/* Select the motion offset, then apply falling or oscillating motion. */
void x06_SelectMotionOffsetApplyFalling(Obj *obj) {
    s32 mode = obj->limitY & 3;
    u16 oldY = obj->y.h.i;
    s16 *motion = (s16 *)((u8 *)obj + 0xB4);
    s32 limit;

    switch (mode) {
    case 0:
        obj->animIndex = 0;
        break;
    case 1:
        obj->animIndex = Rand() & 3;
        if (motion[1] == 0) {
            obj->animIndex = 2;
        }
        break;
    case 2:
        obj->animIndex = (Rand() & 3) + 2;
        if (motion[1] != 0) {
            break;
        }
        /* Fall through. */
    case 3:
        obj->animIndex = 4;
        break;
    }

    {
        s32 base = obj->originY;
        u16 step = obj->animIndex;
        limit = step + base;
    }
    if ((s16)limit <= (s16)oldY) {
        obj->hitFlag = 1;
        obj->y.h.i += limit - oldY;
    } else {
        obj->hitFlag = 0;
    }
    if (obj->hitFlag == 0) {
        obj->velY += 0x28;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w += obj->velY * 256;
    } else {
        s32 wave = rsin(motion[3]);

        obj->y.w += (wave * motion[1]) >> 4;
        obj->y.h.i++;
        obj->velY = 0;
    }
}

/* Apply the path speed command or adjust speed and rotation from held buttons. */
void x06_PathSpeedInput(Obj *obj) {
    X06Path *path = (X06Path *)&obj->animSelect;
    s32 mode;
    X06Point *point;

    if (g_HudHidden) {
        switch (g_GameState.bossIntroFlag) {
        case 0:
            path->speed = 0;
            break;
        case 1:
        case 2:
            path->speed = 512;
            break;
        case 3:
            path->speed = 768;
            break;
        case 4:
            path->speed = 0;
            path->unk16 = 1;
            g_HudHidden = 0;
            Sound_PlayGetChannel(252);
            break;
        case 5:
            path->speed = 512;
            g_HudHidden = 0;
            Sound_PlayGetChannel(252);
            break;
        }
        return;
    }
    if (!path->active) {
        return;
    }
    point = &(*(X06Point **)obj->padA8)[obj->animTimer];
    mode = point->mode;
    obj->limitY = mode;
    if (obj->groundState) {
        mode = 0;
    }
#ifdef VERSION_JP
#define X06_PAD_UP 0x1000
#define X06_PAD_RIGHT 0x2000
#define X06_PAD_LEFT 0x8000
#else
#define X06_PAD_UP 0x10
#define X06_PAD_RIGHT 0x20
#define X06_PAD_LEFT 0x80
#endif

    switch (mode) {
    case 0:
        if (g_PadHeld[0] & X06_PAD_RIGHT) {
            path->speed += 8;
            if (path->speed > 1280) {
                path->speed = 1280;
            }
        } else if (g_PadHeld[0] & X06_PAD_LEFT) {
            path->speed -= 12;
        } else {
            path->speed -= 8;
        }
        break;
    case 1:
#ifndef VERSION_JP
        if (path->speed != 0) {
            Pad_StartVibration(0, 0, 96, 5);
        }
#endif
        if (g_PadHeld[0] & X06_PAD_RIGHT) {
            if (path->speed < 512) {
                path->speed += 6;
            } else {
                path->speed -= 16;
            }
        } else if (g_PadHeld[0] & X06_PAD_LEFT) {
            if (path->speed < 512) {
                path->speed -= 24;
            } else {
                path->speed -= 20;
            }
        } else {
            path->speed -= 16;
        }
        break;
    case 2:
#ifndef VERSION_JP
        if (path->speed != 0) {
            Pad_StartVibration(0, 0, 72, 5);
        }
#endif
        if (g_PadHeld[0] & X06_PAD_RIGHT) {
            if (path->speed < 512) {
                path->speed += 4;
            } else {
                path->speed -= 20;
            }
        } else if (g_PadHeld[0] & X06_PAD_LEFT) {
            if (path->speed < 512) {
                path->speed -= 24;
            } else {
                path->speed -= 20;
            }
        } else {
            path->speed -= 20;
        }
        break;
    case 3:
#ifndef VERSION_JP
        if (path->speed != 0) {
            Pad_StartVibration(0, 0, 112, 5);
        }
#endif
        if (g_PadHeld[0] & X06_PAD_RIGHT) {
            if (path->speed < 256) {
                path->speed += 4;
            } else {
                path->speed -= 24;
            }
        } else if (g_PadHeld[0] & X06_PAD_LEFT) {
            if (path->speed < 256) {
                path->speed -= 28;
            } else {
                path->speed -= 24;
            }
        } else {
            path->speed -= 24;
        }
        break;
    }
    if (path->speed < 0) {
        path->speed = 0;
    }
    if (obj->groundState) {
        if (g_PadHeld[0] & X06_PAD_RIGHT) {
            obj->rot += path->speed >> 8;
        } else if (g_PadHeld[0] & X06_PAD_LEFT) {
            obj->rot -= path->speed >> 6;
        } else if (obj->groundState == 1) {
            obj->rot -= path->speed >> 6;
        } else {
            obj->rot += path->speed >> 7;
        }
        obj->rot &= 0xFFF;
    }
}

extern Obj *g_StageLinkedObj;
extern X06Point x06_pathPoints[], x06_pathPointsB[];
extern void *x06_actorAnimsA[], *x06_linkedAnimsB[];

/* Follow the path during a jump and restore the linked animation on landing. */
void x06_FollowPathJumpRestoreLinked(Obj *obj) {
    s32 onPath;
    Obj *linked = g_StageLinkedObj;

    x06_PathSpeedInput(obj);
    {
        X06Path *path = (X06Path *)&obj->animSelect;

        switch (path->unk14) {
        case 0:
            if (obj->animTimer < 64) {
                if (obj->animTimer >= 62 && (g_PadHeld[0] & X06_PAD_UP)) {
                    *(X06Point **)obj->padA8 = x06_pathPointsB;
                    obj->animTimer -= 62;
                    path->unk14 = 2;
                }
            } else {
                path->unk14 = 1;
            }
            break;
        case 1:
            if ((u32)(obj->animTimer - 114) < 18) {
                path->unk18 = 1;
            } else {
                path->unk18 = 0;
            }
            break;
        case 2:
            if ((u32)(obj->animTimer - 53) < 25) {
                path->unk18 = 1;
            } else {
                path->unk18 = 0;
            }
            if (obj->animTimer == 119) {
                *(X06Point **)obj->padA8 = x06_pathPoints;
                obj->animTimer = 170;
                path->unk14 = 1;
            }
            break;
        }
    }
    x06_PathAddSpeed(obj);
    {
        X06Path *path = (X06Path *)&obj->animSelect;
        X06Point *point = *(X06Point **)obj->padA8;

        point += obj->animTimer;
        if (path->length > 0) {
            obj->originY = path->progress * obj->animStartFrame / path->length;
            obj->originY = obj->originY + point->y - 32;
        } else {
            obj->originY = point->y - 32;
        }
        obj->originZ = (rsin(path->heading) * path->progress) >> 20;
        obj->originX = (rcos(path->heading) * path->progress) >> 20;
        obj->x.h.i = point->x + obj->originX;
        obj->z.h.i = point->z + obj->originZ;
    }
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->groundState = 0;
        break;
    case 1:
        obj->groundState = 1;
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 0) {
            obj->velY = 0;
            obj->groundState = 2;
            obj->substate2++;
            linked->anim = x06_linkedAnimsB[0];
            Anim_ReloadCountdown(linked);
        }
        {
            s16 height;

            obj->y.w += obj->velY * 256;
            height = obj->y.h.i;
            if (height >= obj->originY) {
                obj->y.h.i += obj->originY - height;
            }
        }
        break;
    case 2:
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 mode = obj->limitY & 3;
            u16 oldY = obj->y.h.i;
            X06Path *path = (X06Path *)&obj->animSelect;
            s32 limit;
            /* Keep the landing flag separate from the height calculation. */
            register s32 landed asm("a0");

            switch (mode) {
            case 0:
                obj->animIndex = 0;
                break;
            case 1:
                obj->animIndex = Rand() & 3;
                if (path->speed == 0) {
                    obj->animIndex = 2;
                }
                break;
            case 2:
                obj->animIndex = (Rand() & 3) + 2;
                if (path->speed != 0) {
                    break;
                }
                /* Fall through. */
            case 3:
                obj->animIndex = 4;
                break;
            }

            landed = 0;
            {
                s32 base = obj->originY;
                u16 step = obj->animIndex;
                limit = step + base;
            }
            if ((s16)limit <= (s16)oldY) {
                landed = 1;
                obj->hitFlag = 1;
                obj->y.h.i += limit - oldY;
            } else {
                obj->hitFlag = 0;
            }
            onPath = landed;
        }
        if (onPath) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 128, 5);
#endif
            linked->anim = x06_actorAnimsA[0];
            Anim_ReloadCountdown(linked);
            obj->substate = 1;
            obj->substate2 = 0;
            obj->groundState = 0;
        }
        break;
    }
}

extern void *x06_linkedAnimsC[], *x06_linkedAnimsD[];

/* Follow the jump path, then delay restoring the linked animation. */
void x06_FollowJumpPathDelayRestore(Obj *obj) {
    s32 onPath;
    X06Path *path = (X06Path *)&obj->animSelect;
    Obj *linked = g_StageLinkedObj;

    {
        X06Path *path = (X06Path *)&obj->animSelect;

        switch (path->unk14) {
        case 0:
            if (obj->animTimer < 64) {
                if (obj->animTimer >= 62 && (g_PadHeld[0] & X06_PAD_UP)) {
                    *(X06Point **)obj->padA8 = x06_pathPointsB;
                    obj->animTimer -= 62;
                    path->unk14 = 2;
                }
            } else {
                path->unk14 = 1;
            }
            break;
        case 1:
            if ((u32)(obj->animTimer - 114) < 18) {
                path->unk18 = 1;
            } else {
                path->unk18 = 0;
            }
            break;
        case 2:
            if ((u32)(obj->animTimer - 53) < 25) {
                path->unk18 = 1;
            } else {
                path->unk18 = 0;
            }
            if (obj->animTimer == 119) {
                *(X06Point **)obj->padA8 = x06_pathPoints;
                obj->animTimer = 170;
                path->unk14 = 1;
            }
            break;
        }
    }
    x06_PathAddSpeed(obj);
    {
        X06Path *path = (X06Path *)&obj->animSelect;
        X06Point *point = *(X06Point **)obj->padA8;

        point += obj->animTimer;
        if (path->length > 0) {
            obj->originY = path->progress * obj->animStartFrame / path->length;
            obj->originY = obj->originY + point->y - 32;
        } else {
            obj->originY = point->y - 32;
        }
        obj->originZ = (rsin(path->heading) * path->progress) >> 20;
        obj->originX = (rcos(path->heading) * path->progress) >> 20;
        obj->x.h.i = point->x + obj->originX;
        obj->z.h.i = point->z + obj->originZ;
    }
    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        Pad_StartVibration(0, 1, 80, 60);
#endif
        obj->velY = -512;
        path->speed -= path->speed >> 2;
        if (path->speed < 0) {
            path->speed = 0;
        } else {
            obj->velY -= path->speed >> 2;
        }
        obj->substate2++;
        linked->anim = x06_linkedAnimsC[0];
        Anim_ReloadCountdown(linked);
        break;
    case 1:
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 0) {
            obj->velY = 0;
            obj->groundState = 2;
            obj->substate2++;
        }
        {
            s16 height;

            obj->y.w += obj->velY * 256;
            height = obj->y.h.i;
            if (height >= obj->originY) {
                obj->y.h.i += obj->originY - height;
            }
        }
        break;
    case 2:
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 mode = obj->limitY & 3;
            u16 oldY = obj->y.h.i;
            X06Path *path = (X06Path *)&obj->animSelect;
            s32 limit;
            /* Keep the landing flag separate from the height calculation. */
            register s32 landed asm("a0");

            switch (mode) {
            case 0:
                obj->animIndex = 0;
                break;
            case 1:
                obj->animIndex = Rand() & 3;
                if (path->speed == 0) {
                    obj->animIndex = 2;
                }
                break;
            case 2:
                obj->animIndex = (Rand() & 3) + 2;
                if (path->speed != 0) {
                    break;
                }
                /* Fall through. */
            case 3:
                obj->animIndex = 4;
                break;
            }

            landed = 0;
            {
                s32 base = obj->originY;
                u16 step = obj->animIndex;
                limit = step + base;
            }
            if ((s16)limit <= (s16)oldY) {
                landed = 1;
                obj->hitFlag = 1;
                obj->y.h.i += limit - oldY;
            } else {
                obj->hitFlag = 0;
            }
            onPath = landed;
        }
        if (onPath) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 160, 5);
#endif
            obj->substate2++;
            linked->anim = x06_linkedAnimsD[0];
            Anim_ReloadCountdown(linked);
            obj->timer = 12;
            obj->groundState = 0;
        }
        break;
    case 3:
        if (path->speed > 256) {
            path->speed -= 8;
        }
        if (--obj->timer == -1) {
            linked->anim = x06_actorAnimsA[0];
            Anim_ReloadCountdown(linked);
            obj->substate = 1;
            obj->substate2 = 0;
        }
        x06_SelectMotionOffsetApplyFalling(obj);
        if (obj->hitFlag) {
            obj->velX2 = path->speed >> 1;
        } else {
            obj->velX2 -= 16;
            if (obj->velX2 < 0) {
                obj->velX2 = 0;
            }
        }
        break;
    }
}

/* Reduce speed by the angle difference and set the upward velocity. */
void x06_ReduceSpeedAngleDifferenceSet(Obj *obj) {
    s16 *motion = (s16 *)&obj->animSelect;
    s16 angle;

    obj->substate = 5;
    obj->substate2 = 0;
    obj->velY = 512;
    angle = (obj->rot - motion[3]) & 0xFFF;
    if (angle == 0) {
        obj->velY += motion[1] / 4;
    } else {
        if ((u16)angle < 2048) {
            if (angle >= 512) {
                motion[1] /= 2;
            } else if (angle >= 256) {
                motion[1] -= motion[1] / 4;
            } else {
                motion[1] -= motion[1] / 6;
            }
            obj->velY += motion[1] / 2;
        } else {
            if (angle <= 3584) {
                motion[1] -= motion[1] / 4;
            } else if (angle <= 3840) {
                motion[1] -= motion[1] / 6;
            } else {
                motion[1] -= motion[1] / 8;
            }
            obj->velY += motion[1] / 3;
        }
        if (motion[1] < 0) {
            motion[1] = 0;
        }
    }
    obj->velY = -obj->velY;
}

extern void *x06_linkedAnimA, *x06_linkedAnimE;
extern s16 x06_pathLimits[];

/* Follow the course, handle jumps and update the player and camera angles. */
void x06_CourseFollow(Obj *obj) {
    s32 onPath;
    s32 *camera = (s32 *)g_CameraWork;
    Obj *linked = g_StageLinkedObj;
    X06Path *path = (X06Path *)&obj->animSelect;
    s16 diff;

    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->groundState = 0;
        obj->substate2 = 0;
        sp_CamRotY = -30;
        sp_CamRotX = 80;
        camera[8] = 128;
        camera[31] = -3840;
        sp_CamDistZ = -680;
        obj->hitFlag = 1;
        path->speed = 0;
        path->state = 0;
        path->progress = 0;
        path->total = 0;
        path->unk14 = 0;
        obj->animTimer = 0;
        obj->velX = 0;
        *(X06Point **)obj->padA8 = x06_pathPoints;
        obj->x.h.i = x06_pathPoints[obj->animTimer].x;
        obj->y.h.i = x06_pathPoints[obj->animTimer].y - 32;
        {
            /* Keep z in v0 and store it before copying x to the camera.
             * Single passes keep the y and z reads with their stores. */
            register u16 z asm("v0") = x06_pathPoints[obj->animTimer].z;
            *(volatile s16 *)&obj->z.h.i = z;
            sp_CameraX = obj->x.h.i;
            do { sp_CameraY = obj->y.h.i; } while (0);
            do { sp_CameraZ = obj->z.h.i; } while (0);
        }
        g_GameState.depthLayerCur = 0;
        x06_PathAdvanceSegment(obj);
        path->total += path->length;
        path->active = 128;
        path->unk1A = 30;
        path->elapsed = 0;
        path->unk18 = 0;
        path->unk16 = 0;
        g_MotocrossLastTime = 0;
        g_GameState.gameplayActive = 1;
        linked->anim = x06_actorAnimsA[0];
        Anim_ReloadCountdown(linked);
        obj->limitY = 0;
        break;
    case 1:
        x06_PathSpeedInput(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;

            switch (path->unk14) {
            case 0:
                if (obj->animTimer < 64) {
                    if (obj->animTimer >= 62 && (g_PadHeld[0] & X06_PAD_UP)) {
                        *(X06Point **)obj->padA8 = x06_pathPointsB;
                        obj->animTimer -= 62;
                        path->unk14 = 2;
                    }
                } else {
                    path->unk14 = 1;
                }
                break;
            case 1:
                if ((u32)(obj->animTimer - 114) < 18) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                break;
            case 2:
                if ((u32)(obj->animTimer - 53) < 25) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                if (obj->animTimer == 119) {
                    *(X06Point **)obj->padA8 = x06_pathPoints;
                    obj->animTimer = 170;
                    path->unk14 = 1;
                }
                break;
            }
        }
        x06_PathAddSpeed(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;
            X06Point *point = *(X06Point **)obj->padA8;

            point += obj->animTimer;
            if (path->length > 0) {
                obj->originY = path->progress * obj->animStartFrame / path->length;
                obj->originY = obj->originY + point->y - 32;
            } else {
                obj->originY = point->y - 32;
            }
            obj->originZ = (rsin(path->heading) * path->progress) >> 20;
            obj->originX = (rcos(path->heading) * path->progress) >> 20;
            obj->x.h.i = point->x + obj->originX;
            obj->z.h.i = point->z + obj->originZ;
        }
        x06_SelectMotionOffsetApplyFalling(obj);
        if (obj->hitFlag) {
            if (!g_HudHidden && !path->unk18 && (sp_PadPressed & sp_BtnJump)) {
                linked->anim = x06_linkedAnimA;
                Anim_ReloadCountdown(linked);
                {
                    u8 state = obj->substate;
                    /* Keep the base jump in a0 across the speed adjustment. */
                    register s32 jump asm("a0") = -768;
                    obj->substate = state + 1;
                    obj->hitFlag = 0;
                    obj->velY = jump;
                    obj->velY = jump - (path->speed >> 1);
                    obj->groundState = 1;
                }
            }
            obj->velX2 = path->speed >> 1;
        } else {
            obj->velX2 -= 16;
            if (obj->velX2 < 0) {
                obj->velX2 = 0;
            } else if (obj->velY > 512) {
                obj->substate = 3;
                obj->groundState = 2;
                linked->anim = x06_linkedAnimE;
                Anim_ReloadCountdown(linked);
            }
        }
        break;
    case 2:
        x06_PathSpeedInput(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;

            switch (path->unk14) {
            case 0:
                if (obj->animTimer < 64) {
                    if (obj->animTimer >= 62 && (g_PadHeld[0] & X06_PAD_UP)) {
                        *(X06Point **)obj->padA8 = x06_pathPointsB;
                        obj->animTimer -= 62;
                        path->unk14 = 2;
                    }
                } else {
                    path->unk14 = 1;
                }
                break;
            case 1:
                if ((u32)(obj->animTimer - 114) < 18) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                break;
            case 2:
                if ((u32)(obj->animTimer - 53) < 25) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                if (obj->animTimer == 119) {
                    *(X06Point **)obj->padA8 = x06_pathPoints;
                    obj->animTimer = 170;
                    path->unk14 = 1;
                }
                break;
            }
        }
        x06_PathAddSpeed(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;
            X06Point *point = *(X06Point **)obj->padA8;

            point += obj->animTimer;
            if (path->length > 0) {
                obj->originY = path->progress * obj->animStartFrame / path->length;
                obj->originY = obj->originY + point->y - 32;
            } else {
                obj->originY = point->y - 32;
            }
            obj->originZ = (rsin(path->heading) * path->progress) >> 20;
            obj->originX = (rcos(path->heading) * path->progress) >> 20;
            obj->x.h.i = point->x + obj->originX;
            obj->z.h.i = point->z + obj->originZ;
        }
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 0) {
            obj->velY = 0;
            obj->groundState = 2;
            obj->substate++;
        }
        {
            s16 height;

            obj->y.w += obj->velY * 256;
            height = obj->y.h.i;
            if (height >= obj->originY) {
                obj->y.h.i += obj->originY - height;
            }
        }
        break;
    case 3:
        x06_PathSpeedInput(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;

            switch (path->unk14) {
            case 0:
                if (obj->animTimer < 64) {
                    if (obj->animTimer >= 62 && (g_PadHeld[0] & X06_PAD_UP)) {
                        *(X06Point **)obj->padA8 = x06_pathPointsB;
                        obj->animTimer -= 62;
                        path->unk14 = 2;
                    }
                } else {
                    path->unk14 = 1;
                }
                break;
            case 1:
                if ((u32)(obj->animTimer - 114) < 18) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                break;
            case 2:
                if ((u32)(obj->animTimer - 53) < 25) {
                    path->unk18 = 1;
                } else {
                    path->unk18 = 0;
                }
                if (obj->animTimer == 119) {
                    *(X06Point **)obj->padA8 = x06_pathPoints;
                    obj->animTimer = 170;
                    path->unk14 = 1;
                }
                break;
            }
        }
        x06_PathAddSpeed(obj);
        {
            X06Path *path = (X06Path *)&obj->animSelect;
            X06Point *point = *(X06Point **)obj->padA8;

            point += obj->animTimer;
            if (path->length > 0) {
                obj->originY = path->progress * obj->animStartFrame / path->length;
                obj->originY = obj->originY + point->y - 32;
            } else {
                obj->originY = point->y - 32;
            }
            obj->originZ = (rsin(path->heading) * path->progress) >> 20;
            obj->originX = (rcos(path->heading) * path->progress) >> 20;
            obj->x.h.i = point->x + obj->originX;
            obj->z.h.i = point->z + obj->originZ;
        }
        obj->velX2 -= 16;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
        }
        obj->velY += 64;
        if (obj->velY > 2048) {
            obj->velY = 2048;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 mode = obj->limitY & 3;
            u16 oldY = obj->y.h.i;
            X06Path *path = (X06Path *)&obj->animSelect;
            s32 limit;
            /* Keep the landing flag separate from the height calculation. */
            register s32 landed asm("a0");

            switch (mode) {
            case 0:
                obj->animIndex = 0;
                break;
            case 1:
                obj->animIndex = Rand() & 3;
                if (path->speed == 0) {
                    obj->animIndex = 2;
                }
                break;
            case 2:
                obj->animIndex = (Rand() & 3) + 2;
                if (path->speed != 0) {
                    break;
                }
                /* Fall through. */
            case 3:
                obj->animIndex = 4;
                break;
            }

            landed = 0;
            {
                s32 base = obj->originY;
                u16 step = obj->animIndex;
                limit = step + base;
            }
            if ((s16)limit <= (s16)oldY) {
                landed = 1;
                obj->hitFlag = 1;
                obj->y.h.i += limit - oldY;
            } else {
                obj->hitFlag = 0;
            }
            onPath = landed;
        }
        if (onPath) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 224, 5);
#endif
            linked->anim = x06_actorAnimsA[0];
            Anim_ReloadCountdown(linked);
            obj->groundState = 0;
            x06_ReduceSpeedAngleDifferenceSet(obj);
        }
        break;
    case 4:
        x06_FollowJumpPathDelayRestore(obj);
        break;
    case 5:
        x06_FollowPathJumpRestoreLinked(obj);
        break;
    }

    if (path->unk16 && obj->animTimer <= 192) {
        g_MotocrossLastTime = ++path->elapsed;
        if (!path->active || path->elapsed > 10800) {
            path->speed -= 14;
            if (path->speed < 0) {
                /* Finish the speed reset before setting the end flags. */
                do { path->speed = 0; } while (0);
                g_InputLocked = 1;
                g_EventLocked = 1;
                obj->state = 2;
                obj->substate = 0;
            }
        } else if (--path->unk1A == 0) {
            s16 count = 1280 - path->speed;
            if (count < 0) {
                count = 0;
            } else {
                count >>= 8;
            }
            path->unk1A = x06_pathLimits[count];
            if (--path->active <= 0) {
                path->active = 0;
            }
        }
    }
    /* Schedule the accumulation before the camera check. */
    do { obj->velX += obj->velX2; } while (0);
    if (sp_CamPosX < g_CamBoundMaxX) {
        /* Reuse v0 for x and z so the z read follows the x store. */
        register s32 value asm("v0") = obj->x.w;
        *(s32 *)&sp_ViewCam.h[6] = value;
        sp_CamTargetY = obj->y.w;
        value = obj->z.w;
        *(s32 *)&sp_ViewCam.h[10] = value;
    }
    /* Turn toward the path slope and heading in steps of 40 or 24. */
    if (obj->hitFlag) {
        s32 angle = obj->rot;
        {
            s32 current = angle;
            s32 target = (u16)path->slope;
            s32 delta = (target - current) & 0xFFF;
            s16 diff = delta;
            s32 next;

            if (!diff) {
                next = current & 0xFFF;
                goto storeSlope;
            }
            if ((u16)diff < 2048) {
                if (diff >= 40) {
                    next = current + 40;
                } else if (diff >= 24) {
                    next = current + 24;
                } else {
                    next = current + delta;
                }
            } else {
                if (diff <= 4096 - 40) {
                    next = current - 40;
                } else if (diff <= 4096 - 24) {
                    next = current - 24;
                } else {
                    next = current + delta;
                }
            }
            next &= 0xFFF;
storeSlope:
            obj->rot = next;
        }
    }
    {
        s32 current = obj->rotY;
        s32 target = 4096 - (u16)path->heading;
        s32 delta = (target - current) & 0xFFF;
        s16 diff = delta;
        s32 next, heading;

        if (!diff) {
            heading = current & 0xFFF;
            goto storeHeading;
        }
        if ((u16)diff < 2048) {
            if (diff >= 40) {
                next = current + 40;
            } else if (diff >= 24) {
                next = current + 24;
            } else {
                next = current + delta;
            }
        } else {
            if (diff <= 4096 - 40) {
                next = current - 40;
            } else if (diff <= 4096 - 24) {
                next = current - 24;
            } else {
                next = current + delta;
            }
        }
        heading = next & 0xFFF;
storeHeading:
        obj->rotY = heading;
    }
    if (obj->animTimer <= 192) {
        g_ActiveTargetObj = path->total >> 8;
        diff = (((4096 - obj->rotY) & 0xFFF) - camera[9]) & 0xFFF;
        if (diff) {
            if ((u16)diff < 2048) {
                if (diff < 4) {
                    camera[9] += diff;
                } else {
                    camera[9] += 4;
                }
            } else if (diff <= 4096 - 4) {
                camera[9] -= 4;
            } else {
                camera[9] += diff;
            }
            camera[9] &= 0xFFF;
        }
        camera[9] &= 0xFFF;
    }
}

s32 x06_BlendModelMoveFourLinked(Obj *obj);
s32 x06_BlendNextModelInSeq(Obj *obj);

/* Start model transitions from the parent's state and oscillate while unpaused. */
void x06_StartModelTransParentsState(Obj *obj) {
    Obj *parent = obj->parent;
    s16 *motion = (s16 *)&parent->animSelect;

    switch (obj->substate) {
    case 0:
        obj->velY2 = 0;
        obj->velY = 0;
        obj->substate++;
        *(s32 *)&obj->animSelect = obj->originY;
        break;
    case 1:
        if (parent->groundState) {
            obj->substate++;
        } else if (!motion[14]) {
            obj->substate = 4;
        }
        break;
    case 2:
        if (!parent->groundState) {
            x06_BlendModelMoveFourLinked(obj);
            obj->substate++;
        }
        break;
    case 3:
        if (x06_BlendModelMoveFourLinked(obj) == 1) {
            obj->substate = 1;
        }
        break;
    case 4:
        x06_BlendNextModelInSeq(obj);
        break;
    }
    if (!g_EventLocked) {
        obj->velY2 = (obj->velY2 + 32) & 255;
        obj->velY = g_SinTable[obj->velY2];
        obj->originY = obj->animSelect + (obj->velY << 4);
    }
}

extern void *x06_childAnims[];
void x06_ResolveModelPtr(Obj *obj);

/* Initialize or update a linked model and its child transforms. */
void x06_InitUpdateLinkedModelChild(Obj *obj) {
    Obj *child;
    /* Keep the parent across the matrix operations. */
    register Obj *parent asm("s0");
    GteSVec angles;
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->active = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        ((GteMatrix *)obj->pad48)->t[0] = obj->x.h.i;
        ((GteMatrix *)obj->pad48)->t[1] = obj->y.h.i;
        ((GteMatrix *)obj->pad48)->t[2] = obj->z.h.i;
        switch (obj->variant) {
        case 0:
            for (child = obj->child; child; child = child->child) {
                child->parent = obj;
                child->originX = child->x.w - obj->x.w;
                child->originY = child->y.w - obj->y.w;
                child->originZ = child->z.w - obj->z.w;
            }
            obj->drawMode = 21;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;

                Gte_CopyBaseCameraMatrix(matrix);
                angles.x = obj->rotX;
                angles.y = obj->rotY;
                angles.z = obj->rot;
                RotMatrix(&angles, matrix);
            }
            if (!g_Area) {
                Obj *camera = Actor_AllocEffect();
                if (camera) {
                    camera->active = 1;
                    camera->type = OBJ_EFFECT_X06_CAM_OFFSET;
                    camera->originX = -4;
                    camera->originY = -22;
                    camera->originZ = 0;
                    camera->parent = obj;
                }
                g_StageLinkedObj = camera;
            }
            g_StageTaskObj = obj;
            break;
        case 1:
            parent = obj->parent;
            obj->drawMode = 21;
            obj->interactFlag = 0;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        case 2:
        case 3:
            parent = obj->parent;
            obj->drawMode = 21;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                rotation = &sp_WorkMatrix;
                RotMatrixZ(parent->velX, rotation);
                rotation = &sp_WorkMatrix;
                RotMatrixY(parent->animSelect, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        case 4:
        case 5:
            parent = obj->parent;
            obj->drawMode = 21;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                rotation = &sp_WorkMatrix;
                RotMatrixZ(parent->velX, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->variant) {
        case 0:
            if (!g_Area) {
                x06_CourseFollow(obj);
            } else {
                u8 sub = obj->substate;
                switch (sub) {
                case 0:
                    obj->substate = sub + 1;
                    obj->workA = 512;
                    obj->animSelect = 0;
                    obj->velX = 0;
                    break;
                case 1:
                    obj->workA -= 8;
                    if ((s16)obj->workA < 0) {
                        obj->workA = 0;
                        obj->substate++;
                    }
                    obj->velX2 = (s16)obj->workA >> 1;
                    obj->x.w += (s16)obj->workA * 256;
                    break;
                case 2:
                    break;
                }
                obj->velX += obj->velX2;
            }
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;

                Gte_CopyBaseCameraMatrix(matrix);
                angles.x = obj->rotX;
                angles.y = obj->rotY;
                angles.z = obj->rot;
                RotMatrix(&angles, matrix);
            }
            break;
        case 1:
            if (!g_Area) {
                x06_StartModelTransParentsState(obj);
            } else {
                Obj *root = obj->parent;
                u8 sub = obj->substate;
                switch (sub) {
                case 0:
#ifdef VERSION_JP
                    *(s16 *)&obj->actionId = 1;
                    obj->substate++;
#else
                    if (g_GameState.area == 1 && g_AreaEntry) {
                        *(s16 *)&obj->actionId = 3;
                        x06_ResolveModelPtr(obj);
                        obj->substate = 3;
                    } else {
                        *(s16 *)&obj->actionId = 1;
                        obj->substate++;
                    }
#endif
                    break;
                case 1:
                    if (!*(s16 *)&root->workA) {
                        obj->substate = sub + 1;
                    }
                    break;
                case 2:
                    if (x06_BlendNextModelInSeq(obj) == 2) {
                        obj->substate++;
                    }
                    break;
                }
            }
            parent = obj->parent;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        case 2:
        case 3:
            parent = obj->parent;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                rotation = &sp_WorkMatrix;
                RotMatrixZ(parent->velX, rotation);
                rotation = &sp_WorkMatrix;
                RotMatrixY(parent->animSelect, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        case 4:
        case 5:
            parent = obj->parent;
            {
                GteMatrix *matrix = (GteMatrix *)obj->pad48;
                /* Reload the scratch address in a0 and a1 for each matrix call. */
                register GteMatrix *work asm("a0");
                register GteMatrix *rotation asm("a1");

                work = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(work);
                rotation = &sp_WorkMatrix;
                RotMatrixZ(parent->velX, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
            }
            break;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (!obj->variant) {
            u8 sub = obj->substate;
            child = g_StageLinkedObj;
            switch (sub) {
            case 0:
                obj->substate = sub + 1;
                child->anim = x06_childAnims[0];
                Anim_ReloadCountdown(child);
                x06_SpawnClockDigitList(6, 100, 100);
                break;
            case 1:
                break;
            case 2:
                *(s16 *)((u8 *)obj + 0xD0) = 0;
                break;
            }
        }
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Initialize the task, advance its animation, or release it. */
void x06_InitTaskAdvanceAnimRelease(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 next;
        u16 direction;

        obj->active = 2;
        next = obj->state + 1;
        direction = obj->dirFlags;
        obj->rotX = 0;
        obj->rot = 0;
        obj->rotY = direction * 256;
        obj->state = next;
        break;
    }
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 0x80);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Resolve the object's model pointer through its table offset. */
void x06_ResolveModelPtr(Obj *obj) {
    /* Reuse the index register for the base address and read the table twice. */
    u8 *volatile *table = &sp_ModelFile;
    s32 *entry = (s32 *)*table;
    u32 address = *(s16 *)&obj->actionId;

    entry += (s32)address;
    address = (u32)*table;
    address += entry[1];

    *(u8 **)((u8 *)obj + 0xA0) = (u8 *)address;
}

typedef struct {
    u8 pad00[0xA0];
    u8 *source;
    u8 padA4[4];
    u8 *current;
    s16 index;
    u8 padAE[0xC4 - 0xAE];
    u8 *work, *target;
    s16 amount;
} X06Model;

extern u8 *sp_StageMesh3;

/* Blend the model and move the four linked objects apart and back. */
s32 x06_BlendModelMoveFourLinked(Obj *obj) {
    Obj *child;
    /* Preserve both model base reads before calculating the target. */
    /* Keep the target base in v1 while reading the file header. */
    register u8 *target asm("v1");
    u8 *header;

    switch (obj->substate3) {
    case 0:
        obj->animIndex = 768;
        obj->limitX = -72;
        obj->animStartFrame = 0;
        obj->drawMode = 22;
        obj->substate3++;
        header = sp_StageMesh3;
        target = (u8 *)sp_StageModels[9];
        ((X06Model *)obj)->target = target + ((s32 *)header)[1];
        ((X06Model *)obj)->work = g_ModelBlendBuf;
        ((X06Model *)obj)->current = g_ModelBlendBuf;
        Model_CopyVertexBlocks(((X06Model *)obj)->source, ((X06Model *)obj)->work);
        break;
    case 1:
        child = obj->child;
        obj->animStartFrame += obj->animIndex;
        obj->animIndex += obj->limitX;
        child->originX -= 0xA000;
        child = child->child;
        child->originX -= 0xA000;
        child = child->child;
        child->originX += 0xA000;
        child = child->child;
        child->originX += 0xA000;
        if (obj->animStartFrame > 4096) {
            obj->animStartFrame = 4096;
            obj->timer = 12;
            obj->substate3++;
        }
        goto blend;
    case 2:
        if (--obj->timer == -1) {
            obj->animIndex = 768;
            obj->limitX = -72;
            obj->substate3++;
        }
        break;
    case 3:
        child = obj->child;
        obj->animStartFrame -= obj->animIndex;
        obj->animIndex += obj->limitX;
        child->originX += 0xA000;
        child = child->child;
        child->originX += 0xA000;
        child = child->child;
        child->originX -= 0xA000;
        child = child->child;
        child->originX -= 0xA000;
        if (obj->animStartFrame < 0) {
            obj->animStartFrame = 0;
            obj->substate3++;
        }
    blend:
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 4:
        obj->drawMode = 21;
        obj->substate3 = 0;
        return 1;
    }
    return 0;
}

/* The caller keeps the header and the separately loaded target base live
   until the file offset has been read. */
#define BEGIN_MODEL_BLEND(obj, file, bank, rate) { \
    obj->animIndex = (rate); \
    obj->animStartFrame = 0; \
    obj->drawMode = 22; \
    obj->substate3++; \
    header = (file); \
    target = (u8 *)sp_StageModels[bank]; \
    ((X06Model *)obj)->target = target + ((s32 *)header)[1]; \
    ((X06Model *)obj)->work = g_ModelBlendBuf; \
    ((X06Model *)obj)->current = g_ModelBlendBuf; \
    Model_CopyVertexBlocks(((X06Model *)obj)->source, ((X06Model *)obj)->work); \
}

/* Blend to the next model in the sequence and adjust the camera offset. */
s32 x06_BlendNextModelInSeq(Obj *obj) {
    Obj *camera = g_StageLinkedObj;
    /* Keep the target base in v1 while reading the file header. */
    register u8 *target asm("v1");
    u8 *header;

    switch (obj->substate3) {
    case 0:
        if (((X06Model *)obj)->index == 0) {
            obj->substate3 = 1;
        } else if (((X06Model *)obj)->index == 1) {
            obj->substate3 = 3;
        } else if (((X06Model *)obj)->index == 2) {
            obj->substate3 = 5;
        }
        obj->limitY = 0;
        break;
    case 1:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh0, 6, 128);
        break;
    case 2:
        obj->animStartFrame -= obj->animIndex;
        if (obj->animStartFrame < -4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = -4096;
                m->index = 1;
                m->source = ((s32 *)sp_ModelFile)[2] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 1;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 3:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh1, 7, 128);
        break;
    case 4:
        /* Keep the amount update before the area check. */
        do {
            obj->animStartFrame -= obj->animIndex;
        } while (0);
        if (!g_Area) {
            obj->limitY += 16;
            camera->originY += obj->limitY >> 8;
            if (camera->originY > 0) {
                camera->originY = 0;
            }
        }
        if (obj->animStartFrame < -4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = -4096;
                m->index = 2;
                m->source = ((s32 *)sp_ModelFile)[3] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 1;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 5:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh2, 8, 128);
        break;
    case 6:
        /* Keep the amount update before the area check. */
        do {
            obj->animStartFrame -= obj->animIndex;
        } while (0);
        if (!g_Area) {
            obj->limitY += 16;
            camera->originY += obj->limitY >> 8;
            if (camera->originY > 0) {
                camera->originY = 0;
            }
        }
        if (obj->animStartFrame < -4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = -4096;
                m->index = 3;
                m->source = ((s32 *)sp_ModelFile)[4] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 2;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    }
    return 0;
}

/* Blend in reverse order and bounce once before settling on model zero. */
s32 x06_BlendInRevOrderBounce(Obj *obj) {
    /* Keep the target base in v1 while reading the file header. */
    register u8 *target asm("v1");
    u8 *header;

    switch (obj->substate3) {
    case 0:
        if (((X06Model *)obj)->index == 0) {
            obj->substate3 = 1;
        } else if (((X06Model *)obj)->index == 1) {
            obj->substate3 = 3;
        } else if (((X06Model *)obj)->index == 2) {
            obj->substate3 = 5;
        }
        break;
    case 1:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh2, 8, 96);
        break;
    case 2:
        obj->animStartFrame += obj->animIndex;
        if (obj->animStartFrame > 4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = 4096;
                m->index = 2;
                m->source = ((s32 *)sp_ModelFile)[3] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 1;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 3:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh1, 7, 256);
        break;
    case 4:
        obj->animStartFrame += obj->animIndex;
        if (obj->animStartFrame > 4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = 4096;
                m->index = 1;
                m->source = ((s32 *)sp_ModelFile)[2] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 1;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 5:
        BEGIN_MODEL_BLEND(obj, sp_StageMesh0, 6, 512);
        break;
    case 6:
        obj->animStartFrame += obj->animIndex;
        if (obj->animStartFrame > 4096) {
            obj->animIndex = -640;
            obj->substate3++;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 7:
        obj->animStartFrame += obj->animIndex;
        if (obj->animStartFrame < 2048) {
            obj->animIndex = 640;
            obj->substate3++;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    case 8:
        obj->animStartFrame += obj->animIndex;
        if (obj->animStartFrame > 4096) {
            {
                X06Model *m = (X06Model *)obj;

                obj->animStartFrame = 4096;
                /* Keep the reset before the model table reads. */
                *(volatile s16 *)&m->index = 0;
                m->source = ((s32 *)sp_ModelFile)[1] + (u8 *)sp_StageModels[15];
                obj->drawMode = 21;
                obj->substate3 = 0;
            }
            return 1;
        }
        {
            X06Model *m = (X06Model *)obj;

            m->amount = obj->animStartFrame;
            Model_CopyVertexBlocks(m->source, m->work);
            Model_ApplyVertexDeltas(m->work, m->target, m->amount);
        }
        break;
    }
    return 0;
}

#undef BEGIN_MODEL_BLEND

extern void *x06_subtypeAnims[];
extern s32 g_CamPitchOffset;

/* Position the sprite relative to the camera and draw it within the visible range. */
void x06_PosSpriteRelCamDraw(Obj *obj) {
    u8 state = obj->state;
    s16 x, y;

    switch (state) {
    case 0:
        obj->renderFlags = 0;
        obj->tpage = 14;
#ifdef VERSION_EU
        obj->y.h.i += 96;
#endif
        obj->anim = x06_subtypeAnims[obj->subtype];
        obj->depth = 3;
        obj->model = sp_TexSlots[3];
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        x = (s16)(obj->originX - sp_ViewLeft + ((g_CamScrollMode >> 8) * 4)) >> 3;
#ifdef VERSION_EU
        y = (s16)(obj->originY - sp_ViewY[6] - ((g_CamPitchOffset >> 8) * 8)) >> 2;
#else
        y = (s16)(obj->originY - sp_ViewY[0] - ((g_CamPitchOffset >> 8) * 8)) >> 2;
#endif
        /* The scalar Z store keeps both camera reads ahead of the position writes. */
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        obj->x.h.i = x;
        obj->y.h.i = y;
        if (obj->x.h.i - 64 <= 320 && obj->x.h.i + 64 >= 0) {
            if (obj->subtype != 5 || (u32)((u16)sp_CamPosX - 2000) <= 900) {
                obj->inView = 1;
                ObjList6_Push(obj);
            }
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

s32 x06_SubmitVisible(Obj *);
extern u8 g_ItemHandlerIds[];
extern void (*g_ItemCollectHandlers[])(Obj *);

/* Initialize, animate, dispatch, or release the item according to its state. */
void x06_InitAnimDispatchReleaseItem(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 state;
        Item_InitFromDesc(obj);
        state = obj->state;
        obj->active = 2;
        obj->state = state + 1;
        break;
    }
    case 1:
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
#else
        if (x06_SubmitVisible(obj)) {
#endif
            Anim_Tick(obj);
        }
        break;
    case 2:
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} X06Sprite8;

void SetSprt8(void *);

/* Allocate and submit an eight-pixel sprite using the selected palette. */
void x06_DrawSprite8(s16 x, s16 y, u8 u, u8 v, s32 palette) {
    X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

    SetSprt8(sprite);
    sprite->code |= 1;
    SetSemiTrans(sprite, 0);
    sprite->x = x;
    sprite->y = y;
    sprite->u = u;
    sprite->v = v;
    sprite->clut = GetClut(0x170, 0x1F0 + (s16)palette);
    AddPrim(sp_CurFrameBuffer + 4, sprite);
    sp_NextPrim += sizeof(*sprite);
}

/* Reset the event counters and arm the update. */
void x06_ResetEventCountersArmUpdate(void) {
    g_HudState[0] = 1;
    g_HudState[2] = 0;
    g_HudState[3] = 0;
    *(s16 *)(g_HudState + 0x4C) = 1;
    *(s16 *)(g_HudState + 0x4A) = 0;
}

extern s16 g_HudFlashTimer;
void x06_DrawEventHud(u8 *context);

/* Reset the countdown while paused and draw when the event is ready. */
void x06_ResetCountdownPausedDrawEvent(void) {
    u8 *context = g_HudState;

    if (g_GameState.gameplayActive != 0) {
        if (g_GameState.inputLocked != 0) {
            g_HudFlashTimer = 120;
        }
#ifdef VERSION_JP
        if (g_HudFlashTimer == 0 && context[0]) {
#else
        if (g_HudFlashTimer == 0 && (context[0] & 1)) {
#endif
            x06_DrawEventHud(context);
        }
    }
}

void x06_DrawLiveTime(u8 *, s16, s16);
void x06_DrawTargetTime(u8 *, s16, s16);
void x06_AnimIconZeroDrawGauge(u8 *, s32, s16, s16);
void x06_DrawCounterDigits(u8 *, s16, s16);

/* Draw the event HUD using separate sprite banks for the gauge and counter. */
void x06_DrawEventHud(u8 *context) {
    DrawEnvBuf env;

    GetDrawEnv(&env);
    Gfx_AddDrawMode((u16)env.tpage, 1);
    *(u32 *)(context + 0x18) = sp_StageSpriteModels[0];
    x06_DrawLiveTime(context, 16, 16);
    x06_DrawTargetTime(context, 16, 26);
#ifdef VERSION_EU
    x06_AnimIconZeroDrawGauge(context, 0, 136, 240);
    *(u32 *)(context + 0x18) = sp_CommonEffectModel;
    x06_DrawCounterDigits(context, 24, 240);
#else
    x06_AnimIconZeroDrawGauge(context, 0, 136, 208);
    *(u32 *)(context + 0x18) = sp_CommonEffectModel;
    x06_DrawCounterDigits(context, 24, 208);
#endif
}

/* Draw the live time label, separators and five digits. */
void x06_DrawLiveTime(u8 *context, s16 x, s16 y) {
    s16 frames = g_MotocrossLastTime;
    s16 value, digit;

    /* Stage each glyph's X and U before allocating the sprite. */
    {
        u8 u = 32;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = x;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 40;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 8;
        u8 u = 72;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 32;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 16;
        u8 u = 104;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 32;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 24;
        u8 u = 40;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 32;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 48;
        u8 u = 56;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 16;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 72;
        u8 u = 16;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 16;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }

    value = frames / 3600;
    digit = value % 10;
    {
        s16 px = x + 40;
        u8 u = digit * 8;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 24;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }

    value = frames / 60;
    value %= 60;
    {
        s16 tens = value / 10;
        s16 units;

        tens %= 10;
        units = value % 10;
        {
            s16 px = x + 56;
            u8 u = tens * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
        {
            s16 px = x + 64;
            u8 u = units * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
    }

    value = frames % 60;
    value = value * 100 / 60;
    {
        s16 tens = value / 10;
        s16 units;

        tens %= 10;
        units = value % 10;
        {
            s16 px = x + 80;
            u8 u = tens * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
        {
            s16 px = x + 88;
            u8 u = units * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
    }
    Gfx_AddDrawMode(21, 1);
}

/* Draw the threshold time label, separators and five digits. */
void x06_DrawTargetTime(u8 *context, s16 x, s16 y) {
    s16 value, digit;

    /* Stage each glyph's X and U before allocating the sprite. */
    {
        u8 u = 16;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = x;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 32;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 8;
        u8 u = 40;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 32;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 16;
        u8 u = 24;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 40;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 24;
        u8 u = 32;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 40;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 48;
        u8 u = 56;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 16;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }
    {
        s16 px = x + 72;
        u8 u = 16;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 16;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }

    value = g_MotocrossTime1st / 3600;
    digit = value % 10;
    {
        s16 px = x + 40;
        u8 u = digit * 8;
        X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

        SetSprt8(sprite);
        sprite->code |= 1;
        SetSemiTrans(sprite, 0);
        sprite->x = px;
        sprite->y = y;
        sprite->u = u;
        sprite->v = 24;
        sprite->clut = GetClut(0x170, 0x1F0);
        AddPrim(sp_CurFrameBuffer + 4, sprite);
        sp_NextPrim += sizeof(*sprite);
    }

    value = g_MotocrossTime1st / 60;
    value %= 60;
    {
        s16 tens = value / 10;
        s16 units;

        tens %= 10;
        units = value % 10;
        {
            s16 px = x + 56;
            u8 u = tens * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
        {
            s16 px = x + 64;
            u8 u = units * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
    }

    value = g_MotocrossTime1st % 60;
    value = value * 100 / 60;
    {
        s16 tens = value / 10;
        s16 units;

        tens %= 10;
        units = value % 10;
        {
            s16 px = x + 80;
            u8 u = tens * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
        {
            s16 px = x + 88;
            u8 u = units * 8;
            X06Sprite8 *sprite = (X06Sprite8 *)sp_NextPrim;

            SetSprt8(sprite);
            sprite->code |= 1;
            SetSemiTrans(sprite, 0);
            sprite->x = px;
            sprite->y = y;
            sprite->u = u;
            sprite->v = 24;
            sprite->clut = GetClut(0x170, 0x1F0);
            AddPrim(sp_CurFrameBuffer + 4, sprite);
            sp_NextPrim += sizeof(*sprite);
        }
    }
    Gfx_AddDrawMode(21, 1);
}

extern u16 x06_iconStateVals[];
extern u16 x06_iconFrameIds[];
extern u16 *x06_defaultIconFrame;

/* Animate the icon at zero and draw the gauge over its background. */
void x06_AnimIconZeroDrawGauge(u8 *context, s32 unused, s16 x, s16 y) {
    Obj *task = g_StageTaskObj;
    TileRect rect;
    u16 icon;

    if (*(u16 *)((u8 *)task + 0xD0) == 0) {
        if (--*(s16 *)(context + 0x4C) == 0) {
            if (++*(s16 *)(context + 0x4A) >= 3) {
                *(s16 *)(context + 0x4A) = 0;
            }
            *(s16 *)(context + 0x4C) = x06_iconStateVals[*(s16 *)(context + 0x4A) * 2];
        }
        icon = x06_iconFrameIds[*(s16 *)(context + 0x4A) * 2];
    } else {
        icon = *x06_defaultIconFrame;
    }
    Gfx_DrawTransSprtMultipart(context, x, y, icon);
    Gfx_AddDrawMode(7, 1);
    rect.x = x - 64;
    rect.y = y - 4;
    rect.w = *(u16 *)((u8 *)task + 0xD0);
    rect.h = 8;
    Gfx_AddTileFront(&rect, 255, 255, 0);
    rect.x = x - 64;
    rect.y = y - 4;
    rect.w = 128;
    rect.h = 8;
    Gfx_AddTileFront(&rect, 32, 32, 32);
}

extern u16 *g_HudCountIconAnims[];

/* Draw one or two counter digits and the accompanying icon. */
void x06_DrawCounterDigits(u8 *context, s16 x, s16 y) {
    u8 *count = &g_PlayerLives;
    s32 icon;

    if (*count - 1 >= 10) {
        icon = *g_HudDigitAnims[(*count - 1) / 10];
        Gfx_DrawTransSprtFrame(context, x - 5, y, icon);
        Gfx_DrawTransSprtFrame(context, x + 5, y, *g_HudDigitAnims[(*count - 1) % 10]);
    } else {
        icon = *g_HudCountIconAnims[*count];
        Gfx_DrawTransSprtFrame(context, x, y, icon);
    }
    Gfx_DrawTransSprtFrame(context, x, y - 4, g_HudSprtFrame);
    Gfx_AddDrawMode(21, 1);
}

typedef struct {
    u32 tag, color;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X06Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X06Part;

/* Draw visible sprite parts at their original size with optional mirroring. */
void x06_DrawSpriteParts(Obj *obj) {
    X06Quad *quad;
    X06Part *part;
    s16 *frame;
    s32 count;
    /* Keep the two vertex coordinates live across the width load.
       The volatile stores preserve the order of the coordinate copies. */
    u32 width;
    u16 left;
    u16 top;

    if (!obj->anim) {
        return;
    }
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    frame = (s16 *)obj->model + *(s16 *)obj->anim * 2;
    count = frame[0];
    part = (X06Part *)(*(volatile s32 *)&obj->model + frame[1]);
    do {
        quad = (X06Quad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            quad->x0 = sp_ProjXY + part->x;
            *(volatile s16 *)&quad->y0 = (sp_ProjXY >> 16) + part->y;
            left = *(volatile u16 *)&quad->x0;
            width = part->width;
            top = *(volatile u16 *)&quad->y0;
            *(volatile u16 *)&quad->x2 = left;
            quad->y1 = top;
            quad->x1 = *(volatile u16 *)&quad->x0 + width;
        } else {
            quad->x0 = sp_ProjXY - part->x;
            *(volatile s16 *)&quad->y0 = (sp_ProjXY >> 16) + part->y;
            left = *(volatile u16 *)&quad->x0;
            width = part->width;
            top = *(volatile u16 *)&quad->y0;
            *(volatile u16 *)&quad->x2 = left;
            quad->y1 = top;
            quad->x1 = *(volatile u16 *)&quad->x0 - width;
        }
        quad->y2 = quad->y0 + part->height;
        quad->x3 = quad->x1;
        *(volatile s16 *)&quad->y3 = quad->y2;
        {
            s32 failed;
            /* Load depth before the signed layer. */
            register s32 z asm("v1");

            if (Gfx_IsQuadOnScreen((u8 *)quad)) {
                ((u8 *)quad)[7] = 0x2D;
                SetSemiTrans(quad, obj->renderFlags >> 7);
                quad->uv0 = part->uv0;
                quad->uv1 = part->uv1;
                quad->uv2 = part->uv2;
                quad->uv3 = part->uv3;
                ((u16 *)&quad->uv1)[1] += obj->tpage;
                if (obj->renderFlags & 1) {
                    ((u16 *)&quad->uv0)[1] = obj->clut;
                }
                if (obj->fixedDepth) {
                    u32 flag = 0x09000000;
                    s32 offset = obj->depth * 4;
                    /* Keep the table base in v0 for the offset-first addition. */
                    register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                    u32 *entry;
                    u32 previous;

                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)quad;
                        quad->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    z = sp_ProjZ;
                    {
                        u32 flag = 0x09000000;
                        s32 offset = (obj->depth + z) * 4;
                        /* Keep the table base in v0 for the offset-first addition. */
                        register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                        u32 *entry;
                        u32 previous;

                        if (offset < 0) {
                            offset = 0;
                        }
                        entry = (u32 *)(offset + start);
                        if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                            failed = 1;
                        } else {
                            previous = *entry;
                            *entry = (u32)quad;
                            quad->tag = previous | flag;
                            failed = 0;
                        }
                    }
                }
                if (!failed) {
                    sp_NextPrim += sizeof(*quad);
                }
            }
        }
        part++;
    } while (--count);
}

/* Scale the animation frame and draw its visible parts with optional mirroring. */
void x06_ScaleAnimFrameDrawVis(Obj *obj) {
    X06Quad *quad;
    X06Part *part;
    s16 *frame;
    /* Keep the frame base live across the scale load. */
    register s16 *base asm("v1");
    s32 count;
    u32 width, scale;

    if (!obj->anim) {
        return;
    }
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    base = (s16 *)obj->model;
    scale = obj->scale >> 4;
    frame = base + *(s16 *)obj->anim * 2;
    count = frame[0];
    /* Reload the part base after reading the frame header. */
    part = (X06Part *)(*(volatile s32 *)&obj->model + frame[1]);
    do {
        quad = (X06Quad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            quad->x0 = sp_ProjXY + (part->x * scale >> 8);
            quad->y0 = (sp_ProjXY >> 16) + (part->y * scale >> 8);
            width = part->width * scale >> 8;
            quad->x2 = quad->x0;
            quad->y1 = quad->y0;
            quad->x1 = quad->x0 + width;
        } else {
            quad->x0 = sp_ProjXY - (part->x * scale >> 8);
            quad->y0 = (sp_ProjXY >> 16) + (part->y * scale >> 8);
            width = part->width * scale >> 8;
            quad->x2 = quad->x0;
            quad->y1 = quad->y0;
            quad->x1 = quad->x0 - width;
        }
        quad->y2 = quad->y0 + (part->height * scale >> 8);
        quad->x3 = quad->x1;
        /* Finish the last vertex before passing the quad for clipping. */
        *(volatile s16 *)&quad->y3 = quad->y2;
        {
            s32 failed;
            /* Load depth before the signed layer. */
            register s32 z asm("v1");

            if (Gfx_IsQuadOnScreen((u8 *)quad)) {
                ((u8 *)quad)[7] = 0x2D;
                SetSemiTrans(quad, obj->renderFlags >> 7);
                quad->uv0 = part->uv0;
                quad->uv1 = part->uv1;
                quad->uv2 = part->uv2;
                quad->uv3 = part->uv3;
                ((u16 *)&quad->uv1)[1] += obj->tpage;
                if (obj->renderFlags & 1) {
                    ((u16 *)&quad->uv0)[1] = obj->clut;
                }
                if (obj->fixedDepth) {
                    u32 flag = 0x09000000;
                    s32 offset = obj->depth * 4;
                    /* Keep the table base in v0 for the offset-first addition. */
                    register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                    u32 *entry;
                    u32 previous;

                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)quad;
                        quad->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    z = sp_ProjZ;
                    {
                        u32 flag = 0x09000000;
                        s32 offset = (obj->depth + z) * 4;
                        /* Keep the table base in v0 for the offset-first addition. */
                        register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                        u32 *entry;
                        u32 previous;

                        if (offset < 0) {
                            offset = 0;
                        }
                        entry = (u32 *)(offset + start);
                        if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                            failed = 1;
                        } else {
                            previous = *entry;
                            *entry = (u32)quad;
                            quad->tag = previous | flag;
                            failed = 0;
                        }
                    }
                }
                if (!failed) {
                    sp_NextPrim += sizeof(*quad);
                }
            }
        }
        part++;
    } while (--count);
}

extern s32 sp_RenderTemp;

/* Shift each product before adding it to the projected origin. */
#define X06_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* GCC assigns a different temporary to the first product at two corners.
 * Keep it in t1 for the unscaled top corner and a0 for the scaled lower
 * corner, with the table coefficient in v0 and the second product in v1.
 * Single-pass loops here change the allocation of the table addresses. */
#define X06_TOP_X(dst, x, dx, dy, back) { \
    register s32 coefficient asm("v0") = g_CosTable256[back]; \
    register s32 first asm("t1") = -(dx) * coefficient; \
    register s32 second asm("v1"); \
    coefficient = g_CosTable256[((back) + 192) & 255]; \
    second = -(dy); \
    second *= coefficient; \
    coefficient = first >> 12; \
    (dst) = (x) + coefficient + (second >> 12); \
}

/* Reverse the product registers and narrow the partial sum on the
 * other two top projections. */
#define X06_TOP(dst, origin, table, dx, dy, angle, turn) { \
    register s32 coefficient asm("v0") = (table)[angle]; \
    register s32 first asm("v1") = (dx) * coefficient; \
    register s16 partial asm("v0"); \
    register s32 second asm("t1"); \
    coefficient = (table)[((angle) + (turn)) & 255]; \
    second = -(dy) * coefficient; \
    partial = (origin) + (first >> 12); \
    first = second >> 12; \
    (dst) = partial + first; \
}

/* Draw the rotated sprite, mirroring the parts by facing. */
void x06_DrawSpritePartsRotated(Obj *obj) {
    X06Quad *quad;
    X06Part *part;
    /* Keep the frame in a1 and reload its base for the part offset. */
    register s16 *frame asm("a1");
    s32 screen;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;

    if (!obj->anim) {
        return;
    }
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X06Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        dx = part->x;
        dy = part->y;
        quad = (X06Quad *)sp_NextPrim;
        width = part->width;
        height = part->height;
        if (obj->dirFlags & 1) {
            X06_TOP_X(quad->x0, x, dx, dy, back);
            X06_TOP(quad->y0, y, g_SinTable, -dx, dy, back, 192);
            X06_TOP(quad->x1, x, g_CosTable256, dx + width, dy, angle, 64);
            quad->y1 = X06_PROJECT(y, g_SinTable, dx + width, -dy, angle, 64);
            quad->x2 = X06_PROJECT(x, g_CosTable256, -dx, dy + height, back, 64);
            quad->y2 = X06_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x3 = X06_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y3 = X06_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        } else {
            dx = -(dx + width);
            X06_TOP_X(quad->x1, x, dx, dy, back);
            X06_TOP(quad->y1, y, g_SinTable, -dx, dy, back, 192);
            X06_TOP(quad->x0, x, g_CosTable256, dx + width, dy, angle, 64);
            quad->y0 = X06_PROJECT(y, g_SinTable, dx + width, -dy, angle, 64);
            quad->x3 = X06_PROJECT(x, g_CosTable256, -dx, dy + height, back, 64);
            quad->y3 = X06_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x2 = X06_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y2 = X06_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        }
        {
            s32 failed;
            /* Load depth before the signed layer. */
            register s32 z asm("v1");

            if (Gfx_IsQuadOnScreen((u8 *)quad)) {
                ((u8 *)quad)[7] = 0x2D;
                SetSemiTrans(quad, obj->renderFlags >> 7);
                quad->uv0 = part->uv0;
                quad->uv1 = part->uv1;
                quad->uv2 = part->uv2;
                quad->uv3 = part->uv3;
                ((u16 *)&quad->uv1)[1] += obj->tpage;
                if (obj->renderFlags & 1) {
                    ((u16 *)&quad->uv0)[1] = obj->clut;
                }
                if (obj->fixedDepth) {
                    u32 flag = 0x09000000;
                    s32 offset = obj->depth * 4;
                    /* Keep the table base in v0 for the offset-first addition. */
                    register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                    u32 *entry;
                    u32 previous;

                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)quad;
                        quad->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    z = sp_ProjZ;
                    {
                        u32 flag = 0x09000000;
                        s32 offset = (obj->depth + z) * 4;
                        /* Keep the table base in v0 for the offset-first addition. */
                        register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                        u32 *entry;
                        u32 previous;

                        if (offset < 0) {
                            offset = 0;
                        }
                        entry = (u32 *)(offset + start);
                        if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                            failed = 1;
                        } else {
                            previous = *entry;
                            *entry = (u32)quad;
                            quad->tag = previous | flag;
                            failed = 0;
                        }
                    }
                }
                if (!failed) {
                    sp_NextPrim += sizeof(*quad);
                }
            }
        }
        part++;
    } while (--sp_RenderTemp);
}

#undef X06_TOP_X
#undef X06_TOP

#define X06_SCALED_LOWER_X(dst, x, dx, dy, back) { \
    register s32 coefficient asm("v0") = g_CosTable256[back]; \
    register s32 first asm("a0") = -(dx) * coefficient; \
    register s32 second asm("v1"); \
    coefficient = g_CosTable256[((back) + 64) & 255]; \
    second = (dy); \
    second *= coefficient; \
    coefficient = first >> 12; \
    (dst) = (x) + coefficient + (second >> 12); \
}

/* Draw the scaled and rotated sprite, mirroring the parts by facing. */
void x06_DrawSpritePartsScaled(Obj *obj) {
    X06Quad *quad;
    X06Part *part;
    /* Keep the frame in a1 and reload its base for the part offset. */
    register s16 *frame asm("a1");
    s32 screen;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    u32 scale;

    if (!obj->anim) {
        return;
    }
    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    scale = obj->scale >> 4;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X06Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        dx = (part->x * scale) >> 8;
        dy = (part->y * scale) >> 8;
        width = (part->width * scale) >> 8;
        height = (part->height * scale) >> 8;
        quad = (X06Quad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            quad->x0 = X06_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y0 = X06_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x1 = X06_PROJECT(x, g_CosTable256, dx + width, -dy, angle, 64);
            quad->y1 = X06_PROJECT(y, g_SinTable, dx + width, -dy, angle, 64);
            X06_SCALED_LOWER_X(quad->x2, x, dx, dy + height, back);
            quad->y2 = X06_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x3 = X06_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y3 = X06_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X06_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y1 = X06_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x0 = X06_PROJECT(x, g_CosTable256, dx + width, -dy, angle, 64);
            quad->y0 = X06_PROJECT(y, g_SinTable, dx + width, -dy, angle, 64);
            X06_SCALED_LOWER_X(quad->x3, x, dx, dy + height, back);
            quad->y3 = X06_PROJECT(y, g_SinTable, -dx, dy + height, back, 64);
            quad->x2 = X06_PROJECT(x, g_CosTable256, dx + width, dy + height, angle, 192);
            quad->y2 = X06_PROJECT(y, g_SinTable, dx + width, dy + height, angle, 192);
        }
        {
            s32 failed;
            /* Load depth before the signed layer. */
            register s32 z asm("v1");

            if (Gfx_IsQuadOnScreen((u8 *)quad)) {
                ((u8 *)quad)[7] = 0x2D;
                SetSemiTrans(quad, obj->renderFlags >> 7);
                quad->uv0 = part->uv0;
                quad->uv1 = part->uv1;
                quad->uv2 = part->uv2;
                quad->uv3 = part->uv3;
                ((u16 *)&quad->uv1)[1] += obj->tpage;
                if (obj->renderFlags & 1) {
                    ((u16 *)&quad->uv0)[1] = obj->clut;
                }
                if (obj->fixedDepth) {
                    u32 flag = 0x09000000;
                    s32 offset = obj->depth * 4;
                    /* Keep the table base in v0 for the offset-first addition. */
                    register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                    u32 *entry;
                    u32 previous;

                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)quad;
                        quad->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    z = sp_ProjZ;
                    {
                        u32 flag = 0x09000000;
                        s32 offset = (obj->depth + z) * 4;
                        /* Keep the table base in v0 for the offset-first addition. */
                        register u32 start asm("v0") = (u32)(sp_CurFrameBuffer + 16);
                        u32 *entry;
                        u32 previous;

                        if (offset < 0) {
                            offset = 0;
                        }
                        entry = (u32 *)(offset + start);
                        if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                            failed = 1;
                        } else {
                            previous = *entry;
                            *entry = (u32)quad;
                            quad->tag = previous | flag;
                            failed = 0;
                        }
                    }
                }
                if (!failed) {
                    sp_NextPrim += sizeof(*quad);
                }
            }
        }
        part++;
    } while (--sp_RenderTemp);
}

#undef X06_SCALED_LOWER_X
#undef X06_PROJECT

/* Classify the current value against the three thresholds. */
s32 x06_ClassifyThreshold(void) {
    s32 value = g_MotocrossLastTime;
    s32 result;

    if (g_MotocrossTime3rd < value) {
        result = -1;
    } else if (g_MotocrossTime2nd < value) {
        result = 2;
    } else {
        result = g_MotocrossTime1st < value;
    }
    return result;
}

/* Trigger the contact reaction and decrement the linked task counter. */
void x06_TriggerContactReactDecLinked(Obj *obj, Obj *other) {
    /* Keep the combined result in v0 for the final contact check. */
    register s32 overlap asm("v0");

    if (!g_GameplayActive) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 0x14) >= 0x29) {
        overlap = 0;
        goto checked;
    }
    if ((u16)((obj->xRef->h.i - other->xRef->h.i) + (obj->boxHalfW + other->boxHalfW)) > obj->boxW + other->boxW) {
        overlap = 0;
        goto checked;
    }
    overlap = (u16)((obj->y.h.i - other->y.h.i) + (obj->boxHalfH + other->boxHalfH)) <= obj->boxH + other->boxH;
checked:
#ifdef VERSION_JP
    if (overlap) {
#else
    if (overlap && sp_ContactBlocked == 0) {
#endif
        Obj *task;
        Fix32 *otherX = other->xRef;
        Fix32 *x;
        s32 px, py;
        s32 firstX, secondX;

        other->active = 2;
        x = obj->xRef;
        px = other->x.h.i;
        py = other->y.h.i;
        secondX = otherX->h.i;
        firstX = x->h.i;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        other->dirFlags = secondX < firstX;
        Effect_Spawn(0, px, py, other->z.h.i);
        task = g_StageTaskObj;
        task->substate = 4;
        task->substate2 = 0;
        if ((*(s16 *)((u8 *)task + 0xD0) -= 0x10) < 0) {
            *(s16 *)((u8 *)task + 0xD0) = 0;
        }
        sp_ScanCount = 0;
    }
}

extern void Contact_UpdateOverlappingQueued(Obj *obj);
extern void Contact_DispatchPlayerQueue21C(Obj *obj);

/* Run both player update routines. */
void x06_RunPlayerUpdateRoutines(void) {
    Obj *player = &g_Player;

    Contact_UpdateOverlappingQueued(player);
    Contact_DispatchPlayerQueue21C(player);
}
