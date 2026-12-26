#include "common.h"

extern u8 *g_StageMapScripts[];
extern u8 g_EvWheredTheLightsGo, g_ScreenFadeAlpha;
extern volatile u8 g_AreaTransitionState;

/* Load the area color and advance the fade in steps of eight. */
void x02_AreaFade(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 *color = g_StageMapScripts[g_Stage] + g_Area * 4;
        u8 r = *color++;
        u8 g = color[0];
        u8 b = color[1];

        /* Separate writes here avoid keeping the mode address across the color copy. */
        g_AreaTransitionState = 1;
        g_ScreenFadeAlpha = 0;
        g_BgColorR0 = r;
        g_BgColorG0 = g;
        g_BgColorB0 = b;
        g_BgColorR1 = r;
        g_BgColorG1 = g;
        g_BgColorB1 = b;
        obj->state++;
        switch (g_EvWheredTheLightsGo) {
        case 1:
        case 2:
        case 3:
            g_AreaTransitionState = 16;
            g_ScreenFadeAlpha = 192;
            obj->state = 5;
            break;
        }
        break;
    }
    case 1:
        g_GameState.areaTransitionState = 2;
        if ((g_ScreenFadeAlpha += 8) == 0) {
            g_GameState.areaTransitionState = 0;
            obj->state++;
        }
        break;
    case 2:
        if (g_GameState.areaTransitionState == 3) {
            g_GameState.areaTransitionState = 2;
            g_ScreenFadeAlpha = -g_ScreenFadeAlpha;
            obj->state++;
        }
        break;
    case 3:
        g_GameState.areaTransitionState = 2;
        if ((g_ScreenFadeAlpha -= 8) == 0) {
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
    case 5:
        if (g_GameState.areaTransitionState == 3) {
            g_GameState.areaTransitionState = 2;
            g_ScreenFadeAlpha = -g_ScreenFadeAlpha;
            obj->state = 3;
        } else if (g_EvWheredTheLightsGo == 0xFF) {
            obj->state = 1;
        }
        break;
    }
}

extern u8 g_FlagFlowerGardenReady;
extern void Obj_SpawnVelMode0(s16, s16, s32);

/* Spawn object 0x5F when the progress and event flags allow it. */
#ifdef VERSION_JP
void x02_SpawnGoldFlowerIfReady(Obj *obj) {
    SPos pos;
    s8 spawned = 0;

    if ((u32)g_GameState.adventurePoints >= g_NextVitalityAP && g_EvPlantFlowerGarden && !g_FlagFlowerGardenReady) {
        pos.x = 0xB0;
        pos.y = -0x38;
        pos.z = 0;
        Obj_SpawnVelMode0(0x5F, 0, (s32)&pos);
        spawned = 1;
    }
    if (!spawned) {
        obj->state = 2;
    }
}
#else
void x02_SpawnGoldFlowerIfReady(void) {
    SPos pos;

    if ((u32)g_GameState.adventurePoints >= g_NextVitalityAP && g_EvPlantFlowerGarden && !g_FlagFlowerGardenReady) {
        pos.x = 0xB0;
        pos.y = -0x38;
        pos.z = 0;
        Obj_SpawnVelMode0(0x5F, 0, (s32)&pos);
    }
}
#endif


/* Lock player control for the progress event, then restore it after the timer. */
void x02_LockPlayerCtrlProgEvent(Obj *obj) {
    u8 unused[12]; /* Preserve the original stack frame. */

    switch (obj->substate2) {
    case 0: {
        u8 progress;

        if (!g_GameplayActive) {
            break;
        }
        progress = g_EvPlantFlowerGarden;
        if (!progress || progress == 0xFF || (u32)g_GameState.adventurePoints < g_NextVitalityAP) {
            break;
        }
        g_InputLocked = 1;
        g_GameState.eventLock = 1;
        g_PlayerControlMode = 2;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->substate2++;
        break;
    }
    case 1:
        obj->clut = 200;
        Audio_InvalidateAndRestart(0x27, 0);
        obj->substate2++;
        break;
    case 2:
        if (--obj->clut <= 0) {
            u16 layer;

            g_InputLocked = 0;
            g_GameState.eventLock = 0;
            g_PlayerMoveSpeed = 0;
            layer = *(u16 *)((u8 *)obj + 0x24);
            sp_FadeLevel = 0;
            obj->depth = layer;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Set the object's state to 3. */
void x02_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Manage the progress object through spawning, updating, and removal. */
void x02_ManageProgObjSpawnUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        {
            SPos pos;
#ifdef VERSION_JP
            s8 spawned = 0;

            if ((u32)g_GameState.adventurePoints >= g_NextVitalityAP && g_EvPlantFlowerGarden && !g_FlagFlowerGardenReady) {
                pos.x = 0xB0;
                pos.y = -0x38;
                pos.z = 0;
                Obj_SpawnVelMode0(0x5F, 0, (s32)&pos);
                spawned = 1;
            }
            if (!spawned) {
                obj->state = 2;
            }
#else
            if ((u32)g_GameState.adventurePoints >= g_NextVitalityAP && g_EvPlantFlowerGarden && !g_FlagFlowerGardenReady) {
                pos.x = 0xB0;
                pos.y = -0x38;
                pos.z = 0;
                Obj_SpawnVelMode0(0x5F, 0, (s32)&pos);
            }
#endif
        }
        obj->state++;
        break;
    case 1:
        x02_LockPlayerCtrlProgEvent(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

typedef struct {
    s16 x, y, z, subtype;
} X02SpriteRecord;

extern SpawnRecord x02_spawnListA[], x02_spawnListB[];
extern X02SpriteRecord x02_spriteRecords[];

/* Spawn three object groups and adjust their heights according to progress. */
void x02_SpawnThreeObjGroupsAdjust(Obj *parent) {
    SpawnRecord *entry;
    Obj *obj;
    X02SpriteRecord *sprite;
    s16 i;

    for (i = 0; (entry = &x02_spawnListA[i])->flags != 0xFF; i++) {
        obj = Actor_AllocEnemy();

        if (obj) {
            obj->active = 3;
            if (obj->subtype) {
                obj->active = 2;
            }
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
            g_ScriptObjSlots[i] = obj;
            obj->parent = parent;
            if (i == 0 && g_EvilPigsDefeated != 0x7F) {
                obj->state = 2;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (!g_X02SwitchFlags[i]) {
            obj = g_ScriptObjSlots[i + 2];
            obj->y.h.i -= 320;
        }
    }
    if (g_EvSevenFriends == 0xFF) {
        for (i = 0; i < 6; i++) {
            obj = g_ScriptObjSlots[i + 2];
            obj->y.h.i -= 320;
        }
    }
    if (!g_EvSevenFriends) {
        for (i = 0; (entry = &x02_spawnListB[i])->flags != 0xFF; i++) {
            obj = Actor_AllocEnemy();

            if (obj) {
                obj->active = 2;
                obj->type = OBJ_ENEMY_X02_DELAYED_ACTOR;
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
                g_ScriptObjSlots[i + 40] = obj;
                obj->parent = parent;
                switch (i) {
                case 0:
                    if (!(g_EvilPigsDefeated & 1)) {
                        obj->y.h.i -= 240;
                    }
                    break;
                case 1:
                    if (!(g_EvilPigsDefeated & 2)) {
                        obj->y.h.i -= 300;
                    }
                    break;
                case 2:
                    if (!(g_EvilPigsDefeated & 4)) {
#ifdef VERSION_EU
                        obj->y.h.i -= 320;
#else
                        obj->y.h.i -= 300;
#endif
                    }
                    break;
                case 3:
                    if (!(g_EvilPigsDefeated & 8)) {
                        obj->y.h.i -= 300;
                    }
                    break;
                case 4:
                    if (!(g_EvilPigsDefeated & 16)) {
#ifdef VERSION_EU
                        obj->y.h.i -= 320;
#else
                        obj->y.h.i -= 300;
#endif
                    }
                    break;
                case 5:
                    if (!(g_EvilPigsDefeated & 64)) {
                        obj->y.h.i -= 300;
                    }
                    break;
                case 6:
                    if (!(g_EvilPigsDefeated & 32)) {
                        obj->y.h.i -= 300;
                    }
                    break;
                }
            }
        }
    }
    for (i = 0; (sprite = &x02_spriteRecords[i])->x != 0xFF; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_X02_PROG_SPRITE;
            obj->subtype = sprite->subtype;
            obj->variant = 0;
            obj->depthLayer = 0;
            g_ScriptObjSlots[i + 20] = obj;
            obj->x.h.i = sprite->x;
            obj->y.h.i = sprite->y;
            obj->z.h.i = sprite->z;
        }
    }
}
