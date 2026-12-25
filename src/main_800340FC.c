#include "common.h"
#include "script.h"

extern void Actor_DispatchCoreOverlay(u8 *);

extern void x01_InitTransObjDrawTwo(Obj *);
extern void x02_InitTransObjsUpdateParent(Obj *);
extern void x03_InitTransObjsUpdateParent(Obj *);
extern void x04_RunTransOnParentRot(Obj *);
extern void x09_AnimLinkedPartsDispatchMain(Obj *);
extern void x10_InitTransObjDrawTwo(Obj *);
extern void x16_AnimLinkedPartsDispatchMain(Obj *);

/* Run the object handler for the current stage. */
void Stage_RunObjHandler(Obj *obj) {
    switch (g_Stage) {
    case 1:
        x01_InitTransObjDrawTwo(obj);
        break;
    case 2:
        x02_InitTransObjsUpdateParent(obj);
        break;
    case 3:
        x03_InitTransObjsUpdateParent(obj);
        break;
    case 4:
        x04_RunTransOnParentRot(obj);
        break;
    case 9:
        x09_AnimLinkedPartsDispatchMain(obj);
        break;
    case 10:
        x10_InitTransObjDrawTwo(obj);
        break;
    case 16:
        x16_AnimLinkedPartsDispatchMain(obj);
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
            if (g_EvWhereBarrelRolls) {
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

extern void (*g_PoolObjHandlers[])(u8 *);

/* Runs the update handler g_PoolObjHandlers[type] for each active entry of
   g_Pool6C (10 entries of 0x6C bytes), index kept in scratchpad sp_LoopIdx. */
void ObjPool10_Update(void) {
    u8 *p = g_Pool6C;
    for (sp_LoopIdx = 0; sp_LoopIdx < 10; sp_LoopIdx++, p += 0x6C) {
        if (p[0] != 0) {
            g_PoolObjHandlers[p[2]](p);
        }
    }
}


/* Probably a screen-fixed object: state 0 saves its position (0x30/0x34),
   state 1 places it relative to the camera scroll (sp_ViewLeft/186) and
   draws it (ObjList6_Push); id 0x1B is hidden while g_FlagEndingHidden == 0xFF. */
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
        if (o[3] == 0x1B && g_FlagEndingHidden == 0xFF) {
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
    g_PlayerType = 0;
    switch (g_Stage) {
    case 2:
        switch (g_Area) {
        case 0:
            g_PlayerType = 1;
            break;
        case 3:
            g_PlayerType = 3;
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
            g_PlayerType = 1;
            break;
        case 2:
            g_PlayerType = 2;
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
extern void info_PlayerTask(u8 *);
extern void info2_PlayerTask(u8 *);
extern void info3_PlayerTask(u8 *);

/* Dispatch on obj[2] (type 0..3) to overlay handlers. */
void Actor_DispatchCoreOverlay(u8 *obj) {
    switch (obj[2]) {
    case 0:
        common_PlayerMainStateMachine(obj);
        break;
    case 1:
        info_PlayerTask(obj);
        break;
    case 2:
        info2_PlayerTask(obj);
        break;
    case 3:
        info3_PlayerTask(obj);
        break;
    }
}
