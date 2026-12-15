#include "common.h"
#include "agentS_obj.h"

extern u8 D_8009C18A, D_8009C295;

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012B2B4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012B458);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012B680);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012B824);

extern void *D_80134A54, *D_80134A5C, *D_80134A88, *D_80134A90;

static inline void update_contact(Obj *obj, s32 event, void **active, void **idle) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0:
        obj->unk2E = 1;
        obj->unk68 = 0;
        obj->unk6++;
        break;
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
        /* Store the helper before reloading contact and setting facing. */
        *(Obj *volatile *)&obj->unk90 = func_800307AC(5, event, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = *active;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            obj->unk90->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->unk24 = *idle;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run event 6 on contact and restore the player when the helper finishes. */
void func_8012B9C8(Obj *obj) {
    update_contact(obj, 6, &D_80134A5C, &D_80134A54);
}

/* Run event 13 on contact and restore the player when the helper finishes. */
void func_8012BB34(Obj *obj) {
    update_contact(obj, 13, &D_80134A90, &D_80134A88);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012BCA0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012C448);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012C75C);

static inline void set_spawn_position(Obj *child, SpawnRecord *entry) {
    child->unk2E = entry->facing;
    child->unk3 = entry->subtype;
    child->unkC = entry->unk1A;
    child->x.h.i = entry->x;
    child->y.h.i = entry->y;
    child->z.h.i = entry->z;
}

/* Copy the extended record fields. */
static inline void set_spawn_parameters(Obj *child, SpawnRecord *entry) {
    child->unkB4 = entry->variant;
    child->unkB8 = entry->unk10;
    child->unkBA = entry->unk0E;
    child->unk74 = entry->unk06;
    child->unk76 = entry->unk08;
    child->unk78 = entry->unk0A;
    child->unk7A = entry->unk0C;
}

extern SpawnRecord *D_80130668;

/* Spawn the list and close selected children based on progress flags. */
void func_8012CA38(Obj *parent) {
    SpawnRecord *list = D_80130668;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &D_8009C1A9;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk2 = 0x1A;
                obj->unk0 = one;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk90 = parent;
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->unkBA == one) {
                if (flags[0] != obj->unkBA) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19C)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_8012CC64(void) {
}

/* Set the object state to 3. */
void func_8012CC6C(Obj *obj) {
    obj->unk4 = 3;
}


/* Initialize, advance, or release the object according to its state. */
void func_8012CC78(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CA38(obj);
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

extern SpawnRecord *D_801306A4;

/* Create one object from the pool selected by bit 7. */
static inline void spawn_entry(Obj *obj, SpawnRecord *entry) {
    Obj *child;

    if (entry->flags & 0x80) {
        child = func_80018474();
        if (!child) {
            return;
        }
        child->unk0 = 1;
        child->unk2 = 0x1A;
        child->unkA = 0x10;
        set_spawn_position(child, entry);
    } else {
        child = func_80018354();
        if (!child) {
            return;
        }
        child->unk0 = 3;
        child->unk2 = 0x32;
        child->unkA = 0;
        set_spawn_position(child, entry);
        set_spawn_parameters(child, entry);
        child->unk90 = obj;
    }
}

/* Spawn the list only when the progress byte equals one. */
void func_8012CD10(Obj *obj) {
    SpawnRecord *list;
    s16 i;
    SpawnRecord *entry;

    if (D_8009C18C != 1) {
        obj->unk4 = 2;
        return;
    }
    list = D_801306A4;
    i = 0;
    entry = &list[i];
    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        spawn_entry(obj, entry);
    }
}

/* Return immediately. */
void func_8012CEF8(void) {
}

/* Set the object state to 3. */
void func_8012CF00(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_8012CF0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CD10(obj);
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

extern u8 D_8009C333;
extern SpawnRecord *D_801306E0;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void func_8012CFA4(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!D_8009C113) {
        parent->unk4 = 3;
        return;
    }
    if (D_8009C333) {
        parent->unk4 = 3;
        return;
    }
    list = D_801306E0;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x1A;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk68 = 0;
                obj->unk90 = parent;
            }
        }
    }
}

/* Return immediately. */
void func_8012D1B0(void) {
}

/* Set the object state to 3. */
void func_8012D1B8(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_8012D1C4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CFA4(obj);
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

extern u8 D_8009C291;

/* Clear the progress flag. */
void func_8012D25C(void) {
    D_8009C291 = 0;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012D26C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012D4B4);

extern u8 D_8009C143, D_8009C441, D_8009C13F;

/* Select an event substate from the player position and progress flags. */
void func_8012D6FC(Obj *obj) {
    if (D_800A543A != 1) {
        return;
    }
    if ((u32)((u16)D_800A53D8[1] - 880) < 40 && D_800A53AE == -470) {
        if (D_8009C143 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        } else if (D_8009C441 != 0) {
            obj->unk5 = 1;
            obj->unk6 = 2;
        }
    }
    if ((u32)((u16)D_800A53D8[1] - 968) < 40 && D_800A53AE == -740) {
        if (D_8009C13F == 0) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        } else if (D_8009C442 != 0) {
            obj->unk5 = 2;
            obj->unk6 = 2;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012D804);

/* Set the object state to 3. */
void func_8012D974(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012D804(Obj *);

/* Update the task, enter its terminal state, or release it. */
void func_8012D980(Obj *obj) {
    switch (obj->unk4) {
    case 1:
        func_8012D804(obj);
        break;
    case 2:
    case 0:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_801306E4, D_801306E6, D_801306E8, D_801306EA, D_801306EC, D_801306EE;

/* Spawn a type-0x32 object when the progress flag is set and advance the spawner. */
void func_8012DA00(Obj *o) {
    if (D_8009C18A) {
        u8 *child = func_80018354();

        if (child != NULL) {
            child[0] = 3;
            child[2] = 0x32;
            *(u16 *)(child + 0x2E) = D_801306E4;
            child[3] = D_801306E6;
            child[0xC] = D_801306E8;
            *(u16 *)(child + 0x12) = D_801306EA;
            *(u16 *)(child + 0x16) = D_801306EC;
            *(u16 *)(child + 0x1A) = D_801306EE;
        }
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012DAC4(void) {
}

/* Set the object state to 3. */
void func_8012DACC(Obj *obj) {
    obj->unk4 = 3;
}

/* Spawn a child in the starting state when the progress flag is set. */
void func_8012DAD8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C18A) {
            u8 *child = func_80018354();

            if (child != NULL) {
                child[0] = 3;
                child[2] = 0x32;
                *(u16 *)(child + 0x2E) = D_801306E4;
                child[3] = D_801306E6;
                child[0xC] = D_801306E8;
                *(u16 *)(child + 0x12) = D_801306EA;
                *(u16 *)(child + 0x16) = D_801306EC;
                *(u16 *)(child + 0x1A) = D_801306EE;
            }
        }
        {
            u8 state = obj->unk4;

            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk4 = state + 1;
        }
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

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_801306F4, D_801306F6, D_801306F8, D_801306FA, D_801306FC, D_801306FE;

/* Spawn a type-0x32 object when the progress flag is clear and advance the spawner. */
void func_8012DC00(Obj *o) {
    if (D_8009C295 == 0) {
        u8 *child = func_80018354();

        if (child != NULL) {
            child[0] = 3;
            child[2] = 0x32;
            *(u16 *)(child + 0x2E) = D_801306F4;
            child[3] = D_801306F6;
            child[0xC] = D_801306F8;
            *(u16 *)(child + 0x12) = D_801306FA;
            *(u16 *)(child + 0x16) = D_801306FC;
            {
                u16 z = D_801306FE;

                child[0x6B] = 0;
                *(u16 *)(child + 0x1A) = z;
            }
            D_8009C291 = 0;
        }
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012DCCC(void) {
}

/* Set the object state to 3. */
void func_8012DCD4(Obj *obj) {
    obj->unk4 = 3;
}


/* Spawn the configured child unless progress suppresses it. */
void func_8012DCE0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C62B & 8) {
            goto release;
        }
        if (D_8009C295 == 0) {
            u8 *child = func_80018354();

            if (child != NULL) {
                child[0] = 3;
                child[2] = 0x32;
                *(u16 *)(child + 0x2E) = D_801306F4;
                child[3] = D_801306F6;
                child[0xC] = D_801306F8;
                *(u16 *)(child + 0x12) = D_801306FA;
                *(u16 *)(child + 0x16) = D_801306FC;
                {
                    u16 z = D_801306FE;

                    child[0x6B] = 0;
                    *(u16 *)(child + 0x1A) = z;
                }
                D_8009C291 = 0;
            }
        }
        {
            u8 state = obj->unk4;

            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk4 = state + 1;
        }
        break;
    case 1:
        break;
    case 2:
    release:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

typedef struct {
    u16 flags;
    s16 subtype, variant;
    s16 x, y, z;
    s16 priority;
} SpawnData;

extern SpawnData D_80130704[];

/* Spawn at the configured position or start at the player with a target position. */
inline void func_8012DE28(s16 index, s16 fixed) {
    SpawnData *data = &D_80130704[index];
    Obj *obj = func_80018354();

    if (obj != NULL) {
        obj->unk0 = 4;
        obj->unk2 = 0x32;
        obj->unk2E = data->flags;
        obj->unk3 = data->subtype;
        obj->unkC = data->variant;
        obj->unk6B = data->priority;
        if (fixed) {
            obj->unk40->h.i = data->x;
            obj->y.h.i = data->y;
            obj->z.h.i = data->z;
            obj->unk82 = 0;
            obj->unk80 = 0;
        } else {
            obj->unk7C = data->x;
            obj->unk7E = data->y;
            obj->unk40->h.i = D_800A5398.unk40->h.i;
            obj->y.h.i = D_800A5398.y.h.i;
            obj->z.h.i = data->z;
            obj->unk82 = 3;
            obj->unk80 = 3;
        }
    }
}

extern SpawnData D_8013074C;
extern u8 D_8009C144, D_8009C28C[];

/* Spawn the base object and one fixed object per enabled progress flag. */
void func_8012DF50(Obj *parent) {
    Obj *obj = func_80018354();
    s16 i;

    if (obj != NULL) {
        obj->unk0 = 3;
        obj->unk2 = 0x32;
        obj->unk2E = D_8013074C.flags;
        obj->unk3 = D_8013074C.subtype;
        obj->unkC = D_8013074C.variant;
        obj->x.h.i = D_8013074C.x;
        obj->y.h.i = D_8013074C.y;
        obj->z.h.i = D_8013074C.z;
    }
    for (i = 0; i < 5; i++) {
        if (D_8009C28C[i]) {
            func_8012DE28(i, 1);
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012E0C4);

/* Enter substate 2 when all five progress flags are set. */
inline void func_8012E344(Obj *obj) {
    s16 i;

    if (obj->unk6 != 0) {
        return;
    }
    obj->unk5 = 0;
    obj->unk6 = 0;
    if (D_8009C144 == 0xFF) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (!D_8009C28C[i]) {
            return;
        }
    }
    obj->unk5 = 2;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012E3BC);

void func_8012E0C4(Obj *obj);
void func_8012E3BC(Obj *obj);

/* Dispatch the current substate and check progress in substate 1. */
inline void func_8012E524(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8012E0C4(obj);
        break;
    case 1:
        func_8012E344(obj);
        break;
    case 2:
        func_8012E3BC(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_8012E600(Obj *obj) {
    obj->unk4 = 3;
}

/* Skip disabled events or initialize and dispatch their progress checks. */
void func_8012E60C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if ((D_8009C62B & 8) || D_8009C144 == 0xFF) {
            obj->unk4 = 3;
            break;
        }
        func_8012DF50(obj);
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk4++;
        break;
    case 1:
        func_8012E524(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Advance the state and clear both substates. */
void func_8012E7A0(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012E7B8);

void func_8012E7B8(Obj *obj);

/* Run the object update while substate 5 is zero. */
inline void func_8012E910(Obj *obj) {
    if (obj->unk5 == 0) {
        func_8012E7B8(obj);
    }
}

/* Set the object state to 3. */
void func_8012E940(Obj *obj) {
    obj->unk4 = 3;
}

/* Skip to release when flag 8 is set, otherwise start and update the task. */
void func_8012E94C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C62B & 8) {
            obj->unk4 = 3;
        } else {
            obj->unk4++;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012E910(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012EA0C);

void func_8012EA0C(Obj *obj);

/* Run the object update. */
void func_8012EC84(Obj *obj) {
    func_8012EA0C(obj);
}

extern SBoxAttr D_8013075C[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012ECA4(Obj *obj) {
    obj->unk6C = D_8013075C[obj->unk3].box[0];
    obj->unk6E = D_8013075C[obj->unk3].box[1];
    obj->unk70 = D_8013075C[obj->unk3].box[2];
    obj->unk72 = D_8013075C[obj->unk3].box[3];
    obj->unk1E = D_8013075C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8013075C[obj->unk3].idx];
    obj->unk24 = D_8013075C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkF = -6;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_8012EDFC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012ECA4(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012EA0C(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8012B2B4", func_8012EEA4);

void func_8012EEA4(Obj *obj);

/* Wait for the progress flags before running the active update. */
void func_8012F3EC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && !D_8009C333) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012EEA4(obj);
        break;
    }
}

extern SBoxAttr D_80130768[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012F460(Obj *obj) {
    obj->unk6C = D_80130768[obj->unk3].box[0];
    obj->unk6E = D_80130768[obj->unk3].box[1];
    obj->unk70 = D_80130768[obj->unk3].box[2];
    obj->unk72 = D_80130768[obj->unk3].box[3];
    obj->unk1E = D_80130768[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130768[obj->unk3].idx];
    obj->unk24 = D_80130768[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8 = 0x780A;
    obj->unk0 = 3;
    obj->unk8C = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Start the active substate once the progress flags permit it. */
void func_8012F5D0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012F460(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (D_8009C113 == 1 && !D_8009C333) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_8012EEA4(obj);
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
