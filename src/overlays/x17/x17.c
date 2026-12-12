#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80118CE0[];
extern SAnimSet D_80118CEC[];
extern u8 *D_8009B698;
extern u8 D_8009C124;
extern u8 D_8009C33E;
extern u8 D_8009C349;
extern u8 D_8009C35F;
extern void func_8001891C(s32 *obj);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011546C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801155A8);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80115608);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801158DC);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80115C70);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80115D0C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116068);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801160A0);

/* Select the object's animation and set its starting frame. */
inline void func_80116520(Obj *obj, u16 animation, s16 frame) {
    obj->unk24 = D_80118CE0[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116574);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116814);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011685C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116BB4);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116C78);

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

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116FFC);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011700C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801171EC);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801172E8);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117364);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117390);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801173FC);

/* Select the object's animation from the second table and set its starting frame. */
void func_8011740C(Obj *obj, u16 animation, s16 frame) {
    obj->unk24 = D_80118CEC[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117460);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011767C);

void func_80117460(Obj *obj);

/* Advance the animation or run the secondary state handler. */
void func_80117688(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80117460(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801176D8);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117790);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011784C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801178B8);

/* Return immediately. */
void func_8011792C(void) {
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117934);

/* Set the object's state to 3. */
void func_80117BC4(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117BD0);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117C4C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117C5C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117C60);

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
