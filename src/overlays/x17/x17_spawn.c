#include "common.h"
#include "agentS_obj.h"

extern u8 D_8009C124;

typedef struct {
    s16 flags;
    u16 unk2;
    u16 animation;
    s16 unk6, unk8, unkA, unkC;
    u16 unkE;
    s16 unk10;
    s16 x, y, z;
    s16 subtype, variant;
} X17Spawn;

extern X17Spawn *D_80118D50;

/* Spawn the actor list and apply the release flags to linked actors. */
void func_80117C5C(Obj *parent) {
    X17Spawn *list = D_80118D50;
    X17Spawn *entry;
    Obj *obj;
    s16 i;
    u8 *flags;
    s32 active;

    i = 0;
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    active = 1;
    flags = &D_8009C1A9;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj != NULL) {
                obj->unk2 = 0x1A;
                obj->unk0 = active;
                obj->unkA = 0x10;
                obj->unk2E = entry->unk2;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj != NULL) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->unk2;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->animation;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unkE;
                obj->unk74 = entry->unk6;
                obj->unk76 = entry->unk8;
                obj->unk78 = entry->unkA;
                obj->unk7A = entry->unkC;
                obj->unk90 = parent;
                if (obj->unkBA == active) {
                    if (flags[0] != obj->unkBA) {
                        obj->unk4 = 2;
                    }
                    if (flags[0x1A0]) {
                        obj->unk4 = 2;
                    }
                }
            }
        }
    }
}

/* Clear byte 0x1E of D_8009B698 when the player value is in range. */
void func_80117E80(void) {
    if ((u32)((u16)D_800A53D8[1] - 0x100) < 0x90 && D_8009C33E == 0) {
        D_8009B698[0x1E] = 0;
    }
}

/* Set the object's state to 3. */
void func_80117ED0(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, apply its range check, advance or release it. */
void func_80117EDC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80117C5C(obj);
        obj->unk4++;
        break;
    case 1:
        if ((u32)((u16)D_800A53D8[1] - 0x100) < 0x90 && D_8009C33E == 0) {
            D_8009B698[0x1E] = 0;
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

extern X17Spawn *D_80118DA8;

/* Spawn each list entry, registering type-0x32 actors in the script slots. */
void func_80117FBC(Obj *parent) {
    X17Spawn *list = D_80118DA8;
    X17Spawn *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj != NULL) {
                obj->unk2 = 0x1A;
                obj->unk0 = 1;
                obj->unkA = 0x10;
                obj->unk2E = entry->unk2;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj != NULL) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->unk2;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->animation;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unkE;
                obj->unk74 = entry->unk6;
                obj->unk76 = entry->unk8;
                obj->unk78 = entry->unkA;
                obj->unk7A = entry->unkC;
                D_8009E640[i] = obj;
                /* Keep the parent store ahead of the position override check. */
                *(Obj *volatile *)&obj->unk90 = parent;
                if (D_8009C1A2) {
                    switch (obj->unk3) {
                    case 0:
                        obj->x.h.i = 100;
                        obj->unk2E = 0;
                        break;
                    case 1:
                        obj->x.h.i = 160;
                        obj->unk2E = 0;
                        break;
                    }
                }
            }
        }
    }
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17_spawn", func_801181F0);

/* Set the object's state to 3. */
void func_80118A90(Obj *obj) {
    obj->unk4 = 3;
}

void func_801181F0(Obj *obj);

/* Manage the object list through initialization, update and release. */
void func_80118A9C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80117FBC(obj);
        obj->unk4++;
        if (D_8009C124 != 0xFF) {
            goto done;
        }
        goto release_next_update;
    case 1:
        func_801181F0(obj);
        break;
    case 2:
    release_next_update:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
done:
    return;
}
