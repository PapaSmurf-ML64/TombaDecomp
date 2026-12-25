#include "common.h"

void func_80117884(Obj *);
void func_8012A7A4(Obj *);
void func_80128F34(Obj *);
void func_801341B0(Obj *);
void func_8012B22C(Obj *);
void func_8012BBA8(Obj *);
void func_80129BE0(Obj *);
void func_80128D4C(Obj *);
void func_801287D4(Obj *);
void func_8012EDFC(Obj *);
void func_8012F5D0(Obj *);
void func_80129B68(Obj *);
void func_801293D4(Obj *);
void func_801164F4(Obj *);
void func_801287FC(Obj *);
void func_8012D330(Obj *);
void func_80124F70(Obj *);
void func_801263CC(Obj *);
void func_80118C0C(Obj *);
void func_801172B0(Obj *);
void func_80117E38(Obj *);
void func_8011784C(Obj *);
void func_80117364(Obj *);
void func_80116444(Obj *);
void func_8011967C(Obj *);

/* Dispatch the object by stage, area and subtype. */
void Obj_DispatchOverlay(Obj *obj) {
    switch (g_Stage) {
    case STAGE_DWARF_VILLAGE:
        switch (g_Area) {
        case 2:
        case 3:
            break;
        case 5:
            func_80117884(obj);
            break;
        }
        break;
    case STAGE_PHOENIX_MOUNTAIN:
        switch (g_Area) {
        case 0:
        case 4:
            if (obj->variant == 40) {
                func_8012A7A4(obj);
            } else {
                func_80128F34(obj);
            }
            break;
        case 1:
        case 5:
            switch (obj->variant) {
            case 3:
                func_801341B0(obj);
                break;
            case 9:
                func_80128F34(obj);
                break;
            case 40:
                func_8012B22C(obj);
                break;
            case 41:
                func_8012BBA8(obj);
                break;
            }
            break;
        case 2:
            func_80128F34(obj);
            break;
        case 3:
            func_80129BE0(obj);
            break;
        }
        break;
    case STAGE_HAUNTED_MANSION:
    case STAGE_HAUNTED_MANSION_PURIFIED:
        switch (g_Area) {
        case 7:
            func_80128D4C(obj);
            break;
        case 8:
            func_801287D4(obj);
            break;
        case 9:
            func_8012EDFC(obj);
            break;
        case 12:
            func_8012F5D0(obj);
            break;
        case 17:
            func_80129B68(obj);
            break;
        case 18:
            func_801293D4(obj);
            break;
        }
        break;
    case STAGE_BACCUS_VILLAGE:
        func_801164F4(obj);
        break;
    case STAGE_MUSHROOM_FOREST:
        func_801287FC(obj);
        break;
    case STAGE_DEEP_JUNGLE:
        switch (g_Area) {
        case 0:
        case 4:
            switch (obj->variant) {
            case 0:
                func_8012D330(obj);
                break;
            case 40:
                func_80124F70(obj);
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
            func_801263CC(obj);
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
            func_80118C0C(obj);
            break;
        }
        break;
    case STAGE_CLOCK_TOWER:
        switch (g_Area) {
        case 5:
            func_801172B0(obj);
            break;
        case 6:
            func_80117E38(obj);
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
            func_8011784C(obj);
            break;
        case 2:
        case 7:
            func_80117364(obj);
            break;
        }
        break;
    case STAGE_Y_CROSSING:
        switch (g_Area) {
        case 0:
            break;
        case 1:
            func_80116444(obj);
            break;
        case 2:
            func_8011967C(obj);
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
