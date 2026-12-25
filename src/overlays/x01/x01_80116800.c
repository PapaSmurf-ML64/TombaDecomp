#include "common.h"

typedef struct {
    u8 pad[3];
    u8 count;
    void *part[1];
} X01PartList;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 ofs[1];
} X01PartFile;

/* Append visible model columns for the five areas of this overlay. */
void x01_AppendVisModelColsFive(X01PartList *list, X01PartFile *file) {
#ifdef VERSION_JP
    s16 start, end, i;
    s32 count = file->count;
    s32 *offsets = file->ofs;

    switch (g_Area) {
    case 0:
        if (g_TransitionActive) {
            start = (sp_ViewLeft + 80) / 80;
            end = start + 8;
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 120) / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 120) / 80;
            end = start + 9;
        }
        break;
    case 1:
        if (g_TransitionActive) {
            start = (sp_ViewLeft - 80) / 80;
            end = start + 8;
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 100) / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 100) / 80;
            end = start + 10;
        }
        break;
    case 2:
        if (g_TransitionActive) {
            start = (sp_ViewLeft - 80) / 80;
            end = start + 15;
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 60) / 80;
            end = start + 15;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleSin() - 220) / 80;
            end = start + 15;
        }
        break;
    case 3:
        if (g_TransitionActive) {
            start = (s16)*(u16 *)&sp_ViewLeft / 80;
            end = start + 9;
        } else if (!g_CamScrollMode) {
            start = (s16)*(u16 *)&sp_ViewLeft / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias()) / 80;
            end = start + 9;
        }
        break;
    case 4:
        if (g_TransitionActive) {
            if (sp_CameraX >= 3901) {
                start = (sp_ViewLeft - 1500) / 80;
                end = start + 8;
            } else {
                end = (sp_ViewLeft - 900) / 80;
                start = end - 18;
            }
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 1600) / 80;
            end = start + 12;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() - 1500) / 80;
            end = start + 12;
        }
        break;
    }
    if (start < 0) {
        start = 0;
    }
    if (end >= count) {
        end = count - 1;
    }
    for (i = start; i <= end; i++) {
        list->part[list->count] = (u8 *)file + offsets[i];
        list->count++;
    }
#else
    s16 start, end, i, lo, hi;
    s32 count = file->count;
    s32 *offsets = file->ofs;

    /* The original only sets start and end for area IDs 0 through 4. */
    switch (g_Area) {
    case 0:
        if (g_TransitionActive) {
            start = (sp_ViewLeft + 80) / 80;
            end = start + 8;
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 120) / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() - 40) / 80;
            end = start + 12;
        }
        break;
    case 1:
        if (g_TransitionActive) {
            start = (sp_ViewLeft - 80) / 80;
            end = start + 8;
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 100) / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 100) / 80;
            end = start + 10;
        }
        break;
    case 2:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 120) / 80;
            end = start + 17;
            if (start < 0) {
                start = 0;
            }
            if (end > 32) {
                end = 32;
            }
            lo = (sp_ViewLeft - 80) / 80 + 33;
            hi = lo + 11;
            if (lo < 33) {
                lo = 33;
            }
            if (hi > 62) {
                hi = 62;
            }
            for (i = lo; i <= hi; i++) {
                list->part[list->count] = (u8 *)file + offsets[i];
                list->count++;
            }
        } else {
            /* Keep the adjusted offset separate and reuse the camera address across calls. */
            s32 delta = Math_CameraAngleBias() - 280;
            register s16 *x asm("s5") = &sp_ViewLeft;

            start = (*x + delta) / 80;
            end = start + 18;
            if (start < 0) {
                start = 0;
            }
            if (end > 32) {
                end = 32;
            }
            lo = (*x + Math_CameraAngleBias() - 160) / 80 + 33;
            hi = lo + 14;
            if (lo < 33) {
                lo = 33;
            }
            if (hi > 62) {
                hi = 62;
            }
            for (i = lo; i <= hi; i++) {
                list->part[list->count] = (u8 *)file + offsets[i];
                list->count++;
            }
        }
        if (sp_ViewY[0] + sp_CamRotY >= -89 || (g_CamPitchOffset < 0 && sp_ViewY[0] >= -119)) {
            lo = (sp_ViewLeft - 220) / 80 + 63;
            hi = lo + 7;
            if (lo < 63) {
                lo = 63;
            }
            if (hi >= count) {
                hi = count - 1;
            }
            for (i = lo; i <= hi; i++) {
                list->part[list->count] = (u8 *)file + offsets[i];
                list->count++;
            }
        }
        break;
    case 3:
        /* Keep both halfword loads and their explicit sign extensions. */
        if (g_TransitionActive) {
            start = (s16)*(u16 *)&sp_ViewLeft / 80;
            end = start + 9;
        } else if (!g_CamScrollMode) {
            start = (s16)*(u16 *)&sp_ViewLeft / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias()) / 80;
            end = start + 9;
        }
        break;
    case 4:
        if (g_TransitionActive) {
            if (sp_CameraX >= 3901) {
                start = (sp_ViewLeft - 1500) / 80;
                end = start + 8;
            } else {
                end = (sp_ViewLeft - 900) / 80;
                start = end - 18;
            }
        } else if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 1590) / 80;
            end = start + 9;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() - 1630) / 80;
            end = start + 10;
        }
        break;
    }
    if (start < 0) {
        start = 0;
    }
    if (end >= count) {
        end = count - 1;
    }
    for (i = start; i <= end; i++) {
        list->part[list->count] = (u8 *)file + offsets[i];
        list->count++;
    }
#endif
}

s32 x01_NegateTableAngle(s32 index);

/* Clear the collision box, scale rotation toward zero, or release the object. */
void x01_ClearCollBoxScaleRot(Obj *obj) {
    s32 angle;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 0;
        obj->boxHalfH = 0;
        obj->boxW = 0;
        obj->boxH = 0;
        break;
    case 1:
        if (Obj_DispatchIfVisibleX(obj, 0x50)) {
            angle = (s16)x01_NegateTableAngle(obj->subtype);
            if (angle < 0x800) {
                obj->rot = angle * 3 / 4;
            } else {
                obj->rot = 0x1000 - (0x1000 - angle) * 3 / 4;
            }
        }
        break;
    case 2:
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}

/* Reset vertical speed or apply upward acceleration up to the speed limit. */
void x01_AccelerateUp(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->velY2 = 0;
        obj->substate++;
        break;
    case 1:
        break;
    case 2:
        obj->y.w += obj->velY2 * 256;
        obj->velY2 -= 48;
        if (obj->velY2 < -1920) {
            obj->velY2 = -1920;
        }
        break;
    }
}

/* Position the object relative to its parent. */
void x01_PlaceRelativeToParent(Obj *obj) {
    Obj *parent = obj->parent;

    obj->xRef->h.i = parent->xRef->h.i - 30;
    obj->y.h.i = parent->y.h.i - 10;
    obj->xRef2->h.i = parent->xRef2->h.i - 50;
}

/* Set the object's two pairs of bounds. */
void x01_SetObjsTwoPairsBounds(Obj *obj) {
    obj->boxHalfW = 0x33;
    obj->boxW = 0x66;
    obj->boxHalfH = 0x1A;
    obj->boxH = 0x34;
}

/* Initialize bounds, update motion by subtype and release the object when done. */
void x01_InitBoundsUpdateMotionSubtype(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->boxHalfW = 0x33;
        obj->boxW = 0x66;
        obj->boxHalfH = 0x1A;
        obj->boxH = 0x34;
        obj->state++;
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, 0x28);
#else
        Obj_DispatchIfVisibleMargin(obj, 0x60);
#endif
        switch (obj->subtype) {
        case 0:
            switch (obj->substate) {
            case 0:
                obj->velY2 = 0;
                obj->substate++;
                break;
            case 1:
                break;
            case 2:
                obj->y.w += obj->velY2 * 256;
                obj->velY2 -= 48;
                if (obj->velY2 < -1920) {
                    obj->velY2 = -1920;
                }
                break;
            }
            break;
        case 1:
            {
                Obj *parent = obj->parent;

                obj->xRef->h.i = parent->xRef->h.i - 30;
                obj->y.h.i = parent->y.h.i - 10;
                obj->xRef2->h.i = parent->xRef2->h.i - 50;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}
