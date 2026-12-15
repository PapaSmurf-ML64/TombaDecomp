#include "common.h"
#include "agentS_obj.h"

extern u8 D_8009BCA6, D_8009C276;

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8012EFFC);

extern void *D_8013838C[];
void func_8012EFFC(Obj *obj);

/* Set the bounds, palette and animation before running the sprite update. */
void func_8012F400(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk0 = 3;
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk1E = 4;
        obj->unkD = 1;
        obj->unk8 = GetClut(160, 481);
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_8013838C[0];
        obj->unk3C = D_1F8002F8[2];
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012EFFC(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8009C372;
extern void *D_8013971C, *D_8013972C, *D_8013975C, *D_80139768;

static inline void release_player(void) {
    D_8009BCA7 = 0;
    D_8009BCAA = 0;
    D_800A5398.unk4 = 1;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
}

/* Keep the substate reload and the helper, contact and facing accesses in order. */
static inline void update_contact(Obj *obj, s32 event, s32 second, void **active, void **idle) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0: {
        obj->unk68 = 0;
        obj->unk6 = *(volatile u8 *)&obj->unk6 + 1;
        break;
    }
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, event, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = second ? 3 : 4;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = *active;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            obj->unk90->unk4 = 3;
            if (event == 14) {
                release_player();
            }
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->unk24 = *idle;
            obj->unk6 = 0;
            if (event == 13) {
                /* Check the shared flag after restoring the idle animation. */
                if (*(volatile u8 *)&D_8009C372) {
                    release_player();
                } else {
                    *(volatile u8 *)&D_8009C372 = 1;
                }
            }
        }
        break;
    }
}

/* Mark the first completion and restore the player on subsequent completions. */
void func_8012F510(Obj *obj) {
    update_contact(obj, 13, 0, &D_8013972C, &D_8013971C);
}

/* Run the contact animation and restore the player on completion. */
void func_8012F69C(Obj *obj) {
    update_contact(obj, 14, 0, &D_8013972C, &D_8013971C);
}

/* Mark the first completion and restore the player on subsequent completions. */
void func_8012F808(Obj *obj) {
    update_contact(obj, 13, 1, &D_80139768, &D_8013971C);
}

/* Run the contact animation and restore the player on completion. */
void func_8012F994(Obj *obj) {
    update_contact(obj, 14, 1, &D_80139768, &D_8013975C);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8012FB00);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8012FCE0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8013018C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8013058C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80130900);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80130C34);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80131194);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8013133C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80131564);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80131CB0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_801320D0);

void func_80131194(Obj *obj);
void func_80131564(Obj *obj);
void func_8013133C(Obj *obj);
void func_80131CB0(Obj *obj);
void func_801320D0(Obj *obj);

/* Dispatch the event update by area and substate. */
void func_8013254C(Obj *obj) {
    if (D_8009BCCA == 0) {
        switch (obj->unk5) {
        case 0:
            func_80131194(obj);
            break;
        case 1:
            func_80131564(obj);
            break;
        case 2:
            func_8013133C(obj);
            break;
        }
    } else if (D_8009BCCA == 1) {
        if (obj->unk5 == 0) {
            func_80131CB0(obj);
        }
    } else {
        func_801320D0(obj);
    }
}

/* Set the object state to 3. */
void func_80132610(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_8013261C);

extern u8 D_8009C335;
extern SpawnRecord *D_801353BC;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void func_80132798(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!D_8009C113) {
        parent->unk4 = 3;
        return;
    }
    if (D_8009C335) {
        parent->unk4 = 3;
        return;
    }
    list = D_801353BC;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x1A;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->variant;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unk0E;
                obj->unk74 = entry->unk06;
                obj->unk76 = entry->unk08;
                obj->unk78 = entry->unk0A;
                obj->unk7A = entry->unk0C;
                obj->unk68 = 0;
                obj->unk90 = parent;
            }
        }
    }
}

/* Return immediately. */
void func_801329A4(void) {
}

/* Set the object state to 3. */
void func_801329AC(Obj *obj) {
    obj->unk4 = 3;
}


static inline void run_idle_task(Obj *obj, void (*initialize)(Obj *)) {
    switch (obj->unk4) {
    case 0:
        initialize(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Initialize, advance, or release the object according to its state. */
void func_801329B8(Obj *obj) {
    run_idle_task(obj, func_80132798);
}

/* Return immediately. */
void func_80132A50(void) {
}

extern u8 D_8009C1B6;

/* Advance the event when the player reaches the trigger position. */
inline void func_80132A58(Obj *obj) {
    s32 enabled = D_800A543A;

    if (enabled == 1 && (u32)((u16)D_800A53D8[1] - 0xC8E) < 40 && D_800A53AE == -1979) {
        u8 state = D_8009C1B6;

        switch (state) {
        case 0:
            obj->unk5 = 1;
            obj->unk6 = 0;
            break;
        case 1:
            if (D_8009C62B & 2) {
                obj->unk5 = 1;
                obj->unk6 = 2;
            }
            break;
        }
    }
}

/* Set the player state and shared flags for event 0xAA. */
static inline void beginEventAA(void) {
    D_800A539C = 5;
    D_800A539D = 100;
    D_800A539E = 0;
    D_8009BCA7 = 1;
    D_8009BCAA = 1;
    D_8009BCA6 = 1;
}

/* Start or finish event 0xAA and restore the player state after 200 ticks. */
void func_80132B04(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        beginEventAA();
        func_8001E220(0xAA, 0, 0);
        obj->unk8 = 200;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 2:
        beginEventAA();
        func_8001E31C(0xAA, 0);
        obj->unk8 = 200;
        obj->unk6 = 1;
        break;
    case 15:
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Check the trigger position or run the active event timer. */
inline void func_80132C88(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80132A58(obj);
        break;
    case 1:
        func_80132B04(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_80132D70(Obj *obj) {
    obj->unk4 = 3;
}

/* Update event 0xAA while enabled and release the task when finished. */
void func_80132D7C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_80132C88(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Return immediately. */
void func_80132EE4(void) {
}

extern u8 D_8009C1B7;

/* Advance the substates when both progress conditions hold. */
inline void func_80132EEC(Obj *obj) {
    if (D_8009C1B7 != 0xFF && D_8009C44E >= 5) {
        obj->unk5 = 1;
        obj->unk6 = 2;
    }
}

/* Run the event countdown and clear its flags when the task ends. */
inline void func_80132F2C(Obj *obj) {
    u8 active;

    switch (obj->unk6) {
    case 1:
        if (--obj->unk8 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 2:
        active = 1;
        D_8009BCA7 = active;
        D_8009BCAA = active;
        D_8009BCA6 = active;
        obj->unk8 = 300;
        func_8001E31C(0xAB, 0);
        obj->unk6 = active;
        break;
    case 15:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 0:
        break;
    }
}

/* Check the progress conditions or run the countdown for event 0xAB. */
void func_80133004(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80132EEC(obj);
        break;
    case 1:
        func_80132F2C(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_80133138(Obj *obj) {
    obj->unk4 = 3;
}


/* Start the task, update while the event flag is set, or finish and release it. */
void func_80133144(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_80133004(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern SpawnRecord *D_801353F8;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_801331E4(Obj *parent) {
    SpawnRecord *list = D_801353F8;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->variant;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unk0E;
                obj->unk74 = entry->unk06;
                obj->unk76 = entry->unk08;
                obj->unk78 = entry->unk0A;
                obj->unk7A = entry->unk0C;
                obj->unk90 = parent;
            }
        }
    }
}

/* Return immediately. */
void func_801333BC(void) {
}

/* Set the object state to 3. */
void func_801333C4(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_801333D0(Obj *obj) {
    run_idle_task(obj, func_801331E4);
}

extern u8 D_8009C130;
extern SpawnRecord *D_80135434;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_80133468(Obj *parent) {
    SpawnRecord *list = D_80135434;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    if (D_8009C130 == 0xFF) {
        parent->unk4 = 3;
        return;
    }
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* The original compares the boolean slot test against 40. */
        s32 selector = (s16)entry->unk1A == 40;

        if (selector == 40 && D_8009C130 == 0xFF) {
            continue;
        }
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->variant;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unk0E;
                obj->unk74 = entry->unk06;
                obj->unk76 = entry->unk08;
                obj->unk78 = entry->unk0A;
                obj->unk7A = entry->unk0C;
                obj->unk90 = parent;
            }
        }
    }
}

/* Initialize, advance, or release the object according to its state. */
void func_8013368C(Obj *obj) {
    run_idle_task(obj, func_80133468);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80133724);

/* Return immediately. */
void func_8013396C(void) {
}

/* Set the object state to 3. */
void func_80133974(Obj *obj) {
    obj->unk4 = 3;
}

void func_80133724(Obj *);

/* Initialize, advance, or release the object according to its state. */
void func_80133980(Obj *obj) {
    run_idle_task(obj, func_80133724);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012EFFC", func_80133A18);

void func_80133A18(Obj *obj);

/* Start the active substate when progress permits and update it thereafter. */
inline void func_80133FD4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && !D_8009C335) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_80133A18(obj);
        break;
    }
}

extern SBoxAttr D_80135490[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_80134048(Obj *obj) {
    obj->unk6C = D_80135490[obj->unk3].box[0];
    obj->unk6E = D_80135490[obj->unk3].box[1];
    obj->unk70 = D_80135490[obj->unk3].box[2];
    obj->unk72 = D_80135490[obj->unk3].box[3];
    obj->unk1E = D_80135490[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80135490[obj->unk3].idx];
    obj->unk24 = D_80135490[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8 = 0x780A;
    obj->unk8C = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the actor, start its active substate when progress permits, or finish and release it. */
void func_801341B0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80134048(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80133FD4(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
