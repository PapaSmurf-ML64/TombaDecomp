#include "common.h"

extern SAnimSet x02_animSets[];

extern void *x02_variantAnims[];

/* Save the sprite's starting position and subtract the camera offsets each frame. */
void x02_SaveSpritesStartingPosSubtract(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->dirFlags = 1;
        obj->drawMode = 7;
        obj->renderFlags = 1;
        if (!obj->subtype) {
            obj->clut = GetClut(128, 511);
            obj->tpage = 4;
        } else {
            obj->clut = GetClut(304, 480);
            obj->tpage = 6;
        }
        obj->anim = x02_variantAnims[obj->variant];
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

typedef struct {
    void **anims;
    s32 unk4;
} X02AnimSet;

extern X02AnimSet x02_anims[];
extern void **x02_spriteAnimPtr;

/* Select the subtype animation and set the layer for subtype 1. */
void x02_SelectSubtypeAnimSetLayer(Obj *obj, s16 animation, s16 frame) {
    /* Separate calls let GCC merge the frame setup with each table lookup. */
    if (obj->subtype == 1) {
        if ((u16)animation == 4) {
            /* Preserve the layer store before the animation lookup. */
            *(s16 *)((u8 *)obj + 0x1E) = 5;
            obj->anim = x02_spriteAnimPtr[0];
            Anim_Step(obj, frame);
        } else {
            obj->tpage = 2;
            obj->anim = x02_anims[1].anims[animation];
            Anim_Step(obj, frame);
        }
    } else {
        obj->anim = x02_anims[obj->subtype].anims[animation];
        Anim_Step(obj, frame);
    }
}

typedef struct {
    s16 layer, texture;
    void **anims;
} X02Sprite;

extern X02Sprite x02_spriteDefs[];

/* Choose the sprite animation from progress flags and track the camera. */
void x02_ChooseSpriteAnimProgFlags(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->dirFlags = 1;
        obj->drawMode = 7;
        obj->renderFlags = 1;
        obj->clut = GetClut(128, 511);
        obj->tpage = x02_spriteDefs[obj->subtype].layer;
        obj->model = sp_TexSlots[x02_spriteDefs[obj->subtype].texture];
        if (obj->subtype == 1) {
            if (!g_EvSevenFriends) {
                /* Preserve the layer store before the animation lookup. */
                *(s16 *)((u8 *)obj + 0x1E) = 5;
                obj->anim = x02_spriteAnimPtr[0];
                Anim_Step(obj, 0);
            } else if (g_EvSevenFriends == 0xFF) {
                obj->tpage = 2;
                obj->anim = x02_anims[1].anims[2];
                Anim_Step(obj, 0);
            } else {
                obj->tpage = 2;
                obj->anim = x02_anims[1].anims[0];
                Anim_Step(obj, 0);
            }
        } else if (!g_EvSevenFriends) {
            /* Both subtype switches repeat the layer test for each animation.
             * Sharing a test would merge distinct branches in the original. */
            switch (obj->subtype) {
            case 2:
                if (g_EvilPigsDefeated & 0x2) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 3:
                if (g_EvilPigsDefeated & 0x10) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 4:
                if (g_EvilPigsDefeated & 0x40) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 5:
                if (g_EvilPigsDefeated & 0x4) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 6:
                if (g_EvilPigsDefeated & 0x1) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 7:
                if (g_EvilPigsDefeated & 0x20) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 8:
                if (g_EvilPigsDefeated & 0x8) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            }
        } else {
            switch (obj->subtype) {
            case 2:
                if (g_X02AreaFlagA) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 3:
                if (g_X02SwitchFlags[0]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 4:
                if (g_X02SwitchFlags[1]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 5:
                if (g_X02SwitchFlags[2]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 6:
                if (g_X02SwitchFlags[3]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 7:
                if (g_X02SwitchFlags[4]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            case 8:
                if (g_X02SwitchFlags[5]) {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[0];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[0];
                        Anim_Step(obj, 0);
                    }
                } else {
                    if (obj->subtype == 1) {
                        obj->tpage = 2;
                        obj->anim = x02_anims[1].anims[2];
                        Anim_Step(obj, 0);
                    } else {
                        obj->anim = x02_anims[obj->subtype].anims[2];
                        Anim_Step(obj, 0);
                    }
                }
                break;
            }
        }
        obj->state++;
        break;
    case 1:
        /* Keep the X update before the camera Y load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        obj->inView = 1;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Check player overlap while the event is active and the player can interact. */
s32 x02_CheckPlayerOverlapEventPlayer(Obj *obj) {
    if (!g_GameplayActive) {
        return 0;
    }
    if ((g_InputLocked | g_ItemUseActive) != 0 || g_Player.active == 2) {
        return 0;
    }
    if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((g_PlayerXRef[1] - obj->xRef->h.i) + (obj->boxHalfW + g_PlayerBoxHalfW)) <= obj->boxW + g_PlayerBoxW) {
        return (u16)((g_PlayerY - obj->y.h.i) + (g_PlayerBoxHalfH + obj->boxHalfH)) <= g_PlayerBoxH + obj->boxH;
    }
    return 0;
}

extern u8 g_HudHidden, g_EvilPigGateX02;

/* Run the timed transition and activate two linked objects at full scale. */
void x02_RunTimedTransActivateTwo(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_FadeMode = 3;
        g_CamTargetOffset = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->xRef)->w;
        y = *(volatile s32 *)&obj->y.w;
        sp_CamTargetY = y;
        sp_CamTargetX = x;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->animIndex += 128;
        if (obj->animIndex > 4096) {
            child = obj->child;
            obj->animIndex = 4096;
            obj->timer = 30;
            obj->active = 1;
            obj->substate2++;
            child->scriptControl = 1;
            child = child->child;
            child->scriptControl = 1;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            g_FadeMode = 6;
            g_EvilPigGateX02 = 1;
        }
        break;
    }
}

/* Keep the scene flag and reset writes in the original order. */
extern volatile u8 g_AreaTransitionState;
extern u8 g_CameraTransitionFlag;

/* Start the area transition on player contact and advance its timed phases. */
void x02_StartAreaTransOnPlayer(Obj *obj) {

    switch (obj->substate2) {
    case 0:
        if (obj->inView && x02_CheckPlayerOverlapEventPlayer(obj)) {
            s32 x;
            s32 y;

            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            sp_CamTargetY = y;
            obj->timer = 10;
            sp_CamTargetX = x;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            u8 next;

            g_Player.active = 5;
            g_PlayerState = 5;
            g_HudHidden = 0;
            g_PlayerInView = 0;
            g_PlayerSubstate = 64;
            next = obj->substate2;
            obj->timer = 20;
            obj->substate2 = next + 1;
            g_NextStage = 14;
            g_NextArea = 4;
            g_NextEntry = 0;
        }
        break;
    case 2: {
        s16 timer = obj->timer;
        s16 scale;
        s16 secondScale;

        if (timer == 0) {
            g_AreaTransitionState = 3;
            g_CameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer = timer - 1;
        }
        if ((obj->animIndex += 128) > 0x4000) {
            u8 next = obj->substate2;

            obj->animIndex = 0x4000;
            obj->substate2 = next + 1;
        }
        scale = obj->animIndex;
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        obj->limitX = secondScale;
        break;
    }
    case 3: {
        s16 scale;
        s16 secondScale;

        if ((obj->animIndex += 128) > 0x4000) {
            obj->animIndex = 0x4000;
        }
        scale = obj->animIndex;
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        *(volatile s16 *)&obj->limitX = secondScale;
        if (g_AreaTransitionState == 1) {
            volatile STask *task = sp_CurThread;

            task->exitRequest = 7;
            task->step = 0;
            g_BgColorR0 = 0xFF;
            g_BgColorG0 = 0xFF;
            g_BgColorB0 = 0xFF;
            g_BgColorR1 = 0xFF;
            g_BgColorG1 = 0xFF;
            g_BgColorB1 = 0xFF;
        }
        break;
    }
    }
}

extern u8 g_InvBlueEvilPigBag;
extern u16 x02_clutImage[];
extern s16 x02_variantInitAngles[];

/* Initialize the transition objects and update either the parent or a scaled child. */
void x02_InitTransObjsUpdateParent(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    s32 initial, scale, x, y;

    switch (obj->state) {
    case 0:
        if (!g_InvBlueEvilPigBag || (g_EvilPigsDefeated & 1)) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 508;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x02_clutImage);
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 24;
            obj->boxH = 50;
        } else {
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 14;
            obj->boxH = 54;
        }
        obj->rotX = 0;
        initial = x02_variantInitAngles[obj->variant];
        /* Keep both writes before the progress flag read. */
        *(volatile s32 *)&obj->rot = 0;
        *(volatile s32 *)&obj->rotY = initial;
        if (!g_EvilPigGateX02) {
            obj->substate = 0;
            scale = 2048;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            scale = 4096;
        }
        obj->animIndex = scale;
        obj->animStartFrame = scale;
        obj->limitX = scale;
        break;
    case 1:
        if (obj->variant) {
            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            /* Reload the stored scale for both position offsets. */
            *(volatile s16 *)&obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            x = ((Fix32 *)&obj->originX)->h.i * obj->animIndex;
            y = ((Fix32 *)&obj->originY)->h.i * obj->animIndex;
            obj->xRef->w = parent->xRef->w + (x << 4);
            obj->y.w = parent->y.w + (y << 4);
            obj->inView = 1;
            ObjList4_Push(obj);
            switch (obj->substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate++;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    if ((obj->rotY -= 32) < -1592) {
                        obj->rotY = -1592;
                        obj->substate++;
                    }
                } else if ((obj->rotY += 32) > 1592) {
                    obj->rotY = 1592;
                    obj->substate++;
                }
                break;
            case 2:
                obj->active = 1;
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0: {
                s32 inRange;
                if (!g_GameplayActive || (u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    inRange = 0;
                } else {
                    inRange = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (inRange) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x02_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x02_StartAreaTransOnPlayer(obj);
                break;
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

/* Change the starting frame when the requested animation changes. */
void x02_ChangeStartingFrameRequestedAnim(Obj *obj, s16 animation, s16 frame) {
    /* Keep the animation check after the player state stores. */
    if (animation != *(volatile u16 *)&obj->lastAnimIndex) {
        obj->anim = x02_animSets[obj->subtype].anims[animation];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = animation;
    }
}

extern u8 g_EvARealEvilPig;

/* Choose the interaction by progress and trigger event 0xA0 when enabled. */
void x02_ChooseInteractProgTriggerEvent(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->lastAnimIndex) {
                obj->anim = x02_animSets[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                /* Keep the facing write before the progress check. */
                *(volatile u16 *)&obj->dirFlags = facing & 1;
            }
            if (g_EvSevenFriends == 0xFF) {
                obj->parent = Text_CreateDefault(7, 11, &pos);
            } else {
                obj->parent = Text_CreateDefault(7, 6, &pos);
            }
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->lastAnimIndex) {
                obj->anim = x02_animSets[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            g_PlayerMoveSpeed = 0;
            /* Keep the timer write after clearing g_PlayerMoveSpeed. */
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvARealEvilPig) {
                Audio_StartUncachedEntry(0xA0, 0, 0);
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
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile u16 *)&obj->dirFlags = facing;
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Spawn a random interaction and restore player control when it finishes. */
void x02_RandomInteraction(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->lastAnimIndex) {
                obj->anim = x02_animSets[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            switch (Rand() & 3) {
            case 0:
            case 1:
                obj->parent = Text_CreateDefault(3, 0, &pos);
                break;
            case 2:
                obj->parent = Text_CreateDefault(3, 1, &pos);
                break;
            case 3:
                obj->parent = Text_CreateDefault(3, 2, &pos);
                break;
            }
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            /* Keep the animation check after the player state stores. */
            if (0 != *(volatile u16 *)&obj->lastAnimIndex) {
                obj->anim = x02_animSets[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            g_PlayerMoveSpeed = 0;
            /* Keep the timer write after clearing g_PlayerMoveSpeed. */
            *(volatile s16 *)&obj->timer = 4;
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile u16 *)&obj->dirFlags = facing;
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}
