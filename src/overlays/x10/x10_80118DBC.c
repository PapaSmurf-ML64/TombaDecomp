#include "common.h"

void x10_RotObjBaseAngleSubtype(Obj *obj);
void x10_DriveDampAngularSpeedRot(Obj *obj);

/* Initialize the rotation range and turn on contact or under continuous drive. */
void x10_InitRotRangeTurnOn(Obj *obj) {
    s32 *limits = (s32 *)((u8 *)obj + 0xB4);

    switch (obj->state) {
    case 0:
        /* Finish initialization before reading the drive flag. */
        do {
            obj->boxHalfW = 118;
            obj->boxW = 236;
            obj->boxHalfH = 4;
            obj->boxH = 8;
            obj->drawMode = 17;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->limitY = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->dirFlags = 2;
            obj->hitFlag = 0;
            obj->state++;
        } while (0);
        if (g_EvilPigsDefeated & 0x40) {
            obj->variant = 1;
        } else {
            obj->variant = 0;
        }
        switch (obj->subtype) {
        case 3:
        case 4:
        case 6:
        case 11:
            /* Subtype zero clears its target angle before its subtype. */
            limits[0] = 0x40000;
            limits[1] = -0x40000;
            obj->originZ = 0;
            obj->originY = 0;
            obj->subtype = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1000 - obj->originX) & 0xFFF;
            break;
        case 0:
        case 13:
        case 15:
            limits[0] = 0x80000;
            limits[1] = -0x40000;
            obj->originZ = 0x80000;
            obj->subtype = 1;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1800 - obj->originX) & 0xFFF;
            break;
        case 1:
        case 7:
            limits[0] = 0xC0000;
            limits[1] = -0x40000;
            obj->originZ = 0xC0000;
            obj->subtype = 2;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1800 - obj->originX) & 0xFFF;
            break;
        case 2:
            limits[0] = 0x80000;
            limits[1] = 0x40000;
            obj->originZ = 0x40000;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 12:
            limits[0] = 0x40000;
            limits[1] = 0;
            obj->originZ = 0;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 5:
            limits[0] = 0;
            limits[1] = -0x40000;
            obj->originZ = 0;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 9:
            limits[0] = 0xC0000;
            limits[1] = 0x80000;
            obj->originZ = 0x80000;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 8:
            limits[0] = 0x40000;
            limits[1] = 0;
            obj->originZ = 0x40000;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 14:
            limits[0] = 0;
            limits[1] = -0x40000;
            obj->originZ = -0x40000;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        case 10:
            limits[0] = 0xC0000;
            limits[1] = 0x80000;
            obj->originZ = 0xC0000;
            obj->subtype = 3;
            obj->originY = 0;
            obj->originX = (obj->originZ >> 8) & 0xFFF;
            obj->rot = (0x1400 - obj->originX) & 0xFFF;
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 136);
        if (g_EvilPigsDefeated & 0x40) {
            x10_DriveDampAngularSpeedRot(obj);
            break;
        }
        switch (obj->substate) {
        case 0:
            if (obj->hitFlag) {
                if (obj->wallFlags) {
                    obj->velX = 0x1200;
                    obj->originY = obj->originZ + 0x40000;
                    if (obj->originY > limits[0]) {
                        obj->originY = limits[0];
                    }
                } else {
                    obj->velX = -0x1200;
                    obj->originY = obj->originZ - 0x40000;
                    if (obj->originY < limits[1]) {
                        obj->originY = limits[1];
                    }
                }
                obj->substate++;
            }
            break;
        case 1:
            if (!obj->velX) {
                obj->substate = 0;
                obj->hitFlag = 0;
            }
            break;
        }
        if (obj->velX) {
            x10_RotObjBaseAngleSubtype(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Set subtype bounds and toggle the facing flag on a three-tick timer. */
void x10_SetSubtypeBoundsToggleFacing(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        obj->substate = state + 1;
        obj->boxHalfW = 4;
        obj->boxW = 8;
        switch (obj->dirFlags) {
        case 0:
            obj->boxHalfH = 78;
            obj->boxH = 110;
            break;
        case 1:
            obj->boxHalfH = 76;
            obj->boxH = 120;
            break;
        case 2:
            obj->boxHalfH = 96;
            obj->boxH = 138;
            break;
        case 3:
            obj->boxHalfH = 78;
            obj->boxH = 110;
            break;
        case 4:
            obj->boxHalfH = 56;
            obj->boxH = 88;
            break;
        case 5:
            obj->boxHalfH = 52;
            obj->boxH = 84;
            break;
        case 6:
            obj->boxHalfH = 64;
            obj->boxH = 96;
            break;
        }
        obj->dirFlags = 0;
        obj->timer = 2;
        break;
    case 1:
        if (obj->hitFlag && --obj->timer == -1) {
            obj->timer = 2;
            obj->substate++;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->timer = 2;
            obj->substate--;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    }
}

/* Initialize four vertices for the selected strip. */
void x10_InitFourVtxStrip(Obj *obj) {
    GteSVec *a = (GteSVec *)((u8 *)obj + 0xB4);
    GteSVec *b = (GteSVec *)((u8 *)obj + 0xBC);
    GteSVec *c = (GteSVec *)((u8 *)obj + 0xC4);
    GteSVec *d = (GteSVec *)((u8 *)obj + 0xCC);

    if (obj->substate == 0) {
        obj->substate++;
        obj->active = 2;
        switch (obj->depth) {
        case 0:
            a->x = 1892;
            a->y = -326;
            b->x = 1892 + 12;
            b->y = -326;
            c->x = 2136;
            c->y = -80;
            d->x = 2136 + 12;
            d->y = -80;
            break;
        case 1:
            a->x = 2064;
            a->y = -306;
            b->x = 2064 + 12;
            b->y = -306;
            c->x = 2354;
            c->y = -80;
            d->x = 2354 + 12;
            d->y = -80;
            break;
        case 2:
            a->x = 2258;
            a->y = -300;
            b->x = 2258 + 12;
            b->y = -300;
            c->x = 2480;
            c->y = -80;
            d->x = 2480 + 12;
            d->y = -80;
            break;
        case 3:
            a->x = 2366;
            a->y = -316;
            b->x = 2366 + 12;
            b->y = -316;
            c->x = 2510;
            c->y = -198;
            d->x = 2510 + 12;
            d->y = -198;
            break;
        case 4:
            a->x = 2510;
            a->y = -198;
            b->x = 2510 + 12;
            b->y = -198;
            c->x = 2839;
            c->y = -80;
            d->x = 2839 + 12;
            d->y = -80;
            break;
        }
        a->z = 0;
        b->z = 0;
        c->z = 0;
        d->z = 0;
        obj->depth = 0;
    }
}

extern void *x10_variantAnimsB[];
extern void (*x10_subtypeHandlers[])(Obj *);

/* Initialize the sprite and run its subtype handler on each update. */
void x10_InitSpriteRunSubtypeHandler(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->hitFlag = 0;
        obj->tpage = 12;
        obj->renderFlags = 0;
        obj->anim = x10_variantAnimsB[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype == 3) {
            obj->inView = 1;
            ObjList4_Push(obj);
        } else {
            Obj_DispatchIfVisible(obj);
        }
        x10_subtypeHandlers[obj->subtype](obj);
        obj->hitFlag = 0;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Return immediately. */
void x10_Nop(void) {
}

/* Position the object relative to its parent. */
void x10_PlaceRelativeToParent(Obj *obj) {
    obj->active = 2;
    obj->inView = obj->parent->inView;
    obj->x.w = obj->parent->x.w + obj->originX;
    obj->y.w = obj->parent->y.w + obj->originY;
}

/* Check player overlap while the event is active and the player can interact. */
s32 x10_CheckPlayerOverlapEventPlayer(Obj *obj) {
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

extern u8 g_EvilPigGateX10, g_InvOrangeEvilPigBag;

/* Focus the camera and scale up the object before activating its children. */
void x10_FocusCamScaleUpObj(Obj *obj) {
    Obj *child;

    switch (obj->substate2) {
    case 0:
        /* Read the position pointer after setting the camera mode. */
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_FadeMode = 3;
        g_CamTargetOffset = 0;
        sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
        sp_CamTargetY = obj->y.w;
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
            obj->substate2 = 0;
            obj->substate++;
            g_FadeMode = 6;
            g_EvilPigGateX10 = 1;
        }
        break;
    }
}

/* Start a timed area transition on contact and enlarge the sprite. */
void x10_StartTimedAreaTransOn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->inView && x10_CheckPlayerOverlapEventPlayer(obj)) {
            obj->substate2++;
            g_Player.active = 2;
            /* Read the position pointer after setting the camera mode. */
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
            sp_CamTargetY = obj->y.w;
            obj->timer = 10;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            g_Player.active = 5;
            g_PlayerState = 5;
            g_HudHidden = 0;
            g_PlayerInView = 0;
            g_PlayerSubstate = 64;
            obj->timer = 20;
            obj->substate2++;
            g_NextStage = 14;
            g_NextArea = 1;
            g_NextEntry = 0;
        }
        break;
    case 2:
        if (!obj->timer) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer--;
        }
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
            obj->substate2++;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        if (g_GameState.areaTransitionState == 1) {
            /* Update the task before writing the color channels. */
            ((volatile STask *)sp_CurThread)->exitRequest = 7;
            ((volatile STask *)sp_CurThread)->step = 0;
            g_BgColorR0 = 255;
            g_BgColorG0 = 255;
            g_BgColorB0 = 255;
            g_BgColorR1 = 255;
            g_BgColorG1 = 255;
            g_BgColorB1 = 255;
        }
        break;
    }
}

extern u16 x10_clutImage[];
extern s16 x10_variantAngles[];

/* Initialize the transition object and draw its two scaled child sprites. */
void x10_InitTransObjDrawTwo(Obj *obj) {
    s16 rect[4];
    u8 state = obj->state;
    Obj *parent;

    switch (state) {
    case 0:
        if (!g_InvOrangeEvilPigBag || (g_EvilPigsDefeated & 0x10)) {
            obj->state = 3;
            break;
        }
        obj->state = state + 1;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x10_clutImage);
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
        {
            s32 angle = x10_variantAngles[obj->variant];

            /* Keep the angle stores ahead of the progress check. */
            *(volatile s32 *)&obj->rot = 0;
            *(volatile s32 *)&obj->rotY = angle;
        }
        if (!g_EvilPigGateX10) {
            obj->substate = 0;
            obj->limitX = obj->animStartFrame = obj->animIndex = 0x800;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            obj->limitX = obj->animStartFrame = obj->animIndex = 0x1000;
        }
        break;
    case 1:
        if (obj->variant) {
            u8 substate;

            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            {
                s32 dx = (obj->originX >> 16) * obj->animIndex;
                s32 dy = (obj->originY >> 16) * obj->animIndex;

                obj->xRef->w = parent->xRef->w + dx * 16;
                obj->y.w = parent->y.w + dy * 16;
            }
            obj->inView = 1;
            ObjList4_Push(obj);
            substate = obj->substate;
            switch (substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate = substate + 1;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    obj->rotY -= 32;
                    if (obj->rotY < -1592) {
                        obj->rotY = -1592;
                        obj->substate++;
                    }
                } else {
                    obj->rotY += 32;
                    if (obj->rotY > 1592) {
                        obj->rotY = 1592;
                        obj->substate++;
                    }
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
                s32 visible;
                if (!g_GameplayActive || (u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (visible) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x10_FocusCamScaleUpObj(obj);
                break;
            case 2:
                x10_StartTimedAreaTransOn(obj);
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
