#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_80118C2C);

typedef struct {
    u8 layer;
    u8 pad;
    s16 attribute;
    u16 clutX, clutY;
    void **animations;
} X09SpriteType;

extern X09SpriteType D_80129F04[];

/* Set up a sprite, then draw and animate it relative to the camera. */
void func_80118EFC(Obj *obj) {
    u8 state = obj->unk4;
    X09SpriteType *type;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk2E = 1;
        obj->unkD = 1;
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        type = &D_80129F04[obj->unk3];
        obj->unk1E = type->attribute;
        obj->unk8 = GetClut(type->clutX, type->clutY);
        obj->unkF = type->layer;
        obj->unk24 = type->animations[obj->unkC];
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        /* Keep the Y camera load after the X store. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

typedef struct {
    s16 x, y, z;
    s16 pad;
} X09PathPoint;

typedef struct {
    s16 segment;
    s16 pad;
    s16 azimuth;
    s16 pitch;
    s32 remaining;
    s32 length;
} X09PathState;

extern X09PathPoint D_80129FD0[];

/* Advance past completed path segments and calculate the active segment angles. */
void func_8011907C(Obj *obj) {
    X09PathState *path = (X09PathState *)&obj->unkB4;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 length;

    for (;;) {
        s32 index = path->segment;

        dx = D_80129FD0[index + 1].x - D_80129FD0[index].x;
        dz = D_80129FD0[index + 1].z - D_80129FD0[index].z;
        dy = D_80129FD0[index + 1].y - D_80129FD0[index].y;
        length = SquareRoot0(dx * dx + dz * dz);
        if (length != 0) {
            path->length = length * 256;
            if (path->remaining < path->length) {
                break;
            }
            path->remaining -= path->length;
        }
        path->segment++;
    }
    path->pitch = ratan2(dy, length);
    path->azimuth = ratan2(dz, dx);
}

/* Position the object and player along the current path segment. */
void func_8011919C(Obj *obj) {
    X09PathState *path = (X09PathState *)&obj->unkB4;
    /* Keep the Y offset separate from the path index during scheduling. */
    register s32 dy __asm__("$3");

    obj->unk38 = (rsin(path->azimuth) * path->remaining) >> 20;
    obj->unk30 = (rcos(path->azimuth) * path->remaining) >> 20;
    obj->unk34 = (rsin(path->pitch) * path->remaining) >> 20;
    obj->x.h.i = D_80129FD0[path->segment].x + obj->unk30;
    dy = obj->unk34 - 8;
    obj->y.h.i = D_80129FD0[path->segment].y + dy;
    obj->z.h.i = D_80129FD0[path->segment].z + obj->unk38;
    D_800A5398.x.h.i = obj->x.h.i;
    D_800A5398.y.h.i = obj->y.h.i;
    D_800A5398.z.h.i = obj->z.h.i;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_801192AC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_801197F8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_801199F0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_80119B30);


/* Start and advance the rotation sequence when the player is in range. */
void func_80119D54(Obj *obj) {
    u8 phase = obj->unk6;

    switch (phase) {
    case 0:
        if ((u16)(obj->unk40->h.i - D_1F80016A + 32) < 65 &&
            (u16)(obj->y.h.i - D_1F80016E + 48) < 97) {
            s32 mode = D_800A543A;

            if (mode == 1) {
                break;
            }
            if (mode == 2) {
                obj->unk6 = phase + 1;
                obj->unk7E = 0;
            } else if (D_8009BCA2 == 0) {
                obj->unk6 = 3;
                obj->unk88 = 0xA00;
            }
        }
        break;
    case 1: {
        s32 angle = ((u32)obj->unk88 - 32) & 0xFFF;

        obj->unk88 = angle;
        if (angle <= 0xA00) {
            obj->unk6++;
        }
        break;
    }
    case 2:
        break;
    case 3: {
        s32 angle = ((u32)obj->unk88 + 32) & 0xFFF;

        obj->unk88 = angle;
        if (angle == 0) {
            obj->unk6 = 0;
        }
        break;
    }
    }
}


/* Update the paired rotating objects and synchronize their phases. */
void func_80119E94(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        break;
    case 1: {
        s32 subtype;

        func_80022E44(obj);
        subtype = obj->unk3;
        if (subtype == 0) {
            goto primary;
        }
        if (subtype == state) {
            goto paired;
        }
        break;
    primary:
        func_80119D54(obj);
        break;
    paired: {
        s32 phase = obj->unk6;
        s32 angle;

        switch (phase) {
        case 0: {
            u8 next = obj->unk90->unk6;

            obj->unk6 = next;
            if (next == 3) {
                obj->unk88 = 0x600;
            }
            break;
        }
        case 1:
            angle = ((u32)obj->unk88 + 32) & 0xFFF;
            obj->unk88 = angle;
            if (angle >= 0x600) {
                obj->unk6++;
            }
            break;
        case 2:
            break;
        case 3:
            angle = ((u32)obj->unk88 - 32) & 0xFFF;
            obj->unk88 = angle;
            if (angle == 0) {
                obj->unk6 = 0;
            }
            break;
        }
        break;
    }
    }
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_sprite", func_8011A01C);
