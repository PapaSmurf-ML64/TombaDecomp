#include "common.h"
#include "script.h"

extern void x09_InitSubtypeSpriteRunRelease(u8 *);
extern void x01_InitSubtypeSpriteRunRelease(u8 *);

extern s16 g_ControlLabelIdsA[], g_ControlLabelIdsB[], g_ControlLabelIdsC[], g_ControlLabelIdsD[];
extern s16 g_NpcLabelGroupA[][4], g_NpcLabelIds[][4];
extern void *g_X01PromptAnim, *g_X03PromptAnim;

/* Set up the object, open its dialogue on contact and advance the player state. */
void DialogueObj_Update(Obj *obj) {
    Obj *window;
    s16 id, label;
    u8 *points;
    s16 *playerX;
    s32 model;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 19:
            *(s32 *)((u8 *)obj + 0xA0) = 0;
            break;
        case 34:
            if (g_EvICantSwim || g_PlayerX < 640) {
                obj->state = 3;
                return;
            }
            break;
        case 18:
            obj->state = 3;
            return;
        case 99:
            /* Byte offsets keep the four vertex writes in point order. */
            points = (u8 *)obj;
            *(s16 *)(points + 0xB4) = -16;
            *(s16 *)(points + 0xB6) = -24;
            *(s16 *)(points + 0xB8) = 0;
            *(s16 *)(points + 0xBC) = 24;
            *(s16 *)(points + 0xBE) = -24;
            *(s16 *)(points + 0xC0) = 0;
            *(s16 *)(points + 0xC4) = -16;
            *(s16 *)(points + 0xC6) = 24;
            *(s16 *)(points + 0xC8) = 0;
            *(s16 *)(points + 0xCC) = 24;
            *(s16 *)(points + 0xCE) = 24;
            *(s16 *)(points + 0xD0) = 0;
            if (g_Stage == 1 || g_Stage == 7) {
                obj->renderFlags = 1;
                obj->clut = GetClut(208, 485);
                obj->anim = g_X01PromptAnim;
                obj->tpage = 7;
            } else {
                obj->renderFlags = 0;
                obj->anim = g_X03PromptAnim;
                obj->tpage = 8;
            }
            model = sp_StageSpriteModels[0];
            obj->active = 2;
            obj->depthLayer = 0;
            obj->model = model;
            break;
        }
        obj->boxHalfW = 4;
        obj->boxW = 8;
        obj->boxHalfH = 40;
        obj->boxH = 40;
        obj->state++;
        obj->hitFlag = 0;
        obj->substate = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        if (obj->dirFlags == 1) {
            obj->rotY = -0x400;
#ifndef VERSION_JP
        } else if (obj->dirFlags == 2) {
            obj->rotY = 0x800;
            obj->active = 2;
        } else if (obj->dirFlags == 3) {
            obj->rotY = 0x400;
            obj->active = 2;
#endif
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->hitFlag == 1) {
                if (g_PlayerStatusFlags & 1) {
                    switch (obj->subtype) {
                    case 19:
                        if (g_BaccusRoadNpcState == 2) {
                            obj->subtype = 20;
                        }
                        break;
                    case 20:
                        if (g_EvRoadToBaccusLake == 0xFF) {
                            obj->subtype = 35;
                        }
                        break;
                    }
                    id = g_NpcLabelGroupA[obj->subtype][0];
#ifdef VERSION_JP
                    label = g_NpcLabelIds[obj->subtype][0];
                    switch (obj->subtype) {
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        label += g_ControlScheme;
                        break;
                    }
#else
                    switch (obj->subtype) {
                    case 2:
                        label = g_ControlLabelIdsA[g_ControlScheme];
                        break;
                    case 3:
                        label = g_ControlLabelIdsB[g_ControlScheme];
                        break;
                    case 4:
                        label = g_ControlLabelIdsC[g_ControlScheme];
                        break;
                    case 6:
                        label = g_ControlLabelIdsD[g_ControlScheme];
                        break;
                    default:
                        label = g_NpcLabelIds[obj->subtype][0];
                        break;
                    }
#endif
                    obj->parent = Text_CreateAtPos(id, label, 160, 140);
                    obj->substate++;
                }
                obj->hitFlag = 0;
            }
            break;
        case 1:
            window = obj->parent;
            if (window->state >= 2) {
                window->state++;
                g_EventLocked = 0;
                g_InputLocked = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                sp_FadeLevel = 0;
                g_PlayerStatusFlags = 0;
                obj->substate = 0;
                if (obj->subtype == 17) {
                    Audio_StartUncachedEntry(37, 0, 0);
                }
                if (obj->subtype == 19 && !g_EvWheresBabyMouse) {
                    Audio_StartUncachedEntry(46, 0, 0);
                    g_BaccusRoadNpcState = 1;
                }
                if (obj->subtype == 20 && !g_EvDrinkForGrownups) {
                    Audio_StartUncachedEntry(49, 0, 0);
                }
            } else if (obj->subtype == 1 && (g_AbilityFlags & 1) && g_PlayerTempFlags[0] == 1) {
                obj->substate++;
            }
            break;
        case 2:
            window = obj->parent;
            if (*(u16 *)&window->state == 0x101) {
                window->substate = 0;
                obj->substate++;
            }
            break;
        case 3:
            window = obj->parent;
            if (window->state >= 2) {
                window->state++;
                g_PlayerStatusFlags = 0;
                obj->substate++;
            }
            break;
        case 4:
            if (g_PlayerTempFlags[0] >= 2) {
                obj->substate = 0;
            }
            break;
        }
        if (obj->subtype == 34) {
            playerX = &g_PlayerX;
            if (*playerX < 1000) {
                *playerX = 1000;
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

extern void x00_InitUpdateLinkedModelChild(void);
extern void x06_InitUpdateLinkedModelChild(void);
extern void x11_RunModelTransMoveLeft(void);

/* Per-stage hook: call the overlay routine for stage 0, 6 or 11. */
void Stage_DispatchHook0_6_11(void) {
    u16 stage = g_Stage;
    if (stage == 0) {
        x00_InitUpdateLinkedModelChild();
    } else if (stage == 6) {
        x06_InitUpdateLinkedModelChild();
    } else if (stage == 11) {
        x11_RunModelTransMoveLeft();
    }
}

/* Dispatch on obj[3]: 0 -> x09_InitSubtypeSpriteRunRelease, else x01_InitSubtypeSpriteRunRelease (overlay code). */
void Obj_DispatchSubtypeOverlay(u8 *obj) {
    if (obj[3] == 0) {
        x09_InitSubtypeSpriteRunRelease(obj);
    } else {
        x01_InitSubtypeSpriteRunRelease(obj);
    }
}


/* Create a type 32 object and apply the progress override to its initial state. */
void Prop_SpawnSubtypeOverlayWithProg(s32 kind, s16 x, s16 y, s16 z) {
    Obj *obj = Actor_AllocProp();
    /* Keep the copied ID separate from the original parameter after allocation. */
    register s16 id __asm__("$17") = kind;
    u16 facing;

    if (obj) {
        obj->active = 1;
        obj->type = OBJ_PROP_SUBTYPE_OVERLAY;
        facing = g_PlayerDirFlags;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->subtype = id;
        obj->renderFlags = 0;
        obj->dirFlags = facing & 1;
        if ((s16)kind == 0) {
            obj->substate = 1;
        } else {
            obj->substate = id;
            g_BucketEquipped = 1;
        }
        obj->substate2 = 0;
        if (g_AbilityFlags & 0x100) {
            /* Sign-extend in v0 without overwriting the saved copy in s1. */
            register s32 check __asm__("$2") = id;
            if (check == 1) {
                Text_AllocObject(15, 2);
            }
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
    }
}
