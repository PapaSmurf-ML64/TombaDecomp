#include "common.h"
#include "info.h"

/* Second source file of the info3 overlay: its jump tables start a new
 * rodata object at 0x800E7758. The text boundary is provisional: the
 * file starts somewhere after info3_PlayerTask, at or before info3_MapResolveSlope. */

extern SAnimSet info3_animSets[];
extern u8 *info3_mapCellFlags;
extern u8 g_EvTheThiefsDoor, g_EvMillionYearOldWish;
void info3_PushOutOfCell(Obj *obj, s16 x, s16 y, s16 flags);
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void info3_PlayerRectTriggerCheck(Obj *obj);
extern Obj **sp_ObjList2;

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 info3_MapResolveSlope(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->active & 4;
    if (flag) {
        return flag;
    }
    row = (py + 0x540) >> 3;
    width = &g_MapView.w;
    {
        /* Keep the column in v0 until the sum goes into v1, before loading the map. */
        register s32 column __asm__("v0") = (s16)x >> 3;
        register u16 index __asm__("v1") = column + row * *width;
        initial = info3_mapCellFlags[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register u16 index __asm__("v1");
        register s32 sample __asm__("v0");

        info3_PushOutOfCell(obj, x, y, angle);
        py = sp_ProjZ;
        sample = sp_ProjXY;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample >>= 3;
        index = sample + ((py + 0x540) >> 3) * *width;
        sample = info3_mapCellFlags[index] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}

/* Sets unk68 if the map cell at (x, y + 0x540) has flag 0x80. */
void info3_MapCellFlag(Obj *obj, s16 x, s16 y) {
    if (!(obj->active & 4)) {
        s32 row = ((y + 0x540) >> 3) * g_MapView.w;
        u8 cell = info3_mapCellFlags[(s16)((x >> 3) + row)];
        obj->onFlaggedCell = 0;
        if (cell & 0x80) {
            obj->onFlaggedCell = 1;
        }
    }
}

extern void *info3_variantAnims[][8];
extern u8 info3_rewardItems[][2];

/* Set the animation and activate the event when its required flag is set. */
void info3_EventFlagTrigger(Obj *obj) {
    u8 phase = obj->substate2;

    switch (phase) {
    case 0: {
        s32 variant = obj->variant;

        obj->substate2 = phase + 1;
        obj->onFlaggedCell = 0;
        obj->anim = info3_variantAnims[variant][0];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        if (obj->onFlaggedCell) {
            s32 ready;

            switch (obj->variant) {
            case 0:
                ready = g_Inv100YearOldKey;
                break;
            case 1:
                ready = g_Inv1000YearOldKey;
                break;
            case 2:
                ready = g_Inv10000YearOldKey;
                break;
            case 3:
                ready = g_InvMillionYearOldKey;
                break;
            default:
                Text_AllocObject(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                s32 subtype = obj->subtype;

                if (subtype == 7) {
                    Text_AllocObject(0x4E, 0);
                    Score_Update(300000);
                    Audio_InvalidateAndRestart(0xA1, 1);
                } else {
                    Inventory_Add(info3_rewardItems[subtype][0], info3_rewardItems[subtype][1], 1);
                }
                StageFlags_Set(obj->brightness);
                obj->substate = 2;
                obj->substate2 = 0;
            }
            g_PlayerActionId = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        obj->onFlaggedCell = 0;
        break;
    }
}


/* Set up the event sprite and update its animation and visibility. */
void info3_EventSpriteUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        s32 variant;

        obj->state = state + 1;
        ((volatile Obj *)obj)->tpage = 15;
        model = sp_StageModels[0];
        variant = ((volatile Obj *)obj)->variant;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 13;
        obj->boxH = 29;
        obj->renderFlags = 0;
        obj->depth = -10;
        obj->model = model;
        obj->anim = info3_variantAnims[variant][0];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            info3_EventFlagTrigger(obj);
            break;
        case 2: {
            u8 phase = obj->substate2;

            if (phase == 0) {
                s32 variant = obj->variant;

                obj->substate2 = phase + 1;
                obj->anim = info3_variantAnims[variant][4];
                Anim_ReloadCountdown(obj);
            }
            break;
        }
        }
        if (g_PlayerBrightness != 0) {
            obj->inView = 0;
        } else {
            obj->inView = 1;
        }
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = info3_variantAnims[obj->variant][0];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void info3_SetDirAnimRemember(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;
    obj->anim = info3_animSets[obj->subtype].anims[(s16)i];
    Anim_Step(obj, frame);
    obj->lastAnimIndex = i;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void info3_AnimSubState(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        s16 i = obj->dirFlags;
        obj->anim = info3_animSets[obj->subtype].anims[i];
        Anim_Step(obj, 0);
        obj->lastAnimIndex = i;
        obj->substate2++;
    }
    case 1:
        Anim_Tick(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the Y range. */
void info3_PatrolVertical(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = (obj->dirFlags & 2) ? 128 : -128;
        {
            s16 i = obj->dirFlags + 8;

            obj->anim = info3_animSets[obj->subtype].anims[i];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = i;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->limitY - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velY2 = -obj->velY2;
            {
                s16 i = obj->dirFlags + 8;

                obj->anim = info3_animSets[obj->subtype].anims[i];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = i;
            }
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the X range. */
void info3_PatrolHorizontal(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = (obj->dirFlags & 2) ? -128 : 128;
        {
            s16 i = obj->dirFlags + 8;

            obj->anim = info3_animSets[obj->subtype].anims[i];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = i;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->limitX - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            {
                s16 i = obj->dirFlags + 8;

                obj->anim = info3_animSets[obj->subtype].anims[i];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = i;
            }
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the Y range. */
void info3_PatrolDiagY(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = (obj->dirFlags & 2) ? 128 : -128;
        obj->velY2 = (obj->dirFlags & 2) ? 128 : -128;
        {
            s16 i = obj->dirFlags + 8;

            obj->anim = info3_animSets[obj->subtype].anims[i];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = i;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->limitY - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            {
                s16 i = obj->dirFlags + 8;

                obj->anim = info3_animSets[obj->subtype].anims[i];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = i;
            }
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the X range. */
void info3_PatrolDiagX(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = (obj->dirFlags & 2) ? -128 : 128;
        obj->velY2 = (obj->dirFlags & 2) ? 128 : -128;
        {
            s16 i = obj->dirFlags + 8;

            obj->anim = info3_animSets[obj->subtype].anims[i];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = i;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->hitFlag - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->hitFlag = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->limitX - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->limitX) {
                obj->xRef->h.i = obj->limitX;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->limitY) {
                obj->y.h.i = obj->limitY;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            {
                s16 i = obj->dirFlags + 8;

                obj->anim = info3_animSets[obj->subtype].anims[i];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = i;
            }
        }
        break;
    }
}

extern u8 g_EvUndergroundTreasure, g_EvDigLikeAMole, g_EvBlueFortuneTeller, g_Info3DialogueSeenB;

extern u8 g_Info3IntroSeen;

/* Spawn the dialogue object for event unkBA at the object's position,
   choosing the text from progress flags. Some texts also set substate 2
   and a cue in unkAC, or substate 4/5. Returns 1 when unkBA is known. */
s16 info3_SelectCueOrSubstate(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->workC) {
    case 0:
        obj->parent = Text_CreateDefault(6, 0, &pos);
        count++;
        break;
    case 1:
        obj->parent = Text_CreateDefault(6, 1, &pos);
        count++;
        break;
    case 2:
        obj->parent = Text_CreateDefault(6, 2, &pos);
        count++;
        break;
    case 3:
        if (g_EvTheThiefsDoor == 0) {
            obj->parent = Text_CreateDefault(6, 3, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x7D;
        } else if (g_EvTheThiefsDoor == 0xFF) {
            obj->parent = Text_CreateDefault(6, 5, &pos);
        } else {
            obj->parent = Text_CreateDefault(6, 4, &pos);
        }
        count++;
        break;
    case 4:
        if (g_EvDigLikeAMole == 0) {
            obj->parent = Text_CreateDefault(6, 6, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x91;
        } else {
            obj->parent = Text_CreateDefault(6, 7, &pos);
        }
        count++;
        break;
    case 5:
        obj->parent = Text_CreateDefault(6, 8, &pos);
        count++;
        break;
    case 6:
        obj->parent = Text_CreateDefault(6, 3, &pos);
        count++;
        break;
    case 7: {
        u8 *seen = &g_Info3DialogueSeenB;

        if (*seen == 0) {
            obj->parent = Text_CreateDefault(6, 9, &pos);
            *seen = 1;
        } else {
            obj->parent = Text_CreateDefault(6, 10, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x80;
        }
        count++;
        break;
    }
    case 8:
        if (g_EvUndergroundTreasure == 0) {
            obj->parent = Text_CreateDefault(6, 15, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0xA1;
        } else {
            obj->parent = Text_CreateDefault(6, 17, &pos);
        }
        count++;
        break;
    case 9:
        if (g_EvBlueFortuneTeller == 0) {
            obj->parent = Text_CreateDefault(6, 12, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x92;
        } else {
            obj->parent = Text_CreateDefault(6, 12, &pos);
        }
        count++;
        break;
    case 10:
        if (g_EvBlueFortuneTeller != 0xFF) {
            obj->parent = Text_CreateDefault(5, 0, &pos);
            obj->substate2 = 4;
        } else if ((u32)g_AdventurePoints > 500000) {
#ifdef VERSION_JP
            if (g_Info3IntroSeen == 0) {
                obj->parent = Text_CreateDefault(5, 2, &pos);
            } else {
                obj->parent = Text_CreateDefault(5, 3, &pos);
            }
#else
            obj->parent = Text_CreateDefault(5, 2, &pos);
#endif
            obj->substate2 = 5;
        } else {
            obj->parent = Text_CreateDefault(5, 1, &pos);
        }
        count++;
        break;
    }
    return count;
}

/* Talk sequence: take player control and start the facing animation,
   spawn the dialogue (info3_SelectCueOrSubstate), wait for it to close, play the
   follow-up cue or event, then restore player control and facing. */
void info3_TalkSequence(Obj *obj) {
#ifndef VERSION_JP
    SPos pos;

    pos = *(SPos *)&obj->x;
#endif
    switch (obj->substate2) {
    case 0: {
        u16 *playerFlags = &g_PlayerDirFlags;
        s16 anim;

        g_PlayerState = 1;
        g_PlayerSubstate = 2;
        g_PlayerSubstate2 = 0;
        g_PlayerActionId = 3;
        *playerFlags |= 8;
        obj->slopeAngle = obj->dirFlags;
        anim = obj->hitFlag + 3;
        obj->dirFlags = obj->hitFlag - 1;
        obj->anim = info3_animSets[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->lastAnimIndex = anim;
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (info3_SelectCueOrSubstate(obj) == 0) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto finish;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (g_EventFlags[*(s16 *)((u8 *)obj + 0xAC)] == 0) {
                Audio_StartUncachedEntry(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
                obj->timer = 200;
            } else {
                obj->timer = 2;
            }
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
        finish:
            g_EventLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            /* The pointer read stays after the player flag stores. */
            obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (g_EvBlueFortuneTeller != 0xFF) {
                Audio_InvalidateAndRestart(0x92, 0);
                obj->timer = 200;
            } else {
                obj->timer = 2;
            }
            obj->substate2 = 3;
        }
        break;
    case 5:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            u8 *once = &g_Info3IntroSeen;

            obj->parent->state = 3;
            obj->timer = 4;
            if (*once == 0) {
                *once = 1;
                Health_Refill();
                Text_AllocObject(0x15, 3);
                obj->timer = 0x3C;
            }
#ifdef VERSION_JP
            obj->substate2 = 3;
#else
            obj->substate2++;
#endif
        }
        break;
#ifndef VERSION_JP
    case 6:
        if (--obj->timer <= 0) {
            obj->parent = Text_CreateDefault(5, 3, &pos);
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 4;
            obj->substate2 = 3;
        }
        break;
#endif
    }
}

/* Moving platform task: mode 0 = animate (unkB8 0) or move along the path
   unkB8 selects, until the map cell contact sets mode 1 (info3_TalkSequence);
   mode 2 = animate. Bright (0x80) only for the selected character. */
void info3_PlatformTask(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->workB) {
        case 0:
            switch (obj->substate2) {
            case 0: {
                s16 anim = obj->dirFlags;

                obj->anim = info3_animSets[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
                obj->substate2++;
            }
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            info3_PatrolVertical(obj);
            break;
        case 2:
            info3_PatrolHorizontal(obj);
            break;
        case 3:
            info3_PatrolDiagY(obj);
            break;
        case 4:
            info3_PatrolDiagX(obj);
            break;
        }
        if (obj->onFlaggedCell != 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        info3_TalkSequence(obj);
        break;
    case 2:
        Anim_Tick(obj);
        break;
    }
    if (g_PlayerBrightness != 0) {
        if (g_PlayerBrightness == *(u8 *)&obj->workA) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->workA != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
}

extern SBoxAttr info3_objBoxes[];

/* Load subtype attributes and start the selected animation. */
void info3_CharInitFromSubtype(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = info3_objBoxes[obj->subtype].box[0];
    obj->boxW = info3_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = info3_objBoxes[obj->subtype].box[2];
    obj->boxH = info3_objBoxes[obj->subtype].box[3];
    obj->tpage = info3_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[info3_objBoxes[obj->subtype].idx];
    obj->anim = info3_objBoxes[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    state = obj->state + 1;
    obj->brightness = 0x7F;
#ifndef VERSION_JP
    obj->depth = -4;
#endif
    flags = obj->dispatchList | 0x80;
    *(s32 *)((u8 *)obj + 0x8C) = 0;
    obj->renderFlags = 0;
    obj->dispatchList = flags;
    obj->state = state;
#ifdef VERSION_JP
    if (obj->subtype == 0) {
        obj->depth = -4;
    }
    if (g_EvDigLikeAMole) {
#else
    if (g_EvMillionYearOldWish) {
#endif
        s32 id = obj->workC;

        if (id < 6) {
            if (id >= 4) {
                obj->state = 3;
            }
        }
    }
}

/* Object task: 0 = init (info3_CharInitFromSubtype), 1 = layer -4, animate, update
   (info3_PlatformTask), 2 = advance, 3 = free. */
void info3_CharTask(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        info3_CharInitFromSubtype(obj);
        break;
    case 1:
#ifndef VERSION_JP
        *(s8 *)&obj->depth = -4;
#endif
        Obj_DispatchIfVisible(obj);
        info3_PlatformTask(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 info3_subtypeTextGroups[][4], info3_subtypeTextIds[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void info3_NpcDialogueUpdate(Obj *obj) {
    s16 unused[4];  /* Retain the eight bytes of local stack space. */
    s32 state = obj->substate2;

    obj->inView = g_PlayerBrightness == 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->onFlaggedCell) {
            s32 mode = g_PlayerHitFlag;

            if (mode == 2 && (g_PlayerDirFlags & 7) == mode) {
                /* Store the dialogue pointer before locking control. */
                *(Obj *volatile *)&obj->parent = Text_CreateAtPos(info3_subtypeTextGroups[obj->subtype][0],
                                                             info3_subtypeTextIds[obj->subtype][0], 160, 140);
                g_PlayerControlMode = 2;
                g_EventLocked = 1;
                g_InputLocked = 1;
                g_Player.state = 4;
                sp_FadeLevel = 0;
                g_Player.padBF[1] = 0;
                g_PlayerSubstate = 6;
                g_PlayerSubstate2 = 0;
                obj->substate2++;
                started = 1;
            }
            if (started == 0) {
                obj->substate2 = 2;
            }
        }
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        break;
    }
    case 1: {
        Obj *text = obj->parent;
        u8 textState = text->state;

        if (textState >= 2) {
            text->state = textState + 1;
            obj->substate2++;
        }
        break;
    }
    case 2:
        g_EventLocked = 0;
        g_InputLocked = 0;
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        g_Player.state = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        sp_FadeLevel = 0;
        g_Player.padBF[1] = 0;
        obj->substate2 = 0;
        break;
    }
    if (g_PlayerBrightness) {
        if (g_PlayerBrightness == (u8)obj->workA) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->workA != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
}

extern s16 info3_subtypeNpcAnimIds[][4];
extern void *g_InfoNpcAnimTable[];

/* Object task (same as info2 info2_ObjTask, update info3_NpcDialogueUpdate). */
void info3_ObjTask(Obj *obj) {
    u8 state = obj->state;
    u32 t;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = 0x15;
        t = sp_CommonEffectModel;
        obj->boxHalfW = 4;
        obj->boxW = 8;
        obj->boxHalfH = 8;
        obj->boxH = 0x20;
        obj->renderFlags = 0;
        obj->depth = -0xB;
        obj->model = t;
        obj->anim = g_InfoNpcAnimTable[info3_subtypeNpcAnimIds[obj->subtype][0]];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        info3_NpcDialogueUpdate(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info3Spawn;

extern Info3Spawn *info3_spawnList;

/* Populate the object slots from the spawn list, retaining each entry's index. */
void info3_PopulateIndexedSlots(Obj *parent) {
    /* Keep the list across allocation calls and read the next ID before advancing i. */
    register Info3Spawn *list __asm__("s3") = info3_spawnList;
    Info3Spawn *p;
    Obj *obj;
    s32 i, next;
    register s32 id __asm__("v0");
    s32 end;
    void **slots;

    i = 0;
    p = list;
    if (p->id == 255) {
        return;
    }
    end = 255;
    slots = g_ScriptObjSlots;
    do {
        /* Separate tests keep GCC from combining the signed bounds. */
        if (p->field10 < 6) {
            if (p->field10 >= 4 && g_EvMillionYearOldWish) {
                next = i + 1;
                goto advance;
            }
        }
        obj = Actor_AllocEnemy();
        next = i + 1;
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_ENEMY_INFO3_CHAR;
            obj->drawMode = 13;
            obj->dirFlags = p->base;
            obj->subtype = p->subtype;
            obj->variant = p->variant;
            obj->depthLayer = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->animSelect = p->animation;
            obj->workA = p->character;
            obj->workB = p->field12;
            obj->workC = p->field10;
            obj->animIndex = p->param[0];
            obj->animStartFrame = p->param[1];
            obj->limitX = p->param[2];
            obj->limitY = p->param[3];
            slots[(s16)i] = obj;
            obj->parent = parent;
        }
advance:
        p = &list[(s16)next];
        id = p->id;
        i = next;
    } while (id != end);
}

/* Handle interaction 0x95 and wait 200 frames before restoring control. */
void info3_Interaction95Wait200(Obj *obj) {
    SPos pos;
    u8 *pending;
    s16 active;
    /* Keep the request pointer in a2 while setting the preceding control flag. */
    register u8 *request __asm__("$6");
    Obj *text;

    switch (obj->substate2) {
    case 0:
        pending = (u8 *)&g_GameState + 8;
        active = 0;
        if (*pending) {
            active = g_ActiveItemId == 0x95;
        }
        if (active) {
            pos.x = 144;
            pos.y = 64;
            g_PlayerSubstate = 2;
            g_PlayerSubstate2 = 0;
            request = pending;
            pending--;
            *pending = 1;
            g_EventLocked = 1;
            *request = 0;
            g_Player.parent = Text_CreateDefault(6, 0, &pos);
            obj->substate2++;
        } else {
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 1:
        text = g_Player.parent;
        if (text->state == 2) {
            text->state = 3;
            Audio_InvalidateAndRestart(0x7D, 0);
            obj->clut = 200;
            obj->substate2 = 9;
        }
        break;
    case 9:
        if (--obj->clut <= 0) {
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_PlayerActionId = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Event sub-state: once game-state byte 2 is set, lock the game for 200
   frames (probably a cutscene) with Audio_InvalidateAndRestart(0x4F, 0); then unlock and
   restore the player. */
void info3_RestorePlayerControl(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_GameState.gameplayActive != 0) {
            g_Player.substate = 2;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
            g_Player.substate2 = 0;
            obj->clut = 200;
            Audio_InvalidateAndRestart(0x4F, 0);
            obj->substate2++;
        }
        break;
    case 1:
        if (--obj->clut <= 0) {
            g_GameState.eventLock = 0;
            g_GameState.inputLocked = 0;
            g_Player.actionId = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern s16 g_PlayerVelX2;
extern s16 g_PlayerTargetX;
extern s16 g_PlayerTargetY;

/* Move the player to the target point and restore control after both axes clamp. */
void info3_WalkPlayerToTarget(Obj *obj) {
    s16 reached;

    switch (obj->substate2) {
    case 0:
        g_PlayerSubstate = 2;
        g_Player.active = 4;
        g_PlayerSubstate2 = 0;
        g_Player.inView = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
        reached = 0;
        /* Commit each X step before reloading the player coordinate for clamping. */
        if (g_PlayerVelX2) {
            *(volatile s16 *)&g_Player.xRef->h.i = g_Player.xRef->h.i - 1;
            if (g_PlayerXRef[1] < g_PlayerTargetX) {
                g_PlayerXRef[1] = g_PlayerTargetX;
                reached = 1;
            }
        } else {
            *(volatile s16 *)&g_Player.xRef->h.i = g_Player.xRef->h.i + 1;
            if (g_PlayerXRef[1] > g_PlayerTargetX) {
                g_PlayerXRef[1] = g_PlayerTargetX;
                reached = 1;
            }
        }
        if (g_PlayerVelY2) {
            if (--g_PlayerY < g_PlayerTargetY) {
                g_PlayerY = g_PlayerTargetY;
                if (reached) {
                    obj->substate2 = 9;
                }
            }
        } else if (++g_PlayerY > g_PlayerTargetY) {
            g_PlayerY = g_PlayerTargetY;
            if (reached) {
                obj->substate2 = 9;
            }
        }
        break;
    case 9:
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_Player.active = 1;
        g_PlayerVelX2 = 0;
        g_PlayerVelY2 = 0;
        g_PlayerTargetX = 0;
        g_PlayerTargetY = 0;
        g_Player.inView = 1;
        g_PlayerActionId = 0;
        g_Player.state = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Trigger area: {x0, y0, x1, y1, a, b}. */
typedef struct SArea {
    s16 x0, y0, x1, y1;
    s16 a, b;
} SArea;
extern SArea info3_areaZones[];

/* Select the player's trigger area and set the target coordinates and directions. */
s32 info3_SelectTriggerTarget(void) {
    s16 px, py, targetY;
    s32 coord, index;
    SArea *area;
    /* Keep the comparison result in the return register and separate the
     * target X and player coordinates so the two direction stores stay ordered. */
    register s32 inside asm("v0");
    register s32 targetX asm("a0");
    register s16 *x asm("a1");
    register s32 y asm("a2");

    if (g_PlayerControlMode == 3) {
        return 0;
    }
    py = g_PlayerY;
    px = g_PlayerXRef[1];
    if ((u16)(py + 1200) > 300) {
        return 0;
    }
    coord = px;
    if (coord < 450) {
        index = 0;
    } else if (coord < 640) {
        index = 1;
    } else if (coord < 920) {
        index = 2;
    } else {
        index = 3;
    }
    area = &info3_areaZones[index];
    coord = px;
    inside = area->x0 < coord;
    if (!inside) {
        return inside;
    }
    inside = coord < area->x1;
    if (!inside) {
        return inside;
    }
    coord = py;
    inside = area->y0 < coord;
    if (!inside) {
        return inside;
    }
    inside = coord < area->y1;
    if (inside) {
        inside = 1;
        targetX = (u16)area->a;
        y = g_PlayerY;
        g_PlayerTargetX = targetX;
        targetX = (s16)targetX;
        targetY = *(u16 *)&area->b;
        x = g_PlayerXRef;
        g_PlayerTargetY = targetY;
        g_PlayerVelY2 = targetY < y;
        g_PlayerVelX2 = targetX < x[1];
        return inside;
    }
    return inside;
}

/* Picks the next sub-state from info3_SelectTriggerTarget and two progress flags. */
void info3_PickNextSubstate(Obj *obj) {
    u8 next;

    if ((s16)info3_SelectTriggerTarget() != 0) {
        next = 3;
    } else if (g_EvWhatsUnderForest != 0xFF) {
        next = 2;
    } else if (g_EvTheThiefsDoor == 1) {
        next = 1;
    } else {
        return;
    }
    obj->substate = next;
    obj->substate2 = 0;
}

/* Select the menu update, including the timed event that locks player control. */
void info3_AreaStepDispatch(Obj *obj) {
    s32 enabled = 1;

    switch (obj->substate) {
    case 0: {
        u8 next;

        if ((s16)info3_SelectTriggerTarget() != 0) {
            next = 3;
        } else if (g_EvWhatsUnderForest != 0xFF) {
            next = 2;
        } else if (g_EvTheThiefsDoor == enabled) {
            next = enabled;
        } else {
            break;
        }
        obj->substate = next;
        obj->substate2 = 0;
        break;
    }
    case 1:
        info3_Interaction95Wait200(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            if (g_GameState.gameplayActive != 0) {
                g_Player.substate = 2;
                g_GameState.inputLocked = 1;
                g_GameState.eventLock = 1;
                g_Player.substate2 = 0;
                obj->clut = 200;
                Audio_InvalidateAndRestart(0x4F, 0);
                obj->substate2++;
            }
            break;
        case 1:
            if (--obj->clut <= 0) {
                g_GameState.eventLock = 0;
                g_GameState.inputLocked = 0;
                g_Player.actionId = 0;
                g_Player.state = 1;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 3:
        info3_WalkPlayerToTarget(obj);
        break;
    }
}

/* Menu task: 0 = init (info3_PopulateIndexedSlots), 1 = update (info3_AreaStepDispatch),
   2 = close, 3 = free. */
void info3_AreaTask(Obj *obj) {
    switch (obj->state) {
    case 0:
        info3_PopulateIndexedSlots(obj);
        obj->state++;
        break;
    case 1:
        info3_AreaStepDispatch(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
