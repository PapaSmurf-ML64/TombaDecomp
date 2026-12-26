#include "common.h"

extern u8 x04_clutOffsets[];
extern void *x04_actorAnimsE[];
s32 x04_UseDepthRange90540(Obj *obj);

/* Hide collected objects and cycle the last palette until the first 22 are collected. */
void x04_HideCollectedObjsCycleLast(Obj *obj) {
    s32 flag, index, shift, x;
    s32 locked;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 8;
        obj->model = sp_StageSpriteModels[0];
        if (obj->subtype == 22) {
            obj->renderFlags = 1;
            obj->clut = 0x7812;
        } else {
            obj->renderFlags = 0;
        }
        switch (obj->variant) {
        case 0:
            {
                s32 flag, index, shift, collected;

                flag = obj->subtype;
                index = flag / 8;
                shift = flag % 8;
                collected = g_FlowerCollectBits[index] & (1U << shift);
                if (collected) {
                    obj->state = 3;
                    break;
                }
            }
            obj->boxHalfW = 20;
            obj->boxW = 40;
            obj->boxHalfH = 24;
            obj->scriptControl = 0;
            obj->boxH = 48;
            obj->anim = x04_actorAnimsE[0];
            obj->originX = obj->xRef->h.i;
            obj->originY = obj->y.h.i;
            obj->eventFlag = obj->depth;
            break;
        case 1:
        case 2:
            if (obj->subtype & 1) {
                s32 flag, index, shift, collected;
                s32 id = obj->subtype >> 1;

                flag = id;
                index = id / 8;
                shift = flag % 8;
                collected = g_FlowerCollectBits[index] & (1U << shift);
                if (collected) {
                    obj->state = 3;
                    break;
                }
            }
            obj->active = 2;
            obj->anim = x04_actorAnimsE[obj->variant];
            obj->depth = obj->variant == 1 ? 1 : -10;
            break;
        }
        break;
    case 1:
        if (g_Area < 4) {
            x04_UseDepthRange90540(obj);
        } else {
            Obj_DispatchIfVisible(obj);
        }
        if (obj->subtype == 22) {
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer = 8;
                obj->timer2 = 0;
                obj->scriptControl = 1;
                /* Fall through. */
            case 1:
                if (--obj->timer == -1) {
                    if (++obj->timer2 >= 12) {
                        obj->timer2 = 0;
                    }
                    obj->clut = ((x04_clutOffsets[obj->timer2] + 480) << 6) | 18;
                    obj->timer = 16;
                }
                if (g_FlowerGardenCount == 22) {
                    obj->renderFlags = 0;
                    obj->scriptControl = 0;
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
        }
        break;
    case 2:
        if (g_Area < 4) {
            x04_UseDepthRange90540(obj);
        } else {
            Obj_DispatchIfVisible(obj);
        }
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            if (obj->subtype == 22) {
                locked = g_FlowerGardenCount != 22;
            } else {
                locked = 0;
            }
            if (locked) {
                switch (obj->substate2) {
                case 0:
                    obj->substate2++;
                    obj->timer = 8;
                    obj->timer2 = 0;
                    obj->scriptControl = 1;
                    /* Fall through. */
                case 1:
                    if (--obj->timer == -1) {
                        if (++obj->timer2 >= 12) {
                            obj->timer2 = 0;
                        }
                        obj->clut = ((x04_clutOffsets[obj->timer2] + 480) << 6) | 18;
                        obj->timer = 16;
                    }
                    if (g_FlowerGardenCount == 22) {
                        obj->renderFlags = 0;
                        obj->scriptControl = 0;
                        obj->substate2++;
                    }
                    break;
                case 2:
                    break;
                }
            }
            break;
        case 2:
            if (obj->subtype == 22) {
                locked = g_FlowerGardenCount != 22;
            } else {
                locked = 0;
            }
            if (locked) {
                obj->active = 1;
                obj->state = 1;
                obj->substate = 0;
                obj->depth = obj->eventFlag;
                break;
            }
            Sound_PlayGetChannel(0xF7);
            common_SpawnSixOffsetEffects((u8 *)obj, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            /* g_FlowerGardenCount is the count just before the flag bytes. */
            g_EventFlags2[0x57]++;
            flag = obj->subtype;
            index = flag / 8 + 0x58;
            shift = flag % 8;
            g_EventFlags2[index] = g_EventFlags2[index] | (1U << shift);
            obj->state = 3;
            break;
        case 3:
            obj->limitY = 10;
            obj->depth = obj->eventFlag;
            obj->substate++;
            break;
        case 4:
            if (--obj->limitY == -1) {
                obj->substate++;
            }
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer = 8;
                obj->timer2 = 0;
                obj->scriptControl = 1;
                /* Fall through. */
            case 1:
                if (--obj->timer == -1) {
                    if (++obj->timer2 >= 12) {
                        obj->timer2 = 0;
                    }
                    obj->clut = ((x04_clutOffsets[obj->timer2] + 480) << 6) | 18;
                    obj->timer = 16;
                }
                if (g_FlowerGardenCount == 22) {
                    obj->renderFlags = 0;
                    obj->scriptControl = 0;
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            obj->y.h.i = obj->originY + (sp_FrameCount & 1);
            x = Rand() & 3;
            obj->xRef->h.i = (s16)(obj->originX - 2) + x;
            break;
        case 5:
            obj->active = 1;
            obj->state = 1;
            obj->substate = 0;
            obj->y.h.i = obj->originY;
            obj->xRef->h.i = obj->originX;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x04_propAnimC;

/* Approach the camera coordinates, track them on arrival and exit above y = -130. */
void x04_ApproachCamCoordsTrackOn(Obj *obj) {
    SVec2 from, to;
    s32 close;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = sp_CameraX;
        to.y = sp_CameraY;
        obj->rotY = Math_AngleBetween(from, to);
        if ((u32)(obj->rotY - 4) < 188) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        obj->timer = 32;
        obj->velX = 128;
        /* Fall through. */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += g_CosTable256[(u8)obj->rotY] * obj->velX >> 4;
        obj->y.w += g_SinTable[(u8)obj->rotY] * obj->velX >> 4;
        if ((u16)(obj->y.h.i - sp_CameraY + 32) > 64) {
            close = 0;
        } else {
            close = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
        }
        if (close) {
            obj->substate2++;
            obj->anim = x04_propAnimC;
            Anim_ReloadCountdown(obj);
        } else if (--obj->timer == -1) {
            obj->substate2 = 0;
        }
        break;
    case 2:
        /* Scalar stores preserve both coordinate reads. Read the high half
           of the fixed-point value before testing camera y again. */
        *(s16 *)((u8 *)obj->xRef + 2) = sp_CameraX;
        *(s16 *)((u8 *)obj + 0x16) = ((Fix32 *)&sp_CameraY32)->h.i;
        if (sp_CameraY < -130) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x04_actorAnimB;

/* Move down while slowing horizontally, then restore the saved position. */
void x04_MoveDownSlowingRestorePos(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->anim = x04_actorAnimB;
        obj->velY = 0x600;
        obj->velX = -0x200;
        obj->velX2 = 16;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->y.w += obj->velY * 256;
        obj->xRef->w += obj->velX * 256;
        obj->velX += obj->velX2;
        if (!obj->velX) {
            obj->dirFlags = 1;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->y.h.i < -60) {
            obj->y.w += obj->velY * 256;
        } else {
            obj->rotY = 0;
            obj->substate2++;
        }
        break;
    case 3:
        obj->xRef->h.i = obj->originX;
        obj->y.h.i = obj->originY;
        obj->xRef2->h.i = obj->originZ;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Save the starting position, bob vertically and dispatch the approach and return. */
void x04_SaveStartingPosBobDispatch(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->renderFlags = 0;
        obj->dirFlags = 1;
        obj->tpage = 9;
        obj->anim = x04_actorAnimB;
        obj->model = sp_StageSpriteModels[0];
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->originZ = obj->xRef2->h.i;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                switch (obj->substate2) {
                case 0:
                    obj->substate2++;
                    obj->anim = x04_actorAnimB;
                    obj->velY = -32;
                    obj->velY2 = 1;
                    Anim_ReloadCountdown(obj);
                    /* Fall through. */
                case 1:
                    Anim_Tick(obj);
                    obj->y.w += obj->velY * 256;
                    obj->velY += obj->velY2;
                    if ((u16)(obj->velY + 31) >= 63) {
                        obj->velY2 *= -1;
                    }
                    if (sp_CameraX > 130) {
                        obj->substate = 1;
                        obj->substate2 = 0;
                    }
                    break;
                }
                break;
            case 1:
                x04_ApproachCamCoordsTrackOn(obj);
                break;
            case 2:
                x04_MoveDownSlowingRestorePos(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SAnimSet x04_animsA[];

/* Select the animation and starting frame for the object subtype. */
void x04_SelectAnimStartingFrameObj(Obj *obj, s16 anim, s16 frame) {
    obj->anim = x04_animsA[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

/* Select contact event 0, 3 or 9 by progress and restore control when it ends. */
void x04_SelectContactEvent03(Obj *obj) {
    SPos pos;
    u8 step = obj->substate2;

    switch (step) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        g_GameState.hudHidden = 1;
#endif
        pos = *(SPos *)&obj->x;
        if (g_EvWhatsUnderwater == 0xFF) {
            obj->parent = Text_CreateDefault(4, 9, &pos);
        } else if (g_EvWhatsUnderwater) {
            obj->parent = Text_CreateDefault(4, 3, &pos);
        } else {
            obj->parent = Text_CreateDefault(4, 0, &pos);
        }
        obj->anim = x04_animsA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 2:
        if (obj->parent->state == step) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 3:
        g_Player.state = 1;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_InvSeashellNecklace;

/* Consume item 0x94 and run three events with two 300-tick delays. */
void x04_ConsumeItem94RunThree(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        g_ItemUseActive = 0;
        Inventory_Remove(0x94, g_InvSeashellNecklace);
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
#ifdef VERSION_JP
    case 1:
        g_GameState.hudHidden = 1;
        obj->substate2++;
        break;
#endif
    case 2:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(4, 1, &pos);
        obj->anim = x04_animsA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_InvalidateAndRestart(0x70, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 2, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_StartUncachedEntry(0x99, 0, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(4, 3, &pos);
        obj->anim = x04_animsA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
#ifndef VERSION_JP
    case 1:
        obj->substate2++;
        break;
#endif
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_Player.state = 1;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_EvMightyFishFood;

/* Run events 4 through 9, moving and rotating the player between each exchange. */
void x04_EventSequence(Obj *obj) {
    SPos pos;

    Anim_Tick(&g_Player);
    switch (obj->substate2) {
    case 0:
        if (g_EvMightyFishFood) {
            obj->substate2 = 50;
            break;
        }
        /* Only the integer x coordinate is initialized for this call. */
        pos.x = 0;
        Obj_SpawnVelMode0(0x7E, 0, (s32)&pos);
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        g_GameState.hudHidden = 0;
        g_Player.active = 4;
        g_Player.state = 5;
        g_Player.substate = 0x65;
        g_Player.rot = 256;
        g_Player.dirFlags = 0;
        g_Player.substate2 = 0;
        g_Player.timer = 100;
        common_SetHudAnimAndLatch(&g_Player, 0x47, 0);
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 4, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 5, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            common_SetHudAnimAndLatch(&g_Player, 0x44, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 4:
        g_Player.rot = (g_Player.rot - 1) & 255;
        if (obj->timer) {
            obj->timer--;
            g_Player.y.h.i++;
        }
        if (g_Player.rot < 192) {
            g_Player.rot = 192;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 6, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (++g_Player.y.h.i > -44) {
            g_Player.y.h.i = -44;
            obj->substate2++;
        }
        break;
    case 7:
        if (++g_Player.rot >= 256) {
            g_Player.rot = 256;
            obj->timer = 20;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 7, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 9:
        g_Player.xRef->h.i += 1;
        if (--obj->timer <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 0x45, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 10:
        g_Player.xRef->h.i += 2;
        if (--obj->timer <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 0x44, 0);
            obj->substate2++;
        }
        break;
    case 11:
        g_Player.xRef->h.i++;
        if (g_Player.xRef->h.i > 240) {
            g_Player.active = 1;
            obj->timer = 200;
            obj->substate2++;
        }
        break;
    case 12:
        if (--obj->timer <= 0) {
            g_Player.dirFlags = 1;
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 13:
        g_Player.xRef->h.i -= 1;
        if (--obj->timer <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 0x45, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 14:
        g_Player.xRef->h.i -= 2;
        if (--obj->timer <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 0x44, 0);
            obj->substate2++;
        }
        break;
    case 15:
        g_Player.xRef->h.i--;
        if (g_Player.xRef->h.i < 96) {
            g_Player.rot = 256;
            g_Player.xRef->h.i = 96;
            obj->substate2++;
        }
        break;
    case 16:
        if (--g_Player.rot < 192) {
            obj->substate2++;
        }
        break;
    case 17:
        if (--g_Player.y.h.i < -152) {
            g_Player.dirFlags = 0;
            g_Player.rot = 64;
            obj->substate2++;
        }
        break;
    case 18:
        if (--g_Player.rot < 0) {
            g_Player.rot = 0;
            obj->timer = 60;
            common_SetHudAnimAndLatch(&g_Player, 0x47, 0);
            obj->substate2++;
        }
        break;
    case 19:
        if (--obj->timer <= 0) {
            g_Player.dirFlags = 0;
            g_PlayerWork[8] = 0;
            g_PlayerWork[9] = 5;
            g_Player.groundState = 1;
            g_Player.velX2 = 448;
            g_Player.state = 6;
            g_Player.hitFlag = 0;
            g_Player.moveSpeed = 0;
            g_Player.velX = 0;
            g_Player.velY = 0;
            g_Player.velY2 = 0;
            g_Player.substate = 4;
            g_Player.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 20:
        if (g_Player.hitFlag) {
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 8, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 21:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 22:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 9, &pos);
            obj->anim = x04_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 23:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_StartUncachedEntry(0x77, 0, 0);
            obj->timer = 200;
            obj->substate2++;
        }
        break;
    case 24:
        g_Player.active = 1;
        g_Player.state = 1;
        g_Player.padC8[2] = 0;
        g_Player.pad9F[2] = 0;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Select an event substate from progress and contact. */
void x04_SelectEventSubstateProgContact(Obj *obj) {
    u8 progress;
    u8 contact;

    if (g_EvTenMathBeads == 0) {
        return;
    }
    if (g_ItemUseActive != 0 && g_ActiveItemId == 0x94) {
        obj->substate = 2;
        obj->substate2 = 0;
    }
#ifdef VERSION_JP
    if (g_PlayerY >= -168) {
#else
    if (g_PlayerY >= -168 && g_PlayerOutfit != 1) {
#endif
        progress = g_EvWhatsUnderwater;
        if (progress != 0 && progress != 0xFF) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
    }
    contact = obj->onFlaggedCell;
    if (contact != 0) {
        obj->dirFlags = contact & 1;
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Dispatch the selected event substate and advance the animation. */
void x04_DispatchEventSubstateAdvanceAnim(Obj *obj) {
    switch (obj->substate) {
    case 0:
        {
            u8 progress;
            u8 contact;

            if (g_EvTenMathBeads == 0) {
                break;
            }
            if (g_ItemUseActive != 0 && g_ActiveItemId == 0x94) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
#ifdef VERSION_JP
            if (g_PlayerY >= -168) {
#else
            if (g_PlayerY >= -168 && g_PlayerOutfit != 1) {
#endif
                progress = g_EvWhatsUnderwater;
                if (progress != 0 && progress != 0xFF) {
                    obj->substate = 3;
                    obj->substate2 = 0;
                }
            }
            contact = obj->onFlaggedCell;
            if (contact != 0) {
                obj->dirFlags = contact & 1;
                obj->substate = 1;
                obj->substate2 = 0;
            }
        }
        break;
    case 1:
        x04_SelectContactEvent03(obj);
        break;
    case 2:
        x04_ConsumeItem94RunThree(obj);
        break;
    case 3:
        x04_EventSequence(obj);
        break;
    }
    Anim_Tick(obj);
}

extern SBoxAttr x04_objBoxesA[];

/* Initialize the object when the progress flag is set, then advance its state. */
void x04_InitObjProgFlagSet(Obj *obj) {
    if (g_EvTenMathBeads) {
        obj->boxHalfW = x04_objBoxesA[obj->subtype].box[0];
        obj->boxW = x04_objBoxesA[obj->subtype].box[1];
        obj->boxHalfH = x04_objBoxesA[obj->subtype].box[2];
        obj->boxH = x04_objBoxesA[obj->subtype].box[3];
        obj->tpage = x04_objBoxesA[obj->subtype].tpage;
        obj->model = sp_TexSlots[x04_objBoxesA[obj->subtype].idx];
        obj->anim = x04_objBoxesA[obj->subtype].anims[0];
        Anim_ReloadCountdown(obj);
        obj->renderFlags = 1;
        obj->clut = 0x7809;
        obj->rot = 0;
        obj->drawMode = 2;
        obj->onFlaggedCell = 0;
        obj->dispatchList |= 0x80;
        obj->depth = g_Player.depth + 5;
    }
    obj->state++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void x04_InitUpdateReleaseActorLifecycle(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_InitObjProgFlagSet(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
#ifdef VERSION_JP
        switch (obj->substate) {
        case 0:
            {
                u8 progress;
                u8 contact;

                if (g_EvTenMathBeads == 0) {
                    break;
                }
                if (g_ItemUseActive != 0 && g_ActiveItemId == 0x94) {
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
                if (g_PlayerY >= -168) {
                    progress = g_EvWhatsUnderwater;
                    if (progress != 0 && progress != 0xFF) {
                        obj->substate = 3;
                        obj->substate2 = 0;
                    }
                }
                contact = obj->onFlaggedCell;
                if (contact != 0) {
                    obj->dirFlags = contact & 1;
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            }
            break;
        case 1:
            x04_SelectContactEvent03(obj);
            break;
        case 2:
            x04_ConsumeItem94RunThree(obj);
            break;
        case 3:
            x04_EventSequence(obj);
            break;
        }
        Anim_Tick(obj);
#else
        x04_DispatchEventSubstateAdvanceAnim(obj);
#endif
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SAnimSet x04_animsB[];

/* Change animation and reset its frame when the index changes. */
void x04_ChangeAnimResetFrameIdx(Obj *obj, s16 anim, s16 frame) {
    if (anim != obj->lastAnimIndex) {
        obj->anim = x04_animsB[obj->subtype].anims[anim];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = anim;
    }
}

extern u8 g_X04AreaFlagB;

/* Count the first contact, run event 1 and restore the previous facing. */
void x04_CountFirstContactRunEvent(Obj *obj) {
    s16 anim;
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            anim = 2;
            if (anim != obj->lastAnimIndex) {
                obj->anim = x04_animsB[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
            *(u16 *)obj->padBC = obj->dirFlags;
            if (!g_X04AreaFlagB) {
                g_X04AreaFlagB = 1;
                g_Info2DialogClearCount++;
            }
            Text_AllocObject(g_Info2DialogClearCount + 50, 2);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->parent = Text_CreateDefault(5, 1, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (0 != obj->lastAnimIndex) {
                obj->anim = x04_animsB[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            g_Player.moveSpeed = 0;
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_GameState.inputLocked = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run the object update in substates 0 and 1. */
void x04_RunObjUpdateInSubstates(Obj *obj) {
    u8 state = obj->substate;

    if (state == 0) {
        goto update;
    }
    if (state == 1) {
    update:
        x04_CountFirstContactRunEvent(obj);
    }
}

extern SBoxAttr x04_objBoxesB[];

/* Set up the object’s model, animation and palette. */
void x04_SetUpObjsModelAnim(Obj *obj) {
    obj->boxHalfW = x04_objBoxesB[obj->subtype].box[0];
    obj->boxW = x04_objBoxesB[obj->subtype].box[1];
    obj->boxHalfH = x04_objBoxesB[obj->subtype].box[2];
    obj->boxH = x04_objBoxesB[obj->subtype].box[3];
    obj->tpage = x04_objBoxesB[obj->subtype].tpage;
    obj->model = sp_TexSlots[x04_objBoxesB[obj->subtype].idx];
    obj->anim = x04_objBoxesB[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->renderFlags = 1;
    obj->clut = GetClut(0x120, 0x1E0);
    obj->drawMode = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (g_EvSevenFriends != 1) {
        obj->state = 3;
    }
}

/* Initialize the actor, update active substates, advance or release it. */
void x04_InitActorUpdateSubstatesAdvance(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_SetUpObjsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        {
            u8 state = obj->substate;

            if (state == 0) {
                goto update;
            }
            if (state == 1) {
            update:
                x04_CountFirstContactRunEvent(obj);
            }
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

extern SAnimSet x04_animsC[];

/* Select the animation and starting frame from the second table. */
void x04_SelectAnimStartingFrameSecond(Obj *obj, s16 anim, s16 frame) {
    obj->anim = x04_animsC[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

/* Advance substate 5 when triggered. */
void x04_AdvanceSubstate5Trigger(Obj *obj) {
    if (obj->onFlaggedCell) {
        obj->substate++;
    }
}
