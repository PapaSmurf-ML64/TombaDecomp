#include "common.h"

/* Run the subtype callback and select area exits from player position and progress. */
void x18_AreaExits(Obj *obj) {
    Obj *player = &g_Player;
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive) {
            obj->substate = state + 1;
        }
        ((Fix32 *)obj->originZ)->h.i = 0;
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 1:
            if (g_PlayerX < 20 && g_PlayerY >= -59) {
                if (g_EvWeNeedPower) {
                    Event_TryStart((u8 *)obj, 1, 0);
                } else {
                    goto blocked;
                }
            } else if (player->x.h.i > 300 && player->y.h.i >= -59) {
                Event_TryStart((u8 *)obj, 1, 2);
                break;
            }
            if (g_EvWeNeedPower) {
                if ((u32)((u16)player->x.h.i - 112) < 96 && player->z.h.i > 0) {
                    Player_ApproachAxisBy3(160);
                    if (player->z.h.i > 90) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
                }
            } else {
            blocked:
                g_PlayerCarryTimer = 3;
            }
            /* The second boundary test reads the player's X position again. */
            if ((u32)(*(volatile u16 *)&player->x.h.i - 112) < 96 && player->z.h.i < 0) {
                Player_ApproachAxisBy3(160);
                if (player->z.h.i < -90) {
                    Event_TryStart((u8 *)obj, 1, 3);
                }
            }
            break;
        case 2:
            if (g_PlayerX < 20 && g_PlayerY >= -59) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* In area 1 select entry 1 and resolve its offset from the table base. */
void x18_InArea1SelectEntry(u8 *out, u8 *table) {
    if (g_Area == 1) {
        s32 offset = ((s32 *)table)[1];
        out[3] = 1;
        *(u8 **)(out + 4) = table + offset;
    }
}

extern void *x18_variantAnims[];

/* Save the sprite's starting position and subtract the camera offsets each frame. */
void x18_SaveSpritesStartingPosSubtract(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->dirFlags = 1;
        obj->drawMode = 7;
        obj->renderFlags = 1;
        obj->clut = GetClut(128, 511);
        obj->tpage = 4;
        obj->anim = x18_variantAnims[obj->variant];
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        /* A scalar store keeps the camera Y load after the X update. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        obj->inView = 1;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#ifndef VERSION_JP
extern void *x18_scrollAnims[];
extern volatile u32 sp_CommonSpriteModel;
extern volatile u16 x18_scrollInitX0, x18_scrollInitY0, x18_scrollInitX1, x18_scrollInitY1;
extern volatile u16 x18_scrollStepX0, x18_scrollStepY0, x18_scrollStepX1, x18_scrollStepY1;

/* Initialize the sprite, then move it across the screen and wrap its position. */
void x18_ScrollSprite(Obj *obj) {
    u8 state = obj->state;
    s32 substate;
    u8 nextSubstate;
    u16 value;
    u8 *data = (u8 *)obj;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->depth = 0x40;
        obj->renderFlags = 0x81;
        /* Keep these two stores ahead of the sprite table loads. */
        *(volatile s16 *)&obj->tpage = 11;
        *(volatile s16 *)&obj->clut = 0x7C0C;
        {
            u8 index = obj->variant;

            obj->model = sp_CommonSpriteModel;
            obj->anim = x18_scrollAnims[index];
        }
        break;
    case 1:
        obj->inView = 1;
        ObjList3_Push(obj);
        nextSubstate = obj->substate;
        substate = nextSubstate;
        if (substate == state) {
            goto move;
        }
        if (substate < 2 && substate == 0) {
            obj->substate = nextSubstate + 1;
            *(u16 *)(data + 0xB4) = x18_scrollInitX0;
            value = x18_scrollInitY0;
            *(u16 *)(data + 0xB8) = 0;
            *(u16 *)(data + 0xB6) = value;
            *(u16 *)(data + 0xBC) = x18_scrollInitX1;
            value = x18_scrollInitY1;
            *(u16 *)(data + 0xC0) = 0;
            *(u16 *)(data + 0xBE) = value;
            *(u16 *)(data + 0xC4) = x18_scrollStepX0;
            value = x18_scrollStepY0;
            *(u16 *)(data + 0xC8) = 0;
            *(u16 *)(data + 0xC6) = value;
            *(u16 *)(data + 0xCC) = x18_scrollStepX1;
            value = x18_scrollStepY1;
            *(u16 *)(data + 0xD0) = 0;
            *(u16 *)(data + 0xCE) = value;
        }
        break;
    move:
        obj->x.w += 0xC000;
        if (obj->x.h.i > 480) {
            obj->x.h.i = -120;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
#endif

/* Rotate the object in range and reset its phase once the area is active. */
void x18_RotObjInRangeReset(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (sp_CameraZ > 0 &&
            (u16)(obj->xRef->h.i - sp_CameraX + 32) < 65 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) < 97) {
            s32 mode = g_PlayerAreaFlag;

            if (mode == 1) {
                break;
            }
            if (mode == 2) {
                obj->substate2++;
                obj->rotY = 0;
            }
        }
        break;
    case 1:
        obj->rotY = ((u32)obj->rotY - 32) & 0xFFF;
        if (obj->rotY <= 0xA00) {
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->rotY = ((u32)obj->rotY + 32) & 0xFFF;
        if (obj->rotY == 0) {
            obj->substate2++;
        }
        break;
    case 4:
        if (g_GameplayActive) {
            obj->substate2 = 0;
        }
        break;
    }
}

/* Update the paired rotating objects and synchronize their phases. */
void x18_UpdatePairedRotObjsSync(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    case 1: {
        s32 subtype;

        Obj_DispatchIfVisible(obj);
        subtype = obj->subtype;
        if (subtype == 0) {
            goto primary;
        }
        if (subtype == state) {
            goto paired;
        }
        break;
    primary:
        x18_RotObjInRangeReset(obj);
        break;
    paired: {
        s32 phase = obj->substate2;
        s32 angle;

        switch (phase) {
        case 0: {
            u8 next = obj->parent->substate2;

            obj->substate2 = next;
            if (next == 3) {
                obj->rotY = 0x600;
            }
            break;
        }
        case 1:
            angle = ((u32)obj->rotY + 32) & 0xFFF;
            obj->rotY = angle;
            if (angle >= 0x600) {
                obj->substate2++;
            }
            break;
        case 2:
            break;
        case 3:
            angle = ((u32)obj->rotY - 32) & 0xFFF;
            obj->rotY = angle;
            if (angle == 0) {
                obj->substate2 = 0;
            }
            break;
        }
        break;
    }
    }
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
