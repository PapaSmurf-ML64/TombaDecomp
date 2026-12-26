#include "common.h"

/* Wait for event 0x5C, set the player state and accelerate toward the area transition. */
void x10_WaitEvent5CSetPlayer(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->boxHalfW = 24;
        obj->boxW = 48;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->hitFlag = 0;
        obj->active = 1;
        obj->velX = 0;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (g_ItemUseActive && g_ActiveItemId == 0x5C) {
                obj->substate++;
                obj->timer = 60;
                Obj_DispatchIfVisible(obj);
                g_InputLocked = 1;
            }
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->substate++;
                g_PlayerState = 1;
                g_PlayerSubstate = 18;
                g_PlayerSubstate2 = 0;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            if (obj->hitFlag) {
                obj->substate++;
                Audio_InvalidateAndRestart(150, 0);
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 3:
            obj->velX += 8;
            if (obj->velX > 512) {
                obj->velX = 512;
            }
            obj->xRef->w += obj->velX * 256;
            if (obj->xRef->h.i > 900) {
                obj->substate++;
                g_NextStage = 4;
                g_NextEntry = 11;
                g_NextArea = 0;
                g_GameState.cameraTransitionFlag = 0;
                g_GameState.areaTransitionState = 3;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 4:
            if (g_GameState.areaTransitionState == 1) {
                sp_CurThread->exitRequest = 7;
                sp_CurThread->step = 0;
            }
            obj->xRef->h.i += 2;
            Obj_DispatchIfVisible(obj);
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

/* Adjust angular speed by the signed offset or slow it toward zero. */
void x10_AdjustAngularSpeedSignedOffset(Obj *obj) {
    obj->dirFlags = 2;
    if (obj->hitFlag) {
        obj->hitFlag = 0;
        if ((u16)(obj->velX2 + 8) < 16) {
            obj->dirFlags = 2;
        } else {
            obj->dirFlags = 0;
#ifdef VERSION_JP
            if (obj->velX2 >= 0) {
#else
            if (obj->velX2 <= 0) {
#endif
                obj->dirFlags = 1;
            }
        }
    }
    switch (obj->dirFlags) {
    case 0:
        obj->velX += obj->velX2 >> 1;
#ifdef VERSION_JP
        if (obj->velX > 0x600) {
            obj->velX = 0x600;
        }
#else
        if (obj->velX > 0xC00) {
            obj->velX = 0xC00;
        }
#endif
        break;
    case 1:
        obj->velX += obj->velX2 >> 1;
#ifdef VERSION_JP
        if (obj->velX < -0x600) {
            obj->velX = -0x600;
        }
#else
        if (obj->velX < -0xC00) {
            obj->velX = -0xC00;
        }
#endif
        break;
    case 2:
        if (obj->velX) {
            if (obj->velX > 0) {
                obj->velX -= 16;
                if (obj->velX < 0) {
                    obj->velX = 0;
                }
            } else {
                obj->velX += 16;
                if (obj->velX > 0) {
                    obj->velX = 0;
                }
            }
        }
        break;
    }
    obj->originZ += obj->velX;
    obj->rot = (obj->originZ >> 8) & 0xFFF;
}

extern s16 x10_subtypeBoundsA[][2];

/* Initialize the bounds and select driven or constant rotation. */
void x10_InitBoundsSelectDrivenConstant(Obj *obj) {
    u8 state = obj->state;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->state = state + 1;
        bounds = x10_subtypeBoundsA[obj->subtype];
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->velX = 0;
        obj->originZ = 0;
        obj->velX2 = 0;
        obj->boxHalfW = *bounds;
        obj->boxHalfH = *bounds++;
        obj->boxW = *bounds;
        obj->boxH = *bounds;
        if (g_GameState.area == 7) {
            g_EvilPigsDefeated |= 0x40;
        }
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 0x88);
        if (g_EvilPigsDefeated & 0x40) {
            x10_AdjustAngularSpeedSignedOffset(obj);
        } else if (obj->subtype < 2) {
            obj->rot = (obj->rot - 2) & 0xFFF;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Rotate the object about the base angle for its subtype. */
void x10_RotObjBaseAngleSubtype(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > *(s32 *)&obj->animSelect) {
                obj->originZ = *(s32 *)&obj->animSelect;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ > obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < *(s32 *)&obj->workB) {
                obj->originZ = *(s32 *)&obj->workB;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ < obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        }
        obj->originX = (obj->originZ >> 8) & 0xFFF;
        obj->rot = (0x1000 - obj->originX) & 0xFFF;
        break;
    case 1:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > *(s32 *)&obj->animSelect) {
                obj->originZ = *(s32 *)&obj->animSelect;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ > obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < *(s32 *)&obj->workB) {
                obj->originZ = *(s32 *)&obj->workB;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ < obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        }
        obj->originX = (obj->originZ >> 8) & 0xFFF;
        obj->rot = (0x1800 - obj->originX) & 0xFFF;
        break;
    case 2:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > *(s32 *)&obj->animSelect) {
                obj->originZ = *(s32 *)&obj->animSelect;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ > obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < *(s32 *)&obj->workB) {
                obj->originZ = *(s32 *)&obj->workB;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ < obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        }
        obj->originX = (obj->originZ >> 8) & 0xFFF;
        obj->rot = (0x1800 - obj->originX) & 0xFFF;
        break;
    case 3:
        if (obj->velX > 0) {
            obj->originZ += obj->velX;
            if (obj->originZ > *(s32 *)&obj->animSelect) {
                obj->originZ = *(s32 *)&obj->animSelect;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ > obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        } else {
            obj->originZ += obj->velX;
            if (obj->originZ < *(s32 *)&obj->workB) {
                obj->originZ = *(s32 *)&obj->workB;
                obj->velX = 0;
            } else if (!obj->variant && obj->originZ < obj->originY) {
                obj->originZ = obj->originY;
                obj->velX = 0;
            }
        }
        obj->originX = (obj->originZ >> 8) & 0xFFF;
        obj->rot = (0x1400 - obj->originX) & 0xFFF;
        break;
    }
}

/* Drive or damp angular speed and rotate while the speed is nonzero. */
void x10_DriveDampAngularSpeedRot(Obj *obj) {
    obj->dirFlags = 2;
    if (obj->hitFlag) {
        obj->hitFlag = 0;
        if ((u16)(obj->velX2 + 8) < 16) {
            obj->dirFlags = 2;
        } else {
            obj->dirFlags = 0;
            if (obj->velX2 < 0) {
                obj->dirFlags = 1;
            }
        }
    }
    switch (obj->dirFlags) {
    case 0:
        obj->velX -= 10 + (obj->velX2 >> 1);
        if (obj->velX < -0x600) {
            obj->velX = -0x600;
        }
        break;
    case 1:
        obj->velX += 10 - (obj->velX2 >> 1);
        if (obj->velX > 0x600) {
            obj->velX = 0x600;
        }
        break;
    case 2:
        if (obj->velX) {
            if (obj->velX > 0) {
                obj->velX -= 16;
                if (obj->velX < 0) {
                    obj->velX = 0;
                }
            } else {
                obj->velX += 16;
                if (obj->velX > 0) {
                    obj->velX = 0;
                }
            }
        }
        break;
    }
    if (obj->velX) {
        x10_RotObjBaseAngleSubtype(obj);
    }
}
