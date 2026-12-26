#include "common.h"

typedef struct {
    s16 command;
    s16 argument;
} X06Command;

extern X06Command *x06_motionCommands[];
extern void *x06_actorAnimsB[];
extern u8 g_MoveTableBounceA[];
s32 x06_ClassifyThreshold(void);

/* Choose the result script and advance its dialogue and player-control commands. */
void x06_ChooseResultScriptAdvanceDialog(Obj *obj) {
    X06Command *step;
    void *anim;
    s32 model;
    s32 unused[4]; /* Keep the 56-byte frame. */

    switch (obj->state) {
    case 0:
        obj->animSelect = 6;
        switch (x06_ClassifyThreshold()) {
        case 0:
            if (g_InventoryCounts[0x59]) {
                obj->animSelect = 5;
            } else {
                obj->animSelect = 4;
            }
            break;
        case 1:
            if (g_InventoryCounts[0x58]) {
                obj->animSelect = 3;
            } else {
                obj->animSelect = 2;
            }
            break;
        case 2:
            if (g_InventoryCounts[0x57]) {
                obj->animSelect = 1;
            } else {
                obj->animSelect = 0;
            }
            break;
        default:
            if (g_InventoryCounts[0x57]) {
                obj->animSelect = 1;
            }
            if (g_InventoryCounts[0x58]) {
                obj->animSelect = 3;
            }
            if (g_InventoryCounts[0x59]) {
                obj->animSelect = 5;
            }
            break;
        }
        obj->active = 2;
        obj->tpage = 8;
        obj->workA = 0;
        obj->renderFlags = 1;
        obj->clut = GetClut(144, 480);
        /* Load both resources before storing either pointer. */
        model = sp_TexSlots[3];
        anim = x06_actorAnimsB[0];
        obj->model = model;
        obj->anim = anim;
        Anim_ReloadCountdown(obj);
        obj->drawMode = 0;
        obj->depth = 0;
        obj->dirFlags = 0;
        obj->moveTable = g_MoveTableBounceA;
        obj->timer = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        step = x06_motionCommands[obj->animSelect];
        step += obj->workA;
        switch (step->command) {
        case 0:
            break;
        case 1:
            if (!obj->timer) {
                obj->timer = step->argument;
            } else if (--obj->timer == 0) {
                obj->workA++;
            }
            break;
        case 2:
            switch (obj->substate) {
            case 0:
                obj->anim = x06_actorAnimsB[1];
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* Fall through. */
            case 1:
                if (g_GameplayActive == 1) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                obj->anim = x06_actorAnimsB[1];
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* Fall through. */
            case 1:
                if (obj->xRef->h.i < 196) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 244) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
                if (g_Player.xRef->h.i > 144) {
                    g_Player.xRef->h.i = 144;
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 4:
            obj->anim = x06_actorAnimsB[2];
            obj->dirFlags = 1;
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateAtPos(2, step->argument, 220, 126);
            obj->workA++;
            break;
        case 5:
            obj->anim = x06_actorAnimsB[0];
            obj->dirFlags = 1;
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateAtPos(2, step->argument, 220, 126);
            obj->workA++;
            break;
        case 6:
            if (obj->parent->state >= 2) {
                obj->anim = x06_actorAnimsB[0];
                Anim_ReloadCountdown(obj);
                obj->parent->state++;
                obj->workA++;
            }
            break;
        case 7:
            Inventory_Add(step->argument, 1, 1);
            obj->workA++;
            break;
        case 8:
            Health_Refill();
            Text_AllocObject(step->argument, 3);
            obj->workA++;
            break;
        case 9:
            Audio_StartUncachedEntry(step->argument, 0, 0);
            obj->workA++;
            break;
        case 10:
            switch (obj->substate) {
            case 0:
                if (g_InventoryCounts[step->argument]) {
                    obj->workA++;
                    break;
                }
                switch (step->argument) {
                case 0x57:
                    Audio_StartUncachedEntry(0x85, 0, 1);
                    break;
                case 0x58:
                    Audio_StartUncachedEntry(0x86, 0, 1);
                    break;
                case 0x59:
                    Audio_StartUncachedEntry(0x87, 0, 1);
                    break;
                }
                obj->timer = 360;
                obj->substate++;
                break;
            case 1:
                if (--obj->timer == 0) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 11:
            Audio_InvalidateAndRestart(step->argument, 0);
            obj->workA++;
            break;
        case 12:
            switch (obj->substate) {
            case 0:
                if (g_EventFlags[step->argument] == 0xFF) {
                    obj->workA++;
                    break;
                }
                Audio_InvalidateAndRestart(step->argument, 0);
                obj->timer = 360;
                obj->substate++;
                break;
            case 1:
                if (--obj->timer == 0) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 13:
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 1;
            obj->workA++;
            break;
        case 14:
            g_Player.moveSpeed = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 0;
            obj->workA++;
            break;
        case 15:
            if (g_Player.xRef->h.i > 104) {
                g_Player.xRef->h.i = 104;
            }
            break;
        }
        if (obj->animSelect != 6 && Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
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

#ifndef VERSION_JP
extern s16 sp_ViewZ;

/* Test camera-relative bounds and submit visible objects by draw type. */
s32 x06_SubmitVisible(Obj *obj) {
    if (!obj->active) {
        return 0;
    }
    obj->inView = 0;
    if ((u16)(obj->xRef2->h.i - sp_ViewZ + 400) > 800) {
        return 0;
    }
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + 200) > 900) {
        return 0;
    }
    if ((u16)(sp_ViewBottom - obj->y.h.i + 160) > 560) {
        return 0;
    }
    obj->inView = 1;
    switch (obj->dispatchList & 0x7F) {
    case 1:
        ObjList1_Push(obj);
        break;
    case 2:
        ObjList2_Push(obj);
        break;
    case 3:
        ObjList3_Push(obj);
        break;
    case 4:
        ObjList4_Push(obj);
        break;
    case 5:
        ObjList5_Push(obj);
        break;
    case 7:
        ObjList6_Push(obj);
        break;
    case 8:
        ObjList7_Push(obj);
        break;
    }
    return 1;
}
#endif

extern void *x06_variantAnims[];

/* Animate the object, then spin through an arc and release it offscreen. */
void x06_AnimObjSpinArcRelease(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->renderFlags = 0;
        obj->tpage = 3;
        obj->depth = 0xF0;
        obj->drawMode = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->model = sp_TexSlots[2];
        obj->anim = x06_variantAnims[obj->variant];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, 160);
#else
        x06_SubmitVisible(obj);
#endif
        Anim_Tick(obj);
        break;
    case 2:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, 160);
#else
        x06_SubmitVisible(obj);
#endif
        switch (obj->substate) {
        case 0:
            obj->fixedDepth = 1;
            obj->depth = 4;
            obj->active = 2;
            obj->velY = -1024;
            obj->moveTable = g_MoveTableBounceC;
            obj->substate++;
            obj->anim = x06_variantAnims[3];
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            if (obj->velY > 0) {
                obj->anim = x06_variantAnims[1];
                Anim_ReloadCountdown(obj);
                obj->substate++;
            }
            /* Fall through. */
        case 2:
            Anim_Tick(obj);
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            obj->velY += 64;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY << 8;
            if (!obj->inView) {
                obj->state++;
            }
            break;
        }
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 20) & 255;
        } else {
            obj->rot = (obj->rot - 20) & 255;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
