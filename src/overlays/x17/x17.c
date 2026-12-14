#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80118CE0[];
extern SAnimSet D_80118CEC[];
extern u8 *D_8009B698;
extern u8 D_8009C124;
extern u8 D_8009C33E;
extern u8 D_8009C349;
extern void func_8001891C(s32 *obj);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011546C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801158DC);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80115C70);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116068);

/* Select the object's animation and set its starting frame. */
inline void func_80116520(Obj *obj, u16 animation, s16 frame) {
    obj->unk24 = D_80118CE0[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

extern u8 D_8009C172;

/* Run the contact interaction or switch to walking on the pending event. */
void func_80116574(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCA0.unkA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            func_80116520(obj, 2, 0);
            obj->unk90 = func_800307AC(2, 0x2C, &pos);
            obj->unk6++;
        } else if (D_8009BCA0.unk8) {
            if (D_8009BCA0.unk9 == 60 && D_8009C172 == 1) {
                obj->unk5 = 3;
                obj->unk6 = 0;
            }
            D_8009BCA0.unk8 = 0;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80116520(obj, 0, 0);
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the initial timer store before the flag check. */
            *(volatile s16 *)&obj->unk20 = 4;
            D_1F8001C6 = 0;
            if (D_8009C172 == 0) {
                func_8001E220(0x66, 1, 1);
                obj->unk20 = 200;
            }
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        func_80116520(obj, 0, 0);
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011685C);

/* Walk left, switching the player state after 60 updates. */
void func_80116BB4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_8009BCA0.unkA = 1;
        D_8009BCA0.unk7 = 1;
        D_8009C618 = 2;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        func_80116520(obj, 1, 0);
        obj->unk2E = 1;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        obj->unk40->h.i -= 2;
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            func_80029944(60, 1);
            D_8009C33E = 1;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0x31;
            D_800A5398.unk6 = 0;
            func_80029944(60, 1);
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk40->h.i -= 2;
        func_80022A50(obj);
        break;
    }
}

/* Start a scripted interaction on contact and restore the actor and player afterward. */
void func_80116D3C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            func_80116520(obj, 2, 0);
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 0x30, &pos);
            if (!D_8009C349) {
                D_8009C349 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 0x32, 2);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80116520(obj, 0, 0);
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        func_80116520(obj, 0, 0);
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116FD4);

typedef struct {
    u8 bounds[4];
    s16 unk4;
    s16 texture;
    void **anims;
} X17Setup;

extern X17Setup D_80118CD8[];

/* Initialize bounds and animation, then request release if unkBA is zero and the flag is 0xFF. */
void func_801171EC(Obj *obj) {
    obj->unk6C = D_80118CD8[obj->unk3].bounds[0];
    obj->unk6E = D_80118CD8[obj->unk3].bounds[1];
    obj->unk70 = D_80118CD8[obj->unk3].bounds[2];
    obj->unk72 = D_80118CD8[obj->unk3].bounds[3];
    obj->unk1E = D_80118CD8[obj->unk3].unk4;
    obj->unk3C = D_1F8002C8[D_80118CD8[obj->unk3].texture];
    obj->unk24 = D_80118CE0[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (obj->unkBA == 0 && D_8009C155 == 0xFF) {
        obj->unk4 = 3;
    }
}

void func_80116FD4(Obj *obj);

/* Initialize, update or release the actor according to its lifecycle state. */
void func_80117364(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801171EC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80116FD4(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Select the object's animation from the second table and set its starting frame. */
inline void func_8011740C(Obj *obj, u16 animation, s16 frame) {
    obj->unk24 = D_80118CEC[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

/* Start the subtype's interaction, wait for completion and restore the actor's facing. */
void func_80117460(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCA0.unkA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            func_8011740C(obj, 2, 0);
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            switch (obj->unk3) {
            case 0:
                obj->unk90 = func_800307AC(2, 0x23, &pos);
                break;
            case 1:
                obj->unk90 = func_800307AC(2, 0x27, &pos);
                break;
            }
            obj->unk6 = 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        func_8011740C(obj, 0, 0);
        obj->unk2E = *(u16 *)obj->padBC;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 1;
        obj->unk6 = 0;
        break;
    }
}

/* Return immediately. */
void func_80117680(void) {
}

/* Advance the animation or run the secondary state handler. */
inline void func_80117688(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80117460(obj);
        break;
    }
}

extern X17Setup D_80118CE4[];
extern u8 D_8009C182;

/* Initialize the second actor type and choose its starting substate. */
void func_801176D8(Obj *obj) {
    obj->unk6C = D_80118CE4[obj->unk3].bounds[0];
    obj->unk6E = D_80118CE4[obj->unk3].bounds[1];
    obj->unk70 = D_80118CE4[obj->unk3].bounds[2];
    obj->unk72 = D_80118CE4[obj->unk3].bounds[3];
    obj->unk1E = D_80118CE4[obj->unk3].unk4;
    obj->unk3C = D_1F8002C8[D_80118CE4[obj->unk3].texture];
    obj->unk24 = D_80118CEC[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    /* Keep the rotation reset before the substate flag load. */
    *(volatile s32 *)&obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (D_8009C182) {
        obj->unk5 = 1;
    }
}

/* Initialize, update or release the actor using the second animation table. */
void func_8011784C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801176D8(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80117688(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Return immediately. */
void func_8011792C(void) {
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117934);

/* Set the object's state to 3. */
void func_80117BC4(Obj *obj) {
    obj->unk4 = 3;
}

void func_80117934(Obj *obj);

/* Advance the task, run its update in state 1 and release it in state 3. */
void func_80117BD0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        break;
    case 1:
        func_80117934(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* NONMATCHING notes: spawn loop, 17/137 words differ in the two flag loads' shared base and prologue scheduling. */
INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117C5C);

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

void func_80117C5C(Obj *obj);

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

extern X17Spawn *D_80118DA8;
extern u8 D_8009C1A2;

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

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801181F0);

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
