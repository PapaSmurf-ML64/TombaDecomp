#include "common.h"
extern u8 ***g_StageSpawnTables[];
void Obj_AllocPlaced(u8 *, s32);
extern u8 **g_StageAreaSpawnLists[];
extern u8 g_ObjPool10[];
extern void (*g_ObjPool10Handlers[])(u8 *);

void Stage_RespawnPlacedObjects2(void);
extern void x00_RecordContactSetUpLinked(Obj *, Obj *);
extern void x03_RecordContactSetUpLinked(Obj *, Obj *);
extern void Area_InitObjects(u8 *);
extern void (*g_TransitionStateHandlers[])(u8 *);

/* These sprites keep the animation table pointer at offset 0xA8. */
#define AREA_ANIMS(obj) (*(void ***)&(obj)->padA8)

#ifdef VERSION_JP
#define PROBE_X(obj) (*(s16 *)((u8 *)(obj) + 0xD8))
#define PROBE_Y(obj) (*(s16 *)((u8 *)(obj) + 0xDA))
#define PLAYER_F2(obj) (*(s16 *)((u8 *)(obj) + 0xE2))
#else
#define PROBE_X(obj) (*(s16 *)&(obj)->padE4[4])
#define PROBE_Y(obj) (*(s16 *)&(obj)->padE4[6])
#define PLAYER_F2(obj) (*(s16 *)&(obj)->padE4[14])
#endif

extern u8 g_CameraTransitionFlag, g_AreaTransitionState;

/* Walk the player to the sprite and raise both until the stage transition. */
void Transition_WalkAndRaisePlayer(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if ((*(u32 *)&player->state & 0xFFFFFF) == 0x23001) {
            player->active = 5;
            player->inView = 1;
            player->state = 5;
#ifdef VERSION_JP
            player->substate = 0;
#else
            player->substate = 65;
#endif
            player->substate2 = 0;
            obj->timer = 50;
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (!obj->timer) {
#ifdef VERSION_JP
            if (player->substate2 != 2) {
                break;
            }
#endif
            obj->substate2++;
            obj->timer = 16;
            player->inView = 1;
            player->state = 5;
            player->substate = 65;
            player->substate2 = 0;
#ifndef VERSION_JP
            player->rot = 0;
            player->dirFlags = 0;
#endif
            common_SetHudAnimAndLatch(player, 0, 0);
        } else {
            obj->timer--;
        }
        break;
    case 2:
        obj->xRef->h.i++;
#ifdef VERSION_JP
        if (obj->xRef->h.i > sp_ViewLeft + 310) {
            obj->xRef->h.i = sp_ViewLeft + 310;
        }
#else
        if (obj->xRef->h.i > sp_ViewLeft + 308) {
            obj->xRef->h.i = sp_ViewLeft + 308;
        }
#endif
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 40;
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
            obj->depth = player->depth - 2;
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 4:
        player->dirFlags = 0;
        common_SetHudAnimAndLatch(player, 1, 0);
        obj->substate2++;
        break;
    case 5:
        Anim_Tick(player);
        player->xRef->h.i++;
        if (player->xRef->h.i >= obj->xRef->h.i) {
            player->xRef->h.i = obj->xRef->h.i;
            obj->timer = 30;
            obj->substate2++;
            common_SetHudAnimAndLatch(player, 44, 0);
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        player->y.w -= 0x8000;
        break;
    case 7:
        *(s16 *)&obj->actionId = 1;
        obj->anim = AREA_ANIMS(obj)[1];
        Anim_ReloadCountdown(obj);
        obj->timer = 70;
        obj->velY = 0;
        obj->substate2++;
        break;
    case 8:
        if (--obj->timer == -1) {
            obj->substate2++;
            g_CameraTransitionFlag = 0;
            g_AreaTransitionState = 3;
        }
        obj->velY += 0x20;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w -= obj->velY << 8;
        player->y.w -= obj->velY << 8;
        break;
    case 9:
        obj->velY += 0x20;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w -= obj->velY << 8;
        player->y.w -= obj->velY << 8;
        if (g_AreaTransitionState == 1) {
            g_TransitionEventFlag = 1;
            if (*(u32 *)&g_Stage == 0x7000E && g_EvilPigsDefeated == 0xFF) {
                obj->substate2++;
            } else {
                sp_CurThread->exitRequest = 7;
                sp_CurThread->step = 0;
            }
        }
        break;
    case 10:
        break;
    }
}

/* Lower the sprite and player together, then release the player and follow. */
void Transition_LowerAndReleasePlayer(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if ((*(u32 *)&player->state & 0xFFFFFF) == 0x30405) {
            obj->xRef->h.i = player->xRef->h.i;
            player->xRef->h.i = obj->xRef->h.i;
            player->y.h.i = obj->y.h.i - 20;
            obj->depth = player->depth - 2;
            player->active = 5;
            player->inView = 1;
            player->state = 5;
            player->substate = 65;
            player->substate2 = 0;
            common_SetHudAnimAndLatch(player, 44, 0);
            *(s16 *)&obj->actionId = 1;
            obj->anim = AREA_ANIMS(obj)[1];
            Anim_ReloadCountdown(obj);
            obj->velY = 0x500;
            obj->substate2++;
        }
        break;
    case 1:
        obj->velY -= 8;
        if (obj->velY < 0x100) {
            obj->velY = 0x100;
        }
        obj->y.w += obj->velY << 8;
        player->y.w += obj->velY << 8;
        if (obj->y.h.i >= PLAYER_F2(player) - 30 &&
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->timer = 30;
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 3:
        player->y.w += 0x8000;
        if (Coll_ProbeSideA((u8 *)player, player->xRef->h.i, player->y.h.i + 20)) {
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        obj->timer = 16;
        player->dirFlags = 0;
        common_SetHudAnimAndLatch(player, 1, 0);
        obj->substate2++;
        break;
    case 5:
        Anim_Tick(player);
        player->xRef->h.i++;
        if (--obj->timer == -1) {
            obj->substate2++;
            obj->timer = 30;
            player->dirFlags = 0;
            common_SetHudAnimAndLatch(player, 0, 0);
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->substate2++;
            obj->depth = player->depth + 1;
            obj->dirFlags = 0;
            *(s16 *)&obj->actionId = 3;
            obj->anim = AREA_ANIMS(obj)[3];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 7:
        Anim_Tick(obj);
        obj->xRef->h.i++;
        if (obj->xRef->h.i >= player->xRef->h.i) {
            player->state = 5;
            player->substate = 4;
            player->substate2 = 2;
            g_TransitionEventFlag = 0;
            obj->active = 2;
            obj->state = 3;
        }
        break;
    }
}

/* Overlay entry points selected by area subtype. */
void info_SetModeDirAnim(Obj *, s32, s32);
void info2_SetModeDirAnim(Obj *, s32, s32);
void info3_SetModeDirAnim(Obj *, s32, s32);

/* Raise the sprite and player using the subtype's animation handler. */
void Transition_RaiseWithAnimHandler(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if ((*(u32 *)&player->state & 0xFFFFFF) == 0x23001) {
            player->active = 5;
            player->inView = 1;
            player->state = 4;
            player->substate = 0;
            player->substate2 = 0;
            obj->timer = 50;
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
            obj->timer = 16;
            player->substate = 6;
            switch (obj->scriptControl - 1) {
            case 0:
                info_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 1:
                info2_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 2:
                info3_SetModeDirAnim(&g_Player, 0, 6);
                break;
            }
        }
        break;
    case 2:
        obj->xRef->h.i++;
        if (obj->xRef->h.i > sp_ViewLeft + 310) {
            obj->xRef->h.i = sp_ViewLeft + 310;
        }
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 40;
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
            obj->depth = player->depth - 2;
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 4:
        player->dirFlags = 0;
        switch (obj->scriptControl - 1) {
        case 0:
            info_SetModeDirAnim(&g_Player, 1, 0);
            break;
        case 1:
            info2_SetModeDirAnim(&g_Player, 1, 0);
            break;
        case 2:
            info3_SetModeDirAnim(&g_Player, 1, 0);
            break;
        }
        obj->substate2++;
        break;
    case 5:
        Anim_Tick(player);
        player->xRef->h.i++;
        if (player->xRef->h.i >= obj->xRef->h.i) {
            player->xRef->h.i = obj->xRef->h.i;
            obj->timer = 30;
            obj->substate2++;
            switch (obj->scriptControl - 1) {
            case 0:
                info_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 1:
                info2_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 2:
                info3_SetModeDirAnim(&g_Player, 0, 6);
                break;
            }
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        player->y.w -= 0x8000;
        break;
    case 7:
        *(s16 *)&obj->actionId = 1;
        obj->anim = AREA_ANIMS(obj)[1];
        Anim_ReloadCountdown(obj);
        obj->timer = 70;
        obj->velY = 0;
        obj->substate2++;
        break;
    case 8:
        if (--obj->timer == -1) {
            obj->substate2++;
            g_CameraTransitionFlag = 0;
            g_AreaTransitionState = 3;
        }
        obj->velY += 0x20;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w -= obj->velY << 8;
        player->y.w -= obj->velY << 8;
        break;
    case 9:
        obj->velY += 0x20;
        if (obj->velY > 0x600) {
            obj->velY = 0x600;
        }
        obj->y.w -= obj->velY << 8;
        player->y.w -= obj->velY << 8;
        if (g_AreaTransitionState == 1) {
            g_TransitionEventFlag = 1;
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Lower the player to the saved height and release the sprite after the walk. */
void Transition_LowerToSavedHeight(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate2) {
    case 0:
        if ((*(u32 *)&player->state & 0xFFFFFF) == 0x30504) {
            obj->xRef->h.i = player->xRef->h.i;
            obj->originY = PLAYER_F2(player);
            obj->y.h.i = player->y.h.i + 20;
            player->state = 4;
            player->substate = 6;
            player->substate2 = 0;
            switch (obj->scriptControl - 1) {
            case 0:
                info_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 1:
                info2_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 2:
                info3_SetModeDirAnim(&g_Player, 0, 6);
                break;
            }
            *(s16 *)&obj->actionId = 1;
            obj->anim = AREA_ANIMS(obj)[1];
            Anim_ReloadCountdown(obj);
            obj->velY = 0x100;
            obj->substate2++;
            obj->depth = player->depth - 1;
        }
        break;
    case 1:
        obj->velY += 8;
        obj->y.w += obj->velY << 8;
        player->y.w += obj->velY << 8;
        if (obj->y.h.i > obj->originY) {
            obj->y.h.i = obj->originY;
            obj->timer = 30;
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 3:
        player->y.w += 0x8000;
        if (player->y.h.i > obj->originY) {
            obj->substate2++;
            *(s16 *)&obj->actionId = 0;
            obj->anim = AREA_ANIMS(obj)[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        obj->timer = 16;
        player->dirFlags = 0;
        switch (obj->scriptControl - 1) {
        case 0:
            info_SetModeDirAnim(&g_Player, 1, 4);
            break;
        case 1:
            info2_SetModeDirAnim(&g_Player, 1, 4);
            break;
        case 2:
            info3_SetModeDirAnim(&g_Player, 1, 4);
            break;
        }
        obj->substate2++;
        break;
    case 5:
        Anim_Tick(player);
        player->xRef->h.i++;
        if (--obj->timer == -1) {
            obj->substate2++;
            obj->timer = 30;
            player->dirFlags = 0;
            switch (obj->scriptControl - 1) {
            case 0:
                info_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 1:
                info2_SetModeDirAnim(&g_Player, 0, 6);
                break;
            case 2:
                info3_SetModeDirAnim(&g_Player, 0, 6);
                break;
            }
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->dirFlags = 0;
            obj->substate2++;
            *(s16 *)&obj->actionId = 3;
            obj->anim = AREA_ANIMS(obj)[3];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 7:
        Anim_Tick(obj);
        obj->xRef->h.i++;
        if (obj->xRef->h.i >= player->xRef->h.i) {
            player->state = 4;
            player->substate = 5;
            player->substate2 = 2;
            g_TransitionEventFlag = 0;
            obj->active = 2;
            obj->state = 3;
        }
        break;
    }
}

extern void *g_AreaTransitionAnims[], *g_AreaTransitionAnimsB[], *g_AreaTransitionAnimsC[], *g_AreaTransitionAnimsD[];
extern s32 sp_StageExtraModel;
void x13_MovePlayerObjLandingRun(Obj *obj);

/* Select the area's sprite and route the paired movement sequence. */
void Transition_RoutePairedMovement(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->state) {
    case 0:
        if (!obj->subtype) {
            obj->state = 3;
            break;
        }
        obj->scriptControl = 0;
        switch (g_Stage) {
        case 0:
            obj->tpage = 14;
            AREA_ANIMS(obj) = g_AreaTransitionAnimsB;
            break;
        case 1:
            switch (g_Area) {
            case 0:
            case 1:
                obj->tpage = 11;
                break;
            case 2:
            case 3:
            case 4:
                obj->tpage = 6;
                break;
            }
            AREA_ANIMS(obj) = g_AreaTransitionAnimsB;
            break;
        case 2:
            switch (g_Area) {
            case 0:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsD;
                obj->scriptControl = 1;
                break;
            case 1:
            case 2:
                obj->tpage = 14;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 3:
                obj->tpage = 16;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsC;
                obj->scriptControl = 3;
                break;
            case 4:
            case 5:
                obj->tpage = 17;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            }
            break;
        case 3:
            switch (g_Area) {
            case 0:
            case 4:
                obj->tpage = 13;
                break;
            case 1:
            case 2:
            case 3:
            case 5:
#ifndef VERSION_JP
            case 6:
#endif
                obj->tpage = 5;
                break;
            }
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 4:
            obj->tpage = 16;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 5:
            switch (g_Area) {
            case 0:
            case 2:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsD;
                obj->scriptControl = 2;
                break;
            case 1:
            case 3:
                obj->tpage = 11;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            }
            break;
        case 6:
            obj->tpage = 15;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 8:
            switch (g_Area) {
            case 0:
            case 2:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsD;
                obj->scriptControl = 2;
                break;
            case 1:
            case 3:
                obj->tpage = 14;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            }
            break;
        case 9:
            switch (g_Area) {
            case 0:
                obj->tpage = 12;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsB;
                break;
            case 1:
                obj->tpage = 18;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 2:
                obj->tpage = 17;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 3:
                obj->tpage = 11;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 4:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 5:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            }
            break;
        case 10:
            switch (g_Area) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                obj->tpage = 7;
                break;
            case 8:
                obj->tpage = 12;
                break;
            }
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 11:
            obj->tpage = 13;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 13:
            obj->tpage = 13;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 14:
            obj->tpage = 10;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 16:
            switch (g_Area) {
            case 4:
            case 5:
            case 6:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            }
            break;
        case 17:
            obj->tpage = 11;
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 18:
            switch (g_Area) {
            case 1:
                obj->tpage = 10;
                break;
            case 2:
                obj->tpage = 9;
                break;
            }
            AREA_ANIMS(obj) = g_AreaTransitionAnims;
            break;
        case 19:
            switch (g_Area) {
            case 0:
                obj->tpage = 15;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsD;
                obj->scriptControl = 1;
                break;
            case 1:
                obj->tpage = 14;
                AREA_ANIMS(obj) = g_AreaTransitionAnims;
                break;
            case 2:
                obj->tpage = 18;
                AREA_ANIMS(obj) = g_AreaTransitionAnimsC;
                obj->scriptControl = 2;
                break;
            }
            break;
        }
        obj->dispatchList |= 0x80;
        obj->state++;
        obj->depth = player->depth + 1;
        obj->drawMode = 2;
        obj->dirFlags = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->renderFlags = 0x81;
        /* Byte addressing keeps the CLUT store ahead of the texture load. */
        *(u16 *)((u8 *)obj + 8) = GetClut(128, 505);
        obj->model = sp_StageExtraModel;
        *(s16 *)&obj->actionId = 3;
        obj->anim = AREA_ANIMS(obj)[3];
        Anim_ReloadCountdown(obj);
        if (obj->subtype == 1) {
            obj->x.h.i = player->x.h.i;
            obj->y.h.i = player->y.h.i;
            obj->z.h.i = player->z.h.i;
        }
        if (*(u32 *)&g_Stage == 0x1000D) {
            obj->state = 4;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->subtype) {
            Anim_Tick(obj);
            break;
        }
        switch (obj->scriptControl) {
        case 0:
            switch (g_TransitionEventFlag) {
            case 0:
                Transition_WalkAndRaisePlayer(obj);
                break;
            case 1:
                Transition_LowerAndReleasePlayer(obj);
                break;
            }
            break;
        case 1:
        case 2:
        case 3:
            switch (g_TransitionEventFlag) {
            case 0:
                Transition_RaiseWithAnimHandler(obj);
                break;
            case 1:
                Transition_LowerToSavedHeight(obj);
                break;
            }
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    case 4:
        x13_MovePlayerObjLandingRun(obj);
        break;
    }
}

#undef AREA_ANIMS

extern s16 g_VariantOffsetsB[][2];

/* Register a hit against the box shifted by the variant's X and Y offsets. */
void Contact_RegisterShiftedBoxHit(Obj *a, Obj *b) {
    s16 dx, x, y, distance;
    s16 offsetX, offsetY;
    s16 unused[4]; /* Retain the original eight-byte frame. */

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return;
    }
    dx = PROBE_X(a) - a->xRef->h.i;
    offsetX = g_VariantOffsetsB[b->variant][0];
    offsetY = g_VariantOffsetsB[b->variant][1];
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = PROBE_X(a) - (b->xRef->h.i + offsetX);
    if (a->dirFlags & 1) {
        x += b->boxHalfW + distance;
    } else {
        x += b->boxHalfW;
    }
    if ((u16)x > b->boxW + distance) {
        return;
    }
    y = PROBE_Y(a) - (b->y.h.i + offsetY);
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->boxHalfH + y;
    if ((u16)distance > b->boxH) {
        return;
    }
    a->contactState = 3;
    a->velY2 = 0;
    a->workB = offsetX;
    a->workC = 0;
    b->hitFlag = 2;
    sp_ScanCount = 0;
    sp_ContactObj = b;
}

/* Check the contact point against the box and save the horizontal push-out on a hit. */
s32 Contact_TestPointPushOutA(u8 *point, u8 *box) {
    Obj *a = (Obj *)point;
    Obj *b = (Obj *)box;
    s16 dx, x, y, distance;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        goto miss;
    }
    dx = PROBE_X(a) - a->xRef->h.i;
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = PROBE_X(a) - b->xRef->h.i;
    if (a->dirFlags & 1) {
        x += b->boxHalfW + distance;
    } else {
        x += b->boxHalfW;
    }
    if ((u16)x > b->boxW + distance) {
        goto miss;
    }
    y = PROBE_Y(a) - b->y.h.i;
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->boxHalfH + y;
    if ((u16)distance > b->boxH) {
    miss:
        return 0;
    }
    if (!(a->dirFlags & 1)) {
        sp_ContactOffset = -b->boxHalfW;
    } else {
        sp_ContactOffset = b->boxW - b->boxHalfW;
    }
    return 1;
}

/* Second entry point for the same point-versus-box test. */
s32 Contact_TestPointPushOutB(u8 *point, u8 *box) {
    Obj *a = (Obj *)point;
    Obj *b = (Obj *)box;
    s16 dx, x, y, distance;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        goto miss;
    }
    dx = PROBE_X(a) - a->xRef->h.i;
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = PROBE_X(a) - b->xRef->h.i;
    if (a->dirFlags & 1) {
        x += b->boxHalfW + distance;
    } else {
        x += b->boxHalfW;
    }
    if ((u16)x > b->boxW + distance) {
        goto miss;
    }
    y = PROBE_Y(a) - b->y.h.i;
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->boxHalfH + y;
    if ((u16)distance > b->boxH) {
    miss:
        return 0;
    }
    if (!(a->dirFlags & 1)) {
        sp_ContactOffset = -b->boxHalfW;
    } else {
        sp_ContactOffset = b->boxW - b->boxHalfW;
    }
    return 1;
}

/* Set the contact response and horizontal offset for an overlapping candidate. */
s32 Contact_SetOverlapOffset(Obj *a, Obj *b) {
    s16 dx, x, y, distance;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return 0;
    }
    dx = PROBE_X(a) - a->xRef->h.i;
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = PROBE_X(a) - b->xRef->h.i;
    if (a->dirFlags & 1) {
        x += b->boxHalfW + distance;
    } else {
        x += b->boxHalfW;
    }
    if ((u16)x > b->boxW + distance) {
        return 0;
    }
    y = PROBE_Y(a) - b->y.h.i;
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->boxHalfH + y;
    if ((u16)distance > b->boxH) {
        return 0;
    }
    switch (b->type) {
    case 0x19:
    case 0x37:
    case 0x3D:
        if (!b->subtype && distance < 8) {
            a->contactState = 11;
            if (b->type == 0x3D && (b->dirFlags & 2)) {
                a->dirFlags = 0;
            } else {
                a->dirFlags = 1;
            }
        } else {
            a->contactState = 10;
        }
        if (a->dirFlags & 1) {
            a->workB = 8;
            a->xRef->h.i = b->xRef->h.i + 8;
        } else {
            a->workB = -5;
            a->xRef->h.i = b->xRef->h.i - 5;
        }
        break;
    case 0x11:
        a->contactState = distance < 8 ? 11 : 10;
        a->dirFlags = 0;
        a->workB = -8;
        a->xRef->h.i = b->xRef->h.i - 8;
        break;
    case 0x10:
    case 0x3E:
        if (!b->subtype && distance < 8) {
            a->contactState = 12;
        } else {
            a->contactState = 10;
        }
        if (a->dirFlags & 1) {
            a->workB = 8;
            a->xRef->h.i = b->xRef->h.i + 8;
        } else {
            a->workB = -8;
            a->xRef->h.i = b->xRef->h.i - 8;
        }
        break;
    case 0x35:
        if (b->subtype) {
            return 0;
        }
        if (a->dirFlags & 1) {
            a->workB = 8;
            a->xRef->h.i = b->xRef->h.i + 8;
        } else {
            a->workB = -8;
            a->xRef->h.i = b->xRef->h.i - 8;
        }
        a->contactState = 10;
        b->hitFlag = 1;
        break;
    }
    a->workC = y;
    a->velY2 = 0;
    sp_ScanCount = 0;
    sp_ContactObj = b;
    return 1;
}

/* Scan active candidates until the first accepted hit clears the counter. */
Obj *Contact_ScanCandidatesUntilHit(Obj *obj, Obj *unused) {
    Obj **list = (Obj **)sp_ObjList4Saved;
    Obj *candidate;

    sp_ContactObj = NULL;
    sp_ScanCount = sp_ObjList4SavedCount;
    while (sp_ScanCount) {
        candidate = *list++;
        sp_ScanCount--;
        if (candidate->active & 1) {
#ifdef VERSION_JP
            Contact_SetOverlapOffset(obj, candidate);
#else
            switch (candidate->type) {
            case 0x10:
            case 0x11:
            case 0x19:
            case 0x35:
            case 0x37:
            case 0x3D:
            case 0x3E:
                Contact_SetOverlapOffset(obj, candidate);
                break;
            }
#endif
        }
    }
    return sp_ContactObj;
}

/* Forward both objects to the stage contact handler. */
void Contact_ForwardPairToStage(Obj *obj, Obj *other) {
    if (g_Stage == 0) {
        x00_RecordContactSetUpLinked(obj, other);
    } else {
        x03_RecordContactSetUpLinked(obj, other);
    }
}

extern s16 sp_VisListCount;
extern void **sp_VisList;
s16 Coll_ProbeFloor(u8 *, s16, s16);
void x00_RecordContactSetLinkedObjs(Obj *, Obj *);
void x01_RecordContactSubtypeZeroObj(Obj *, Obj *);
void x00_RecordContactTargetLiesFacing(Obj *, Obj *);
void x01_SnapContactingObjFacingEdge(Obj *, Obj *);
void x01_RecordContactRelOffsetsSubtype(Obj *, Obj *);
void x09_ProbeAheadObjMoveToward(Obj *, Obj *);
void x10_RecordCollOffsetMarkSecond(Obj *, Obj *);
s32 x01_ReturnPairCheckResultRetrying(Obj *, Obj *);
s32 x10_GateSubtypeCheckOnProg(Obj *, Obj *);
void x04_RecordContactTargetsFacingSide(Obj *, Obj *);
void x03_RecordContactOffsetMarkLinked(Obj *, Obj *);
void x10_TestPtOutlineAttachOn(Obj *, Obj *);
void x14_CheckSweptHorizRangeRecord(Obj *, Obj *);
void x03_RecordCollOffsetSecondObj(Obj *, Obj *);
void x01_RecordCollOffsetMarkNonzero(Obj *, Obj *);
void x09_OnContactResetObjRecord(Obj *, Obj *);

/* Probe ahead of the object, then dispatch contacts from the two candidate lists. */
s32 Contact_ProbeAheadAndDispatch(Obj *obj, u8 low) {
    Obj **list;
    Obj *other;
    /* Keep the offset in the register later reused for the probe Y. */
    register s16 delta asm("a2");
    s16 distance;
    s16 x;
    s16 hit;

    if (obj->contactState) {
        return 0;
    }
    sp_ContactObj = NULL;
    if (low) {
        PROBE_Y(obj) = obj->y.h.i - 2;
    } else {
        PROBE_Y(obj) = obj->y.h.i - 8;
    }
    delta = (obj->dirFlags & 1) ? -16 : 16;
    hit = Coll_ProbeFloor((u8 *)obj, obj->xRef->h.i + delta, PROBE_Y(obj));
    if (hit) {
        obj->contactState = hit == 2 ? 5 : 6;
        if (obj->dirFlags & 1) {
            obj->xRef->h.i -= 12;
        } else {
            obj->xRef->h.i += 12;
        }
        /* This probe records a count in the same word as the candidate pointer. */
        sp_ContactObj = (Obj *)((s32)sp_ContactObj + 1);
        return (s32)sp_ContactObj;
    }

    switch (((u16 *)obj->anim)[2]) {
    case 0:
        distance = 9;
        break;
    case 1:
        distance = 10;
        break;
    case 2:
        distance = 12;
        break;
    default:
        distance = 24;
        break;
    }
    if (obj->padA8[1]) {
        distance = 12;
    }
    delta = -distance;
    if (!(obj->dirFlags & 1)) {
        delta = distance;
    }
    x = delta + obj->xRef->h.i;
    list = (Obj **)sp_ObjList4Saved;
    sp_ScanCount = sp_ObjList4SavedCount;
    PROBE_X(obj) = x;
    while (sp_ScanCount) {
        other = *list++;
        sp_ScanCount--;
        if (other->active & 1) {
            switch (other->type) {
            case 0x1:
                x00_RecordContactSetLinkedObjs(obj, other);
                break;
            case 0x2:
                x00_RecordContactSetUpLinked(obj, other);
                break;
            case 0x3:
                Contact_RegisterShiftedBoxHit(obj, other);
                break;
            case 0x4:
                if (g_Stage == 0) {
                    x00_RecordContactSetUpLinked(obj, other);
                } else {
                    x03_RecordContactSetUpLinked(obj, other);
                }
                break;
            case 0x5:
                x01_RecordContactSubtypeZeroObj(obj, other);
                break;
            case 0x6:
                x00_RecordContactTargetLiesFacing(obj, other);
                break;
            case 0x15:
                x01_SnapContactingObjFacingEdge(obj, other);
                break;
            case 0xE:
                x01_RecordContactRelOffsetsSubtype(obj, other);
                break;
            case 0x1C:
                x09_ProbeAheadObjMoveToward(obj, other);
                break;
            case 0x1D:
                x10_RecordCollOffsetMarkSecond(obj, other);
                break;
            case 0x14:
                x01_ReturnPairCheckResultRetrying(obj, other);
                break;
            case 0x34:
                x10_GateSubtypeCheckOnProg(obj, other);
                break;
            case 0x10:
            case 0x11:
            case 0x19:
            case 0x35:
            case 0x37:
            case 0x3D:
            case 0x3E:
                Contact_SetOverlapOffset(obj, other);
                break;
            case 0x1F:
                x04_RecordContactTargetsFacingSide(obj, other);
                break;
            case 0x22:
                x03_RecordContactOffsetMarkLinked(obj, other);
                break;
            case 0x31:
                x10_TestPtOutlineAttachOn(obj, other);
                break;
            case 0x42:
                x14_CheckSweptHorizRangeRecord(obj, other);
                break;
            case 0x24:
                x03_RecordCollOffsetSecondObj(obj, other);
                break;
            }
        }
    }
    if (!sp_ContactObj) {
        sp_ScanCount = sp_VisListCount;
        list = (Obj **)sp_VisList;
        while (sp_ScanCount) {
            other = *list++;
            sp_ScanCount--;
            if (other->active & 1) {
                switch (other->type) {
                case 0xB:
                    x01_RecordCollOffsetMarkNonzero(obj, other);
                    break;
                case 0x21:
                    x09_OnContactResetObjRecord(obj, other);
                    break;
                }
            }
        }
    }
    return (s32)sp_ContactObj;
}

/* Spawns the objects listed for the current stage/area: g_StageAreaSpawnLists[stage][area] is a list of 4-byte {type, id, ?, init-now} entries ended by 0xFF; if init-now is set the type's handler is run once immediately. */
void Stage_SpawnAreaObjects(void) {
    u8 *p = g_StageAreaSpawnLists[g_Stage][g_Area];
    u8 *o;
    while (p[0] != 0xFF) {
        o = ObjPool10_Alloc();
        if (o != NULL) {
            o[0] = 1;
            o[2] = p[0];
            o[3] = p[1];
            if (p[3]) {
                g_ObjPool10Handlers[o[2]](o);
            }
        }
        p += 4;
    }
}

/* Runs the update handler g_ObjPool10Handlers[type] for each active entry of g_ObjPool10 (10 entries of 0x3C bytes), index kept in scratchpad sp_LoopIdx. */
void ObjPool10_RunHandlers(void) {
    u8 *p = g_ObjPool10;
    void (**tbl)(u8 *) = g_ObjPool10Handlers;
    for (sp_LoopIdx = 0; sp_LoopIdx < 0xA; sp_LoopIdx++, p += 0x3C) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

/* Allocate an entry via ObjPool10_Alloc, init it (active = 1, type = a0) and run Area_InitObjects on it. */
void ObjPool10_AllocAndInitArea(u8 a0) {
    u8 *e = ObjPool10_Alloc();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
        Area_InitObjects(e);
    }
}

/* Allocate an entry via ObjPool10_Alloc and init it (active = 1, type byte [2] = a0). */
void ObjPool10_AllocType(u8 a0) {
    u8 *e = ObjPool10_Alloc();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
    }
}

extern u8 g_EvSaveTheDwarves;
extern u32 sp_AreaResTable[], sp_AreaResSlot1, sp_AreaResSlot6, sp_AreaResSlot7, sp_AreaResSlot8;
void Stage_RespawnPlacedObjects(u8 *unused);
void Stage_SpawnPrevAndSharedObjects(Obj *obj);
void Pool_CullByDepth(u8 *obj);
void Stage_SpawnCurrentAreaObjects(u8 *obj);

/* Initialize area objects and refresh the object pools when the area changes. */
void Area_InitObjects(u8 *obj) {
    u8 state = obj[4];
    u8 active = 1;

    switch (state) {
    case 0: {
        volatile u16 *stage = &g_Stage; /* Preserve both stage reads. */
        u8 next;
        u16 area;

        *(u16 *)(obj + 0xC) = *stage;
        next = obj[4] + 1;
        area = g_Area;
        obj[5] = 0;
        obj[4] = next;
        obj[0xE] = area;
        if (*stage == 1 && !(g_EvilPigsDefeated & 1) && g_EvSaveTheDwarves == 0 && g_Area < 2) {
            u32 *table = sp_AreaResTable;
            u32 first = sp_AreaResSlot6;
            u32 second = sp_AreaResSlot7;
            u16 key = g_StageAreaCounts[1];
            u32 last;

            table[0] = first;
            last = sp_AreaResSlot8;
            sp_AreaResSlot1 = second;
            table[key] = last;
        }
        Stage_RespawnPlacedObjects(obj);
        Stage_SpawnPrevAndSharedObjects((Obj *)obj);
        break;
    }
    case 1:
        switch (obj[5]) {
        case 0: {
            u16 *area = &g_Area;
            s8 change = obj[0xE] - *(u8 *)area;

            obj[0xF] = change;
            if (change != 0) {
                u16 current;
                u8 next;
                if (change < 0) {
                    obj[0xF] = 0;
                }
                current = *area;
                next = obj[5];
                *(u16 *)(obj + 8) = 2;
                obj[0xE] = current;
                obj[5] = next + 1;
                Pool_CullByDepth(obj);
            }
            break;
        }
        case 1:
            if (--*(s16 *)(obj + 8) == 0) {
                s32 direction = (s8)obj[0xF];

                obj[5]--;
                if (direction == 0) {
                    Stage_RespawnPlacedObjects(obj);
                } else {
                    Stage_SpawnCurrentAreaObjects(obj);
                }
            }
            break;
        }
        break;
    case 2:
        obj[4] = state - active;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern u8 g_PoolD4b[45][0xD4];

/* Mark active objects in the three pools for removal when the depth check passes. */
void Pool_CullByDepth(u8 *source) {
    s32 i;
    u8 *p;

    /* Indexed traversal below preserves GCC's addressing for the last two pools. */
    p = (u8 *)g_ActorPool;
    for (i = 0; i < 200; i++, p += 0xD4) {
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }

    for (i = 0; i < 45; i++) {
        p = (u8 *)g_PoolD4b + i * 0xD4;
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }

    for (i = 0; i < 10; i++) {
        p = (u8 *)g_Pool6C + i * 0x6C;
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }
}

/* Probably (re)spawns the stage's placed objects: first the area list g_StageSpawnTables[stage][area & 7] unconditionally, then the shared list (index g_StageAreaCounts[stage], max 15) for entries whose area byte matches (or is ~area) and whose flag (+0xF >> 2) is not yet set. */
void Stage_RespawnPlacedObjects(u8 *unused) {
    u8 ***t = g_StageSpawnTables[g_Stage];
    u8 *p;
    s16 k;
    s32 f;
    for (p = *t[g_Area & 7]; p[2] < 0xFF; p += 0x10) {
        Obj_AllocPlaced(p, -1);
    }
    k = g_StageAreaCounts[g_Stage];
    if (g_StageAreaCounts[g_Stage] >= 0x10) {
        k = 0xF;
    }
    for (p = *t[k]; p[2] < 0xFF; p += 0x10) {
        f = p[0xF] >> 2;
        if (!StageFlags_Get(f)) {
            if ((s8)p[0] == g_Area || (s8)p[0] == ~g_Area) {
                Obj_AllocPlaced(p, f);
            }
        }
    }
}

extern u8 g_DepthLayerFilter;

/* Spawn flagged objects from the previous area and the stage's shared list. */
void Stage_SpawnPrevAndSharedObjects(Obj *obj) {
    if (g_DepthLayerFilter == 1 && (s8)obj->depthLayer > 0) {
        u8 ***entries = g_StageSpawnTables[g_Stage];
        u8 *entry;
        s16 shared;
        s32 flag;

        for (entry = *entries[(g_Area - 1) & 7]; entry[2] < 0xFF; entry += 0x10) {
            if ((s8)entry[0] < 0) {
                Obj_AllocPlaced(entry, -1);
            }
        }
        shared = g_StageAreaCounts[g_Stage];
        if (g_StageAreaCounts[g_Stage] >= 0x10) {
            shared = 0xF;
        }
        for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
            flag = entry[0xF] >> 2;
            if (!StageFlags_Get(flag) && (s8)entry[0] == -g_Area) {
                Obj_AllocPlaced(entry, flag);
            }
        }
    }
}

/* Spawn current-area objects and, when requested, flagged objects from the previous area. */
void Stage_SpawnCurrentAreaObjects(u8 *obj) {
    u16 stage = g_Stage;
    u16 area = g_Area;
    u8 ***entries = g_StageSpawnTables[stage];
    u8 *entry;
    s16 shared;
    s16 flag;

    for (entry = *entries[area % 8]; entry[2] < 0xFF; entry += 0x10) {
        if ((s8)entry[0] >= 0) {
            Obj_AllocPlaced(entry, -1);
        }
    }
    shared = g_StageAreaCounts[g_Stage];
    if (g_StageAreaCounts[g_Stage] >= 0x10) {
        shared = 0xF;
    }
    for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
        flag = entry[0xF] >> 2;
        if (!StageFlags_Get(flag) && (s8)entry[0] == g_Area) {
            Obj_AllocPlaced(entry, flag);
        }
    }
    if ((s8)obj[0xE] > 0) {
        stage = g_Stage;
        area = g_Area;
        entries = g_StageSpawnTables[stage];
        for (entry = *entries[(area - 1) & 7]; entry[2] < 0xFF; entry += 0x10) {
            if ((s8)entry[0] < 0) {
                Obj_AllocPlaced(entry, -1);
            }
        }
        shared = g_StageAreaCounts[g_Stage];
        if (g_StageAreaCounts[g_Stage] >= 0x10) {
            shared = 0xF;
        }
        for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
            flag = entry[0xF] >> 2;
            if (!StageFlags_Get(flag) && (s8)entry[0] == -g_Area) {
                Obj_AllocPlaced(entry, flag);
            }
        }
    }
}

extern Obj *g_StageCtrlObj, *g_StageCtrlParent;
extern u8 *sp_StageAnimData;
u8 *PoolD4b_Alloc(void);

/* Allocate a placed object, set its model and position, and link it to the saved parent. */
void Obj_AllocPlaced(u8 *p, s32 flag) {
    u8 type = p[1] & 0x7F;

    switch (type) {
    case 2:
        g_StageCtrlObj = Actor_AllocEnemy();
        if (!g_StageCtrlObj) {
            return;
        }
        if (p[12] & 0x10) {
            {
                /* Preserve both scratchpad loads and the model index register. */
                u8 *volatile *block = &sp_ModelFile;
                register s32 offset asm("v0") = p[14] * 4;
                register u8 *table asm("a0") = *block;
                u8 *base = *block;

                *(u8 **)((u8 *)g_StageCtrlObj + 0xA0) = base + *(u32 *)(table + offset + 4);
                g_StageCtrlObj->interactFlag = 1;
            }
        }
        break;
    case 3:
        g_StageCtrlObj = Actor_AllocEffect();
        if (!g_StageCtrlObj) {
            return;
        }
        break;
    case 4:
        g_StageCtrlObj = Actor_AllocProp();
        if (!g_StageCtrlObj) {
            return;
        }
        if (p[14] == 0xFF) {
            *(u8 **)((u8 *)g_StageCtrlObj + 0xA0) = NULL;
        } else if (p[12] & 0x10) {
            {
                /* Preserve both scratchpad loads and the model index register. */
                u8 *volatile *block = &sp_ModelFile;
                register s32 offset asm("v0") = p[14] * 4;
                register u8 *table asm("a0") = *block;
                u8 *base = *block;

                *(u8 **)((u8 *)g_StageCtrlObj + 0xA0) = base + *(u32 *)(table + offset + 4);
                g_StageCtrlObj->interactFlag = 1;
            }
        }
        break;
    case 5:
        g_StageCtrlObj = (Obj *)Actor_AllocItem();
        if (!g_StageCtrlObj) {
            return;
        }
        break;
    case 8:
        g_StageCtrlObj = (Obj *)PoolD4b_Alloc();
        if (!g_StageCtrlObj) {
            return;
        }
        {
            {
                /* Preserve both scratchpad loads and the model index register. */
                u8 *volatile *block = &sp_StageAnimData;
                register s32 offset asm("v0") = p[14] * 4;
                register u8 *table asm("a0") = *block;
                u8 *base = *block;

                *(u8 **)((u8 *)g_StageCtrlObj + 0xA0) = base + *(u32 *)(table + offset + 4);
                g_StageCtrlObj->interactFlag = 1;
            }
        }
        break;
    case 7:
        g_StageCtrlObj = (Obj *)Pool214_Alloc();
        if (!g_StageCtrlObj) {
            return;
        }
        break;
    }
    if (flag >= 0) {
        g_StageCtrlObj->brightness = flag;
    } else {
        g_StageCtrlObj->brightness = (p[15] >> 2) - 1;
    }
    g_StageCtrlObj->dispatchList |= p[1] & 0x80;
    g_StageCtrlObj->active = 1;
    g_StageCtrlObj->texSlot = p[0];
    g_StageCtrlObj->type = p[2];
    g_StageCtrlObj->subtype = p[4];
    g_StageCtrlObj->variant = p[3];
    g_StageCtrlObj->drawMode = p[12];
    g_StageCtrlObj->dirFlags = p[5];
    g_StageCtrlObj->depth = p[13];
    g_StageCtrlObj->x.w = *(s16 *)(p + 6) << 16;
    g_StageCtrlObj->y.w = *(s16 *)(p + 8) << 16;
    g_StageCtrlObj->z.w = *(s16 *)(p + 10) << 16;
    if (type == 3 && (p[2] == 0x18 || p[2] == 0x19 || p[2] == 0x24 || p[2] == 0x33)) {
        g_StageCtrlObj->boxHalfW = p[14];
    }
    if (type == 6 || type == 7) {
        return;
    }
    switch (p[15] & 3) {
    case 0:
        g_StageCtrlObj->x.w = *(s16 *)(p + 6) << 16;
        g_StageCtrlObj->y.w = *(s16 *)(p + 8) << 16;
        g_StageCtrlObj->z.w = *(s16 *)(p + 10) << 16;
        g_StageCtrlObj->parent = NULL;
        g_StageCtrlObj->child = NULL;
        break;
    case 1:
        g_StageCtrlObj->x.w = *(s16 *)(p + 6) << 16;
        g_StageCtrlObj->y.w = *(s16 *)(p + 8) << 16;
        g_StageCtrlObj->z.w = *(s16 *)(p + 10) << 16;
        g_StageCtrlParent = g_StageCtrlObj;
        g_StageCtrlObj->parent = NULL;
        break;
    case 2: {
        Obj *parent = g_StageCtrlParent;
        g_StageCtrlObj->x.w = g_StageCtrlParent->x.w + (*(s16 *)(p + 6) << 16);
        g_StageCtrlObj->y.w = g_StageCtrlParent->y.w + (*(s16 *)(p + 8) << 16);
        g_StageCtrlObj->z.w = g_StageCtrlParent->z.w + (*(s16 *)(p + 10) << 16);
        g_StageCtrlObj->originX = *(s16 *)(p + 6) << 16;
        g_StageCtrlObj->originY = *(s16 *)(p + 8) << 16;
        g_StageCtrlObj->originZ = *(s16 *)(p + 10) << 16;
        g_StageCtrlParent = g_StageCtrlObj;
        g_StageCtrlObj->parent = parent;
        parent->child = g_StageCtrlObj;
        break;
    }
    case 3:
        g_StageCtrlObj->x.w = g_StageCtrlParent->x.w + (*(s16 *)(p + 6) << 16);
        g_StageCtrlObj->y.w = g_StageCtrlParent->y.w + (*(s16 *)(p + 8) << 16);
        g_StageCtrlObj->z.w = g_StageCtrlParent->z.w + (*(s16 *)(p + 10) << 16);
        g_StageCtrlObj->originX = *(s16 *)(p + 6) << 16;
        g_StageCtrlObj->originY = *(s16 *)(p + 8) << 16;
        g_StageCtrlObj->originZ = *(s16 *)(p + 10) << 16;
        g_StageCtrlObj->parent = g_StageCtrlParent;
        g_StageCtrlParent->child = g_StageCtrlObj;
        g_StageCtrlObj->child = NULL;
        break;
    }
}

extern u8 *g_DefaultMapScript;

/* Load the area colors into both buffers and advance the fade sequence. */
void Stage_TransitionParams(Obj *obj) {
    u8 *p;
    u8 r, g, b;
    s32 stage;
    u8 *fade;

    switch (obj->state) {
    case 0:
        /* Separate the two steps so GCC keeps the fade address as the
         * base for the stage and flag reads, then clears the counter. */
        do {
            fade = &g_GameState.areaTransitionState;
        } while (0);
        do {
            stage = g_GameState.stage;
            *fade = 1;
        } while (0);
        g_ScreenFadeAlpha = 0;
        p = g_StageMapScripts[stage];
        if (stage == 4 && (g_GameState.evilPigsDefeated & 8)) {
            p = g_DefaultMapScript;
        }
        p += g_Area * 4;
        r = *p++;
        g = *p++;
        b = *p++;
        if (g_Stage == 3 && (g_EvilPigsDefeated & 2) && g_Area == 3) {
            r = 96;
            g = 151;
            b = 255;
        }
        g_BgColorR0 = r;
        g_BgColorG0 = g;
        g_BgColorB0 = b;
        g_BgColorR1 = r;
        g_BgColorG1 = g;
        g_BgColorB1 = b;
        obj->state++;
        break;
    case 1:
        g_GameState.areaTransitionState = 2;
        g_ScreenFadeAlpha += 8;
        if (!g_ScreenFadeAlpha) {
#ifndef VERSION_JP
            if (sp_ScreenFlashFlag == 1) {
                sp_ScreenFlashFlag = 0;
            }
#endif
            g_GameState.areaTransitionState = 0;
            obj->state++;
        }
        break;
    case 2:
        if (g_GameState.areaTransitionState == 3) {
            obj->state++;
        }
        break;
    case 3:
        g_GameState.areaTransitionState = 2;
        g_ScreenFadeAlpha -= 8;
        if (!g_ScreenFadeAlpha) {
            g_GameState.areaTransitionState = 1;
            obj->state++;
            g_BgColorR0 = 0;
            g_BgColorG0 = 0;
            g_BgColorB0 = 0;
            g_BgColorR1 = 0;
            g_BgColorG1 = 0;
            g_BgColorB1 = 0;
        }
        break;
    case 4:
        if (g_GameState.areaTransitionState == 4) {
            obj->state = 0;
        }
        break;
    }
}

/* Cache the current stage and area, then initialize the objects once. */
void Area_InitOnce(u8 *obj) {
    if (obj[4] == 0) {
        u8 state;
        u16 area;

        *(u16 *)(obj + 0xC) = g_Stage;
        state = *(u8 *)(obj + 4);
        area = g_Area;
        obj[4] = state + 1;
        obj[0xE] = area;
        Stage_RespawnPlacedObjects2();
    }
}

/* Identical copy of Stage_RespawnPlacedObjects. */
void Stage_RespawnPlacedObjects2(void) {
    u8 ***t = g_StageSpawnTables[g_Stage];
    u8 *p;
    s16 k;
    s32 f;
    for (p = *t[g_Area & 7]; p[2] < 0xFF; p += 0x10) {
        Obj_AllocPlaced(p, -1);
    }
    k = g_StageAreaCounts[g_Stage];
    if (g_StageAreaCounts[g_Stage] >= 0x10) {
        k = 0xF;
    }
    for (p = *t[k]; p[2] < 0xFF; p += 0x10) {
        f = p[0xF] >> 2;
        if (!StageFlags_Get(f)) {
            if ((s8)p[0] == g_Area || (s8)p[0] == ~g_Area) {
                Obj_AllocPlaced(p, f);
            }
        }
    }
}

/* Call the handler in g_TransitionStateHandlers selected by state byte [3]. */
void Obj_DispatchSubtype7F988(u8 *obj) {
    g_TransitionStateHandlers[obj[3]](obj);
}
