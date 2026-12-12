#include "common.h"
#include "agentS_obj.h"

typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u16 unk4;
    s16 unk6;
    void **animations;
} X05ObjectConfig;

extern u8 D_8009C370;
extern void func_80029788(s32, s32, s32);
extern X05ObjectConfig D_80116A14[];
extern void func_8001891C(s32 *obj);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115234);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115274);

extern void *D_801193B8[];

/* Set up a subtype animation, then update it relative to the camera. */
void func_80115330(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unkD = 0x81;
            obj->z.h.i = 130;
            obj->unkF = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        case 1:
            obj->unkD = 1;
            obj->z.h.i = 130;
            obj->unkF = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        case 2:
            obj->unkD = 1;
            obj->unkF = 1;
            obj->z.h.i = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        }
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        /* The scalar X store keeps the camera Y load after it. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_801154F8);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_801155A8);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115604);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115608);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_801158DC);

/* Spawn the helper when triggered and restore the saved flags when it finishes. */
void func_801159E0(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            u16 facing;
            u8 substate;
            u16 flags;

            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 0x33, &pos);
            D_8009BCA0.unkA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            facing = obj->unk68 & 1;
            substate = obj->unk6 + 1;
            flags = obj->unk2E;
            *(u16 *)obj->padBC = flags;
            obj->unk2E = facing;
            obj->unk6 = substate;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            u16 flags;

            obj->unk90->unk4 = 3;
            D_1F8001C6 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            if (!D_8009BCA0.unk7) {
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            flags = *(u16 *)obj->padBC;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = flags;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115B40);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115C70);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115CDC);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80115D0C);

/* Select a helper by the event flag and set the flag when the helper finishes. */
void func_80115E94(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            u16 facing;
            u8 substate;
            u16 flags;

            pos = *(SPos *)&obj->x;
            if (D_8009C370) {
                obj->unk90 = func_800307AC(2, 0x66, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 0x65, &pos);
            }
            D_8009BCA0.unkA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            facing = obj->unk68 & 1;
            substate = obj->unk6 + 1;
            flags = obj->unk2E;
            *(u16 *)obj->padBC = flags;
            obj->unk2E = facing;
            obj->unk6 = substate;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            u16 flags;
            u8 *flag = &D_8009C370;

            obj->unk90->unk4 = 3;
            if (!*flag) {
                func_80029788(0x41, 1, 1);
                *flag = 1;
            }
            D_1F8001C6 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            if (!D_8009BCA0.unk7) {
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            flags = *(u16 *)obj->padBC;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = flags;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80116048);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_801160A0);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_801161C8);

/* Load the object's subtype configuration and start its selected animation. */
void func_801163A0(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80116A14[obj->unk3].unk0;
    obj->unk6E = D_80116A14[obj->unk3].unk1;
    obj->unk70 = D_80116A14[obj->unk3].unk2;
    obj->unk72 = D_80116A14[obj->unk3].unk3;
    obj->unk1E = D_80116A14[obj->unk3].unk4;
    obj->unk3C = D_1F8002C8[D_80116A14[obj->unk3].unk6];
    obj->unk24 = D_80116A14[obj->unk3].animations[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkF = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
}

void func_801161C8(Obj *obj);

/* Initialize, animate, advance or remove the object according to its state. */
void func_801164F4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801163A0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801161C8(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_8011659C);

INCLUDE_ASM("asm/overlays/x05/nonmatchings/x05", func_80116814);

/* Return immediately. */
void func_80116968(void) {
}

/* Set the object's state to 3. */
void func_80116970(Obj *obj) {
    obj->unk4 = 3;
}

void func_8011659C(Obj *obj);

/* Spawn the object's dependents, advance its state, or release it. */
void func_8011697C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8011659C(obj);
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
