#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80118CE0[];
extern SAnimSet D_80118CEC[];
extern u8 *D_8009B698;
extern u8 D_8009C124;
extern u8 D_8009C33E;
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
void func_80116520(Obj *obj, u16 animation, s16 frame) {
    obj->unk24 = D_80118CE0[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116574);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116814);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_8011685C);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116BB4);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116C78);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80116D3C);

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

/* NONMATCHING notes: spawn entries and attach scripted objects, 100/141 words differ; GCC allocates the loop registers and stack frame differently. */
INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_80117FBC);

INCLUDE_ASM("asm/overlays/x17/nonmatchings/x17", func_801181F0);

/* Set the object's state to 3. */
void func_80118A90(Obj *obj) {
    obj->unk4 = 3;
}

void func_80117FBC(Obj *obj);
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
