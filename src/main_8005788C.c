#include "common.h"

void x02_InitActorUpdateContactDialog(Obj *);
void x03_StartInteractOnContactEvent(Obj *);
void x03_UpdateActorWaitVariant3(Obj *);
void x03_InitActorStartSubstateProg(Obj *);
void x03_InitTriggerDispatchUpdateRelease(Obj *);
void x03_UpdateTriggerIdx41Advance(Obj *);
void x03_StartProgEventPrepareTrans(Obj *);
void x04_InitActorUpdateSubstatesAdvance(Obj *);
void x04_InitUpdateReleaseActorLifecycle(Obj *);
void x04_InitUpdateReleaseActorLifecycle2(Obj *);
void x04_StartSubstateProgFlagsPermit(Obj *);
void x04_RunTriggerObjsInitializationUpdate(Obj *);
void x04_InitObjUpdateAnimSubtype(Obj *);
void x05_ObjLifecycle(Obj *);
void x09_InitUpdateAdvanceReleaseObj(Obj *);
void x10_InitWaitTwoProgFlags(Obj *);
void x10_RunVariant28InteractAnim(Obj *);
void x10_InitUpdateAnimSubstateRelease(Obj *);
void x11_InitObjUpdateAdvanceRelease(Obj *);
void x16_InitContactObjDispatchStep(Obj *);
void x16_InitRunEventSubstatesAdvance(Obj *);
void x17_InitUpdateReleaseActorSecond(Obj *);
void x17_InitUpdateReleaseActorLifecycle(Obj *);
void x18_DispatchObjInitializationAnimState(Obj *);
void x18_InitObjDispatchInteractSubstate(Obj *);

/* Dispatch the object by stage, area and subtype. */
void Obj_DispatchOverlay(Obj *obj) {
    switch (g_Stage) {
    case STAGE_DWARF_VILLAGE:
        switch (g_Area) {
        case 2:
        case 3:
            break;
        case 5:
            x02_InitActorUpdateContactDialog(obj);
            break;
        }
        break;
    case STAGE_PHOENIX_MOUNTAIN:
        switch (g_Area) {
        case 0:
        case 4:
            if (obj->variant == 40) {
                x03_StartInteractOnContactEvent(obj);
            } else {
                x03_UpdateActorWaitVariant3(obj);
            }
            break;
        case 1:
        case 5:
            switch (obj->variant) {
            case 3:
                x03_InitActorStartSubstateProg(obj);
                break;
            case 9:
                x03_UpdateActorWaitVariant3(obj);
                break;
            case 40:
                x03_InitTriggerDispatchUpdateRelease(obj);
                break;
            case 41:
                x03_UpdateTriggerIdx41Advance(obj);
                break;
            }
            break;
        case 2:
            x03_UpdateActorWaitVariant3(obj);
            break;
        case 3:
            x03_StartProgEventPrepareTrans(obj);
            break;
        }
        break;
    case STAGE_HAUNTED_MANSION:
    case STAGE_HAUNTED_MANSION_PURIFIED:
        switch (g_Area) {
        case 7:
            x04_InitActorUpdateSubstatesAdvance(obj);
            break;
        case 8:
            x04_InitUpdateReleaseActorLifecycle(obj);
            break;
        case 9:
            x04_InitUpdateReleaseActorLifecycle2(obj);
            break;
        case 12:
            x04_StartSubstateProgFlagsPermit(obj);
            break;
        case 17:
            x04_RunTriggerObjsInitializationUpdate(obj);
            break;
        case 18:
            x04_InitObjUpdateAnimSubtype(obj);
            break;
        }
        break;
    case STAGE_BACCUS_VILLAGE:
        x05_ObjLifecycle(obj);
        break;
    case STAGE_MUSHROOM_FOREST:
        x09_InitUpdateAdvanceReleaseObj(obj);
        break;
    case STAGE_DEEP_JUNGLE:
        switch (g_Area) {
        case 0:
        case 4:
            switch (obj->variant) {
            case 0:
                x10_InitWaitTwoProgFlags(obj);
                break;
            case 40:
                x10_RunVariant28InteractAnim(obj);
                break;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
            break;
        case 8:
            x10_InitUpdateAnimSubstateRelease(obj);
            break;
        }
        break;
    case STAGE_LUMBERJACK_FACTORY:
        switch (g_Area) {
        case 0:
        case 2:
        case 4:
            break;
        case 1:
        case 3:
            x11_InitObjUpdateAdvanceRelease(obj);
            break;
        }
        break;
    case STAGE_CLOCK_TOWER:
        switch (g_Area) {
        case 5:
            x16_InitContactObjDispatchStep(obj);
            break;
        case 6:
            x16_InitRunEventSubstatesAdvance(obj);
            break;
        }
        break;
    case STAGE_IRON_CASTLE:
        switch (g_Area) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 10:
            x17_InitUpdateReleaseActorSecond(obj);
            break;
        case 2:
        case 7:
            x17_InitUpdateReleaseActorLifecycle(obj);
            break;
        }
        break;
    case STAGE_Y_CROSSING:
        switch (g_Area) {
        case 0:
            break;
        case 1:
            x18_DispatchObjInitializationAnimState(obj);
            break;
        case 2:
            x18_InitObjDispatchInteractSubstate(obj);
            break;
        }
        break;
    }
}

/* Set animation index a1 (+0xAC), fetch frame pointer from table at +0xA8 into +0x24, then refresh via Anim_ReloadCountdown. */
void Anim_SetFromTableA8(u8 *p, s16 a1) {
    *(s16 *)(p + 0xAC) = a1;
    *(s32 *)(p + 0x24) = (*(s32 **)(p + 0xA8))[a1];
    Anim_ReloadCountdown((Obj *)p);
}
