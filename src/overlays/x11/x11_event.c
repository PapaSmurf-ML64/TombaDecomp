#include "common.h"

extern SBoxAttr x11_objBoxes[];
#ifdef VERSION_JP
extern u16 sp_BtnCancel;
#endif

/* Start the nearby interaction and run messages 6 through 10. */
void x11_StartInteractRunMsgs6(Obj *obj) {
    SPos pos;
    Obj *child;
    s8 *mode;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        g_ItemUseActive = 0;
        if ((u32)((u16)g_PlayerX - 64) < 32 &&
            !g_PlayerZRef[1] && (sp_PadPressed & sp_BtnCancel)) {
            u8 facing;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
#else
        mode = &g_PlayerControlMode;
        if (*mode != 3 && (u32)((u16)g_PlayerX - 64) < 32 &&
            !g_PlayerZRef[1] && (sp_PadPressed & sp_BtnConfirm)) {
            u8 facing;
            g_EventLocked = 1;
            *mode = 0;
#endif
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            facing = obj->onFlaggedCell;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = facing & 1;
            pos = *(SPos *)&obj->x;
            obj->anim = x11_objBoxes[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateDefault(2, 6, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            sp_FadeLevel = 0;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            obj->dirFlags = 1;
            child = (Obj *)Actor_AllocItem();
            if (child) {
                child->active = 2;
                child->type = OBJ_ITEM_LAUNCHED;
                child->subtype = 51;
                child->variant = 128;
                child->depth = 0;
                child->dirFlags = 0;
            }
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 2;
        }
        break;
    case 2:
        if (g_X11EventPhase == 1) {
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 7, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_X11EventPhase = 2;
            obj->substate2++;
        }
        break;
    case 4:
        if (g_X11EventPhase == 3) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 8, &pos);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(104, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 6:
        if (!--obj->timer) {
            obj->dirFlags = 0;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 9, &pos);
            obj->substate2++;
        }
        break;
    case 7:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 10, &pos);
            obj->substate2++;
        }
        break;
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 9:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Consume event 65 or run message 10 on nearby interaction. */
void x11_ConsumeEvent65RunMsg(Obj *obj) {
    SPos pos;
    u8 *event;
    s8 *mode;

    switch (obj->substate2) {
    case 0:
        event = &g_ItemUseActive;
#ifdef VERSION_JP
        if (*event) {
            if (g_ActiveItemId == 65) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            *event = 0;
        }
        if ((u32)((u16)g_PlayerX - 64) < 32 &&
            !g_PlayerZRef[1] && (sp_PadPressed & sp_BtnCancel)) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
#else
        if (*event) {
            if (g_ActiveItemId == 65) {
                obj->substate = 3;
                obj->substate2 = 0;
                *event = 0;
            }
            break;
        }
        mode = &g_PlayerControlMode;
        if (*mode != 3 && (u32)((u16)g_PlayerX - 64) < 32 &&
            !g_PlayerZRef[1] && (sp_PadPressed & sp_BtnConfirm)) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            *mode = 0;
#endif
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 10, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run messages 7, 8 and 20, then jump and move left. */
void x11_RunMsgs7820(Obj *obj) {
    SPos pos;
    Obj *child;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        g_EventLocked = 1;
        g_PlayerControlMode = 2;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        *(s16 *)obj->padBC = obj->dirFlags;
        obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
        obj->anim = x11_objBoxes[obj->subtype].anims[2];
        Anim_ReloadCountdown(obj);
#endif
        obj->parent = Text_CreateDefault(3, 7, &pos);
        obj->substate2++;
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 8, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(51, 1, 1);
            Audio_InvalidateAndRestart(104, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (!--obj->timer) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 20, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            sp_FadeLevel = 0;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            child = (Obj *)Actor_AllocItem();
            if (child) {
                child->active = 2;
                child->type = OBJ_ITEM_LAUNCHED;
                child->subtype = 51;
                child->variant = 128;
                child->depth = 0;
                child->dirFlags = 0;
            }
            obj->anim = x11_objBoxes[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
#ifdef VERSION_JP
    case 5: {
        u8 *event = &g_X11EventPhase;
        if (*event == 1) {
            obj->velX2 = -512;
            obj->dirFlags = 1;
            obj->timer = 60;
            *event = 4;
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    }
    case 6:
        obj->x.w += obj->velX2 << 8;
        if (!--obj->timer) {
            obj->substate2++;
        }
        break;
    case 7:
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(s16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->state = 2;
        break;
#else
    case 5:
        if (g_X11EventPhase == 1) {
            obj->timer = 8;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->dirFlags = 1;
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->timer = 32;
            obj->velY = -640;
            obj->velY2 = 32;
            obj->substate2++;
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            /* Keep both movement stores before the event flag update. */
            *(volatile s16 *)&obj->velX2 = -512;
            *(volatile s16 *)&obj->timer = 60;
            g_X11EventPhase = 4;
            obj->substate2++;
        } else {
            obj->x.w -= 0x4000;
            obj->y.w += obj->velY << 8;
            obj->velY += obj->velY2;
        }
        break;
    case 8:
        obj->x.w -= 0x18000;
        if (!--obj->timer) {
            obj->substate2++;
        }
        break;
    case 9:
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(s16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->state = 2;
        break;
#endif
    }
}

/* Run the interaction for messages 0 through 2. */
void x11_RunInteractMsgs02(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 0, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->parent = Text_CreateDefault(2, 1, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(65, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (!--obj->timer) {
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* This update likewise passes the local position without initializing it. */
#endif
            obj->parent = Text_CreateDefault(2, 2, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 5:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for messages 1 and 2. */
void x11_RunInteractMsgs12(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 1, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->parent = Text_CreateDefault(2, 2, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 3:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 12. */
void x11_RunInteractMsg12(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 12, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run messages 13 through 15 with a delay after the first. */
void x11_RunMsgs1315Delay(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 13, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(105, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 2:
        if (!--obj->timer) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 14, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 15, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 5:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 15. */
void x11_RunInteractionMsg15(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 15, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 16. */
void x11_RunInteractMsg16(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0: {
        u8 *pending = &g_ItemUseActive;

#ifdef VERSION_JP
        if (*pending) {
            if (g_ActiveItemId == 60) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
            *pending = 0;
        }
        if (obj->onFlaggedCell) {
#else
        if (*pending) {
            if (g_ActiveItemId == 60) {
                obj->substate = 5;
                obj->substate2 = 0;
                *pending = 0;
            }
        } else if (obj->onFlaggedCell) {
#endif
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 16, &pos);
            obj->substate2++;
        }
        break;
    }
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 17. */
void x11_RunInteractMsg17(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 17, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 18. */
void x11_RunInteractMsg18(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 18, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Play messages 4 and 5, then wait 360 updates before releasing the player. */
void x11_PlayMsgs45Wait(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 4, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            Audio_StartUncachedEntry(0x4F, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->substate2++;
        }
        break;
    case 4:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 5. */
void x11_RunInteractMsg5(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            g_EventLocked = 0;
            g_Player.moveSpeed = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_X11AreaFlagA;

/* Start the interaction, count the first contact and restore facing on cleanup. */
void x11_StartInteractCountFirstContact(Obj *obj) {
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
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(3, 21, &pos);
            if (!g_X11AreaFlagA) {
                g_X11AreaFlagA = 1;
                g_Info2DialogClearCount++;
            }
            Text_AllocObject(g_Info2DialogClearCount + 0x32, 2);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x11_objBoxes[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            g_Player.moveSpeed = 0;
            obj->timer = 4;
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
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

extern u8 g_EvNeedATearBottle;

/* Select the interaction by subtype and progress, then update the animation. */
void x11_SelectInteractSubtypeProgUpdate(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (g_EvCivilizationMachine != 0xFF || g_EvFoodForFuel == 0xFF) {
                obj->state = 2;
            } else {
                if (!g_EvFoodForFuel) {
                    obj->substate = 1;
                } else {
                    obj->substate = 2;
                }
                obj->substate2 = 0;
            }
            break;
        case 1:
            x11_StartInteractRunMsgs6(obj);
            break;
        case 2:
            x11_ConsumeEvent65RunMsg(obj);
            break;
        case 3:
            x11_RunMsgs7820(obj);
            break;
        }
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (!g_EvNeedATearBottle) {
                obj->substate = 1;
            } else {
                obj->substate = 2;
            }
            obj->substate2 = 0;
            break;
        case 1:
            x11_RunInteractMsgs02(obj);
            break;
        case 2:
            x11_RunInteractMsgs12(obj);
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            switch (g_EvBreakTheRustyDoor) {
            case 0:
                obj->substate = 1;
                break;
            case 0xFF:
                if (g_EvCivilizationMachine != 0xFF) {
                    obj->substate = 6;
                } else {
                    if (!g_EvWhatsUnderForest) {
                        obj->substate = 7;
                    } else {
                        obj->substate = 8;
                    }
                }
                break;
            default:
                switch (g_EvINeedABomb) {
                case 0:
                    obj->substate = 2;
                    break;
                case 0xFF:
                    obj->substate = 4;
                    break;
                default:
                    obj->substate = 3;
                    break;
                }
                break;
            }
            obj->substate2 = 0;
            break;
        case 1:
            x11_RunInteractMsg12(obj);
            break;
        case 2:
            x11_RunMsgs1315Delay(obj);
            break;
        case 3:
            x11_RunInteractionMsg15(obj);
            break;
        case 4:
            x11_RunInteractMsg16(obj);
            break;
        case 5:
            x11_RunInteractMsg17(obj);
            break;
        case 6:
            x11_RunInteractMsg18(obj);
            break;
        case 7:
            x11_PlayMsgs45Wait(obj);
            break;
        case 8:
            x11_RunInteractMsg5(obj);
            break;
        }
        break;
    case 3:
        x11_StartInteractCountFirstContact(obj);
        break;
    }
    Anim_Tick(obj);
}

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void x11_InitBoundsAnimSubtypeSpecific(Obj *obj) {
    s32 subtype;

    obj->boxHalfW = x11_objBoxes[obj->subtype].box[0];
    obj->boxW = x11_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = x11_objBoxes[obj->subtype].box[2];
    obj->boxH = x11_objBoxes[obj->subtype].box[3];
    obj->tpage = x11_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[x11_objBoxes[obj->subtype].idx];
    obj->anim = x11_objBoxes[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->renderFlags = 1;
    obj->rot = 0;
    subtype = obj->subtype;
    switch (subtype) {
    case 1:
        obj->clut = GetClut(192, 482);
        break;
    /* Separate case 2 to preserve the palette call setup. */
    case 2:
        obj->clut = GetClut(192, 480);
        break;
    case 0:
    case 3:
        obj->clut = GetClut(192, 480);
        break;
    }
    obj->depth = -10;
    obj->drawMode = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize the object, update it while active, or advance to release. */
void x11_InitObjUpdateAdvanceRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x11_InitBoundsAnimSubtypeSpecific(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x11_SelectInteractSubtypeProgUpdate(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Return immediately. */
void x11_Nop(void) {
}

extern SpawnRecord *x11_spawnList;

/* Spawn the area's objects and check progress flags for the fourth entry. */
void x11_SpawnList(Obj *parent) {
    SpawnRecord *list = x11_spawnList;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 type;
    u8 *flags;

    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    type = 3;
    flags = &g_EvSevenFriends;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        obj = Actor_AllocEnemy();
        if (obj) {
            obj->active = type;
            obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
            obj->drawMode = 0;
            obj->dirFlags = entry->facing;
            obj->subtype = entry->subtype;
            obj->variant = entry->objVariant;
            obj->x.h.i = entry->x;
            obj->y.h.i = entry->y;
            obj->z.h.i = entry->z;
            obj->animSelect = entry->variant;
            obj->workB = entry->workB;
            obj->workC = entry->workC;
            obj->animIndex = entry->animIndex;
            obj->animStartFrame = entry->animStartFrame;
            obj->limitX = entry->limitX;
            obj->limitY = entry->limitY;
            obj->parent = parent;
            if (i == type) {
                if (flags[0] != 1) {
                    obj->state = 2;
                }
                if (*(u8 *)((u32)flags + 0x19E)) {
                    obj->state = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void x11_Nop2(void) {
}

/* Set the object's state to 3. */
void x11_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Initialize the task, advance its closing state, or free it. */
void x11_InitTaskAdvanceClosingState(Obj *obj) {
    switch (obj->state) {
    case 0:
        x11_SpawnList(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
