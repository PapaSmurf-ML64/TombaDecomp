#include "common.h"

/* Dispatch the object to the handler in the current stage overlay. */
void Stage_DispatchObjToOverlay(Obj *obj) {
    switch (g_Stage) {
    case 0:
        func_8011D65C(obj);
        break;
    case 1:
    case 7:
        func_8011B0D4(obj);
        break;
    case 2:
        func_800E80F0(obj);
        break;
    case 3:
        func_80119BC4(obj);
        break;
    case 4:
    case 12:
        func_8011AB14(obj);
        break;
    case 9:
        func_80119E94(obj);
        break;
    case 10:
        func_801178A8(obj);
        break;
    case 18:
        func_80115D20(obj);
        break;
    }
}
