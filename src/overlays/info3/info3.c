#include "common.h"
#include "gte_macros.h"
#include "info.h"

extern SAnimSet info3_animSets[];
extern u8 *info3_mapCellFlags;

extern u8 g_EvTheThiefsDoor, g_EvMillionYearOldWish;

/* Clamp an object's coordinates against barriers enabled by progress flags. */
void info3_ClampToBarriers(Obj *obj) {
    s16 edge, limit;
    /* Keep the Y range sum separate from its low halfword for GCC. */
    u32 offset;
    register u32 dy __asm__("a1");

#ifdef VERSION_EU
    if (g_GameState.lockMode == 3) {
        return;
    }
#endif
    if (g_EvTheThiefsDoor != 255 && obj->x.h.i >= 950 && obj->x.h.i <= 1000) {
        dy = (u16)obj->y.h.i + 422;
        offset = (u16)dy;
        if (offset < 20) {
            if (obj->y.h.i < -411) {
                obj->y.h.i = -422;
            } else {
                obj->y.h.i = -402;
            }
        }
    }
    if (g_EvUnbreakableWire != 255 && obj->x.h.i >= 780 && obj->x.h.i <= 810) {
        dy = (u16)obj->y.h.i + 932;
        offset = (u16)dy;
        if (offset <= 90) {
            edge = -(obj->x.h.i + 92);
            if (obj->y.h.i > edge) {
                limit = edge + 10;
                if (obj->y.h.i < limit) {
                    obj->y.h.i = limit;
                }
            } else {
                limit = edge - 20;
                if (obj->y.h.i > limit) {
                    obj->y.h.i = limit;
                }
            }
        }
    }
    if (!g_EvMillionYearOldWish) {
        if (obj->x.h.i >= 764 && obj->x.h.i <= 878) {
            offset = (u16)obj->y.h.i;
            dy = offset + 484;
            offset = (u16)dy;
            if (offset <= 138) {
                if (obj->x.h.i < 822) {
                    obj->x.h.i = 764;
                } else {
                    obj->x.h.i = 878;
                }
            }
        }
        if (obj->x.h.i >= 1296 && obj->x.h.i <= 1358) {
            dy = (u16)obj->y.h.i + 857;
            offset = (u16)dy;
            if (offset <= 100) {
                limit = obj->x.h.i - 520;
                limit = -limit;
                if (obj->y.h.i > limit) {
                    obj->y.h.i = limit;
                }
            }
        }
        if (obj->x.h.i >= 1390 && obj->x.h.i <= 1450) {
            dy = (u16)obj->y.h.i + 772;
            offset = (u16)dy;
            if (offset <= 100) {
                limit = 712 - obj->x.h.i;
                if (obj->y.h.i < limit) {
                    obj->y.h.i = limit;
                }
            }
        }
    }
}

extern u8 g_Info3ToX00Trigger;

/* Apply area barriers, update the object and check five event triggers. */
void info3_AreaUpdate(Obj *obj) {
    Obj *player = &g_Player;

    switch (obj->substate) {
    case 0:
        /* Word stores keep both initializers before the flag test. */
        *(s32 *)&obj->anim = 0;
        *(s32 *)&obj->timer = -0x1E00;
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        info3_ClampToBarriers(player);
        g_InfoObjHandlers[obj->subtype](obj);
#ifdef VERSION_JP
        if (g_PlayerX >= 1104 && g_PlayerX < 1136 &&
            (u16)(g_PlayerY + 1131) < 28) {
#else
        if (g_PlayerX >= 1096 && g_PlayerX < 1144 &&
            (u16)(g_PlayerY + 1140) < 20) {
#endif
            Event_TryStart((u8 *)obj, 1, 0);
            break;
        }
        if (player->x.h.i < 153) {
            if ((u16)(player->y.h.i + 1278) < 128) {
                Event_TryStart((u8 *)obj, 1, 1);
                break;
            }
            if ((u16)(player->y.h.i + 744) < 128) {
                g_Info3ToX00Trigger = 1;
                Event_TryStart((u8 *)obj, 1, 2);
                break;
            }
        }
#ifdef VERSION_JP
        if (player->x.h.i >= 1643 && player->x.h.i < 1691 &&
#else
        if (player->x.h.i >= 1631 && player->x.h.i < 1703 &&
#endif
            (u16)(player->y.h.i + 720) < 20) {
            Event_TryStart((u8 *)obj, 1, 3);
            break;
        }
#ifdef VERSION_JP
        if (player->x.h.i >= 1651 && player->x.h.i < 1699 &&
#else
        if (player->x.h.i >= 1639 && player->x.h.i < 1711 &&
#endif
            (u16)(player->y.h.i + 1200) < 25) {
            Event_TryStart((u8 *)obj, 1, 4);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Draw list of model parts (count at 3, pointers from 4). */
typedef struct SPartList {
    u8 pad0[3];
    u8 count;
    void *part[1];
} SPartList;
/* Model file: offset table from +4. */
typedef struct SPartFile {
    s32 pad0;
    s32 ofs[24];
} SPartFile;

/* Collect the fixed model part or the visible columns for area 3. */
void info3_CollectModelParts(SPartList *list, SPartFile *file) {
    s16 start, end, i;
    s32 *offsets;

#ifdef VERSION_JP
    offsets = file->ofs;
    if (g_Area != 3) {
        return;
    }
#else
    if (g_Area != 3) {
        return;
    }
    offsets = file->ofs;
#endif
    switch (g_PlayerBrightness) {
    case 1:
    case 2:
        list->part[0] = (u8 *)file + offsets[22];
        list->count = 1;
        break;
    case 3:
        list->part[0] = (u8 *)file + offsets[23];
        list->count = 1;
        break;
    default:
        start = (sp_ViewLeft - 120) / 80;
        end = start + 8;
        if (start < 0) {
            start = 0;
        }
        if (end > 21) {
            end = 21;
        }
        for (i = start; i < end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    }
}


/* Like info3_SpinDecorUpdate, but first waits for progress flag g_EvUnbreakableWire to become 0xFF. */
void info3_SpinDecorWaitC18C(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvUnbreakableWire == 0xFF) {
            obj->timer = 0x10;
            obj->substate++;
        }
        break;
    case 1:
        if (obj->variant == 0) {
            if ((u16)(obj->xRef->h.i - sp_CameraX + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&sp_CameraY + 0x30) <= 0x60) {
                obj->timer = 0x10;
                obj->substate++;
            }
        } else {
            obj->timer = 0x10;
            obj->substate = obj->parent->substate;
        }
        break;
    case 2:
        if (obj->variant == 0) {
            obj->rot += 0x40;
        } else {
            obj->rot -= 0x40;
        }
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    }
}


/* Type-5 decoration: when on screen (or linked to a parent) start a
   16-frame spin, turning by 0x40 per frame in the unkC direction. */
void info3_SpinDecorUpdate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->variant == 0) {
            if ((u16)(obj->xRef->h.i - sp_CameraX + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&sp_CameraY + 0x30) <= 0x60) {
                obj->timer = 0x10;
                obj->substate++;
            }
        } else {
            obj->timer = 0x10;
            obj->substate = obj->parent->substate;
        }
        break;
    case 1:
        if (obj->variant == 0) {
            obj->rot += 0x40;
        } else {
            obj->rot -= 0x40;
        }
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 2:
        break;
    }
}

/* Like info3_SpinDecorUpdate, but first waits for progress flag g_EvTheThiefsDoor to become 0xFF. */
void info3_SpinDecorWaitC189(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvTheThiefsDoor == 0xFF) {
            obj->timer = 0x10;
            obj->substate++;
        }
        break;
    case 1:
        if (obj->variant == 0) {
            if ((u16)(obj->xRef->h.i - sp_CameraX + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&sp_CameraY + 0x30) <= 0x60) {
                obj->timer = 0x10;
                obj->substate++;
            }
        } else {
            obj->timer = 0x10;
            obj->substate = obj->parent->substate;
        }
        break;
    case 2:
        if (obj->variant == 0) {
            obj->rot += 0x40;
        } else {
            obj->rot -= 0x40;
        }
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    }
}

/* Object task for decorations: 0 = init rotation from unk2E, 1 = animate
   and run the per-type update (types 2, 5, 6), 3 = free. */
void info3_DecorTask(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = obj->dirFlags << 9;
        break;
    case 1:
        if (g_PlayerBrightness == 0) {
            Obj_DispatchIfVisible(obj);
            switch (obj->subtype) {
            case 2:
                info3_SpinDecorWaitC18C(obj);
                break;
            case 5:
                info3_SpinDecorUpdate(obj);
                break;
            case 6:
                info3_SpinDecorWaitC189(obj);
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

/* Object task: 0 = skip straight to 3 if g_EvMillionYearOldWish is set, 1 = animate
   unless a character is selected, 3 = free (Actor_FreeProp). */
void info3_PropTaskFlagC19C(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_EvMillionYearOldWish != 0) {
            obj->state = 3;
        } else {
            obj->state = state + 1;
        }
        break;
    case 1:
        if (g_PlayerBrightness == 0) {
            Obj_DispatchIfVisible(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Object task: 0 = activate (unk0 = 2), 1 = animate unless a character is
   selected, 3 = free (Actor_FreeProp). */
void info3_PropTaskActive(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->active = 2;
        break;
    case 1:
        if (g_PlayerBrightness == 0) {
            Obj_DispatchIfVisible(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 g_InfoNpcIdleAnim[];
extern void *g_MapAnimIdleDown;
extern s32 sp_AreaSpriteModels[];
extern u8 info3_entryDirFlags[];

/* Probably: player setup. Point g_PlayerWork at the state block after the
   object, reset it, pick the variant and facing from progress flags, set the
   default animation and enter state 1 (state 4, substate 5 when
   g_PlayerControlMode is 3). */
void info3_PlayerInitFromMode(Obj *obj) {
    u8 *state;
    u8 *p;
    u8 unused[8]; /* Preserve the original stack frame. */

    /* Pointer-cast stores below keep GCC from moving later global loads
       above them; struct-field accesses keep the remaining order. */
    g_PlayerWork = (u8 *)obj + OBJ_SIZE;
    if (obj->substate == 0) {
        obj->anim = g_InfoNpcIdleAnim;
        Anim_ReloadCountdown(obj);
        state = g_PlayerWork;
#ifndef VERSION_EU
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
#endif
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 0;
        ((ObjViewC2 *)&g_Player)->pantsType = g_EquippedPants;
        g_Player.clut = g_PlayerClutTable[g_PlayerOutfit][0];
        ((ObjViewC2 *)&g_Player)->clut2 = g_PantsClutTable[g_EquippedPants][0];
        p = g_PlayerWork;
        *(u16 *)(p + 0x28) = 0xFFFF;
        *(u16 *)(p + 0x2A) = 0xFFFF;
        *(u16 *)(p + 0x2E) = 0xFFFF;
        p[0] = 0;
        obj->inView = 1;
        obj->drawMode = 1;
        obj->actionFlag = 0;
        *(s16 *)((u8 *)obj + 0xB0) = 0;
        *(s16 *)((u8 *)obj + 0x80) = 0;
        *(s16 *)((u8 *)obj + 0x82) = 0;
        *(s16 *)((u8 *)obj + 0xB2) = 0;
        obj->brightness = 1;
        obj->wallFlags = 0;
        obj->subtype = 0;
#ifndef VERSION_JP
        g_BucketEquipped = 0;
#endif
        if (g_MouseFormActive) {
            obj->subtype = 1;
        }
#ifndef VERSION_JP
        if (g_PsychicFishActive) {
            obj->subtype = 2;
        }
#endif
        obj->dirFlags = info3_entryDirFlags[((GameStateView4A *)&g_GameState)->areaEntry];
        if (((GameStateView4A *)&g_GameState)->areaEntry) {
            obj->dirFlags = 4;
        }
        obj->displayHealth = g_GameState.hudHealth;
        obj->health = g_GameState.hudHealth;
        obj->depth = -8;
        obj->model = sp_AreaSpriteModels[0];
        obj->anim = g_MapAnimIdleDown;
        Anim_ReloadCountdown(obj);
        g_PlayerBrightness = 0;
        obj->substate = 0x63;
        obj->state = 1;
        obj->substate2 = 0;
        obj->dirFlags = 6;
        if (g_GameState.lockMode == 3) {
            obj->state = 4;
            obj->substate = 5;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
    }
}

#ifndef VERSION_JP
s32 rand(void);
extern void *g_MapAnimFidget[];
extern void *g_MapAnimTalk[];
extern void *g_MapAnimCheer[];

/* Idle animation by g_PlayerInteractHit: pick a facing column from unk2E, then start
   animation 0x5A (randomly), 0x5B or 0x5C when it is not already playing,
   and advance the animation. */
void info3_PlayerIdleAnimStep(Obj *obj) {
    s16 column;

    /* One assignment per case: the extra references give column the
       first callee-saved register. */
    switch (obj->dirFlags & 7) {
    case 0:
        column = 1;
        break;
    case 1:
        column = 1;
        break;
    case 2:
        column = 0;
        break;
    case 3:
        column = 1;
        break;
    case 4:
        column = 1;
        break;
    case 5:
        column = 1;
        break;
    case 6:
        column = 2;
        break;
    case 7:
        column = 1;
        break;
    }
    switch (g_PlayerInteractHit) {
    case 1:
    case 5:
        if ((rand() & 0x3F) == 0) {
            *(u16 *)(g_PlayerWork + 0x2C) = 0x5A;
            if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5A) {
                obj->anim = g_MapAnimFidget[column];
                Anim_ReloadCountdown(obj);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
        }
        if (Anim_Tick(obj)) {
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFF;
        }
        break;
    case 2:
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5B;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5B) {
            obj->anim = g_MapAnimTalk[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(obj);
        break;
    case 3:
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5B;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5B) {
            obj->anim = g_MapAnimTalk[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(obj);
        break;
    case 4:
        *(u16 *)(g_PlayerWork + 0x2C) = 0x5C;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x5C) {
            obj->anim = g_MapAnimCheer[column];
            Anim_ReloadCountdown(obj);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(obj);
        break;
    }
}
#endif

extern void *g_MapAnimIdleDownSide, *g_MapAnimIdleSide, *g_MapAnimIdleUpSide, *g_MapAnimIdleUp, *g_MapAnimWalkDown,
    *g_MapAnimWalkDownSide, *g_MapAnimWalkSide, *g_MapAnimWalkUpSide, *g_MapAnimWalkUp, *g_MapAnimRunDown,
    *g_MapAnimRunDownSide, *g_MapAnimRunSide, *g_MapAnimRunUpSide, *g_MapAnimRunUp;

/* Set the animation for mode (0 to 2, others like 0) and the facing
   direction dir & 7, then start it. */
void info3_SetModeDirAnim(Obj *obj, s16 mode, u16 dir) {
    switch (mode) {
    case 0:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 1:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 3:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 5:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 7:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
        break;
    case 1:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 1:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimWalkDown;
            break;
        case 3:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 5:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimWalkUp;
            break;
        case 7:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        }
        break;
    case 2:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimRunSide;
            break;
        case 1:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimRunDown;
            break;
        case 3:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimRunSide;
            break;
        case 5:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimRunUp;
            break;
        case 7:
            obj->anim = g_MapAnimRunUpSide;
            break;
        }
        break;
    default:
        switch (dir & 7) {
        case 0:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 1:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 3:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 5:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 7:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
        break;
    }
    Anim_ReloadCountdown(obj);
}

/* Set the state-block animation id from unk2E (plus 0x10 while the
   button in sp_BtnConfirm is held) and, when it changed, start the matching
   animation for direction unk2E. */
void info3_UpdateDirAnim(Obj *obj) {
    if (g_PadHeld[0] & sp_BtnConfirm) {
        u16 id;

        id = obj->dirFlags + 0x10;
        *(u16 *)(g_PlayerWork + 0x2C) = id;
        if (id == *(u16 *)(g_PlayerWork + 0x2E)) {
            return;
        }
        switch (obj->dirFlags) {
        case 0:
            obj->anim = g_MapAnimRunSide;
            break;
        case 1:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimRunDown;
            break;
        case 3:
            obj->anim = g_MapAnimRunDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimRunSide;
            break;
        case 5:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimRunUp;
            break;
        case 7:
            obj->anim = g_MapAnimRunUpSide;
            break;
        case 8:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 9:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 10:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 11:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 12:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 13:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 14:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 15:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
    } else {
        u16 id;

        id = obj->dirFlags;
        *(u16 *)(g_PlayerWork + 0x2C) = id;
        if (id == *(u16 *)(g_PlayerWork + 0x2E)) {
            return;
        }
        switch (obj->dirFlags) {
        case 0:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 1:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 2:
            obj->anim = g_MapAnimWalkDown;
            break;
        case 3:
            obj->anim = g_MapAnimWalkDownSide;
            break;
        case 4:
            obj->anim = g_MapAnimWalkSide;
            break;
        case 5:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 6:
            obj->anim = g_MapAnimWalkUp;
            break;
        case 7:
            obj->anim = g_MapAnimWalkUpSide;
            break;
        case 8:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 9:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 10:
            obj->anim = g_MapAnimIdleDown;
            break;
        case 11:
            obj->anim = g_MapAnimIdleDownSide;
            break;
        case 12:
            obj->anim = g_MapAnimIdleSide;
            break;
        case 13:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        case 14:
            obj->anim = g_MapAnimIdleUp;
            break;
        case 15:
            obj->anim = g_MapAnimIdleUpSide;
            break;
        }
    }
    Anim_ReloadCountdown(obj);
    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
}

s32 info3_MapResolveSlope();
extern u8 g_EvDigLikeAMole;

/* Controller-driven movement (like info info_PadMove) plus two
   position triggers for cue 0x91 once g_EvMillionYearOldWish is set. */
void info3_PadMove(Obj *obj) {
    if (g_GameplayActive != 0) {
        u8 phase = obj->substate2;

        obj->actionId = 0;
        switch (phase) {
        case 0:
            obj->substate2 = phase + 1;
            /* fall through */
        case 1: {
            u16 direction;
            s32 speed;

            info3_UpdateDirAnim(obj);
            Anim_Tick(obj);
            direction = obj->dirFlags;
            if (direction & 8) {
                obj->moveSpeed = 0;
                obj->workA = 0;
            } else {
                obj->workA = (direction & 7) << 5;
                speed = g_PadHeld[0] & sp_BtnConfirm;
                if (speed == 0) {
                    speed = 0x180;
                } else {
                    speed = 0x280;
                }
                obj->moveSpeed = speed;
            }
            Obj_SetVelocityFromAngle(obj, (s16)obj->workA, obj->moveSpeed);
            Obj_ApplyVelocity(obj);
            if (g_EvMillionYearOldWish != 0 && g_EvDigLikeAMole != 0xFF) {
                if ((u16)(obj->xRef->h.i - 0x546) < 0x64 &&
                    (u16)(obj->y.h.i + 0x2FF) < 0x20) {
                    Audio_InvalidateAndRestart(0x91, 1);
                }
                if ((u16)(obj->xRef->h.i - 0x334) < 0x46 &&
                    (u16)(obj->y.h.i + 0x190) < 0x20) {
                    Audio_InvalidateAndRestart(0x91, 1);
                }
            }
            info3_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
            if (obj->dirFlags & 8) {
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        }
        if (obj->actionId >= 2) {
            obj->actionId = 0;
            obj->substate = 2;
            obj->substate2 = 0;
#ifdef VERSION_JP
        } else if (sp_PadPressed & sp_BtnCancel) {
#else
        } else if (sp_PadPressed & sp_BtnConfirm) {
#endif
            obj->actionId = 1;
            obj->dirFlags |= 8;
        }
    }
}

extern u8 g_EvSomethingsCookin, g_EvWheredTheLightsGo;

/* Event start: 0 = reset movement and face the current direction, 1 = idle;
   while g_ItemUseActive is set, run the action for event g_ActiveItemId (flag
   updates, the descent in state 4, or the timed sequence in state 1). */
void info3_PlayerApplyEvent(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->interactFlag = 0;
        obj->actionFlag = 0;
        obj->eventFlag = 0;
        obj->groundState = 0;
        obj->moveSpeed = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        g_PlayerWork[8] = 0;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        obj->rot = 0;
        OBJ_INVULN_TIMER(obj) = 0;
        obj->timer2 = 0;
        obj->dirFlags |= 8;
        info3_UpdateDirAnim(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        if (g_ItemUseActive == 0) {
            break;
        }
        switch (g_ActiveItemId) {
        case 15:
            g_EvSomethingsCookin = 5;
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        case 17:
            g_EvWheredTheLightsGo = 4;
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
        case 3:
        case 10:
        case 16:
        case 18:
        case 150:
            g_ItemUseActive = 0;
            break;
        case 9:
            g_MushroomEffect = 0;
            g_ItemUseActive = 0;
            break;
        case 154:
            g_FlagYanLunchBoxActive = 0;
            g_ItemUseActive = 0;
            break;
        case 5:
        case 124:
        case 151:
        case 152:
            g_ItemUseActive = 0;
            obj->state = 4;
            obj->substate = 4;
            obj->substate2 = 0;
            obj->substate3 = 1;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
            break;
        case 7:
            g_ItemUseActive = 0;
            obj->state = 4;
            obj->substate = 4;
            obj->substate2 = 0;
            obj->substate3 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
            Inventory_Remove(g_ActiveItemId, 1);
            break;
        case 149:
            Inventory_Remove(g_ActiveItemId, 1);
            Text_AllocObject(0x27, 2);
            Audio_InvalidateAndRestart(0x7D, 1);
            g_ItemUseActive = 0;
            break;
        case 14:
            obj->active = 4;
            obj->interactFlag = 0;
            obj->actionFlag = 0;
            obj->groundState = 1;
            obj->inView = 1;
            obj->eventFlag = 0;
            obj->active = 4;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            *(s16 *)(g_PlayerWork + 0x20) = 0;
            obj->timer = 0x1E;
            /* Pointer-cast stores stay ahead of the flag writes. */
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0x22) = 0;
            g_PlayerControlMode = 3;
            g_InputLocked = 1;
            g_EventLocked = 1;
            obj->substate = 0x30;
            obj->rot = 0;
            obj->state = 1;
            obj->substate2 = 2;
            obj->substate3 = 0;
            break;
        }
        break;
    }
}

extern u8 g_AreaTransitionState;

/* Start the timed animation, play its cue and request a task transition. */
void info3_PlayerAscendTransition(Obj *obj) {
    u8 unused; /* Preserve the original stack frame. */

    switch (obj->substate2) {
    case 0: {
#ifndef VERSION_JP
        u8 *playerState = g_PlayerWork;

        *(s16 *)(playerState + 0x20) = 0;
        *(s16 *)(playerState + 0x2E) = 0xFF;
        info3_UpdateDirAnim(obj);
#else
        *(s16 *)(g_PlayerWork + 0x20) = 0;
#endif
        /* Scalar stores preserve initialization order and all three rotation clears. */
        *(s16 *)((u8 *)obj + 0x20) = 30;
        *(volatile s32 *)&obj->rot = 0;
        OBJ_INVULN_TIMER(obj) = 0;
        *(s16 *)((u8 *)obj + 0x22) = 0;
        *(volatile s32 *)&obj->rot = 0;
        *(s16 *)((u8 *)obj + 0x7C) = 0;
        *(s16 *)((u8 *)obj + 0x7E) = 0;
        g_PlayerControlMode = 3;
        obj->rot = 0;
        Seq_PrepareStage(1);
        goto advance;
    }
    case 1:
        if (obj->substate3 && (sp_FrameCount & 3) == 0) {
            Sound_PlayGetChannel(0x16);
        }
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (--obj->timer <= 0) {
            /* The scalar store keeps the timer reset ahead of the flag write. */
            *(s16 *)((u8 *)obj + 0x20) = 0x3C;
            g_AreaTransitionState = 3;
        advance:
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (obj->timer != 0 && --obj->timer <= 0) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Initialize movement, descend to the target Y and restore control on landing. */
void info3_PlayerDescendLanding(Obj *obj) {
    u8 *state;
    Obj *effect;
    s16 target;

    switch (obj->substate2) {
    case 0:
        obj->active = 4;
        Stage_LoadEntryCoords((u8 *)obj);
        obj->depth = -12;
        /* The pointer and the two animation values use v0 in succession.
           Distinct widths keep GCC from merging the two initializers. */
        {
            register u8 *prev __asm__("v0") = g_PlayerWork;
            obj->rot = 0;
            prev[8] = 0;
            state = g_PlayerWork;
            *(u16 *)(prev + 0x20) = 0;
        }
        *(u16 *)(state + 0x2E) = 0xFFFF;
        *(u16 *)(state + 0x28) = 0xFFFF;
        *(u16 *)(state + 0x2A) = 0xFFFF;
        obj->interactFlag = 0;
        obj->actionFlag = 0;
        obj->groundState = 2;
        obj->actionId = 0;
        obj->eventFlag = 0;
        obj->moveSpeed = 0;
        obj->velX2 = 0;
        obj->velY2 = 0x1000;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        obj->inView = 1;
        state = g_PlayerWork;
        {
            register u16 facing __asm__("v0") = 14;
            obj->dirFlags = facing;
        }
        {
            register s32 animation __asm__("v0") = 14;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->rot = 0;
            obj->timer2 = 0;
            *(u16 *)(state + 0x2C) = animation;
        }
        info3_UpdateDirAnim(obj);
        g_EventLocked = 1;
        g_InputLocked = 1;
        obj->substate2++;
        if (g_TransitionEventFlag) {
            effect = Actor_AllocEnemy();
            if (effect) {
                effect->active = 2;
                effect->type = OBJ_ENEMY_TRANSITION_ROUTER;
                effect->subtype = 1;
            }
            obj->substate2 = 3;
        }
        break;
    case 1:
        Anim_Tick(obj);
        g_PlayerWork[8] = 1;
        obj->contactState = 0;
        obj->slopeAngle = 0;
        obj->workA = 0;
        obj->velY2 -= 0x3000;
        if (obj->velY2 < 0x200) {
            obj->velY2 = 0x200;
        }
        Obj_ApplyVelY2(obj);
#ifdef VERSION_JP
        target = *(s16 *)((u8 *)obj + 0xE2);
#else
        target = *(s16 *)((u8 *)obj + 0xF2);
#endif
        if (obj->y.h.i >= target) {
            obj->y.h.i = target;
            Sound_Play2(0x1C, 0x7F);
            obj->substate2++;
        }
        break;
    case 2:
        obj->active = 1;
#ifndef VERSION_JP
        obj->depth = -8;
#endif
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        g_GameplayActive = 1;
        g_PlayerControlMode = 0;
        g_EventLocked = 0;
        g_InputLocked = 0;
        break;
    }
}

/* Advance the timed object sequence and request the task transition. */
void info3_PlayerTimedTransition(Obj *obj) {
    /* Preserve the original local stack space. */
    u8 unused;

    switch (obj->substate2) {
    case 0: {
        u8 state;

        obj->active = 4;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        state = obj->substate2;
        /* Keep both rotation clears emitted by the original. */
        *(volatile s32 *)&obj->rot = 0;
        OBJ_INVULN_TIMER(obj) = 0;
        obj->timer = 0x1E;
        obj->timer2 = 0;
        *(volatile s32 *)&obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->substate2 = state + 1;
        break;
    }
    case 1:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (--obj->timer <= 0) {
            /* The scalar store keeps the timer reset ahead of the flag write. */
            *(s16 *)((u8 *)obj + 0x20) = 0x3C;
            g_AreaTransitionState = 3;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 0x100;
        obj->velY2 -= 0x30;
        if (obj->timer != 0 && --obj->timer <= 0) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences info3_PlayerAscendTransition / info3_PlayerDescendLanding, 6 = set unk1. */
void info3_PlayerDispatchMode(Obj *obj) {
    switch (obj->substate) {
    case 0:
#ifdef VERSION_JP
        Anim_Tick(obj);
#else
        if (g_PlayerInteractHit != 0) {
            info3_PlayerIdleAnimStep(obj);
            break;
        }
        if (obj->active == 5) {
            Anim_Tick(obj);
            break;
        }
        *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
        info3_UpdateDirAnim(obj);
#endif
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info3_UpdateDirAnim(obj);
            obj->contactState = 1;
            obj->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(obj);
            if (--obj->timer <= 0) {
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags &= 7;
            info3_UpdateDirAnim(obj);
            obj->contactState = 1;
            obj->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(obj);
            {
                u16 dir = obj->dirFlags;

                obj->workA = (dir & 7) << 5;
                Obj_SetVelocityFromAngle2(obj, (dir & 7) << 5, obj->moveSpeed);
            }
            Obj_ApplyVelocity(obj);
            info3_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
            if (--obj->timer <= 0) {
                obj->contactState = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 3:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info3_UpdateDirAnim(obj);
            obj->substate2++;
#ifdef VERSION_JP
            break;
#else
            /* fall through */
        case 1:
            if (g_PlayerInteractHit != 0) {
                info3_PlayerIdleAnimStep(obj);
            } else {
                info3_UpdateDirAnim(obj);
            }
            break;
#endif
        }
        break;
    case 4:
        info3_PlayerAscendTransition(obj);
        break;
    case 5:
        info3_PlayerDescendLanding(obj);
        break;
    case 6:
        obj->inView = 1;
        break;
    case 7:
        break;
    }
}

typedef struct {
    s16 left, top, right, bottom;
} ContactRect;

extern ContactRect info3_contactRects[];

/* Update player movement and select the first contact rectangle containing the player. */
void info3_PlayerRectTriggerCheck(Obj *obj) {
    ContactRect *base, *rect;
    s16 i;
    s16 x, *y;
    u16 delta;
    s16 size, sentinel;

    OBJ_USED_ITEM_ID(obj) = 0;
    switch (obj->substate) {
    case 0:
        g_GameState.lockMode = 1;
        {
            volatile u16 *pad;
            u16 f;

            pad = g_PadHeld;
            f = obj->dirFlags & 7;
            obj->dirFlags = f;
#ifdef VERSION_JP
            if (*pad & 0x1000) {
                if (*pad & 0x2000) {
                    obj->dirFlags = 1;
                } else if (*pad & 0x8000) {
                    obj->dirFlags = 3;
                } else {
                    obj->dirFlags = 2;
                }
            } else if (*pad & 0x4000) {
                if (*pad & 0x2000) {
                    obj->dirFlags = 7;
                } else if (*pad & 0x8000) {
                    obj->dirFlags = 5;
                } else {
                    obj->dirFlags = 6;
                }
            } else if (*pad & 0x8000) {
                obj->dirFlags = 4;
            } else if (*pad & 0x2000) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = f | 8;
            }
#else
            if (*pad & 0x10) {
                if (*pad & 0x20) {
                    obj->dirFlags = 1;
                } else if (*pad & 0x80) {
                    obj->dirFlags = 3;
                } else {
                    obj->dirFlags = 2;
                }
            } else if (*pad & 0x40) {
                if (*pad & 0x20) {
                    obj->dirFlags = 7;
                } else if (*pad & 0x80) {
                    obj->dirFlags = 5;
                } else {
                    obj->dirFlags = 6;
                }
            } else if (*pad & 0x80) {
                obj->dirFlags = 4;
            } else if (*pad & 0x20) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = f | 8;
            }
#endif
        }
        if (g_GameplayActive) {
            u8 step = obj->substate2;

            obj->actionId = 0;
            switch (step) {
            case 0:
                obj->substate2 = step + 1;
                /* fall through */
            case 1:
#ifndef VERSION_JP
                if (g_PlayerInteractHit) {
                    info3_PlayerIdleAnimStep(obj);
                } else
#endif
                {
                    info3_UpdateDirAnim(obj);
                    Anim_Tick(obj);
                }
                if (!(obj->dirFlags & 8)) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
                break;
            }
            if (obj->actionId >= 2) {
                obj->actionId = 0;
                obj->substate = 2;
                obj->substate2 = 0;
#ifdef VERSION_JP
            } else if (sp_PadPressed & sp_BtnCancel) {
#else
            } else if (sp_PadPressed & sp_BtnConfirm) {
#endif
                obj->actionId = 1;
                obj->dirFlags |= 8;
            }
        }
        break;
    case 1:
        g_GameState.lockMode = 1;
        {
            volatile u16 *pad;
            u16 f;

            pad = g_PadHeld;
            f = obj->dirFlags & 7;
            obj->dirFlags = f;
#ifdef VERSION_JP
            if (*pad & 0x1000) {
                if (*pad & 0x2000) {
                    obj->dirFlags = 1;
                } else if (*pad & 0x8000) {
                    obj->dirFlags = 3;
                } else {
                    obj->dirFlags = 2;
                }
            } else if (*pad & 0x4000) {
                if (*pad & 0x2000) {
                    obj->dirFlags = 7;
                } else if (*pad & 0x8000) {
                    obj->dirFlags = 5;
                } else {
                    obj->dirFlags = 6;
                }
            } else if (*pad & 0x8000) {
                obj->dirFlags = 4;
            } else if (*pad & 0x2000) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = f | 8;
            }
#else
            if (*pad & 0x10) {
                if (*pad & 0x20) {
                    obj->dirFlags = 1;
                } else if (*pad & 0x80) {
                    obj->dirFlags = 3;
                } else {
                    obj->dirFlags = 2;
                }
            } else if (*pad & 0x40) {
                if (*pad & 0x20) {
                    obj->dirFlags = 7;
                } else if (*pad & 0x80) {
                    obj->dirFlags = 5;
                } else {
                    obj->dirFlags = 6;
                }
            } else if (*pad & 0x80) {
                obj->dirFlags = 4;
            } else if (*pad & 0x20) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = f | 8;
            }
#endif
        }
        info3_PadMove(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->dirFlags |= 8;
            info3_UpdateDirAnim(obj);
            obj->substate2++;
            break;
#ifndef VERSION_JP
        case 1:
            if (g_PlayerInteractHit) {
                info3_PlayerIdleAnimStep(obj);
            } else {
                info3_UpdateDirAnim(obj);
                Anim_Tick(obj);
            }
            break;
#endif
        }
        break;
    case 0x30:
        info3_PlayerApplyEvent(obj);
        break;
    case 99:
        obj->actionId = 0;
        switch (obj->substate2) {
        case 0:
            *(u16 *)(g_PlayerWork + 0x2C) = obj->dirFlags |= 8;
            info3_UpdateDirAnim(obj);
            obj->substate2++;
#ifdef VERSION_JP
            break;
#else
            /* fall through */
        case 1:
            if (g_PlayerInteractHit) {
                info3_PlayerIdleAnimStep(obj);
            } else {
                info3_UpdateDirAnim(obj);
            }
            break;
#endif
        }
        if (!g_AreaTransitionState) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            g_GameplayActive = 1;
        }
        break;
    }
    info3_MapCellFlag(obj, obj->xRef->h.i, obj->y.h.i);
    if (obj->onFlaggedCell) {
        rect = info3_contactRects;
        i = 0;
        if (rect->left == 255) {
            return;
        }
        y = &g_PlayerY;
        base = rect;
        x = g_PlayerXRef[1];
        /* Keep the sentinel in a register across the loop. */
        sentinel = 255;
        /* A goto loop keeps the small frame. Unsigned deltas reject points below each minimum. */
    check:
        delta = x - rect->left;
        size = rect->right - rect->left;
        if (delta <= size) {
            delta = *y - rect->top;
            size = rect->bottom - rect->top;
            if (delta <= size) {
                goto found;
            }
        }
        /* Integer addition keeps the byte offset before the base in the address calculation. */
        rect = (ContactRect *)(++i * sizeof(*rect) + (u32)base);
        if (rect->left != sentinel) {
            goto check;
        }
        return;
    found:
        obj->brightness = i + 1;
    } else {
        obj->brightness = 0;
    }
}

void Pad_AnalogToButtons(void);
extern u16 sp_PadPrev;
extern u8 g_RawPadBuf[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range g_PlayerControlMode, run the state (0 = setup,
   1 = info3_PlayerRectTriggerCheck, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void info3_PlayerTask(Obj *obj) {
#ifndef VERSION_JP
    u16 pad[4];
    u16 pressed, released;

    /* Keep the short copy as a call when GCC recognizes memcpy. */
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy(pad, (u16 *)g_PadHeld, 8);
    }
    pressed = sp_PadPressed;
    released = sp_PadPrev;
#endif
    if (obj->subtype == 1) {
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
    }
    if (obj->subtype == 2) {
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
    }
    {
        s8 *mode = &g_PlayerControlMode;

        if (*mode >= 5) {
            *mode = 0;
        } else if (*mode < 3) {
            *mode = 0;
        }
    }
#ifndef VERSION_JP
    if (g_RawPadBuf[0] == 0 && g_DualShockPads == 7) {
        Pad_AnalogToButtons();
    }
#endif
    switch (obj->state) {
    case 0:
        info3_PlayerInitFromMode(obj);
        break;
    case 1:
        info3_PlayerRectTriggerCheck(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 4:
        info3_PlayerDispatchMode(obj);
        break;
    case 3:
        break;
    }
    /* Pointer reads keep each load after the previous camera store. */
    sp_CameraX = (*(s16 **)((u8 *)obj + 0x40))[1];
    sp_CameraY = *(s16 *)((u8 *)obj + 0x16);
    sp_CameraZ = (*(s16 **)((u8 *)obj + 0x44))[1];
#ifndef VERSION_JP
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy((u16 *)g_PadHeld, pad, 8);
    }
    sp_PadPressed = pressed;
    sp_PadPrev = released;
#endif
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} Info3PolyFT4;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u8 w, h;
    u16 uv3;
    u8 x, y;
} Info3SprPart;

#define INFO3_ROT_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Project the rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. */
void info3_DrawRotatedPortraitParts(Obj *obj) {
    /* Scratchpad staging addresses match the original local layout. */
    GteSVec *sv = (GteSVec *)0x1F800028;
    s32 *sxy = (s32 *)0x1F800030;
    s16 *px = (s16 *)0x1F80003C;
    s16 *py = (s16 *)0x1F80003E;
    s16 *pZero = (s16 *)0x1F800040;
    s16 *screenX = (s16 *)0x1F800042;
    s16 *screenY = (s16 *)0x1F800044;
    u16 *frameIdx = (u16 *)0x1F800046;
    u16 *angle = (u16 *)0x1F800048;
    u16 *back = (u16 *)0x1F80004A;
    u16 *count = (u16 *)0x1F80004C;
    Info3PolyFT4 *poly = (Info3PolyFT4 *)0x1F800000;
    s32 otz;
    s32 xy;
    s16 *frame;
    Info3SprPart *part;

    gte_SetRotMatrix(&sp_ViewCam.mat);
    gte_SetTransMatrix(&sp_ViewCam.mat);
    sv->x = obj->x.h.i;
    sv->y = obj->y.h.i;
    sv->z = obj->z.h.i;
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(&otz);

    xy = *sxy;
    *screenX = xy;
    *screenY = xy >> 16;

    *frameIdx = *(u16 *)obj->anim;
    frame = (s16 *)obj->model + (*frameIdx * 2);
    /* Volatile read reloads obj->unk3C for the part pointer calculation. */
    part = (Info3SprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    if (((u16 *)(g_PlayerWork + 0x28))[sp_CurBufIdx] != *frameIdx) {
        Portrait_Load((u8 *)obj);
    }

    *angle = (u8)obj->rot;
    *back = (obj->rot + 0x80) & 0xFF;

    do {
        Info3PolyFT4 *dst;

        *px = (s8)part->x;
        *py = (s8)part->y;
        poly->code = 0x2D;
        poly->u0 = part->u0 + (sp_CurBufIdx << 6) + 4;
        poly->v0 = part->v0 + 4;
        poly->u1 = poly->u0 + part->w;
        poly->v1 = poly->v0;
        poly->u2 = poly->u0;
        poly->v2 = poly->v0 + part->h;
        poly->u3 = poly->u0 + part->w;
        poly->v3 = poly->v0 + part->h;
        *pZero = 0;
        *(s16 *)(g_PlayerWork + 0x18) = *screenX;
        *(s16 *)(g_PlayerWork + 0x1A) = *screenY;
        poly->tpage = obj->tpage;
        if (*count & 2) {
            poly->clut = obj->clut;
        } else {
            poly->clut = obj->clut2;
        }
        if ((obj->dirFlags & 7) >= 3 && (obj->dirFlags & 7) <= 5) {
            *px = -(*px + part->w);
            poly->x1 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y1 = INFO3_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x0 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y0 = INFO3_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x3 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y3 = INFO3_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x2 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y2 = INFO3_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        } else {
            poly->x0 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, -*px, -*py, *back, 192);
            poly->y0 = INFO3_ROT_PROJECT(*screenY, g_SinTable, -*px, -*py, *back, 192);
            poly->x1 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), -*py, *angle, 64);
            poly->y1 = INFO3_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), -*py, *angle, 64);
            poly->x2 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, -*px, (*py + part->h), *back, 64);
            poly->y2 = INFO3_ROT_PROJECT(*screenY, g_SinTable, -*px, (*py + part->h), *back, 64);
            poly->x3 = INFO3_ROT_PROJECT(*screenX, g_CosTable256, (*px + part->w), (*py + part->h), *angle, 192);
            poly->y3 = INFO3_ROT_PROJECT(*screenY, g_SinTable, (*px + part->w), (*py + part->h), *angle, 192);
        }
        dst = (Info3PolyFT4 *)sp_NextPrim;
        *dst = *poly;
        Gfx_AddPrimAtOffsetZ(&dst->tag, sp_CurFrameBuffer + 0x10, otz, obj->depth, 0x09000000);
        sp_NextPrim += sizeof(Info3PolyFT4);
        part++;
    } while (--*count != 0);
}

#undef INFO3_ROT_PROJECT

/* Project the object's sprite parts via GTE and emit POLY_FT4 primitives. */
void info3_DrawSpriteParts(Obj *obj) {
    /* Scratchpad staging addresses match the original local layout. */
    GteSVec *sv = (GteSVec *)0x1F800048;
    Info3PolyFT4 *poly = (Info3PolyFT4 *)0x1F800050;
    s32 *count = (s32 *)0x1F800078;
    s32 *sxy = (s32 *)0x1F80007C;
    u32 *otTmp = (u32 *)0x1F800080;
    s32 *otz = (s32 *)0x1F800084;
    u32 *primLen = (u32 *)0x1F800088;
    u16 *frameIdx = (u16 *)0x1F80008C;
    s16 *frame;
    Info3SprPart *part;
    u8 col;

    if (obj->brightness == 0) {
        return;
    }

    gte_SetRotMatrix(&sp_ViewCam.mat);
    gte_SetTransMatrix(&sp_ViewCam.mat);
    sv->x = obj->x.h.i;
    sv->y = obj->y.h.i;
    sv->z = obj->z.h.i;
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(otz);

    *frameIdx = *(u16 *)obj->anim;
    frame = (s16 *)obj->model + (*frameIdx * 2);
    /* Volatile read reloads obj->unk3C for the part pointer calculation. */
    part = (Info3SprPart *)(*(volatile s32 *)&obj->model + frame[1]);
    *count = frame[0];
    *primLen = 0x09000000;
    col = obj->brightness;

    do {
        poly->code = 0x2C;
        poly->r0 = col;
        poly->g0 = col;
        poly->b0 = col;
        *(u32 *)&poly->u0 = *(u32 *)&part->u0;
        *(u32 *)&poly->u1 = *(u32 *)&part->uv1;
        *(u16 *)&poly->u2 = part->uv2;
        *(u16 *)&poly->u3 = part->uv3;

        switch (obj->dispatchList & 0x7F) {
        case 2:
        case 9:
            poly->code |= 2;
            if (obj->dirFlags == 2) {
                poly->x0 = (s8)part->x + *sxy;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 + part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            } else {
                poly->x0 = *sxy - (s8)part->x;
                poly->y0 = (s8)part->y + (*sxy >> 16);
                poly->x1 = poly->x0 - part->w;
                poly->y1 = poly->y0;
                poly->x2 = poly->x0;
            }
            poly->y2 = poly->y0 + part->h;
            poly->x3 = poly->x1;
            poly->y3 = poly->y2;
            poly->tpage = obj->tpage + part->tpage;
            if (obj->renderFlags != 0) {
                poly->clut = obj->clut;
            }
            break;
        case 3:
            poly->x0 = (s8)part->x + *sxy;
            poly->y0 = (s8)part->y + (*sxy >> 16);
            poly->x1 = poly->x0 + part->w;
            poly->y1 = poly->y0;
            poly->x2 = poly->x0;
            poly->y2 = poly->y0 + part->h;
            poly->x3 = poly->x1;
            poly->y3 = poly->y2;
            poly->tpage = obj->tpage + part->tpage;
            poly->clut = obj->clut;
            break;
        }

        if (((u16)poly->y0 <= 240 || (u16)poly->y1 <= 240 ||
             (u16)poly->y2 <= 240 || (u16)poly->y3 <= 240) &&
            ((u16)poly->x0 <= 320 || (u16)poly->x1 <= 320 ||
             (u16)poly->x2 <= 320 || (u16)poly->x3 <= 320)) {
            Info3PolyFT4 *dst = (Info3PolyFT4 *)sp_NextPrim;
            u32 *ot;

            *dst = *poly;
            /* Keep *otz and sp_CurFrameBuffer sharing v0 and keep zoff separate so GCC preserves the retail OT schedule. */
            {
                register s32 z __asm__("v0") = *otz;
                register u8 *fb __asm__("v0");
                u32 *zoff = (u32 *)((z << 2) - 0x10);
                fb = sp_CurFrameBuffer;
                ot = (u32 *)((u32)zoff + (u32)((u32 *)(fb + 0x10) + obj->depth));
            }
            *otTmp = *ot;
            *ot = (u32)dst;
            *otTmp |= *primLen;
            dst->tag = *otTmp;
            sp_NextPrim += sizeof(Info3PolyFT4);
        }
        part++;
    } while (--*count != 0);
}

extern Obj **sp_ObjList2;

/* The shift keeps the stack base first in the address calculation.
   The swap uses normal indexing to get the opposite order. */
#define ORDER_ENTRY(n) (*(Obj **)((u32)list + ((n) << 2)))

/* Sort eligible actors by descending Y and place each child one layer above its parent. */
void info3_SortActorsByY(void) {
    /* The final pass relies on a null slot after the actors. */
    Obj *list[64];
    Obj **slot;
    Obj *temp;
    s16 count, left;
    s16 i, j, best;
    s16 y, candidate;

    for (i = 0; i < 64; i++) {
        ORDER_ENTRY(i) = NULL;
    }
    i = 0;
    count = sp_ObjList2Count;
    left = count;
    slot = sp_ObjList2;
    while (left) {
        Obj *item = *slot++;

        left--;
        if (item->type != 0x44 && item->type != 0x45 && item->type != 0x4C) {
            count--;
        } else if (item->depthLayer) {
            switch (item->depthLayer) {
            case 1:
                item->depth = -12;
                break;
            case 2:
                item->depth = -1;
                break;
            }
            count--;
        } else {
            ORDER_ENTRY(i++) = item;
        }
    }
    if (g_PlayerControlMode != 3) {
        count++;
        ORDER_ENTRY(i) = &g_Player;
    }
    for (j = 0; j < count; j++) {
        best = j;
        y = ORDER_ENTRY(j)->y.h.i;
        for (i = j; i < count; i++) {
            Obj *item = ORDER_ENTRY(i);

            candidate = item->y.h.i;
            /* Candidate first keeps the height load before the comparison setup. */
            if (candidate > y) {
                best = i;
                y = candidate;
            }
        }
        temp = list[j];
        list[j] = list[best];
        list[best] = temp;
    }
    for (i = 0; ORDER_ENTRY(i); i++) {
        Obj *item = ORDER_ENTRY(i);

        item->depth = i - 10;
        if (item->child) {
            item->child->depth = i - 9;
        }
    }
    if (g_PlayerControlMode == 3) {
        g_Player.depth = -12;
    }
}

#undef ORDER_ENTRY

extern u16 *sp_MapViewHeader;

/* Map task: 0 = read the map header and 40 KB of cell flags into
   0x80124000, 1 = idle, 2 = advance, 3 = free. */
void info3_MapTask(Obj *obj) {
    u8 state = obj->state;
    u16 *hdr;
    u8 *src;
    s32 i;

    switch (state) {
    case 0:
        hdr = sp_MapViewHeader;
        g_MapView.w = hdr[0];
        g_MapView.h = hdr[1];
        g_MapView.w4 = hdr[0] >> 2;
        info3_mapCellFlags = (u8 *)0x80124000; /* fixed map-flag buffer, no symbol in the original */
        g_MapView.h4 = hdr[1] >> 2;
        src = (u8 *)(hdr + 2);
        for (i = 0; i < 0x9FF0; i++) {
            info3_mapCellFlags[i] = *src++;
        }
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

/* Separate overlapping objects and stop the search on a facing contact. */
void info3_SeparateOverlappingObjs(Obj *player, Obj *obj) {
    u16 offset;
    s16 dx, dy, x, y, width, height;

    dx = player->x.h.i - obj->x.h.i;
    x = obj->boxHalfW + player->boxHalfW;
    if ((u16)(dx + x) > obj->boxW + player->boxW) {
        return;
    }
    if (obj->groundState == 1) {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->boxHalfH + player->boxHalfH + 8;
        offset = dy + y;
        if (offset > player->boxH + obj->boxH + 16) {
            return;
        }
    } else {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->boxHalfH + player->boxHalfH;
        offset = dy + y;
        if (offset > player->boxH + obj->boxH) {
            return;
        }
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (obj->boxW - obj->boxHalfW) + (player->boxW - player->boxHalfW);
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = height = (obj->boxH - obj->boxHalfH) + (player->boxH - player->boxHalfH);
    }
    if (obj->groundState == 1 || width - dx < height - dy) {
        player->x.h.i = obj->x.h.i + x;
        if (x < 0) {
            player->hitFlag = 1;
            obj->hitFlag = 3;
        } else {
            player->hitFlag = 3;
            obj->hitFlag = 1;
        }
    } else if (y <= 0) {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->hitFlag = 4;
        obj->hitFlag = 2;
#ifndef VERSION_JP
        if (obj->type == 0x45) {
            obj->depth = -12;
        }
#endif
    } else {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->hitFlag = 2;
        obj->hitFlag = 4;
#ifndef VERSION_JP
        if (obj->type == 0x45) {
            obj->depth = -3;
        }
#endif
    }
    if (!(obj->active & 2) && player->actionId == 1 &&
        player->hitFlag == ((player->dirFlags & 7) >> 1) + 1) {
        player->actionId = 2;
        obj->onFlaggedCell = 1;
        player->parent = obj;
        sp_ScanCount = 0;
    }
}

extern u8 sp_ContactFlag, g_PlayerHitFlag;
extern s16 *g_PlayerAnim;
extern s16 info3_areaBounds[][4];

/* Load the player bounds and process active contacts from the collision queue. */
void info3_CheckPlayerContacts(void) {
#ifndef VERSION_JP
    if (!sp_ContactFlag)
#endif
    {
        s16 *bounds = info3_areaBounds[g_PlayerAnim[1]];
        Obj *player = &g_Player;

        g_PlayerBoxHalfW = *bounds++;
        g_PlayerBoxW = *bounds++;
        g_PlayerBoxHalfH = *bounds++;
        g_PlayerBoxH = *bounds;

        if (!g_EventLocked) {
            s32 active = player->active;
            if (active < 4 && active && g_GameplayActive) {
                Obj **entry = sp_ObjList2;

                g_PlayerHitFlag = 0;
                sp_ScanCount = sp_ObjList2Count;
                while (sp_ScanCount != 0) {
                    Obj *other = *entry++;
                    u8 type;

                    --sp_ScanCount;
                    if (other->active & 1) {
                        type = other->type;
                        switch (type) {
                        case 0x44:
                        case 0x45:
                        case 0x4C:
                            info3_SeparateOverlappingObjs(player, other);
                            break;
                        }
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void info3_PushOutOfCell(Obj *obj, s16 x, s16 y, s16 flags) {
    s16 nextX = x;
    s16 nextY = y;
    s16 dx = x & 7;
    s16 dy = y & 7;
    s16 quadrant = dx >= 4;

    if (dy >= 4) {
        quadrant |= 2;
    }
    /* Narrow the adjusted coordinates before subtracting the cell offsets. */
    switch (quadrant) {
    case 0:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 1:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    case 2:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 3:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    }
    sp_ProjXY = nextX;
    sp_ProjZ = nextY;
}
