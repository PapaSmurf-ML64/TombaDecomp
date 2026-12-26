#include "common.h"

extern void *x01_actorAnimsC[];

/* Start the first event variant with animation 16. */
void x01_StartFirstEventVariantAnim(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->depth = -6;
        *(s16 *)&obj->actionId = 16;
        obj->substate2++;
        obj->dirFlags = 1 - obj->dirFlags;
        obj->anim = x01_actorAnimsC[16];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->depth = -6;
        *(s16 *)&obj->actionId = 8;
        obj->substate2++;
        obj->dirFlags = 1 - obj->dirFlags;
        obj->anim = x01_actorAnimsC[8];
        Anim_ReloadCountdown(obj);
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        if (!obj->dirFlags) {
            obj->xRef->w += 0x4000;
        } else {
            obj->xRef->w -= 0x4000;
        }
        break;
    case 4:
        *(s16 *)&obj->actionId = 14;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[14];
        Anim_ReloadCountdown(obj);
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        if (!obj->dirFlags) {
            obj->xRef->w += 0x8000;
        } else {
            obj->xRef->w -= 0x8000;
        }
        break;
    case 6:
        *(s16 *)&obj->actionId = 9;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[9];
        Anim_ReloadCountdown(obj);
        break;
    case 7:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        } else if (!obj->dirFlags) {
            obj->xRef->w += 0x10000;
        } else {
            obj->xRef->w -= 0x10000;
        }
        break;
    case 8:
        *(s16 *)&obj->actionId = 12;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[12];
        Anim_ReloadCountdown(obj);
        break;
    case 9:
        Anim_Tick(obj);
        if (!obj->inView) {
            obj->substate2++;
        } else {
            if (!obj->dirFlags) {
                obj->xRef->w += 0x10000;
            } else {
                obj->xRef->w -= 0x10000;
            }
            obj->y.w -= 0x28000;
        }
        break;
    case 10:
        obj->substate2 = 0;
        obj->substate++;
        break;
    }
}

/* Start the second event variant with animation 13. */
void x01_StartSecondEventVariantAnim(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->depth = -6;
        *(s16 *)&obj->actionId = 13;
        obj->substate2++;
        obj->dirFlags = 1 - obj->dirFlags;
        obj->anim = x01_actorAnimsC[13];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->depth = -6;
        *(s16 *)&obj->actionId = 8;
        obj->substate2++;
        obj->dirFlags = 1 - obj->dirFlags;
        obj->anim = x01_actorAnimsC[8];
        Anim_ReloadCountdown(obj);
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        if (!obj->dirFlags) {
            obj->xRef->w += 0x4000;
        } else {
            obj->xRef->w -= 0x4000;
        }
        break;
    case 4:
        *(s16 *)&obj->actionId = 14;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[14];
        Anim_ReloadCountdown(obj);
        break;
    case 5:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        if (!obj->dirFlags) {
            obj->xRef->w += 0x8000;
        } else {
            obj->xRef->w -= 0x8000;
        }
        break;
    case 6:
        *(s16 *)&obj->actionId = 9;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[9];
        Anim_ReloadCountdown(obj);
        break;
    case 7:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        } else if (!obj->dirFlags) {
            obj->xRef->w += 0x10000;
        } else {
            obj->xRef->w -= 0x10000;
        }
        break;
    case 8:
        *(s16 *)&obj->actionId = 12;
        obj->substate2++;
        obj->anim = x01_actorAnimsC[12];
        Anim_ReloadCountdown(obj);
        break;
    case 9:
        Anim_Tick(obj);
        if (!obj->inView) {
            obj->substate2++;
        } else {
            if (!obj->dirFlags) {
                obj->xRef->w += 0x10000;
            } else {
                obj->xRef->w -= 0x10000;
            }
            obj->y.w -= 0x28000;
        }
        break;
    case 10:
        obj->substate2 = 0;
        obj->substate++;
        break;
    }
}

/* Alternate animation frames, time the event and dispatch its two variants. */
void x01_AltAnimFramesTimeEvent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_X01EventPhaseB == 1) {
            obj->timer = 0;
            obj->substate++;
        }
        break;
    case 1:
        if (!((sp_FrameCount + sp_LoopIdx) & 3)) {
            *(s16 *)&obj->actionId += 4;
            obj->anim = x01_actorAnimsC[*(s16 *)&obj->actionId];
            obj->substate++;
        }
        break;
    case 2:
        if (!((sp_FrameCount + sp_LoopIdx) & 3)) {
            if (++obj->timer >= 16) {
                obj->substate++;
                switch (*(s16 *)&obj->actionId) {
                case 4:
                    *(s16 *)&obj->actionId = 10;
                    obj->anim = x01_actorAnimsC[10];
                    Anim_ReloadCountdown(obj);
                    break;
                case 5:
                    *(s16 *)&obj->actionId = 11;
                    obj->anim = x01_actorAnimsC[11];
                    Anim_ReloadCountdown(obj);
                    break;
                case 6:
                    /* Preserve the three-way dispatch for the animation index. */
                    break;
                }
            } else {
                *(s16 *)&obj->actionId -= 4;
                obj->anim = x01_actorAnimsC[*(s16 *)&obj->actionId];
                obj->substate--;
            }
        }
        break;
    case 3:
        Audio_InvalidateAndRestart(27, 0);
        obj->timer = 180;
        obj->substate++;
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate++;
            g_X01EventPhaseB = 2;
        }
        break;
    case 5:
        Anim_Tick(obj);
        if (g_X01EventPhaseB >= 5) {
            obj->substate++;
        }
        break;
    case 6:
        switch (obj->variant) {
        case 0:
            obj->substate2 = 0;
            obj->substate++;
            break;
        case 1:
            x01_StartFirstEventVariantAnim(obj);
            break;
        case 2:
            x01_StartSecondEventVariantAnim(obj);
            break;
        }
        break;
    case 7:
        if (obj->variant == 2) {
            g_X01EventPhaseB = 6;
            g_ItemUseActive = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
        }
        obj->substate++;
        break;
    case 8:
        if (obj->variant) {
            obj->state = 3;
        } else {
            obj->brightness = 1;
        }
        break;
    }
}
