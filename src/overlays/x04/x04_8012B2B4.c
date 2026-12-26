#include "common.h"

extern u8 g_X04FlaggedCellCleared;

extern void *x04_effectAnimC, *x04_effectAnimD, *x04_effectAnimA, *x04_effectAnimB;

/* Select contact event 9 or 10. */
void x04_SelectContactEvent910(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        ((volatile Obj *)obj)->dirFlags = 1;
#endif
        ((volatile Obj *)obj)->onFlaggedCell = 0;
        if (g_EvUnbreakableWire && g_EvUnbreakableWire != 0xFF) {
            obj->substate2 = 3;
        } else {
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 9, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 10, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x04_effectAnimC;
        }
        break;
    }
}

extern void *x04_effectAnimE, *x04_effectAnimF, *x04_effectAnimG;

/* Select event 11 or 12 and restore the corresponding animation when it ends. */
void x04_SelectEvent1112Restore(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        ((volatile Obj *)obj)->dirFlags = 1;
#endif
        ((volatile Obj *)obj)->onFlaggedCell = 0;
        if (g_EvUnbreakableWire && g_EvUnbreakableWire != 0xFF) {
            obj->substate2 = 3;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x04_effectAnimE;
        } else {
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 11, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimF;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)&obj->actionId = 7;
            obj->anim = x04_effectAnimG;
            obj->substate2 = 0;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 12, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimF;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x04_effectAnimE;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Select contact event 7 or 8. */
void x04_SelectContactEvent78(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        ((volatile Obj *)obj)->dirFlags = 1;
#endif
        ((volatile Obj *)obj)->onFlaggedCell = 0;
        if (g_EvTenMathBeads && g_EvWhatsUnderwater != 0xFF) {
            obj->substate2 = 3;
        } else {
            obj->substate2 = 1;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 7, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 8, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x04_effectAnimC;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Select contact event 4 or 5. */
void x04_SelectContactEvent45(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        ((volatile Obj *)obj)->dirFlags = 1;
#endif
        ((volatile Obj *)obj)->onFlaggedCell = 0;
        if (g_EvTenMathBeads && g_EvWhatsUnderwater != 0xFF) {
            obj->substate2 = 3;
        } else {
            obj->substate2 = 1;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 4, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Store the helper before reloading contact and setting facing. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 5, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x04_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->anim = x04_effectAnimA;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run event 6 on contact and restore the player when the helper finishes. */
void x04_RunEvent6OnContact(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0:
#ifndef VERSION_JP
        obj->dirFlags = 1;
#endif
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->onFlaggedCell == 0) {
            break;
        }
        obj->substate2++;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        /* Store the helper before reloading contact and setting facing. */
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 6, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x04_effectAnimD;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimC;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run event 13 on contact and restore the player when the helper finishes. */
void x04_RunEvent13OnContact(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0:
#ifndef VERSION_JP
        obj->dirFlags = 1;
#endif
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->onFlaggedCell == 0) {
            break;
        }
        obj->substate2++;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        /* Store the helper before reloading contact and setting facing. */
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(5, 13, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x04_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimA;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_EvTheTroubledThief, g_EvWhatTheThiefForgot, g_X04EventPhaseB;

/* Run the item 0x90 contact sequence, including the rise and exit jump. */
void x04_RunItem90ContactSeq(Obj *obj) {
    /* Keep the two facing calculations in their original registers. */
    register u16 facing asm("v0");
    u8 step;
    register u16 direction asm("a0");

    switch (obj->substate2) {
    case 0:
        if (g_EvTheTroubledThief == 0xFF) {
            obj->active = 2;
            /* Scalar stores keep the progress read after the bounds setup. */
            *(s16 *)((u8 *)obj + 0x6C) = 32;
            *(s16 *)((u8 *)obj + 0x6E) = 64;
            obj->onFlaggedCell = 0;
            if (g_X04EventPhaseB == 0) {
                obj->substate2 = 1;
            } else if (g_X04EventPhaseB == 1) {
                obj->substate2 = 4;
            } else {
                obj->state = 3;
            }
        } else {
            obj->state = 3;
        }
        break;
    case 1:
        if (g_ItemUseActive && g_ActiveItemId != 0x90) {
            break;
        }
        if ((sp_CameraY < -0x40B && (g_Player.throwAngle || g_PlayerContactState)) ||
            sp_CameraY == -0x450) {
            obj->substate2++;
            g_X04EventPhaseB = 1;
            g_InputLocked = 1;
            g_EventLocked = 1;
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 0, &obj->x);
            facing = g_PlayerDirFlags;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(u16 *)((u8 *)obj + 0x2E) = ~facing & 1;
            obj->anim = x04_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_EvWhatTheThiefForgot) {
                obj->timer = 320;
                obj->substate2++;
                Audio_StartUncachedEntry(0xBF, 0, 0);
            } else {
                g_InputLocked = 0;
                g_EventLocked = 0;
                *(u16 *)((u8 *)obj + 0xAC) = 0;
                obj->anim = x04_effectAnimA;
                obj->substate2 = 0;
            }
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimA;
            obj->substate2 = 0;
        }
        break;
    case 4:
        if (g_ItemUseActive && g_ActiveItemId == 0x90) {
            obj->substate2 = 6;
        } else if (obj->onFlaggedCell) {
            obj->substate2++;
            g_X04EventPhaseB = 1;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 0, &obj->x);
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
            obj->anim = x04_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 5:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimA;
            obj->substate2 = 0;
        }
        break;
    case 6:
        obj->substate2++;
        g_ItemUseActive = 0;
        Inventory_Remove(0x90, 1);
        *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 1, &obj->x);
        g_InputLocked = 1;
        g_EventLocked = 1;
        /* Separate the state store from the facing load and animation setup. */
        do {
            g_PlayerState = 5;
        } while (0);
        do {
            facing = g_PlayerDirFlags;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
        } while (0);
        *(u16 *)((u8 *)obj + 0x2E) = ~facing & 1;
        obj->anim = x04_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(u16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x04_effectAnimA;
        }
        break;
    case 8:
        if (!obj->dirFlags) {
            obj->velX = -0x40;
        } else {
            obj->velX = 0x40;
        }
        obj->velY = 0x200;
        obj->rotY = 0;
        /* Reload the step before the facing field after setting velocity. */
        step = ((volatile Obj *)obj)->substate2;
        direction = ((volatile Obj *)obj)->dirFlags;
        step++;
        obj->dirFlags = 1 - direction;
        obj->substate2 = step;
        break;
    case 9:
        obj->xRef->w += obj->velX * 256;
        obj->y.w -= g_CosTable256[(u8)obj->rotY] * obj->velY >> 4;
        obj->rotY += 2;
        if (obj->rotY >= 96) {
            *(u16 *)&obj->actionId = 2;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->dirFlags;
            obj->anim = x04_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 10:
        obj->substate2++;
        /* Scalar stores keep the helper and animation changes in order. */
        *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 2, &obj->x);
        *(u16 *)((u8 *)obj + 0xAC) = 2;
        obj->anim = x04_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 11:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(u16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x04_effectAnimA;
            obj->timer = 320;
            Audio_InvalidateAndRestart(0xBF, 0);
        }
        break;
    case 12:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 13:
        obj->substate2++;
        /* Scalar stores keep the helper and animation changes in order. */
        *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 3, &obj->x);
        *(u16 *)((u8 *)obj + 0xAC) = 2;
        obj->anim = x04_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 14:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(u16 *)&obj->actionId = 0;
            obj->substate2++;
            obj->anim = x04_effectAnimA;
            obj->timer = 120;
        }
        break;
    case 15:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        if (obj->timer == 100 || obj->timer == 80) {
            Obj_SpawnVelMode5(0x37, 0, (s32)&obj->x);
        }
        break;
    case 16:
        obj->substate2++;
        /* Scalar stores keep the helper and animation changes in order. */
        *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(3, 4, &obj->x);
        *(u16 *)((u8 *)obj + 0xAC) = 2;
        obj->anim = x04_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 17:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(u16 *)&obj->actionId = 0;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->dirFlags;
            obj->anim = x04_effectAnimA;
        }
        break;
    case 18:
        if (!obj->dirFlags) {
            obj->velX = 0x280;
        } else {
            obj->velX = -0x280;
        }
        obj->velY = -0x380;
        obj->velY2 = 0x40;
        obj->substate2++;
        break;
    case 19:
        if (!obj->inView) {
            obj->substate2++;
        } else {
            obj->xRef->w += obj->velX * 256;
            obj->y.w += obj->velY * 256;
            if (obj->velY < 0x400) {
                obj->velY += obj->velY2;
            }
        }
        break;
    case 20:
        g_Player.state = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_X04EventPhaseB = 2;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_EvTheBossTreasure;
extern void *x04_effectAnimH, *x04_effectAnimJ, *x04_effectAnimI;

/* Run contact event 2 or 3 and move the actor left during the second sequence. */
void x04_RunContactEvent23(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_EvTheBossTreasure) {
            obj->state = 3;
            break;
        }
        obj->onFlaggedCell = 0;
        /* Store facing before testing progress. */
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        if (g_EvWhatTheThiefForgot == 0xFF) {
            obj->substate2 = 3;
        } else {
            obj->substate2 = 1;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Keep the helper store before the animation load. */
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(5, 2, &obj->x);
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            obj->anim = x04_effectAnimI;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimH;
            obj->substate2 = 0;
        }
        break;
    case 3:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            /* Keep the helper store before the animation load. */
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(5, 3, &obj->x);
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            obj->anim = x04_effectAnimI;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->anim = x04_effectAnimJ;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 5:
        Anim_Tick(obj);
        obj->xRef->h.i -= 2;
        obj->y.h.i += 2;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        if (obj->xRef->h.i < 10) {
            Audio_StartUncachedEntry(0x51, 0, 0);
#ifndef VERSION_JP
            obj->timer = 360;
#endif
            obj->substate2++;
        }
        break;
#ifdef VERSION_JP
    case 6:
#else
    case 6:
        if (obj->timer > 320) {
            obj->xRef->h.i -= 2;
        }
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 7:
#endif
        g_Player.state = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->state = 3;
        break;
    }
    if (sp_CameraX > 158) {
        g_PlayerX = 158;
    }
}

/* Set up one of four appearances and dispatch the subtype's contact handler. */
void x04_SetUpOneFourAppearances(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->active = 3;
        /* Scalar stores keep the palette and animation selector in order. */
        switch (obj->variant) {
        case 0:
            obj->boxHalfW = 6;
            obj->boxW = 12;
            obj->boxHalfH = 24;
            obj->boxH = 32;
            obj->tpage = 1;
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 8) = GetClut(288, 480);
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimC;
            break;
        case 1:
            obj->boxHalfW = 6;
            obj->boxW = 12;
            obj->boxHalfH = 8;
            obj->boxH = 16;
            obj->tpage = 2;
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 8) = GetClut(288, 481);
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimA;
            break;
        case 2:
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 26;
            obj->boxH = 34;
            obj->tpage = 3;
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 8) = GetClut(288, 482);
            *(u16 *)((u8 *)obj + 0xAC) = 7;
            obj->anim = x04_effectAnimG;
            break;
        case 3:
            obj->boxHalfW = 16;
            obj->boxW = 32;
            obj->boxHalfH = 24;
            obj->boxH = 48;
            obj->tpage = 4;
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 8) = GetClut(288, 483);
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x04_effectAnimH;
            break;
        }
        obj->model = sp_ExtraSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            x04_SelectContactEvent910(obj);
            break;
        case 1:
            x04_SelectEvent1112Restore(obj);
            break;
        case 2:
            x04_SelectContactEvent78(obj);
            break;
        case 3:
            x04_SelectContactEvent45(obj);
            break;
        case 4:
            x04_RunEvent6OnContact(obj);
            break;
        case 5:
            x04_RunEvent13OnContact(obj);
            break;
        case 6:
            x04_RunItem90ContactSeq(obj);
            break;
        case 7:
            x04_RunContactEvent23(obj);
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

extern SpawnRecord *x04_spawnListA;

/* Spawn the list and close selected children based on progress flags. */
void x04_SpawnListCloseChildrenOn(Obj *parent) {
    SpawnRecord *list = x04_spawnListA;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &g_EvSevenFriends;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->type = OBJ_PROP_UNUSED_1A;
                obj->active = one;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj) {
                obj->active = 3;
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
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->workC == one) {
                if (flags[0] != obj->workC) {
                    obj->state = 2;
                }
                if (*(u8 *)((u32)flags + 0x19C)) {
                    obj->state = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void x04_Nop(void) {
}

/* Set the object state to 3. */
void x04_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x04_InitAdvanceReleaseObjState(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_SpawnListCloseChildrenOn(obj);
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

extern SpawnRecord *x04_spawnListB;

/* Spawn the list only when the progress byte equals one. */
void x04_SpawnListProgByteEquals(Obj *obj) {
    SpawnRecord *list;
    s16 i;
    SpawnRecord *entry;

    if (g_EvUnbreakableWire != 1) {
        obj->state = 2;
        return;
    }
    list = x04_spawnListB;
    i = 0;
    entry = &list[i];
    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        {
            Obj *child;

            if (entry->flags & 0x80) {
                child = Actor_AllocProp();
                if (!child) {
                    continue;
                }
                child->active = 1;
                child->type = OBJ_PROP_UNUSED_1A;
                child->drawMode = 0x10;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            } else {
                child = Actor_AllocEnemy();
                if (!child) {
                    continue;
                }
                child->active = 3;
                child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                child->drawMode = 0;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->animSelect = entry->variant;
                child->workB = entry->workB;
                child->workC = entry->workC;
                child->animIndex = entry->animIndex;
                child->animStartFrame = entry->animStartFrame;
                child->limitX = entry->limitX;
                child->limitY = entry->limitY;
                child->parent = obj;
            }
        }
    }
}

/* Return immediately. */
void x04_Nop2(void) {
}

/* Set the object state to 3. */
void x04_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x04_InitAdvanceReleaseObjState2(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_SpawnListProgByteEquals(obj);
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

extern u8 g_X04AreaFlagA;
extern SpawnRecord *x04_spawnListC;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void x04_SpawnTextAndOverlayActors(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!g_EvHideAndGoSeek) {
        parent->state = 3;
        return;
    }
    if (g_X04AreaFlagA) {
        parent->state = 3;
        return;
    }
    list = x04_spawnListC;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->active = 1;
                obj->type = OBJ_PROP_UNUSED_1A;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj) {
                obj->active = 1;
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
                obj->onFlaggedCell = 0;
                obj->parent = parent;
            }
        }
    }
}

/* Return immediately. */
void x04_Nop3(void) {
}

/* Set the object state to 3. */
void x04_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x04_InitAdvanceReleaseObjState3(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_SpawnTextAndOverlayActors(obj);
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

/* Clear the progress flag. */
void x04_ClearProgFlag(void) {
    g_X04EventFlagA = 0;
}

extern u8 g_EvLargeKeyHole, g_InvBigKey, g_EvSmallKeyHole;
extern s16 g_PlayerTimer;

/* Run the event for the first trigger. */
void x04_RunEventFirstTrigger(Obj *obj) {
    s16 *timer;
    s16 remaining;

    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 100;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_GameState.hudHidden = 1;
        Audio_StartUncachedEntry(0x37, 0, 0);
        obj->clut = 200;
        obj->substate2++;
        break;
    case 1:
        if (--obj->clut <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 2:
        g_PlayerState = 5;
        g_PlayerSubstate = 7;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 3:
        g_GameState.hudHidden = 1;
        if (g_EvLargeKeyHole == 0xFF) {
            g_PlayerState = 1;
            g_PlayerSubstate = 32;
            g_PlayerSubstate2 = 0;
            g_PlayerTimer = 1;
            obj->substate2 = 5;
        } else {
            Audio_InvalidateAndRestart(0x37, 0);
            obj->clut = 250;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            g_PlayerState = 1;
            g_PlayerSubstate = 32;
            g_PlayerSubstate2 = 0;
            g_PlayerTimer = 1;
            obj->substate2++;
        }
        break;
    case 5:
        /* Keep the timer address live across the flag updates. */
        do {
            timer = &g_PlayerTimer;
        } while (0);
        remaining = *timer;
        g_X04EventFlagA = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        *timer = remaining - 1;
        ((volatile Obj *)obj)->substate = 0;
        obj->substate2 = 0;
        break;
    case 15:
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        ((volatile Obj *)obj)->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run the event for the second trigger. */
void x04_RunEventSecondTrigger(Obj *obj) {
    s16 *timer;
    s16 remaining;

    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 100;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_GameState.hudHidden = 1;
        Audio_StartUncachedEntry(0x33, 0, 0);
        obj->clut = 200;
        obj->substate2++;
        break;
    case 1:
        if (--obj->clut <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 2:
        g_PlayerState = 5;
        g_PlayerSubstate = 7;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 3:
        g_GameState.hudHidden = 1;
        if (g_EvSmallKeyHole == 0xFF) {
            g_PlayerState = 1;
            g_PlayerSubstate = 32;
            g_PlayerSubstate2 = 0;
            g_PlayerTimer = 1;
            obj->substate2 = 5;
        } else {
            Audio_InvalidateAndRestart(0x33, 0);
            obj->clut = 250;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            g_PlayerState = 1;
            g_PlayerSubstate = 32;
            g_PlayerSubstate2 = 0;
            g_PlayerTimer = 1;
            obj->substate2++;
        }
        break;
    case 5:
        /* Keep the timer address live across the flag updates. */
        do {
            timer = &g_PlayerTimer;
        } while (0);
        remaining = *timer;
        g_X04EventFlagA = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        *timer = remaining - 1;
        ((volatile Obj *)obj)->substate = 0;
        obj->substate2 = 0;
        break;
    case 15:
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        ((volatile Obj *)obj)->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Select an event substate from the player position and progress flags. */
void x04_SelectEventSubstatePlayerPos(Obj *obj) {
    if (g_PlayerAreaFlag != 1) {
        return;
    }
    if ((u32)((u16)g_PlayerXRef[1] - 880) < 40 && g_PlayerY == -470) {
        if (g_EvLargeKeyHole == 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        } else if (g_InvBigKey != 0) {
            obj->substate = 1;
            obj->substate2 = 2;
        }
    }
    if ((u32)((u16)g_PlayerXRef[1] - 968) < 40 && g_PlayerY == -740) {
        if (g_EvSmallKeyHole == 0) {
            obj->substate = 2;
            obj->substate2 = 0;
        } else if (g_InvSmallKey != 0) {
            obj->substate = 2;
            obj->substate2 = 2;
        }
    }
}

/* Check both trigger positions or run the selected event. */
void x04_CheckTriggerPosRunEvent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_PlayerAreaFlag != 1) {
            break;
        }
        if ((u32)((u16)g_PlayerXRef[1] - 880) < 40 && g_PlayerY == -470) {
            if (g_EvLargeKeyHole == 0) {
                obj->substate = 1;
                obj->substate2 = 0;
            } else if (g_InvBigKey != 0) {
                obj->substate = 1;
                obj->substate2 = 2;
            }
        }
        if ((u32)((u16)g_PlayerXRef[1] - 968) < 40 && g_PlayerY == -740) {
            if (g_EvSmallKeyHole == 0) {
                obj->substate = 2;
                obj->substate2 = 0;
            } else if (g_InvSmallKey != 0) {
                obj->substate = 2;
                obj->substate2 = 2;
            }
        }
        break;
    case 1:
        x04_RunEventFirstTrigger(obj);
        break;
    case 2:
        x04_RunEventSecondTrigger(obj);
        break;
    }
}

/* Set the object state to 3. */
void x04_ObjClose4(Obj *obj) {
    obj->state = 3;
}

/* Update the task, enter its terminal state, or release it. */
void x04_UpdateTaskEnterTerminalState(Obj *obj) {
    switch (obj->state) {
    case 1:
        x04_CheckTriggerPosRunEvent(obj);
        break;
    case 2:
    case 0:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 x04_childADirFlags, x04_childASubtype, x04_childAVariant, x04_childAPosX, x04_childAPosY, x04_childAPosZ;

/* Spawn a type-0x32 object when the progress flag is set and advance the spawner. */
void x04_SpawnOverlayActorIfSet(Obj *o) {
    if (g_EvTenMathBeads) {
        u8 *child = Actor_AllocEnemy();

        if (child != NULL) {
            child[0] = 3;
            child[2] = OBJ_ENEMY_OVERLAY_DISPATCH;
            *(u16 *)(child + 0x2E) = x04_childADirFlags;
            child[3] = x04_childASubtype;
            child[0xC] = x04_childAVariant;
            *(u16 *)(child + 0x12) = x04_childAPosX;
            *(u16 *)(child + 0x16) = x04_childAPosY;
            *(u16 *)(child + 0x1A) = x04_childAPosZ;
        }
    }
    o->state++;
    o->substate = 0;
    o->substate2 = 0;
}

/* Return immediately. */
void x04_Nop4(void) {
}

/* Set the object state to 3. */
void x04_ObjClose5(Obj *obj) {
    obj->state = 3;
}

/* Spawn a child in the starting state when the progress flag is set. */
void x04_SpawnChildInStartingState(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_EvTenMathBeads) {
            u8 *child = Actor_AllocEnemy();

            if (child != NULL) {
                child[0] = 3;
                child[2] = OBJ_ENEMY_OVERLAY_DISPATCH;
                *(u16 *)(child + 0x2E) = x04_childADirFlags;
                child[3] = x04_childASubtype;
                child[0xC] = x04_childAVariant;
                *(u16 *)(child + 0x12) = x04_childAPosX;
                *(u16 *)(child + 0x16) = x04_childAPosY;
                *(u16 *)(child + 0x1A) = x04_childAPosZ;
            }
        }
        {
            u8 state = obj->state;

            obj->substate = 0;
            obj->substate2 = 0;
            obj->state = state + 1;
        }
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

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 x04_childBDirFlags, x04_childBSubtype, x04_childBVariant, x04_childBPosX, x04_childBPosY, x04_childBPosZ;

/* Spawn a type-0x32 object when the progress flag is clear and advance the spawner. */
void x04_SpawnOverlayActorIfClear(Obj *o) {
    if (g_X04FlaggedCellCleared == 0) {
        u8 *child = Actor_AllocEnemy();

        if (child != NULL) {
            child[0] = 3;
            child[2] = OBJ_ENEMY_OVERLAY_DISPATCH;
            *(u16 *)(child + 0x2E) = x04_childBDirFlags;
            child[3] = x04_childBSubtype;
            child[0xC] = x04_childBVariant;
            *(u16 *)(child + 0x12) = x04_childBPosX;
            *(u16 *)(child + 0x16) = x04_childBPosY;
            {
                u16 z = x04_childBPosZ;

                child[0x6B] = 0;
                *(u16 *)(child + 0x1A) = z;
            }
            g_X04EventFlagA = 0;
        }
    }
    o->state++;
    o->substate = 0;
    o->substate2 = 0;
}

/* Return immediately. */
void x04_Nop5(void) {
}

/* Set the object state to 3. */
void x04_ObjClose6(Obj *obj) {
    obj->state = 3;
}

/* Spawn the configured child unless progress suppresses it. */
void x04_SpawnCfgChildProgSuppresses(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_EvilPigsDefeated & 8) {
            goto release;
        }
        if (g_X04FlaggedCellCleared == 0) {
            u8 *child = Actor_AllocEnemy();

            if (child != NULL) {
                child[0] = 3;
                child[2] = OBJ_ENEMY_OVERLAY_DISPATCH;
                *(u16 *)(child + 0x2E) = x04_childBDirFlags;
                child[3] = x04_childBSubtype;
                child[0xC] = x04_childBVariant;
                *(u16 *)(child + 0x12) = x04_childBPosX;
                *(u16 *)(child + 0x16) = x04_childBPosY;
                {
                    u16 z = x04_childBPosZ;

                    child[0x6B] = 0;
                    *(u16 *)(child + 0x1A) = z;
                }
                g_X04EventFlagA = 0;
            }
        }
        {
            u8 state = obj->state;

            obj->substate = 0;
            obj->substate2 = 0;
            obj->state = state + 1;
        }
        break;
    case 1:
        break;
    case 2:
    release:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

typedef struct {
    u16 flags;
    s16 subtype, variant;
    s16 x, y, z;
    s16 priority;
} SpawnData;

extern SpawnData x04_spawnData[];

/* Spawn at the configured position or start at the player with a target position. */
void x04_SpawnCfgPosStartPlayer(s16 index, s16 fixed) {
    SpawnData *data = &x04_spawnData[index];
    Obj *obj = Actor_AllocEnemy();

    if (obj != NULL) {
        obj->active = 4;
        obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
        obj->dirFlags = data->flags;
        obj->subtype = data->subtype;
        obj->variant = data->variant;
        obj->brightness = data->priority;
        if (fixed) {
            obj->xRef->h.i = data->x;
            obj->y.h.i = data->y;
            obj->z.h.i = data->z;
            obj->velY = 0;
            obj->velX = 0;
        } else {
            obj->velX2 = data->x;
            obj->velY2 = data->y;
            obj->xRef->h.i = g_Player.xRef->h.i;
            obj->y.h.i = g_Player.y.h.i;
            obj->z.h.i = data->z;
            obj->velY = 3;
            obj->velX = 3;
        }
    }
}

extern SpawnData x04_defaultSpawn;
extern u8 g_X04ItemCollected[];

/* Spawn the base object and one fixed object per enabled progress flag. */
void x04_SpawnBaseObjOneFixed(Obj *parent) {
    Obj *obj = Actor_AllocEnemy();
    s16 i;

    if (obj != NULL) {
        obj->active = 3;
        obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
        obj->dirFlags = x04_defaultSpawn.flags;
        obj->subtype = x04_defaultSpawn.subtype;
        obj->variant = x04_defaultSpawn.variant;
        obj->x.h.i = x04_defaultSpawn.x;
        obj->y.h.i = x04_defaultSpawn.y;
        obj->z.h.i = x04_defaultSpawn.z;
    }
    for (i = 0; i < 5; i++) {
        if (g_X04ItemCollected[i]) {
            SpawnData *data = &x04_spawnData[i];
            Obj *child = Actor_AllocEnemy();

            if (child != NULL) {
                child->active = 4;
                child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                child->dirFlags = data->flags;
                child->subtype = data->subtype;
                child->variant = data->variant;
                child->brightness = data->priority;
                child->xRef->h.i = data->x;
                child->y.h.i = data->y;
                child->z.h.i = data->z;
                child->velY = 0;
                child->velX = 0;
            }
        }
    }
}

/* Spawn the selected object at the player, wait for it to stop and restore control. */
void x04_SpawnObjPlayerWaitStop(Obj *obj) {
    s16 index;
    s32 item;

    switch (obj->substate2) {
    case 0:
        if (g_ItemUseActive) {
            item = g_ActiveItemId;
            index = item - 0x2E;
            /* Check progress first, then mask the item for both signed comparisons. */
            if (g_X04ItemCollected[index] || (item & 255) >= 0x33) {
                break;
            }
            if ((item & 255) >= 0x2E) {
                SpawnData *data = &x04_spawnData[index];
                Obj *child = Actor_AllocEnemy();

                if (child != NULL) {
                    child->active = 4;
                    child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                    child->dirFlags = data->flags;
                    child->subtype = data->subtype;
                    child->variant = data->variant;
                    child->brightness = data->priority;
                    child->velX2 = data->x;
                    child->velY2 = data->y;
                    child->xRef->h.i = g_Player.xRef->h.i;
                    child->y.h.i = g_Player.y.h.i;
                    child->z.h.i = data->z;
                    child->velY = 3;
                    child->velX = 3;
                }
                g_X04ItemCollected[index] = 1;
                Inventory_Remove(index + 0x2E, 1);
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                g_GameState.inputLocked = 1;
                g_GameState.eventLock = 1;
                obj->substate2++;
                g_X04EventFlagA = 1;
            }
        }
        break;
    case 1:
        if (!g_X04EventFlagA) {
            obj->substate2++;
        }
        break;
    case 2:
        g_GameState.hudHidden = 1;
        obj->clut = 60;
        obj->substate2++;
        break;
    case 3:
        if (--obj->clut <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_Player.moveSpeed = 0;
        g_GameState.hudHidden = 0;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        obj->substate2 = 0;
        obj->substate++;
        break;
    }
}

/* Enter substate 2 when all five progress flags are set. */
void x04_EnterSubstate2FiveProg(Obj *obj) {
    s16 i;

    if (obj->substate2 != 0) {
        return;
    }
    obj->substate = 0;
    obj->substate2 = 0;
    if (g_EvPaintingOfBigKey == 0xFF) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (!g_X04ItemCollected[i]) {
            return;
        }
    }
    obj->substate = 2;
}

/* Run event 0x38, restore the player state and delay completion by 60 ticks. */
void x04_RunEvent38RestorePlayer(Obj *obj) {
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
        g_GameState.hudHidden = 1;
        obj->clut = 200;
        obj->substate2++;
        Audio_InvalidateAndRestart(0x38, 0);
        break;
    case 2:
        if (--obj->clut <= 0) {
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
            obj->substate2++;
        }
        break;
    case 3:
        Inventory_Add(0x35, 1, 1);
        obj->clut = 60;
        obj->substate2 = 15;
        break;
    case 15:
        if (--obj->clut <= 0) {
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Dispatch the current substate and check progress in substate 1. */
void x04_DispatchSubstateCheckProgIn(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x04_SpawnObjPlayerWaitStop(obj);
        break;
    case 1:
        {
            s16 i;

            if (obj->substate2 != 0) {
                return;
            }
            obj->substate = 0;
            obj->substate2 = 0;
            if (g_EvPaintingOfBigKey == 0xFF) {
                return;
            }
            for (i = 0; i < 5; i++) {
                if (!g_X04ItemCollected[i]) {
                    return;
                }
            }
            obj->substate = 2;
        }
        break;
    case 2:
        x04_RunEvent38RestorePlayer(obj);
        break;
    }
}

/* Set the object state to 3. */
void x04_ObjClose7(Obj *obj) {
    obj->state = 3;
}

/* Skip disabled events or initialize and dispatch their progress checks. */
void x04_SkipDisabledEventsInitDispatch(Obj *obj) {
    switch (obj->state) {
    case 0:
        if ((g_EvilPigsDefeated & 8) || g_EvPaintingOfBigKey == 0xFF) {
            obj->state = 3;
            break;
        }
        x04_SpawnBaseObjOneFixed(obj);
        obj->substate = 0;
        obj->substate2 = 0;
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            x04_SpawnObjPlayerWaitStop(obj);
            break;
        case 1:
            {
                s16 i;

                if (obj->substate2 != 0) {
                    return;
                }
                obj->substate = 0;
                obj->substate2 = 0;
                if (g_EvPaintingOfBigKey == 0xFF) {
                    return;
                }
                for (i = 0; i < 5; i++) {
                    if (!g_X04ItemCollected[i]) {
                        return;
                    }
                }
                obj->substate = 2;
            }
            break;
        case 2:
            x04_RunEvent38RestorePlayer(obj);
            break;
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

/* Advance the state and clear both substates. */
void x04_AdvanceStateClearSubstates(Obj *obj) {
    u8 state = obj->state;

    obj->substate = 0;
    obj->substate2 = 0;
    obj->state = state + 1;
}

extern u8 g_EvHauntedPigBag;

/* Skip the completed event or run event 0xAE and restore the player after 200 ticks. */
void x04_SkipCompletedEventRunEvent(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_EvHauntedPigBag) {
            obj->state = 3;
        } else {
            obj->clut = 100;
            obj->substate2++;
        }
        break;
    case 1:
        if (g_GameplayActive) {
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            obj->substate2++;
        }
        break;
    case 2:
        g_GameState.hudHidden = 1;
        Audio_StartUncachedEntry(0xAE, 0, 0);
        obj->clut = 200;
        obj->substate2++;
        break;
    case 3:
        if (--obj->clut == 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_Player.active = 1;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->state = 3;
        break;
    }
}

/* Run the object update while substate 5 is zero. */
void x04_RunObjUpdateSubstate5(Obj *obj) {
    if (obj->substate == 0) {
        x04_SkipCompletedEventRunEvent(obj);
    }
}

/* Set the object state to 3. */
void x04_ObjClose8(Obj *obj) {
    obj->state = 3;
}

/* Skip to release when flag 8 is set, otherwise start and update the task. */
void x04_SkipReleaseFlag8Set(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_EvilPigsDefeated & 8) {
            obj->state = 3;
        } else {
            obj->state++;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 1:
        if (obj->substate == 0) {
            x04_SkipCompletedEventRunEvent(obj);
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

extern SAnimSet x04_animSetsB[];

/* Face the contact, run event 0 and restore the original facing and player state. */
void x04_FaceContactRunEvent0(Obj *obj) {
    SPos pos;
    u8 step = obj->substate2;

    switch (step) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_GameState.eventLock = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->parent = Text_CreateDefault(5, 0, &pos);
            obj->anim = x04_animSetsB[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            /* Store the timer before reading the progress flag. */
            *(s16 *)((u8 *)obj + 0x20) = 4;
            sp_FadeLevel = 0;
            if (g_EvUnbreakableWire == step) {
                Audio_InvalidateAndRestart(0x80, 1);
                Inventory_Add(0x96, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        sp_FadeLevel = 0;
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        obj->anim = x04_animSetsB[obj->subtype].anims[0];
        Anim_ReloadCountdown(obj);
        obj->dirFlags = *(u16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run the object update. */
void x04_RunObjUpdate(Obj *obj) {
    x04_FaceContactRunEvent0(obj);
}

extern SBoxAttr x04_objBoxesE[];

/* Initialize collision bounds, model and animation from the subtype table. */
void x04_InitCollBoundsModelAnim(Obj *obj) {
    obj->boxHalfW = x04_objBoxesE[obj->subtype].box[0];
    obj->boxW = x04_objBoxesE[obj->subtype].box[1];
    obj->boxHalfH = x04_objBoxesE[obj->subtype].box[2];
    obj->boxH = x04_objBoxesE[obj->subtype].box[3];
    obj->tpage = x04_objBoxesE[obj->subtype].tpage;
    obj->model = sp_TexSlots[x04_objBoxesE[obj->subtype].idx];
    obj->anim = x04_objBoxesE[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->depth = -6;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void x04_InitUpdateReleaseActorLifecycle2(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_InitCollBoundsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x04_FaceContactRunEvent0(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SAnimSet x04_animSets[];
extern u8 g_EvTakeOut, g_Info2TakeOutSubPhase, g_InvYansLunchBox;

/* Run the contact event and optional follow-up, then bounce until the actor leaves. */
void x04_RunContactEventFollowUp(Obj *obj) {
    SPos pos;
    u8 *counter;
    u8 count;
    u16 facing;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_X04AreaFlagA = 1;
            /* Scalar accesses keep the facing changes between flag updates. */
            *(u16 *)obj->padBC = *(u16 *)((u8 *)obj + 0x2E);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = x04_animSets[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            if (g_EvTakeOut == 1) {
#ifdef VERSION_JP
                obj->parent = Text_CreateDefault(2, 13, &pos);
#else
                obj->parent = Text_CreateDefault(2, 14, &pos);
#endif
                obj->substate2 = 10;
            } else {
#ifdef VERSION_JP
                obj->parent = Text_CreateDefault(2, 13, &pos);
#else
                obj->parent = Text_CreateDefault(2, 14, &pos);
#endif
                obj->substate2 = 1;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animSets[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->dirFlags = 1;
            obj->velX2 = -0x180;
            obj->velY2 = -0x600;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 0x40;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 0x40;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->anim = x04_animSets[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->velX2 = -0x180;
            obj->velY2 = -0x600;
            obj->substate2 = 2;
        }
        if (!obj->inView) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        facing = *(u16 *)obj->padBC;
        /* Keep the counter address live while restoring the player. */
        counter = &g_Info2TakeOutSubPhase;
        sp_FadeLevel = 0;
        *(u16 *)((u8 *)obj + 0x2E) = facing;
        count = *counter;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        *counter = count + 1;
        obj->onFlaggedCell = 0;
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_InvYansLunchBox) {
                obj->anim = x04_animSets[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
#ifdef VERSION_JP
                obj->parent = Text_CreateDefault(2, 15, &pos);
#else
                obj->parent = Text_CreateDefault(2, 16, &pos);
#endif
                obj->substate2 = 11;
            } else {
                obj->anim = x04_animSets[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
#ifdef VERSION_JP
                obj->parent = Text_CreateDefault(2, 14, &pos);
#else
                obj->parent = Text_CreateDefault(2, 15, &pos);
#endif
                obj->substate2 = 12;
            }
        }
        break;
    case 11:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2 = 14;
        }
        break;
    case 12:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x37, 1, 1);
            Inventory_Add(0x37, 1, 1);
            obj->substate2 = 14;
        }
        break;
    case 14:
        obj->timer = 200;
        Audio_InvalidateAndRestart(0x97, 0);
        obj->substate2++;
        break;
    case 15:
        if (--obj->timer <= 0) {
            obj->substate2 = 1;
        }
        break;
    }
}

/* Wait for the progress flags before running the active update. */
void x04_WaitProgFlagsRunningUpdate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvHideAndGoSeek == 1 && !g_X04AreaFlagA) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x04_RunContactEventFollowUp(obj);
        break;
    }
}

extern SBoxAttr x04_objBoxesF[];

/* Initialize collision bounds, model and animation from the subtype table. */
void x04_InitCollBoundsModelAnim2(Obj *obj) {
    obj->boxHalfW = x04_objBoxesF[obj->subtype].box[0];
    obj->boxW = x04_objBoxesF[obj->subtype].box[1];
    obj->boxHalfH = x04_objBoxesF[obj->subtype].box[2];
    obj->boxH = x04_objBoxesF[obj->subtype].box[3];
    obj->tpage = x04_objBoxesF[obj->subtype].tpage;
    obj->model = sp_TexSlots[x04_objBoxesF[obj->subtype].idx];
    obj->anim = x04_objBoxesF[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->renderFlags = 1;
    obj->clut = 0x780A;
    obj->active = 3;
    obj->rot = 0;
    obj->depth = 0;
    obj->drawMode = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Start the active substate once the progress flags permit it. */
void x04_StartSubstateProgFlagsPermit(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_InitCollBoundsModelAnim2(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (g_EvHideAndGoSeek == 1 && !g_X04AreaFlagA) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x04_RunContactEventFollowUp(obj);
            break;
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
