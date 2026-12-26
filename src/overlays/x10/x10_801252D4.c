#include "common.h"

extern SBoxAttr x10_objBoxesA[];

/* Run dialogues 6 through 9, restore player health, and handle events 0x7E and 0x9C. */
void x10_RunDialogs69Restore(Obj *obj) {
    SPos pos;
    s16 i;
    u8 subtype;

    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        g_HudHidden = 1;
#endif
        Audio_InvalidateAndRestart(0x7E, 0);
        obj->timer = 300;
        obj->substate2++;
        break;
    case 2:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 6, &pos);
            obj->anim = x10_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            for (i = 0; i < 10; i++) {
                Inventory_Remove(i + 0x43, g_InvMathBead1[i]);
            }
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x2C, 1, 1);
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 7, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 8, &pos);
            subtype = obj->subtype;
            goto talkAnim;
        }
        break;
    case 6:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x95, 1, 1);
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_StartUncachedEntry(0x9C, 0, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 7:
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        break;
    case 8:
        {
#ifdef VERSION_JP
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 9, &pos);
            subtype = obj->subtype;
#else
            SPos *posPtr;

            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            pos = *(SPos *)&obj->x;
            /* Keep the address setup across combine so GCC materializes it before both constants. */
            if (obj) {
                posPtr = &pos;
            } else {
                posPtr = &pos;
            }
            /* Single-pass loop keeps the dialogue handle store ahead of the subtype load. */
            do {
                obj->parent = Text_CreateDefault(5, 9, posPtr);
            } while (0);
            subtype = obj->subtype;
#endif
        }
    talkAnim:
        obj->anim = x10_objBoxesA[subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 9:
        if (obj->parent->state == 2) {
#ifdef VERSION_JP
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_PlayerState = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            g_PlayerMoveSpeed = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->dirFlags = 1;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
#else
            u8 *hp = &g_HudHealth;
            obj->parent->state = 3;
            if (*hp < g_MaxHealth) {
                s16 max = g_MaxHealth;
                g_PlayerHealth = max;
                g_PlayerPrevHealth = max;
                *hp = max;
                Sound_PlayGetChannel(10);
            }
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_PlayerState = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerMoveSpeed = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->dirFlags = 1;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
#endif
        }
        break;
    }
}

/* Run dialogues 10 through 14 and handle the two stages of event 0x7F. */
void x10_RunDialogs1014Handle(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
#ifdef VERSION_JP
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
#endif
    case 2:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 10, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(0x7F, 0, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 11, &pos);
            obj->anim = x10_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2 = 15;
        }
        break;
#ifdef VERSION_JP
    case 5:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
#endif
    case 7:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 12, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Remove(0x59, 1);
            Inventory_Remove(0x5D, 1);
            Inventory_Remove(0x5E, 1);
            Inventory_Remove(0x5F, 1);
            Inventory_Remove(0x73, 1);
            Inventory_Add(0x60, 1, 1);
            Audio_InvalidateAndRestart(0x7F, 1);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 9:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 13, &pos);
            obj->anim = x10_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 10:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto lastDialogue;
        }
        break;
#ifdef VERSION_JP
    case 11:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
    case 6:
    case 12:
        g_HudHidden = 1;
        obj->substate2++;
        break;
#else
    case 0:
    case 5:
    case 11:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
    case 6:
    case 12:
        obj->substate2++;
        break;
#endif
    case 13:
    lastDialogue:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 14, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2 = 15;
        break;
    case 15:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_PlayerState = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
#ifdef VERSION_JP
            g_HudHidden = 0;
#endif
            g_PlayerMoveSpeed = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->dirFlags = 1;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_X10DialogueFlags[];

/* Select the dialogue sequence from progress and record each completed conversation. */
void x10_SelectDialogSeqProgRecord(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        g_HudHidden = 1;
#endif
        if (g_EvWhatsUnderwater == 0xFF) {
            obj->substate2 = !g_X10DialogueFlags[1] ? 15 : 18;
        } else {
            obj->substate2 = !g_X10DialogueFlags[0] ? 2 : 8;
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 0, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_InvalidateAndRestart(0x76, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 1, &pos);
            obj->anim = x10_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            Audio_StartUncachedEntry(0x7E, 0, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(5, 2, &pos);
            obj->anim = x10_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 7:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 8:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 3, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 9:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_X10DialogueFlags[0] = 1;
            obj->substate2 = 30;
        }
        break;
    case 15:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 4, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 16:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
#ifdef VERSION_JP
            Audio_StartUncachedEntry(0x74, 0, 0);
            obj->timer = 300;
#else
            if (!g_EvPowerUpForTools) {
                Audio_StartUncachedEntry(0x74, 0, 0);
                obj->timer = 300;
            } else {
                obj->timer = 1;
            }
#endif
            obj->substate2++;
        }
        break;
    case 17:
        if (--obj->timer <= 0) {
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 18:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(5, 5, &pos);
        obj->anim = x10_objBoxesA[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 19:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_X10DialogueFlags[1] = 1;
            obj->substate2 = 30;
        }
        break;
    case 30:
        g_PlayerState = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
#ifdef VERSION_JP
        g_HudHidden = 0;
#endif
        g_PlayerMoveSpeed = 0;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

void x10_SelectInteractSubstatesContactBit(Obj *obj);

/* Dispatch the current substate, then advance the animation. */
void x10_DispatchSubstateAdvanceAnim(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x10_SelectInteractSubstatesContactBit(obj);
        break;
    case 1:
        x10_SelectDialogSeqProgRecord(obj);
        break;
    case 2:
        x10_RunDialogs69Restore(obj);
        break;
    case 3:
        x10_RunDialogs1014Handle(obj);
        break;
    }
    Anim_Tick(obj);
}

/* Initialize bounds and animation and offset the layer from the player. */
void x10_InitBoundsAnimOffsetLayer(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x10_objBoxesA[obj->subtype].box[0];
    obj->boxW = x10_objBoxesA[obj->subtype].box[1];
    obj->boxHalfH = x10_objBoxesA[obj->subtype].box[2];
    obj->boxH = x10_objBoxesA[obj->subtype].box[3];
    obj->tpage = x10_objBoxesA[obj->subtype].tpage;
    obj->model = sp_TexSlots[x10_objBoxesA[obj->subtype].idx];
    obj->anim = x10_objBoxesA[obj->subtype].anims[0];
    Anim_ReloadCountdown(obj);
    flags = obj->dispatchList;
    obj->drawMode = 2;
    state = obj->state;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = g_PlayerDepth;
    obj->state = state + 1;
    obj->depth = layer + 10;
}

/* Initialize, update the animation and substate, or release the object. */
void x10_InitUpdateAnimSubstateRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_InitBoundsAnimOffsetLayer(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x10_SelectInteractSubstatesContactBit(obj);
            break;
        case 1:
            x10_SelectDialogSeqProgRecord(obj);
            break;
        case 2:
            x10_RunDialogs69Restore(obj);
            break;
        case 3:
            x10_RunDialogs1014Handle(obj);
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

/* Oscillate the player's height and move horizontally according to the mode. */
void x10_OscPlayersHeightMoveMode(Obj *obj, s32 mode) {
    s32 offset;

    if (mode >= 2) {
        obj->eventFlag += 2;
        offset = g_SinTable[obj->eventFlag];
        g_Player.y.w = obj->originY;
        g_Player.y.w += offset * 64;
        if (mode == 3) {
            *(s32 *)g_PlayerXRef += 0x8000;
            if (g_PlayerXRef[1] > obj->originX + 64) {
                g_PlayerXRef[1] = obj->originX + 64;
            }
        } else if (mode == 4) {
            *(s32 *)g_PlayerXRef -= 0x10000;
            if (g_PlayerXRef[1] < obj->originX - 32) {
                g_PlayerXRef[1] = obj->originX - 32;
            }
        } else if (g_PlayerXRef[1] != obj->originX) {
            if (g_PlayerXRef[1] > obj->originX) {
                *(s32 *)g_PlayerXRef -= 0x8000;
            } else {
                *(s32 *)g_PlayerXRef += 0x8000;
            }
        }
    } else {
        obj->eventFlag += 8;
        offset = g_SinTable[obj->eventFlag];
        g_Player.y.w = obj->originY;
        g_Player.y.w += offset * 128;
        if (mode && !(sp_FrameCount & 31)) {
            Sound_PlayGetChannel(14);
        }
    }
}
