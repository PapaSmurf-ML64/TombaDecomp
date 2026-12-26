#include "common.h"

extern u8 g_HudHidden, g_EvilPigGateX03;

extern void *x03_effectAnims[], *x03_effectAnimsB[];

/* Run a conversation in stages, waiting for the item and timed events. */
void x03_RunConversationInStagesWaiting(Obj *obj) {
    /* Store the dialogue pointer before reading contact and setting facing. */
    switch (obj->substate2) {
    case 0:
        obj->onFlaggedCell = 0;
        if (!g_FlagThiefItemCount) {
            obj->substate2 = 1;
        } else if (g_FlagThiefItemCount == 1) {
            obj->substate2 = 8;
        } else if (g_FlagThiefItemCount == 2) {
            obj->substate2 = 16;
        } else if (g_FlagThiefItemCount == 4) {
            obj->state = 3;
        }
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2++;
            g_FlagThiefItemCount = 1;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(8, 0, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x03_effectAnims[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->parent = Text_CreateDefault(8, 1, &obj->x);
        obj->substate2++;
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
            Audio_StartUncachedEntry(190, 0, 0);
            obj->timer = 300;
        }
        break;
    case 6:
        Anim_Tick(obj);
        obj->parent = Text_CreateDefault(8, 2, &obj->x);
        obj->substate2++;
        break;
    case 8:
        if (g_ItemUseActive && g_ActiveItemId == 143) {
            obj->substate2 = 10;
        } else if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(8, 2, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x03_effectAnims[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 10:
        obj->substate2++;
        g_FlagThiefItemCount = 2;
        g_ItemUseActive = 0;
        Inventory_Remove(143, 1);
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(8, 3, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x03_effectAnims[0];
        Anim_ReloadCountdown(obj);
        break;
    case 11:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 12:
        obj->substate2++;
        obj->parent = Text_CreateDefault(8, 4, &obj->x);
        break;
    case 13:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
            Audio_InvalidateAndRestart(190, 0);
            obj->timer = 300;
        }
        break;
    case 5:
    case 14:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 16:
        if (!obj->inView) {
            g_FlagThiefItemCount = 4;
            obj->state = 3;
        } else if (obj->onFlaggedCell) {
            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(8, 4, &obj->x);
            {
                u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

                *(u16 *)((u8 *)obj + 0xAC) = 2;
                *(volatile u16 *)&obj->dirFlags = contact & 1;
            }
            obj->anim = x03_effectAnims[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 7:
    case 9:
    case 17:
        Anim_Tick(obj);
        if (obj->parent->state != 2) {
            break;
        }
        obj->parent->state = 3;
        /* fall through */
    case 15:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->substate2 = 0;
        *(u16 *)((u8 *)obj + 0xAC) = 6;
        obj->anim = x03_effectAnimsB[0];
        break;
    }
}

/* Set the bounds, palette and animation before running the sprite update. */
void x03_SetBoundsPalAnimRunning(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->active = 3;
        obj->boxHalfW = 6;
        obj->boxW = 12;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->tpage = 4;
        obj->renderFlags = 1;
        obj->clut = GetClut(160, 481);
        *(s16 *)&obj->actionId = 6;
        obj->anim = x03_effectAnimsB[0];
        obj->model = sp_StageModels[2];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x03_RunConversationInStagesWaiting(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 g_X03AreaFlagD;
extern void *x03_effectAnimB, *x03_effectAnimC, *x03_effectAnimD, *x03_effectAnimE;

/* Mark the first completion and restore the player on subsequent completions. */
void x03_MarkFirstCompletionRestorePlayer(Obj *obj) {
    /* Reload substate and keep the dialogue, contact and facing accesses in order. */
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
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
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 13, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

#ifdef VERSION_JP
            *(u16 *)((u8 *)obj + 0xAC) = 2;
#else
            *(u16 *)((u8 *)obj + 0xAC) = 4;
#endif
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x03_effectAnimC;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            obj->parent->state = 3;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x03_effectAnimB;
            obj->substate2 = 0;
            /* Check the shared flag after restoring the idle animation. */
            if (*(volatile u8 *)&g_X03AreaFlagD) {
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_Player.state = 1;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
            } else {
                *(volatile u8 *)&g_X03AreaFlagD = 1;
            }
        }
        break;
    }
}

/* Run the contact animation and restore the player on completion. */
void x03_RunContactAnimRestorePlayer(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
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
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 14, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

#ifdef VERSION_JP
            *(u16 *)((u8 *)obj + 0xAC) = 2;
#else
            *(u16 *)((u8 *)obj + 0xAC) = 4;
#endif
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x03_effectAnimC;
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
            obj->anim = x03_effectAnimB;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Mark the first completion and restore the player on subsequent completions. */
void x03_MarkFirstCompletionRestorePlayer2(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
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
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 13, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

            *(u16 *)((u8 *)obj + 0xAC) = 3;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x03_effectAnimE;
        Anim_ReloadCountdown(obj);
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == substate) {
            obj->parent->state = 3;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x03_effectAnimB;
            obj->substate2 = 0;
            /* Check the shared flag after restoring the idle animation. */
            if (*(volatile u8 *)&g_X03AreaFlagD) {
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_Player.state = 1;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
            } else {
                *(volatile u8 *)&g_X03AreaFlagD = 1;
            }
        }
        break;
    }
}

/* Run the contact animation and restore the player on completion. */
void x03_RunContactAnimRestorePlayer2(Obj *obj) {
    u8 substate = obj->substate2;

    switch (substate) {
    case 0: {
        obj->onFlaggedCell = 0;
        obj->substate2 = *(volatile u8 *)&obj->substate2 + 1;
        break;
    }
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
        *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 14, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->onFlaggedCell;

            *(u16 *)((u8 *)obj + 0xAC) = 3;
            *(volatile u16 *)&obj->dirFlags = contact & 1;
        }
        obj->anim = x03_effectAnimE;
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
            obj->anim = x03_effectAnimD;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Initialize one of two sprites and dispatch the contact event by progress. */
void x03_InitOneTwoSpritesDispatch(Obj *obj) {
    /* Preserve bounds and sprite data stores before loading the script. */
    volatile Obj *init = obj;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->active = 3;
        obj->depth = -4;
        if (!(g_EvilPigsDefeated & 16)) {
            init->boxHalfW = 8;
            init->boxW = 16;
            init->boxHalfH = 12;
            init->boxH = 28;
            init->tpage = 1;
            init->renderFlags = 0;
            *(volatile s32 *)&obj->model = sp_CommonSpriteModel;
            *(s16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x03_effectAnimB;
            Anim_ReloadCountdown(obj);
        } else {
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 24;
            obj->boxH = 46;
            obj->tpage = 10;
            obj->renderFlags = 1;
            obj->clut = GetClut(208, 482);
            *(volatile s32 *)&obj->model = sp_StageModels[0];
            *(s16 *)((u8 *)obj + 0xAC) = 0;
            obj->anim = x03_effectAnimD;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Anim_Tick(obj);
        Obj_DispatchIfVisible(obj);
        if (!(g_EvilPigsDefeated & 16)) {
            if (!g_EvMousePigBag) {
                x03_MarkFirstCompletionRestorePlayer(obj);
            } else {
                x03_RunContactAnimRestorePlayer(obj);
            }
        } else if (!g_EvMousePigBag) {
            x03_MarkFirstCompletionRestorePlayer2(obj);
        } else {
            x03_RunContactAnimRestorePlayer2(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 g_PlayerScriptFlagC;
extern s16 x03_randDispatchIds[], x03_randTpageIds[];

/* Apply horizontal drift above the height limit or vertical gusts in three ranges. */
void x03_ApplyHorizDriftHeightLimit(Obj *obj) {
    Obj *player = &g_Player;
    s16 speed;

    switch (obj->state) {
    case 0:
        if (g_EvilPigsDefeated & 2) {
            obj->state = 2;
        } else if (g_Area < 2) {
            obj->state++;
        } else {
            obj->state = 3;
        }
        g_WindVelX = 0;
        break;
    case 1:
        if (sp_ContactBlocked) {
            g_WindVelX = 0;
            break;
        }
        switch (obj->substate) {
        case 0:
            if (g_GameplayActive) {
                obj->substate++;
                g_WindVelX = 256;
            }
            break;
        case 1:
            if (g_PlayerY >= -339 || (g_PlayerAreaFlag | g_PlayerScriptFlagC) ||
                g_InputLocked || g_PlayerSubstate == 52) {
                g_WindVelX = 0;
                break;
            }
            switch (g_PlayerGroundState) {
            case 0:
                g_WindVelX = 256;
                break;
            case 1:
                if ((g_WindVelX += 8) > 512) {
                    g_WindVelX = 512;
                }
                break;
            case 2:
                if ((g_WindVelX += 16) > 768) {
                    g_WindVelX = 768;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            if (g_Area < 4) {
                obj->state = 3;
            } else {
                obj->clut = 0;
                obj->substate++;
            }
            break;
        case 1:
            obj->clut = 0;
            *(s16 *)&obj->dispatchList = x03_randDispatchIds[Rand() & 3];
            obj->tpage = x03_randTpageIds[Rand() & 3];
            obj->substate++;
            break;
        case 2:
            if ((obj->clut += *(s16 *)&obj->dispatchList) < -768) {
                obj->clut = -768;
            }
            if (--*(u16 *)&obj->tpage == 0xFFFF) {
                obj->tpage = 50;
                obj->clut = 0;
                obj->substate++;
            }
            break;
        case 3:
            if (--*(u16 *)&obj->tpage == 0xFFFF) {
                obj->substate = 1;
            }
            break;
        }
        g_WindVelY = 0;
        if (player->hitFlag != 1) {
            speed = ((u8 *)player)[0xC9] ? obj->clut >> 1 : obj->clut;
            if ((u32)((u16)player->x.h.i - 1300) < 180) {
                if (player->groundState && player->velY2 > 512) {
                    player->velY2 = 512;
                }
                g_WindVelY = speed;
            }
            if ((u32)((u16)player->x.h.i - 4114) < 550) {
                if (player->groundState && player->velY2 > 512) {
                    player->velY2 = 512;
                }
                g_WindVelY = speed;
            }
            if ((u32)((u16)player->x.h.i - 5027) < 133) {
                if (player->groundState && player->velY2 > 512) {
                    player->velY2 = 512;
                }
                g_WindVelY = speed;
            }
        }
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

typedef struct {
    s16 x, y, z;
    u8 subtype, variant;
} AreaSpawn;

extern AreaSpawn x03_areaSpawnsA[], x03_areaSpawnsB[];

/* Spawn the area's actors, linking children to the first and third entries. */
void x03_SpawnAreasActorsLinkingChildren(Obj *obj) {
    AreaSpawn *list;
    Obj *parent, *child;

    switch (g_Area) {
    case 0:
    case 4:
        list = x03_areaSpawnsB;
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[0].x;
            child->y.h.i = list[0].y;
            child->z.h.i = list[0].z;
            child->subtype = list[0].subtype;
            child->variant = list[0].variant;
            child->parent = 0;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[1].x;
            child->y.h.i = list[1].y;
            child->z.h.i = list[1].z;
            child->subtype = list[1].subtype;
            child->variant = list[1].variant;
            child->parent = 0;
        }
        break;
    case 1:
    case 5:
        list = x03_areaSpawnsA;
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[0].x;
            child->y.h.i = list[0].y;
            child->z.h.i = list[0].z;
            child->subtype = list[0].subtype;
            child->variant = list[0].variant;
            child->parent = 0;
            parent = child;
        } else {
            parent = NULL;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[1].x;
            child->y.h.i = list[1].y;
            child->z.h.i = list[1].z;
            child->subtype = list[1].subtype;
            child->variant = list[1].variant;
            child->parent = parent;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[2].x;
            child->y.h.i = list[2].y;
            child->z.h.i = list[2].z;
            child->subtype = list[2].subtype;
            child->variant = list[2].variant;
            child->parent = 0;
            parent = child;
        } else {
            parent = NULL;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[3].x;
            child->y.h.i = list[3].y;
            child->z.h.i = list[3].z;
            child->subtype = list[3].subtype;
            child->variant = list[3].variant;
            child->parent = parent;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[4].x;
            child->y.h.i = list[4].y;
            child->z.h.i = list[4].z;
            child->subtype = list[4].subtype;
            child->variant = list[4].variant;
            child->parent = parent;
        }
        child = Actor_AllocProp();
        if (child) {
            child->active = 1;
            child->type = OBJ_PROP_X03_SWING_PLATFORM;
            child->drawMode = 7;
            child->x.h.i = list[5].x;
            child->y.h.i = list[5].y;
            child->z.h.i = list[5].z;
            child->subtype = list[5].subtype;
            child->variant = list[5].variant;
            child->parent = 0;
        }
        break;
    }
    ObjPool10_Free((s32 *)obj);
}

/* The controller's first live count occupies bytes 0x1C and 0x1D. */
#define LIVE_COUNT(obj) (*(u16 *)((u8 *)(obj) + 0x1C))

/* Spawn along either path, alternating sides on the higher path. */
void x03_SpawnPathAltSidesOn(Obj *obj) {
    Obj *player = &g_Player;
    Obj *child;
    s16 *camera;

    switch (obj->state) {
    case 0:
        obj->state++;
        LIVE_COUNT(obj) = 0;
        obj->tpage = 0;
        obj->timer = Rand() & 1;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (!player->z.h.i) {
                obj->subtype = 3;
                obj->substate++;
            } else {
                obj->subtype = 2;
                obj->substate = 3;
            }
            break;
        case 1:
            if (LIVE_COUNT(obj)) {
                break;
            }
            if (player->z.h.i) {
                obj->substate = 0;
                break;
            }
            /* Separate child pointers keep both coordinates live across each allocation. */
            if ((u32)((u16)player->x.h.i - 4230) < 190) {
                if ((sp_FrameCount & 15) || !(Rand() & 1)) {
                    break;
                }
                {
                    s32 x = (u16)sp_ViewLeft - 64;
                    s16 y = -1740;
                    Obj *lower = Actor_AllocEnemy();

                    if (lower) {
                        lower->active = 1;
                        lower->type = OBJ_ENEMY_X03_PATROL_ENEMY;
                        lower->drawMode = 2;
                        lower->subtype = obj->subtype;
                        lower->x.h.i = x;
                        lower->y.h.i = y;
                        lower->z.h.i = 0;
                        lower->parent = (Obj *)&LIVE_COUNT(obj);
                        LIVE_COUNT(obj)++;
                    }
                    obj->clut = 240;
                    obj->substate++;
                }
            } else if ((u32)((u16)player->x.h.i - 4420) < 175) {
                if ((sp_FrameCount & 15) || !(Rand() & 1)) {
                    break;
                }
                {
                    s32 x = (u16)sp_ViewLeft - 64;
                    s16 y = -1824;
                    Obj *lower = Actor_AllocEnemy();

                    if (lower) {
                        lower->active = 1;
                        lower->type = OBJ_ENEMY_X03_PATROL_ENEMY;
                        lower->drawMode = 2;
                        lower->subtype = obj->subtype;
                        lower->x.h.i = x;
                        lower->y.h.i = y;
                        lower->z.h.i = 0;
                        lower->parent = (Obj *)&LIVE_COUNT(obj);
                        LIVE_COUNT(obj)++;
                    }
                    obj->clut = 240;
                    obj->substate++;
                }
            } else {
                break;
            }
            break;
        case 2:
        case 4:
            if (--obj->clut == -1) {
                obj->substate = 0;
            }
            break;
        case 3:
            if ((u16)obj->tpage >= 2) {
                break;
            }
            if (player->z.h.i != 90) {
                obj->substate = 0;
                break;
            }
            camera = &sp_ViewLeft;
            if ((u32)((u16)*camera - 4265) >= 115 || (sp_FrameCount & 15) || !(Rand() & 1)) {
                break;
            }
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 1;
                child->type = OBJ_ENEMY_X03_PATROL_ENEMY;
                child->drawMode = 2;
                child->subtype = 2;
                child->dirFlags = obj->timer;
                obj->timer = (obj->timer + 1) & 1;
                if (!child->dirFlags) {
                    child->x.h.i = *camera - 64;
                    child->y.h.i = -2030;
                } else {
                    child->x.h.i = *camera + 384;
                    child->y.h.i = -2143;
                }
                child->z.h.i = 90;
                child->parent = (Obj *)&obj->tpage;
                obj->clut = 240;
                obj->tpage++;
                obj->substate++;
            }
            break;
        }
        break;
    case 2:
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern u16 x03_spawnOriginX, x03_spawnOriginY;
extern Pair16 x03_randSpawnPointsA[], x03_randSpawnPointsB[];
extern u16 x03_randClutTable[];

/* Spawn at most two children in the player range selected by subtype. */
void x03_SpawnTwoChildrenInPlayer(Obj *obj) {
    Obj *player = &g_Player;
    Pair16 *point;

    switch (obj->state) {
    case 0:
        LIVE_COUNT(obj) = 0;
        obj->tpage = 0;
        obj->timer = 0;
        obj->state++;
        obj->substate = obj->subtype * 2;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            obj->clut = (Rand() & 7) * 8 + 20;
            obj->substate++;
            break;
        case 1:
            if (LIVE_COUNT(obj) < 2 && !player->z.h.i &&
                (u32)((u16)player->x.h.i - 997) < 152 && --obj->clut == -1) {
                u16 x = x03_spawnOriginX, y = x03_spawnOriginY;
                Obj *child;

                child = Actor_AllocEnemy();
                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_STAGE_CONTACT;
                    child->drawMode = 2;
                    child->subtype = 2;
                    child->variant = 4;
                    child->z.h.i = 60;
                    child->dirFlags = 0;
                    child->x.h.i = x;
                    child->y.h.i = y;
                    child->parent = (Obj *)&LIVE_COUNT(obj);
                    LIVE_COUNT(obj)++;
                }
                obj->timer = (obj->timer + 8) & 8;
                obj->clut = x03_randClutTable[(Rand() & 7) + (u16)obj->timer];
            }
            break;
        case 2:
            obj->clut = (Rand() & 7) * 8 + 1;
            obj->substate++;
            break;
        case 3:
            if (LIVE_COUNT(obj) < 2 && !player->z.h.i &&
                (u32)((u16)player->x.h.i - 2100) < 281 && --obj->clut == -1) {
                point = &x03_randSpawnPointsA[Rand() & 3];
                {
                    u16 x = point->dx, y = point->dy;
                    Obj *child;

                    child = Actor_AllocEnemy();
                    if (child) {
                        child->active = 2;
                        child->type = OBJ_ENEMY_STAGE_CONTACT;
                        child->drawMode = 2;
                        child->subtype = 2;
                        child->variant = 4;
                        child->z.h.i = 60;
                        child->dirFlags = 0;
                        child->x.h.i = x;
                        child->y.h.i = y;
                        child->parent = (Obj *)&LIVE_COUNT(obj);
                        LIVE_COUNT(obj)++;
                    }
                    obj->timer = (obj->timer + 8) & 8;
                    obj->clut = x03_randClutTable[(Rand() & 7) + (u16)obj->timer];
                }
            }
            break;
        case 4:
            obj->clut = (Rand() & 7) * 8 + 10;
            obj->substate++;
            break;
        case 5:
            if (LIVE_COUNT(obj) < 2 && !player->z.h.i &&
                (u32)((u16)player->x.h.i - 2337) < 189 && --obj->clut == -1) {
                point = &x03_randSpawnPointsB[Rand() & 3];
                {
                    u16 x = point->dx, y = point->dy;
                    Obj *child;

                    child = Actor_AllocEnemy();
                    if (child) {
                        child->active = 2;
                        child->type = OBJ_ENEMY_STAGE_CONTACT;
                        child->drawMode = 2;
                        child->subtype = 2;
                        child->variant = 4;
                        child->z.h.i = 60;
                        child->dirFlags = 0;
                        child->x.h.i = x;
                        child->y.h.i = y;
                        child->parent = (Obj *)&LIVE_COUNT(obj);
                        LIVE_COUNT(obj)++;
                    }
                    obj->timer = (obj->timer + 8) & 8;
                    obj->clut = x03_randClutTable[(Rand() & 7) + (u16)obj->timer];
                }
            }
            break;
        }
        break;
    case 2:
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

#undef LIVE_COUNT

extern u8 g_EvStormyPigBag;
extern SpawnRecord x03_spawnListA[], x03_spawnListB[], x03_spawnListC[];

/* Select the event list by area and progress, then register its actors.
 * Reload the type bit separately after each sentinel check. */
void x03_SelectEventListAreaProg(Obj *parent) {
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    if (g_Area == 2) {
        if (g_EvilPigsDefeated & 4) {
            parent->state = 3;
            return;
        }
        for (i = 0, entry = x03_spawnListC; entry->flags != 0xFF; entry = &x03_spawnListC[++i]) {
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
                g_ScriptObjSlots[i] = obj;
                obj->onFlaggedCell = 0;
            }
        }
        return;
    }
    switch (g_EvMasterOfTheSkies) {
    case 0:
        if (g_Area) {
            parent->state = 3;
            return;
        }
        for (i = 0, entry = x03_spawnListA; entry->flags != 0xFF; entry = &x03_spawnListA[++i]) {
            if (*(volatile u16 *)&entry->flags & 0x80) {
                Obj *sprite = Actor_AllocProp();

                if (sprite) {
                    sprite->active = 1;
                    sprite->type = OBJ_PROP_UNUSED_1A;
                    sprite->drawMode = 0x10;
                    sprite->dirFlags = entry->facing;
                    sprite->subtype = entry->subtype;
                    sprite->variant = entry->objVariant;
                    sprite->x.h.i = entry->x;
                    sprite->y.h.i = entry->y;
                    sprite->z.h.i = entry->z;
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
                    g_ScriptObjSlots[i] = obj;
                }
                /* The original assumes allocation succeeded for this entry. */
                if ((s16)entry->workC == 3 && g_EvStormyPigBag) {
                    /* Keep the state load separate from the loop's type constant. */
                    register s32 state __asm__("v0") = 3;

                    obj->state = state;
                }
            }
        }
        break;
    case 1:
        if (g_Area != 1) {
            parent->state = 3;
            return;
        }
        for (i = 0, entry = x03_spawnListB; entry->flags != 0xFF; entry = &x03_spawnListB[++i]) {
            if (*(volatile u16 *)&entry->flags & 0x80) {
                Obj *sprite = Actor_AllocProp();

                if (sprite) {
                    sprite->active = 1;
                    sprite->type = OBJ_PROP_UNUSED_1A;
                    sprite->drawMode = 0x10;
                    sprite->dirFlags = entry->facing;
                    sprite->subtype = entry->subtype;
                    sprite->variant = entry->objVariant;
                    sprite->x.h.i = entry->x;
                    sprite->y.h.i = entry->y;
                    sprite->z.h.i = entry->z;
                }
            } else {
                obj = Actor_AllocEnemy();
                if (obj) {
                    obj->active = 2;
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
                    g_ScriptObjSlots[63] = obj;
                }
            }
        }
        break;
    default:
        parent->state = 3;
    }
}

void x03_SelectAnimStartingFrameObj(Obj *obj, s16 anim, s16 frame);

/* Stop the player at the trigger, start both actors and wait for their arrival. */
void x03_StopPlayerTriggerStartActors(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        if (g_PlayerXRef[1] > 440) {
            s32 x;
            /* Prepare X here but clear the flag before writing the position. */
            do {
                g_InputLocked = 1;
                g_EventLocked = 1;
                x = 440;
                g_PlayerControlMode = 0;
            } while (0);
#else
        if (g_GameplayActive && g_PlayerXRef[1] > 440) {
            s32 x;
            /* Prepare X here but clear the flag before writing the position. */
            do {
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_Player.active = 1;
                x = 440;
                g_PlayerControlMode = 0;
            } while (0);
#endif
            g_PlayerXRef[1] = x;
            g_PlayerDirFlags = 0;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
        }
        break;
    case 1:
        if (g_PlayerHitFlag) {
            g_X03ActorArrivalCount = 1;
            x03_SelectAnimStartingFrameObj(first, 0, 0);
            x03_SelectAnimStartingFrameObj(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 2:
        if (g_X03ActorArrivalCount == 3) {
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            g_X03ActorArrivalCount = 4;
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Pause the player, run the third actor's timed dialogue, then release both. */
void x03_PausePlayerRunActorsTimed(Obj *obj) {
    Obj *actor = g_ScriptObjSlots[2];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (g_EvStormyPigBag) {
            obj->substate = 2;
            obj->substate2 = 0;
        } else {
            obj->substate2++;
        }
        break;
    case 1:
        if (g_GameplayActive) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.active = 1;
            g_PlayerDirFlags = 0;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            Audio_StartUncachedEntry(29, 0, 0);
            obj->clut = 200;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&actor->x;
            actor->parent = Text_CreateDefault(2, 15, &pos);
            x03_SelectAnimStartingFrameObj(actor, 9, 0);
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(actor);
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            x03_SelectAnimStartingFrameObj(actor, 0, 0);
            Audio_InvalidateAndRestart(26, 0);
            obj->clut = 200;
            obj->substate2 = 15;
        }
        break;
    case 15:
        if (--obj->clut <= 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            actor->onFlaggedCell = 0;
            actor->substate = 1;
            actor->substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Alternate dialogue between two actors, then move them offscreen in turn. */
void x03_AltDialogTwoActorsMove(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&second->x;
        second->parent = Text_CreateDefault(2, 4, &pos);
        x03_SelectAnimStartingFrameObj(first, 0, 0);
        obj->substate2++;
        break;
    case 1:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            obj->clut = 4;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 5, &pos);
            x03_SelectAnimStartingFrameObj(first, 3, 0);
            x03_SelectAnimStartingFrameObj(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 6, &pos);
            x03_SelectAnimStartingFrameObj(first, 0, 0);
            x03_SelectAnimStartingFrameObj(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 4:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 7, &pos);
            x03_SelectAnimStartingFrameObj(first, 3, 0);
            x03_SelectAnimStartingFrameObj(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 8, &pos);
            x03_SelectAnimStartingFrameObj(first, 0, 0);
            x03_SelectAnimStartingFrameObj(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 9, &pos);
            x03_SelectAnimStartingFrameObj(first, 3, 0);
            x03_SelectAnimStartingFrameObj(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 7:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            obj->clut = 200;
            Audio_StartUncachedEntry(35, 0, 0);
            obj->substate2 = 16;
        }
        break;
    case 8:
        first->xRef->h.i = first->originX + (obj->clut & 1);
        first->y.h.i = first->originY + (Rand() & 1);
        if (--obj->clut <= 0) {
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 10, &pos);
            x03_SelectAnimStartingFrameObj(first, 3, 0);
            x03_SelectAnimStartingFrameObj(second, 0, 0);
            obj->substate2++;
        }
        break;
    case 9:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            first->dirFlags = 1;
            first->substate = 2;
            first->substate2 = 0;
            obj->substate2++;
        }
        break;
    case 10:
        if (!first->inView) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 11, &pos);
            x03_SelectAnimStartingFrameObj(second, 3, 0);
            first->state = 3;
            obj->substate2++;
        }
        break;
    case 11:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            second->substate = 2;
            second->substate2 = 0;
            obj->substate2++;
        }
        break;
    case 12:
        if (second->xRef->h.i < 464) {
            second->xRef->h.i = 464;
            second->substate = 1;
            second->substate2 = 0;
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 13:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 12, &pos);
            x03_SelectAnimStartingFrameObj(second, 3, 0);
            obj->substate2++;
        }
        break;
    case 14:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            second->substate = 2;
            second->substate2 = 0;
            obj->substate2++;
        }
        break;
    case 15:
        g_PlayerDirFlags = second->xRef->h.i < g_PlayerXRef[1];
        if (!second->inView) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            second->state = 3;
            obj->state = 3;
        }
        break;
    case 16:
        if (--obj->clut <= 0) {
            obj->clut = 60;
            x03_SelectAnimStartingFrameObj(first, 0, 0);
            first->originX = first->xRef->h.i;
            first->originY = first->y.h.i;
            obj->substate2 = 8;
        }
        break;
    }
}

extern s16 g_PlayerVelX2;

/* Wait for the actor's cue, then jump the player toward the actor. */
void x03_WaitActorsCueJumpPlayer(Obj *obj) {
    Obj *actor = g_ScriptObjSlots[63];
    u8 *trigger;
    s16 *playerY;
    u16 *facing;

    switch (obj->substate2) {
    case 0:
        trigger = &g_X03AreaFlagD;
        if (*trigger == 1) {
            s32 left;

            facing = &g_PlayerDirFlags;
            g_InputLocked = 1;
            g_EventLocked = 1;
            /* Preserve the initial reset before the direction comparison. */
            *(volatile u16 *)facing = 0;
            left = actor->xRef->h.i < g_PlayerXRef[1];
            g_Player.state = 5;
#ifdef VERSION_JP
            g_Player.substate = 0;
#else
            g_Player.substate = 100;
#endif
            g_Player.substate2 = 0;
            *trigger = 2;
            *facing = left;
            obj->substate2++;
            actor->substate = 1;
            actor->substate2 = 0;
        }
        break;
    case 1:
        obj->substate2++;
        /* fall through */
    case 2:
        if (g_DrinkForGrownupsSub == 1) {
            common_StartAnimAtFrame(&g_Player, 20, 0);
            obj->clut = 20;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->clut <= 0) {
            common_StartAnimAtFrame(&g_Player, 21, 0);
            if (actor->xRef->h.i < g_PlayerXRef[1]) {
                g_PlayerVelX2 = -512;
            } else {
                g_PlayerVelX2 = 512;
            }
#ifdef VERSION_JP
            g_Player.velY2 = -768;
#else
            g_Player.velY2 = -512;
#endif
            g_PlayerGroundState = 1;
            obj->clut = 16;
            obj->substate2++;
        }
        break;
    case 4:
        g_Player.xRef2->h.i += 5;
        g_Player.y.w += g_Player.velY2 * 256;
        g_Player.velY2 += 16;
        /* The field alias reloads velocity after updating position. */
        g_Player.xRef->w += g_PlayerVelX2 * 256;
        if (g_Player.velX2 < 0) {
            if (g_PlayerXRef[1] < actor->xRef->h.i) {
                g_PlayerXRef[1] = actor->xRef->h.i;
            }
        } else if (g_PlayerXRef[1] > actor->xRef->h.i) {
            g_PlayerXRef[1] = actor->xRef->h.i;
        }
        if (g_Player.velY2 > 0) {
            g_PlayerGroundState = 2;
            obj->substate2++;
        }
        if (g_PlayerZRef[1] > 135) {
            g_PlayerZRef[1] = 135;
        }
        break;
    case 5:
        g_Player.xRef2->h.i += 5;
        /* Finish updating y before reloading the other coordinate. */
        *(volatile s32 *)&g_Player.y.w += g_Player.velY2 * 256;
        g_Player.velY2 += 16;
        if (g_PlayerZRef[1] > 135) {
            g_PlayerZRef[1] = 135;
        }
        g_Player.xRef->w += g_PlayerVelX2 * 256;
        if (g_Player.velX2 < 0) {
            if (g_PlayerXRef[1] < actor->xRef->h.i) {
                g_PlayerXRef[1] = actor->xRef->h.i;
            }
        } else if (g_PlayerXRef[1] > actor->xRef->h.i) {
            g_PlayerXRef[1] = actor->xRef->h.i;
        }
        playerY = &g_Player.y.h.i;
        if (*playerY > actor->y.h.i - 16) {
            common_StartAnimAtFrame(&g_Player, 13, 0);
            g_Player.dirFlags = 0;
            g_PlayerXRef[1] = actor->xRef->h.i;
            *playerY = actor->y.h.i;
            actor->substate = 2;
            actor->substate2 = 0;
            obj->substate2++;
        }
        break;
    case 6:
        break;
    }
}

extern u8 g_EvFirePigBag, g_X03AreaFlagB;

/* Run the first actor's conversation, skipping the reward on repeat visits. */
void x03_RunFirstActorsConversationSkipping(Obj *obj) {
    Obj *actor = g_ScriptObjSlots[0];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (g_GameplayActive) {
            obj->substate2 = 10;
            if (!g_EvFirePigBag) {
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_PlayerDirFlags = 0;
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                Audio_StartUncachedEntry(172, 0, 0);
                obj->clut = 300;
                obj->substate2 = 1;
            }
        }
        break;
    case 1:
        if (--obj->clut <= 0) {
            obj->substate2 = 11;
        }
        break;
    case 10:
        if (actor->onFlaggedCell) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_Player.active = 1;
            g_PlayerDirFlags = 0;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2++;
            if (g_X03AreaFlagB) {
                pos = *(SPos *)&actor->x;
                actor->parent = Text_CreateDefault(7, 2, &pos);
                x03_SelectAnimStartingFrameObj(actor, 3, 0);
                obj->substate2 = 17;
            }
        }
        break;
    case 11:
        actor->dirFlags = 1;
        pos = *(SPos *)&actor->x;
        actor->parent = Text_CreateDefault(7, 0, &pos);
        x03_SelectAnimStartingFrameObj(actor, 3, 0);
        obj->substate2++;
        break;
    case 12:
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            pos = *(SPos *)&actor->x;
            actor->parent = Text_CreateDefault(7, 1, &pos);
            x03_SelectAnimStartingFrameObj(actor, 3, 0);
            obj->substate2++;
        }
        break;
    case 13:
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            actor->dirFlags = 0;
            pos = *(SPos *)&actor->x;
            actor->parent = Text_CreateDefault(7, 2, &pos);
            x03_SelectAnimStartingFrameObj(actor, 3, 0);
            obj->substate2++;
        }
        break;
    case 14:
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            x03_SelectAnimStartingFrameObj(actor, 0, 0);
            obj->clut = 8;
            obj->substate2++;
        }
        break;
    case 15:
        if (--obj->clut <= 0) {
            actor->dirFlags = 1;
            pos = *(SPos *)&actor->x;
            actor->parent = Text_CreateDefault(7, 3, &pos);
            x03_SelectAnimStartingFrameObj(actor, 3, 0);
            obj->substate2++;
        }
        break;
    case 16:
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            actor->dirFlags = 0;
            Inventory_Add(141, 1, 1);
            g_X03AreaFlagB = 1;
            obj->clut = 60;
            obj->substate2 = 25;
        }
        break;
    case 17:
        if (actor->parent->state == 2) {
            actor->parent->state = 3;
            obj->clut = 2;
            obj->substate2 = 25;
        }
        break;
    case 25:
        if (--obj->clut <= 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            /* Restore facing after clearing the player flags. */
            *(volatile u16 *)&actor->dirFlags = 1;
            actor->onFlaggedCell = 0;
            g_Player.active = 1;
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            x03_SelectAnimStartingFrameObj(actor, 0, 0);
            obj->substate2 = 0;
        }
        break;
    }
}

/* Update an active event. */
void x03_UpdateEvent(Obj *obj) {
    if (g_Area == 0) {
        switch (obj->substate) {
        case 0:
            x03_StopPlayerTriggerStartActors(obj);
            break;
        case 1:
            x03_AltDialogTwoActorsMove(obj);
            break;
        case 2:
            x03_PausePlayerRunActorsTimed(obj);
            break;
        }
    } else if (g_Area == 1) {
        if (obj->substate == 0) {
            x03_WaitActorsCueJumpPlayer(obj);
        }
    } else {
        x03_RunFirstActorsConversationSkipping(obj);
    }
}

/* Set the object state to 3. */
void x03_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Initialize the event and select its update from the area and substate. */
void x03_InitEventSelectUpdateArea(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SelectEventListAreaProg(obj);
        obj->state++;
        if (!g_Area && !g_EvStormyPigBag) {
            obj->substate = 2;
        }
        break;
    case 1:
        if (g_Area == 0) {
            switch (obj->substate) {
            case 0:
                x03_StopPlayerTriggerStartActors(obj);
                break;
            case 1:
                x03_AltDialogTwoActorsMove(obj);
                break;
            case 2:
                x03_PausePlayerRunActorsTimed(obj);
                break;
            }
        } else if (g_Area == 1) {
            if (obj->substate == 0) {
                x03_WaitActorsCueJumpPlayer(obj);
            }
        } else {
            x03_RunFirstActorsConversationSkipping(obj);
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

extern u8 g_X03AreaFlagA;
extern SpawnRecord *x03_spawnListD;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void x03_SpawnTextAndOverlayActors(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!g_EvHideAndGoSeek) {
        parent->state = 3;
        return;
    }
    if (g_X03AreaFlagA) {
        parent->state = 3;
        return;
    }
    list = x03_spawnListD;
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
void x03_Nop2(void) {
}

/* Set the object state to 3. */
void x03_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x03_InitAdvanceReleaseObjState(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SpawnTextAndOverlayActors(obj);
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

/* Return immediately. */
void x03_Nop3(void) {
}

extern u8 g_EvWhenWindDiesDown;

/* Advance the event when the player reaches the trigger position. */
void x03_PlayerTrigger(Obj *obj) {
    s32 enabled = g_PlayerAreaFlag;

    if (enabled == 1 && (u32)((u16)g_PlayerXRef[1] - 0xC8E) < 40 && g_PlayerY == -1979) {
        u8 state = g_EvWhenWindDiesDown;

        switch (state) {
        case 0:
            obj->substate = 1;
            obj->substate2 = 0;
            break;
        case 1:
            if (g_EvilPigsDefeated & 2) {
                obj->substate = 1;
                obj->substate2 = 2;
            }
            break;
        }
    }
}

/* Start or finish event 0xAA and restore the player state after 200 ticks. */
void x03_StartFinishEventAARestore(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 100;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_HudHidden = 1;
        Audio_StartUncachedEntry(0xAA, 0, 0);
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
        g_PlayerSubstate = 100;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_HudHidden = 1;
        Audio_InvalidateAndRestart(0xAA, 0);
        obj->clut = 200;
        obj->substate2 = 1;
        break;
    case 15:
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_HudHidden = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Check the trigger position or run the active event timer. */
void x03_CheckTriggerPosRunEvent(Obj *obj) {
    switch (obj->substate) {
    case 0: {
        s32 enabled = g_PlayerAreaFlag;

        if (enabled == 1 && (u32)((u16)g_PlayerXRef[1] - 0xC8E) < 40 && g_PlayerY == -1979) {
            u8 state = g_EvWhenWindDiesDown;

            switch (state) {
            case 0:
                obj->substate = 1;
                obj->substate2 = 0;
                break;
            case 1:
                if (g_EvilPigsDefeated & 2) {
                    obj->substate = 1;
                    obj->substate2 = 2;
                }
                break;
            }
        }
        break;
    }
    case 1:
        x03_StartFinishEventAARestore(obj);
        break;
    }
}

/* Set the object state to 3. */
void x03_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Update event 0xAA while enabled and release the task when finished. */
void x03_UpdateEventAAEnabledRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        if (g_GameplayActive) {
            switch (obj->substate) {
            case 0: {
                s32 enabled = g_PlayerAreaFlag;

                if (enabled == 1 && (u32)((u16)g_PlayerXRef[1] - 0xC8E) < 40 && g_PlayerY == -1979) {
                    u8 state = g_EvWhenWindDiesDown;

                    switch (state) {
                    case 0:
                        obj->substate = 1;
                        obj->substate2 = 0;
                        break;
                    case 1:
                        if (g_EvilPigsDefeated & 2) {
                            obj->substate = 1;
                            obj->substate2 = 2;
                        }
                        break;
                    }
                }
                break;
            }
            case 1:
                x03_StartFinishEventAARestore(obj);
                break;
            }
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

/* Return immediately. */
void x03_Nop4(void) {
}

extern u8 g_EvPhoenixsFavorite;

/* Advance the substates when both progress conditions hold. */
void x03_AdvanceSubstatesProgCondsHold(Obj *obj) {
    if (g_EvPhoenixsFavorite != 0xFF && g_InvBunkFlower >= 5) {
        obj->substate = 1;
        obj->substate2 = 2;
    }
}

/* Run the event countdown and clear its flags when the task ends. */
void x03_RunEventCountdownClearFlags(Obj *obj) {
    u8 active;

    switch (obj->substate2) {
    case 1:
        if (--obj->clut <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 2:
        active = 1;
        g_InputLocked = active;
        g_EventLocked = active;
        g_HudHidden = active;
        obj->clut = 300;
        Audio_InvalidateAndRestart(0xAB, 0);
        obj->substate2 = active;
        break;
    case 15:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_HudHidden = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 0:
        break;
    }
}

/* Check the progress conditions or run the countdown for event 0xAB. */
void x03_CheckProgCondsRunCountdown(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvPhoenixsFavorite != 0xFF && g_InvBunkFlower >= 5) {
            obj->substate = 1;
            obj->substate2 = 2;
        }
        break;
    case 1: {
        u8 active;

        switch (obj->substate2) {
        case 1:
            if (--obj->clut <= 0) {
                obj->substate2 = 15;
            }
            break;
        case 2:
            active = 1;
            g_InputLocked = active;
            g_EventLocked = active;
            g_HudHidden = active;
            obj->clut = 300;
            Audio_InvalidateAndRestart(0xAB, 0);
            obj->substate2 = active;
            break;
        case 15:
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        case 0:
            break;
        }
        break;
    }
    }
}

/* Set the object state to 3. */
void x03_ObjClose4(Obj *obj) {
    obj->state = 3;
}

/* Start the task, update while the event flag is set, or finish and release it. */
void x03_StartTaskUpdateEventFlag(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        if (g_GameplayActive) {
            x03_CheckProgCondsRunCountdown(obj);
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

extern SpawnRecord *x03_spawnListE;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void x03_SpawnOverlayActorsA(Obj *parent) {
    SpawnRecord *list = x03_spawnListE;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->active = 1;
                obj->type = OBJ_PROP_X10_EVENT_5C_GATE;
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
        }
    }
}

/* Return immediately. */
void x03_Nop5(void) {
}

/* Set the object state to 3. */
void x03_ObjClose5(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x03_InitAdvanceReleaseObjState2(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SpawnOverlayActorsA(obj);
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

extern u8 g_EvWhatsAFunga;
extern SpawnRecord *x03_spawnListF;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void x03_SpawnOverlayActorsB(Obj *parent) {
    SpawnRecord *list = x03_spawnListF;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    if (g_EvWhatsAFunga == 0xFF) {
        parent->state = 3;
        return;
    }
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* The original compares the boolean slot test against 40. */
        s32 selector = (s16)entry->objVariant == 40;

        if (selector == 40 && g_EvWhatsAFunga == 0xFF) {
            continue;
        }
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->active = 1;
                obj->type = OBJ_PROP_X10_EVENT_5C_GATE;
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
        }
    }
}

/* Initialize, advance, or release the object according to its state. */
void x03_InitAdvanceReleaseObjState3(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SpawnOverlayActorsB(obj);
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

extern SpawnRecord *x03_spawnListG;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void x03_SpawnOverlayActorsC(Obj *parent) {
    SpawnRecord *list = x03_spawnListG;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* The original compares the boolean slot test against both 40 and 41. */
        s32 selector = (s16)entry->objVariant == 40;

        switch (selector) {
        case 40:
            if (g_EvPreciousTreasureChest == 0xFF) {
                continue;
            }
            break;
        case 41:
            if (g_EvTheFamousDigger == 0xFF) {
                continue;
            }
            break;
        }
        /* Reload the flags after the sentinel check. Reuse v0 for each pool's
           initial fields so GCC does not hoist the type into a saved register. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            Obj *effect = Actor_AllocProp();
            if (effect) {
                register s32 value __asm__("v0");
                value = 1;
                effect->active = value;
                value = 0x32;
                effect->type = value;
                value = 0x10;
                effect->drawMode = value;
                effect->dirFlags = entry->facing;
                effect->subtype = entry->subtype;
                effect->variant = entry->objVariant;
                effect->x.h.i = entry->x;
                effect->y.h.i = entry->y;
                effect->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj) {
                register s32 value __asm__("v0");
                value = 3;
                obj->active = value;
                value = 0x32;
                obj->type = value;
                obj->drawMode = 0;
                /* Keep the facing write ahead of the area check. */
                do {
                    obj->dirFlags = entry->facing;
                } while (0);
                if (g_Area == 1) {
                    obj->subtype = entry->subtype + 1;
                } else {
                    obj->subtype = entry->subtype;
                }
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
        }
    }
}

/* Return immediately. */
void x03_Nop6(void) {
}

/* Set the object state to 3. */
void x03_ObjClose6(Obj *obj) {
    obj->state = 3;
}

/* Initialize, advance, or release the object according to its state. */
void x03_InitAdvanceReleaseObjState4(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SpawnOverlayActorsC(obj);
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

extern SBoxAttr x03_objBoxesD[];

/* Trigger dialogue in the player range, then bounce until out of view. */
void x03_TriggerDialogInPlayerRange(Obj *obj) {
    SPos pos;
    u8 *count;

    switch (obj->substate2) {
    case 0:
        if (g_EvHideAndGoSeek == 1 && g_PlayerZRef[1] == 90 &&
            (u32)((u16)g_PlayerXRef[1] - 3160) < 20 && (u16)(g_PlayerY + 1780) < 10 &&
            g_PlayerState == 5 && g_PlayerSubstate == 11) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_HudHidden = 1;
            g_PlayerControlMode = 2;
            g_X03AreaFlagA = 1;
            /* Keep the facing save and restore ordered with the event flags. */
            *(u16 *)((u8 *)obj + 0xBC) = *(volatile u16 *)&obj->dirFlags;
            obj->dirFlags = 1;
            obj->anim = x03_objBoxesD[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            if (g_EvTakeOut == 1) {
                obj->parent = Text_CreateDefault(5, 0, &pos);
                obj->substate2 = 10;
            } else {
                obj->parent = Text_CreateDefault(5, 0, &pos);
                obj->substate2 = 1;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x03_objBoxesD[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->velX2 = -384;
            obj->velY2 = -1024;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        if (!obj->inView) {
            obj->substate2 = 9;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->anim = x03_objBoxesD[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->velX2 = -384;
            obj->velY2 = -1024;
            obj->substate2 = 2;
        }
        if (!obj->inView) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_EventLocked = 0;
        g_HudHidden = 0;
        g_PlayerMoveSpeed = 0;
        *(volatile u16 *)&obj->dirFlags = *(u16 *)((u8 *)obj + 0xBC);
        count = &g_Info2TakeOutSubPhase;
        sp_FadeLevel = 0;
        (*count)++;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_InvYansLunchBox) {
                obj->anim = x03_objBoxesD[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(5, 2, &pos);
                obj->substate2 = 11;
            } else {
                obj->anim = x03_objBoxesD[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(5, 1, &pos);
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
            Inventory_Add(55, 1, 1);
            Inventory_Add(55, 1, 1);
            obj->substate2 = 14;
        }
        break;
    case 14:
        obj->timer = 200;
        Audio_InvalidateAndRestart(151, 0);
        obj->substate2++;
        break;
    case 15:
        if (--obj->timer <= 0) {
            obj->substate2 = 1;
        }
        break;
    }
}

/* Start the active substate when progress permits and update it thereafter. */
void x03_StartSubstateProgPermitsUpdate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvHideAndGoSeek == 1 && !g_X03AreaFlagA) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x03_TriggerDialogInPlayerRange(obj);
        break;
    }
}

/* Initialize collision bounds, model and animation from the subtype table. */
void x03_InitCollBoundsModelAnim(Obj *obj) {
    obj->boxHalfW = x03_objBoxesD[obj->subtype].box[0];
    obj->boxW = x03_objBoxesD[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesD[obj->subtype].box[2];
    obj->boxH = x03_objBoxesD[obj->subtype].box[3];
    obj->tpage = x03_objBoxesD[obj->subtype].tpage;
    obj->model = sp_TexSlots[x03_objBoxesD[obj->subtype].idx];
    obj->anim = x03_objBoxesD[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->renderFlags = 1;
    obj->clut = 0x780A;
    obj->rot = 0;
    obj->depth = 0;
    obj->drawMode = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize the actor, start its active substate when progress permits, or finish and release it. */
void x03_InitActorStartSubstateProg(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_InitCollBoundsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (g_EvHideAndGoSeek == 1 && !g_X03AreaFlagA) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x03_TriggerDialogInPlayerRange(obj);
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
