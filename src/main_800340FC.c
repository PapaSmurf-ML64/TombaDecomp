#include "common.h"
#include "script.h"

extern void Actor_DispatchCoreOverlay(u8 *);

extern void func_8011FD7C(Obj *);
extern void func_80116C44(Obj *);
extern void func_8011CB9C(Obj *);
extern void func_8011C210(Obj *);
extern void func_8011C0D4(Obj *);
extern void func_80119AC8(Obj *);
extern void func_80115DB0(Obj *);

/* Run the object handler for the current stage. */
void Stage_RunObjHandler(Obj *obj) {
    switch (g_Stage) {
    case 1:
        func_8011FD7C(obj);
        break;
    case 2:
        func_80116C44(obj);
        break;
    case 3:
        func_8011CB9C(obj);
        break;
    case 4:
        func_8011C210(obj);
        break;
    case 9:
        func_8011C0D4(obj);
        break;
    case 10:
        func_80119AC8(obj);
        break;
    case 16:
        func_80115DB0(obj);
        break;
    }
}

/* Set bounds by subtype and dispatch active entries, retiring subtype 2 on its flag. */
void Obj_DispatchSubtypeBounds(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
#ifdef VERSION_JP
        if (obj->variant == 0) {
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 64;
            obj->boxH = 92;
        } else if (obj->variant == 1) {
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 24;
            obj->boxH = 36;
        }
        *(s32 *)((u8 *)obj + 0xA0) = 0;
#else
        *(s32 *)((u8 *)obj + 0xA0) = 0;
        switch (obj->variant) {
        case 0:
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 64;
            obj->boxH = 92;
            break;
        case 1:
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 24;
            obj->boxH = 36;
            break;
        case 2:
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 80;
            obj->boxH = 160;
            break;
        case 3:
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 8;
            obj->boxH = 16;
            break;
        case 4:
            if (!obj->subtype) {
                obj->boxHalfW = 36;
                obj->boxW = 54;
                obj->boxHalfH = 8;
                obj->boxH = 46;
            } else {
                obj->boxHalfW = 16;
                obj->boxW = 40;
                obj->boxHalfH = 6;
                obj->boxH = 38;
            }
            break;
        }
#endif
        break;
    case 1:
#ifdef VERSION_JP
        if (obj->variant == 0) {
            obj->inView = 1;
            ObjList4_Push(obj);
        } else {
            Obj_DispatchIfVisible(obj);
        }
#else
        switch (obj->variant) {
        case 0:
            obj->inView = 1;
            ObjList4_Push(obj);
            break;
        case 2:
            if (D_8009C1C0) {
                obj->state = 3;
                break;
            }
            /* fall through */
        case 1:
        case 3:
        case 4:
            Obj_DispatchIfVisible(obj);
            break;
        }
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern void (*D_8007D57C[])(u8 *);

/* Runs the update handler D_8007D57C[type] for each active entry of
   g_Pool6C (10 entries of 0x6C bytes), index kept in scratchpad sp_LoopIdx. */
void ObjPool10_Update(void) {
    u8 *p = g_Pool6C;
    for (sp_LoopIdx = 0; sp_LoopIdx < 10; sp_LoopIdx++, p += 0x6C) {
        if (p[0] != 0) {
            D_8007D57C[p[2]](p);
        }
    }
}


/* Probably a screen-fixed object: state 0 saves its position (0x30/0x34),
   state 1 places it relative to the camera scroll (sp_ViewLeft/186) and
   draws it (ObjList6_Push); id 0x1B is hidden while D_8009C3F0 == 0xFF. */
void Obj_SubmitIfNotHidden1B(u8 *o) {
    switch (o[4]) {
    case 0:
        o[0xD] = 1;
        o[0xF] = 0;
        *(s32 *)(o + 0x30) = *(s16 *)(o + 0x12);
        *(s32 *)(o + 0x34) = *(s16 *)(o + 0x16);
        o[4]++;
        break;
    case 1:
        if (o[3] == 0x1B && D_8009C3F0 == 0xFF) {
            break;
        }
        o[1] = 1;
        *(s16 *)(o + 0x12) = *(s32 *)(o + 0x30) - sp_ViewLeft;
        *(s16 *)(o + 0x16) = *(s32 *)(o + 0x34) - sp_ViewBottom;
        ObjList6_Push(o);
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        Pool214_Free(o);
        break;
    }
}

extern u8 g_HudHidden;
extern void PoolEC_Update(void);

/* Per-frame player/object update: pick the player variant (unk2) for the
   current stage/area, then (except in stage 6 area 0 and stage 9 areas
   >= 6) run the player handler and, unless area 7 with g_HudHidden set, the
   g_PoolEC entries (PoolEC_Update). */
void Player_Update(void) {
    Obj *pl = &g_Player;
    D_800A539A = 0;
    switch (g_Stage) {
    case 2:
        switch (g_Area) {
        case 0:
            D_800A539A = 1;
            break;
        case 3:
            D_800A539A = 3;
            break;
        }
        break;
    case 5:
    case 8:
        switch (g_Area) {
        case 0:
        case 2:
            pl->type = 2;
            break;
        }
        break;
    case 0x13:
        switch (g_Area) {
        case 0:
            D_800A539A = 1;
            break;
        case 2:
            D_800A539A = 2;
            break;
        }
        break;
    }
    if (g_Stage == 6 && g_Area == 0) {
        return;
    }
    if (g_Stage == 9 && g_Area >= 6) {
        return;
    }
    if (pl->active != 0) {
        Actor_DispatchCoreOverlay((u8 *)pl);
    }
    if (g_Area == 7 && g_HudHidden != 0) {
        return;
    }
    PoolEC_Update();
}

extern void common_PlayerMainStateMachine(u8 *);
extern void func_800E92C0(u8 *);
extern void func_800EA898(u8 *);
extern void func_800E9ED0(u8 *);

/* Dispatch on obj[2] (type 0..3) to overlay handlers. */
void Actor_DispatchCoreOverlay(u8 *obj) {
    switch (obj[2]) {
    case 0:
        common_PlayerMainStateMachine(obj);
        break;
    case 1:
        func_800E92C0(obj);
        break;
    case 2:
        func_800EA898(obj);
        break;
    case 3:
        func_800E9ED0(obj);
        break;
    }
}
