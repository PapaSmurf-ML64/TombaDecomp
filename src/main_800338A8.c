#include "common.h"

/* Dispatch the object to the handler in the current stage overlay. */
void Stage_DispatchObjToOverlay(Obj *obj) {
    switch (g_Stage) {
    case 0:
        x00_RotSubtypeTriggerSeqVis(obj);
        break;
    case 1:
    case 7:
        x01_RotSubtypeAreaProgParent(obj);
        break;
    case 2:
        info3_DecorTask(obj);
        break;
    case 3:
        x03_CoordPairedObjsPausePlayer(obj);
        break;
    case 4:
    case 12:
        x04_UpdatePairedObjsPlayContact(obj);
        break;
    case 9:
        x09_UpdatePairedRotObjsSync(obj);
        break;
    case 10:
        x10_UpdateMainObjRotChild(obj);
        break;
    case 18:
        x18_UpdatePairedRotObjsSync(obj);
        break;
    }
}
