#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801155C8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80115608);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801158DC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801158F0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80115C70);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80115D0C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80115F20);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801160A0);

void func_801155C8(Obj *obj);
void func_801158F0(Obj *obj);
void func_80115F20(Obj *obj);

/* Select the object update for the current area. */
void func_80116120(Obj *obj) {
    switch (D_8009BCCA) {
    case 0:
        func_801155C8(obj);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_801158F0(obj);
        break;
    case 6:
        func_80115F20(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011619C);

void RotMatrix(void *, void *);

/* Initialize the object matrix and set its rotation. */
void func_801167B4(Obj *obj) {
    GteSVec rotation;
    void *matrix = (u8 *)obj + 0x48;

    func_80024AEC(matrix);
    rotation.x = obj->unk84;
    rotation.y = obj->unk88;
    rotation.z = obj->unk8C;
    RotMatrix(&rotation, matrix);
}

/* Rotate the local offset by the parent's matrix and record the X and Y movement. */
void func_80116814(Obj *obj) {
    GteMatrix unused; /* Preserve the stack slot before the local vector. */
    GteSVec offset;
    Obj *parent = obj->unk90;
    GteMatrix *matrix = (GteMatrix *)obj->pad48;

    obj->x.h.i = matrix->t[0];
    obj->y.h.i = matrix->t[1];
    obj->z.h.i = matrix->t[2];
    func_80024AEC(matrix);
    offset.x = obj->unk30 >> 16;
    offset.y = obj->unk34 >> 16;
    offset.z = obj->unk38 >> 16;
    SetRotMatrix(parent->pad48);
    ApplyRotMatrix(&offset, matrix->t);
    matrix->t[0] += parent->x.h.i;
    matrix->t[1] += parent->y.h.i;
    matrix->t[2] += parent->z.h.i;
    obj->unk7C = matrix->t[0] - obj->x.h.i;
    obj->unk7E = matrix->t[1] - obj->y.h.i;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801168EC);

/* Oscillate the rotation by reversing acceleration at the two velocity limits. */
void func_80116B48(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk80 = 128;
        obj->unk74 = -2;
        obj->unk7A = obj->unk80;
        ((s32 *)&obj->unkB4)[2] = 0;
        obj->unk7++;
        break;
    case 1: {
        s32 *work = (s32 *)&obj->unkB4;

        work[2] += obj->unk80;
        obj->unk80 += obj->unk74;
        if (obj->unk80 == obj->unk7A || obj->unk80 == -obj->unk7A) {
            /* Widen before negation to keep the signed load. */
            s32 acceleration = obj->unk74;
            obj->unk74 = -acceleration;
        }
        obj->unk8C = work[2] >> 8;
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80116C00);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80116C78);

extern u8 D_8009C619;

/* Play the requested sound pair and move vertically until the timer expires. */
void func_80116C7C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C619) {
            if (obj->unk6A == 1) {
                obj->unk6 = 1;
                obj->unk20 = 32;
                obj->unk82 = 0x100;
                func_80020264(0x93, 1, 8, 120);
                func_8001FFE8(0x91);
            } else if (obj->unk6A == 2) {
                obj->unk6 = 2;
                obj->unk20 = 32;
                obj->unk82 = 0x100;
                func_80020264(0x94, 1, -8, 120);
                func_8001FFE8(0x92);
            }
        }
        break;
    case 1:
        obj->y.w -= obj->unk82 << 8;
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == -1) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Move down for a timed interval, selecting the next step from the initial flags. */
void func_80116DEC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C619 == 0) {
            obj->unk6 = 1;
            obj->unk6A = 3;
            obj->unk20 = 32;
            obj->unk82 = 256;
        } else {
            switch (obj->unk6A) {
            case 1:
                break;
            case 2:
                obj->unk6 = 2;
                obj->unk20 = 64;
                obj->unk82 = 256;
                func_80020264(0x94, 1, -8, 120);
                func_8001FFE8(0x92);
                break;
            }
        }
        break;
    case 1:
        obj->y.w += obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->y.w += obj->unk82 * 256;
        if (--obj->unk20 == -1) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80116F40);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80116FFC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011700C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117098);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117210);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801172E8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117334);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117390);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801173FC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011767C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117790);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801178B8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117B88);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80117C4C);

/* Spawn a type 0x26 object at its fixed starting position. */
void func_80117C60(void) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *x = obj->unk40;
        Fix32 *z;

        obj->unk0 = 1;
        obj->unk2 = 0x26;
        x->w = 0x7430000;
        z = obj->unk44;
        obj->y.w = (s32)0xFCC00000;
        z->w = 0xB540000;
        obj->unk3 = 0;
        obj->unkC = 0;
    }
}

extern s16 D_80129E08[][8];

/* Copy four coordinate pairs for the current frame and clear the third components. */
void func_80117CC0(Obj *obj) {
    s16 *coords = (s16 *)&obj->unkB4;

    coords[0] = D_80129E08[*(u16 *)obj->unk24][0];
    coords[1] = D_80129E08[*(u16 *)obj->unk24][1];
    coords[2] = 0;
    coords[4] = D_80129E08[*(u16 *)obj->unk24][2];
    coords[5] = D_80129E08[*(u16 *)obj->unk24][3];
    coords[6] = 0;
    coords[8] = D_80129E08[*(u16 *)obj->unk24][4];
    coords[9] = D_80129E08[*(u16 *)obj->unk24][5];
    coords[10] = 0;
    coords[12] = D_80129E08[*(u16 *)obj->unk24][6];
    coords[13] = D_80129E08[*(u16 *)obj->unk24][7];
    coords[14] = 0;
}

extern void *D_8012DD68[];

/* Copy the parent's position, link the child and reset its transform. */
static inline void attachChild(Obj *obj, Obj *child, s16 flags) {
    child->unk0 = 1;
    child->unk1D = obj->unk1D;
    child->unk1C = obj->unk1C;
    child->unk2 = obj->unk2;
    child->unk3 = obj->unk3;
    child->unk30 = 0;
    child->unk34 = 0;
    child->unk38 = 0;
    child->unk90 = obj;
    *child->unk40 = *obj->unk40;
    child->y = obj->y;
    *child->unk44 = *obj->unk44;
    child->unkA = obj->unkA;
    child->unk2E = flags;
    child->unkF = 0;
    child->unk84 = 0;
    child->unk88 = 0;
    child->unk8C = 0;
    child->unk5C = child->x.h.i;
    *(s32 *)child->pad60 = child->y.h.i;
    child->unk64 = child->z.h.i;
    child->unk4++;
}

/* Set up the animated object and allocate a child with the other frame. */
void func_80117DD0(Obj *obj) {
    Obj *child;
    u32 *model = &D_1F8002E8;

    obj->unk1E = 1;
    obj->unkD = 0;
    obj->unkE = 0;
    obj->unk3C = *model;
    obj->unk3 = 1;
    obj->unkC = 1;
    obj->unk24 = D_8012DD68[1];
    func_800229FC(obj);
    func_80117CC0(obj);
    obj->unk20 = 0;

    child = func_800183E4();
    if (child != NULL) {
        attachChild(obj, child, 1);
        child->unk1E = 1;
        child->unkD = 0;
        child->unkE = 0;
        child->unk3C = *model;
        child->unk3 = 0;
        child->unkC = 0;
        child->unk24 = D_8012DD68[0];
        func_80117CC0(child);
    }
}

extern void *D_8012DD90[];

/* Set the four sprite corners at a common depth. */
static inline void setCorners(Obj *obj, s16 left, s16 top, s16 right, s16 bottom) {
    s16 *coords = (s16 *)&obj->unkB4;

    coords[0] = left;
    coords[1] = top;
    coords[2] = 0;
    coords[4] = right;
    coords[5] = top;
    coords[6] = 0;
    coords[8] = left;
    coords[9] = bottom;
    coords[10] = 0;
    coords[12] = right;
    coords[13] = bottom;
    coords[14] = 0;
}

/* Set up two sprites with separate palettes and fixed corner coordinates. */
void func_80117F48(Obj *obj) {
    Obj *child;
    u32 *model = &D_1F8002E8;

    setCorners(obj, -32, -36, 16, 12);
    obj->unk1E = 11;
    obj->unkD = 1;
    obj->unk8 = GetClut(288, 481);
    obj->unkE = 0;
    obj->unk3C = *model;
    obj->unk3 = 1;
    obj->unk24 = D_8012DD90[2];
    obj->unk20 = 0;
    child = func_800183E4();
    if (child != NULL) {
        u32 childModel;
        void *frame;

        attachChild(obj, child, 0x81);
        child->unk1E = 11;
        child->unkD = 1;
        child->unk8 = GetClut(288, 494);
        child->unkE = 0;
        childModel = *model;
        child->unk3 = 0;
        frame = D_8012DD90[0];
        setCorners(child, -43, -76, 30, 12);
        child->unk3C = childModel;
        child->unk24 = frame;
    }
}

/* Count down from 60, then spawn two type-0x2C objects on opposite sides. */
void func_80118150(Obj *obj) {
    Obj *child;
    u8 step = obj->unk6;

    switch (step) {
    case 0:
        obj->unk6 = step + 1;
        obj->unk20 = 60;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x2C;
            child->unk40->w = obj->unk40->w - (22 << 16);
            child->y = obj->y;
            child->unk44->w = obj->unk44->w - (26 << 16);
            child->unk3 = 1;
            child->unk8C = 0xC0;
        }
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x2C;
            child->unk40->w = obj->unk40->w + (14 << 16);
            child->y = obj->y;
            child->unk44->w = obj->unk44->w - (22 << 16);
            child->unk3 = 0;
            child->unk8C = 0x40;
        }
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801182CC);

void func_801182CC(Obj *obj);
void func_8011869C(Obj *obj);

/* Initialize and update the sprite pair, resuming from state 2 in mode 32. */
void func_80118500(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 step = obj->unk5;

        switch (step) {
        case 0:
            obj->unk5 = step + 1;
            break;
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk5C = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->unk64 = obj->z.h.i;
            if (obj->unk2E & 0x80) {
                func_80117F48(obj);
            } else {
                func_80117DD0(obj);
            }
            break;
        }
        break;
    }
    case 1:
        if (D_8009BCA0.unk2C != 32 && D_8009BCA2 == 1) {
            obj->unk4 = state + 1;
            break;
        }
        func_80116814(obj);
        if (obj->unk2E & 0x80) {
            func_801182CC(obj);
        } else {
            func_80022E44(obj);
            if (obj->unk3 != 0) {
                func_8011869C(obj);
            }
        }
        break;
    case 2:
        if (D_8009BCA0.unk2C == 32) {
            obj->unk4 = state - 1;
        }
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011869C);

extern void **D_80129EE8[];
extern u16 D_80129EF4[], D_80129EFC[];

/* Decode scale and rotation from the two nibbles of the sprite parameter. */
void func_80118ABC(Obj *obj) {
    u8 state = obj->unk4;
    u32 scale, rotation;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 10;
        obj->unkD = 1;
        obj->unk8 = ((D_80129EFC[obj->unk3] + obj->unkC) << 6) |
                    ((D_80129EF4[obj->unk3] >> 4) & 0x3F);
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_80129EE8[obj->unk3][0];
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
        func_80022D3C(obj, 200);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80118C2C);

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

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801192AC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80119404);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80119798);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801197F8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801199F0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80119B30);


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

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A01C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A1E4);

typedef struct {
    u8 subtype;
    s8 x;
    s8 y;
    s8 z;
} X09SpawnOffset;

extern X09SpawnOffset D_8012A560[];

/* Spawn a child at the signed offset selected by the table index. */
Obj *func_8011A268(Obj *parent, s32 index) {
    Obj *child = func_80018354();
    u8 subtype;

    if (child == NULL) {
        return NULL;
    }
    child->unk0 = 1;
    child->unk1D = 0;
    child->unk2 = 10;
    subtype = D_8012A560[index].subtype;
    child->unkC = 0;
    child->unkA = 0;
    child->unk2E = 1;
    child->unkF = 0;
    child->unk3 = subtype;
    child->unk30 = D_8012A560[index].x;
    child->unk34 = D_8012A560[index].y;
    child->unk38 = D_8012A560[index].z;
    child->x.w = child->unk30 * 65536 + parent->x.w;
    child->y.w = child->unk34 * 65536 + parent->y.w;
    child->z.w = child->unk38 * 65536 + parent->z.w;
    child->unk90 = parent;
    child->unk94 = NULL;
    return child;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A36C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A650);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A6F8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011A858);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011AA0C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011AC30);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011AE5C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011B328);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011B65C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011B7E4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011B91C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011BA78);


/* Check player overlap while the event is active and the player can interact. */
s32 func_8011BB80(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011BC94);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011BD20);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011BE24);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011BFF8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011C0D4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011C4CC);

extern u8 D_8009C360;
void func_80033FF0(s32 kind, s16 x, s16 y, s16 z);

/* Clear the event flag and trigger the positional effect when enabled. */
void func_8011C678(Obj *obj) {
    u8 enabled = D_8009C360;

    D_8009C25F = 0;
    if (enabled != 0) {
        func_80033FF0(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

void func_800EDD9C(Obj *);
extern Obj *D_8009C650;

/* Clear motion, update the linked object's rotation, and enter substate 3. */
void func_8011C6BC(Obj *obj) {
    obj->unk69 = 0;
    obj->unkAC = 3;
    obj->unk9C = 0;
    obj->unk7C = 0;
    obj->unk7E = 0;
    obj->unk80 = 0;
    obj->unk82 = 0;
    obj->unkB2 = 0;
    func_800EDD9C(obj);
    D_8009C650->unk8C = (0x100 - (u32)obj->unk8C) & 0xFF;
    obj->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011C730);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011C914);

extern Obj *D_8009E454;

/* Move the rotation center, position the sprite and update its phase. */
void func_8011C9C4(Obj *obj, s32 unused, s32 angle) {
    Obj *center = D_8009E454;
    s32 phase;
    u16 flags;
    u8 *state;
    s32 initial;

    obj->unk30 += center->unk7C;
    flags = obj->unk2E;
    obj->unk34 += center->unk7E;
    if (flags & 1) {
        phase = (0x1BF - angle) & 0xFF;
        obj->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + obj->unk30;
        obj->y.h.i = func_8002299C(phase, D_8009B698[1]) + obj->unk34;
        obj->unk84 = 0;
        obj->unk8C = 256 - (u8)angle;
    } else {
        phase = (angle + 0xC0) & 0xFF;
        obj->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + obj->unk30;
        obj->y.h.i = func_8002299C(phase, D_8009B698[1]) + obj->unk34;
        obj->unk84 = 0;
        obj->unk8C = (u8)angle;
    }
    state = D_8009B698;
    initial = *(s16 *)(state + 14);
    if (state[8]) {
        phase = initial - *(s16 *)(state + 2);
    } else {
        phase = initial + *(s16 *)(state + 2);
    }
    *(s16 *)(state + 14) = phase;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CB24);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CC08);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CCE8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CE24);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CF50);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011CF9C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D098);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D1A8);

extern u8 D_80010DB0[], D_80114638[];

/* Play the cue, select the animation, and advance the substate. */
void func_8011D3A8(Obj *obj) {
    s32 index;
    u8 state;
    u8 rotation;

    func_800200EC(0x1C, 0x7F);
    obj->unk9C = 0;
    obj->unk24 = D_80010DB0;
    func_80022A24(obj, 4);
    index = obj->unkB0;
    state = obj->unk6;
    obj->unkAA = 0;
    obj->unk88 = 0;
    rotation = D_80114638[index];
    obj->unk6 = state + 1;
    obj->unk8C = rotation;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D41C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D4F4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D6A8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011D9CC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011DA00);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011DE38);

/* NONMATCHING notes: type-0x1C collision queue scan, 1/98 words differ in the order of the two X offset operands. */
INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011E00C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011E194);

extern u8 D_8009C481, D_8007DD88[];
extern void (*D_8007DE28[])(Obj *);

/* Initialize or release the item and dispatch its subtype-specific action. */
void func_8011E46C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C481 != 0 || D_8009C26E != 0) {
            obj->unk4 = 3;
        } else {
            func_8003FDD4(obj);
            obj->unk0 = 2;
            obj->unk4++;
        }
        break;
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011E584);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011ECB0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011EE90);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011F108);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011F324);

u8 *func_8011ECB0(void *, void *);
u8 *func_8011EE90(void *, void *);
u8 *func_8011F108(void *, void *);
u8 *func_8011F324(void *, void *);
u8 *func_8002564C(void *, void *, void *);
u8 *func_80025810(void *, void *, void *);
u8 *func_80025A38(void *, void *, void *);

/* Submit each primitive group from the model to the ordering table. */
void func_8011F5C4(void *model, void *ot) {
    u8 *group = func_8011ECB0(model, ot);

    group = func_8011EE90(group, ot);
    group = func_8011F108(group, ot);
    group = func_8011F324(group, ot);
    group = func_8002564C(group, group + 4, ot);
    group = func_80025810(group, group + 4, ot);
    group = func_80025A38(group, group + 4, ot);
    func_80025C14(group, group + 4, ot);
}

extern u8 D_8009C356;

/* Set the first object's reaction fields on overlap with a subtype-zero object. */
void func_8011F650(Obj *obj, Obj *other) {
    if (other->unk3 != 0) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 33) {
        return;
    }
    if ((u16)(obj->unk70 + (obj->y.h.i - other->y.h.i + 32)) <= obj->unk72 + 64 &&
        D_8009C356 == 1) {
        ((u8 *)obj)[0xA8] = 8;
        ((u8 *)obj)[0xA0] = 1;
    }
}

s16 func_80051284(void *, void *);
extern u8 D_8009C132;

/* Link the objects and trigger the contact effect when the progress flag permits. */
void func_8011F710(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);
    u8 progress;

    if (hit == 0) {
        return;
    }
    progress = D_8009C132;
    if (progress != 1 || hit >= 3 || obj->unkAC != progress) {
        return;
    }
    other->unk0 = 2;
    other->unk4 = 2;
    other->unk5 = 0;
    other->unk6 = 0;
    other->unk69 = 0;
    other->unkF = obj->unkF + 1;
    *(Obj **)((u8 *)obj + 0xE4) = other;
    obj->unkAC = 2;
    func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011F7C0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011FC08);

s32 func_80052624(u8 *, u8 *);

/* Select a contact response and spawn the type-0x1C effect when needed. */
void func_8011FD70(Obj *obj, Obj *other) {
    s32 result;
    Obj *effect;
    u16 facing;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        other->unk7A = obj->unk2E & 1;
        result = func_80050BBC((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (!(other->unk0 & 2)) {
                    other->unk0 = 3;
                    other->unk4 = 2;
                    other->unk5 = 0;
                    other->unk6 = 0;
                }
            } else if (other->unkB4 != 3) {
                if (obj->unk2 == 1) {
                    if (obj->unk3 == 4 && (obj->unkD | other->unkD)) {
                        effect = func_80018354();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 0x1C;
                            effect->unk3 = 4;
                            effect->unkC = 4;
                            effect->x.h.i = other->x.h.i;
                            effect->y.h.i = other->y.h.i;
                            effect->z.h.i = other->z.h.i;
                        }
                    }
                }
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                other->unk2E = ~facing & 1;
            }
        }
        D_1F80019E = 0;
    }
}

s32 func_80050AD0(Obj *obj, Obj *other);

/* Apply the contact reaction and restore the player on a marked hit. */
void func_8011FEE4(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (func_80050AD0(obj, other)) {
            if (!(other->unk0 & 2)) {
                u16 facing;

                other->unk0 = 6;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk2E = facing & 1;
            }
            if (other->unk6A == 2) {
                D_800A5398.unk0 = 1;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
            }
            other->unk6A = 0;
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8011FFAC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120278);

/* Select the contact reaction and clear the scratchpad contact flag. */
void func_801204C4(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051090(obj, other);

    if (hit != 0) {
        u8 mode = obj->unkAC;

        if (mode == 1 && hit == mode) {
            if (other->unk0 == 5) {
                s32 x = obj->unk40->h.i;
                s32 otherX = other->unk40->h.i;

                if (otherX < x) {
                    obj->unkBE = 8;
                    obj->unkB0 = 1;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -1;
                }
            } else {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk69 = 0;
                *(Obj **)obj->padE4 = other;
                obj->unkAC = 2;
            }
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120598);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801205D8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120608);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120708);

extern u16 *D_1F800278;
u16 *func_80042610(s16, u8);
s16 func_80043740(void *, s32, s32, s32);

/* Select the collision stream and probe using the supplied mode and flag. */
s16 func_80120778(Obj *obj, s16 x, s16 y, s32 flag, u8 mode) {
    D_1F800278 = func_80042610(x, mode);
    return (s16)func_80043740(obj, x, y, (s16)((mode << 8) | (flag & 1)));
}

s16 func_80043B3C(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120814(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_80043B3C(obj, column, (s16)y);
}

s16 func_80044B0C(void *, s32, s32, s32);

/* Select the collision stream and pass its mode to the probe. */
s16 func_80120884(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    /* The explicit mask keeps GCC from sharing the first call's byte conversion. */
    return func_80044B0C(obj, column, (s16)y, mode & 0xFF);
}

s16 func_8004339C(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120904(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_8004339C(obj, column, (s16)y);
}

s16 func_800443CC(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120974(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_800443CC(obj, column, (s16)y);
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801209E4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120AC8);

/* Move both objects into reaction step 5 when a type-0x21 object overlaps its peer. */
void func_80120B3C(Obj *obj, Obj *other) {
    if (obj->unk2 != 0x21 || obj == other || other->unk0 == 2 ||
        obj->unk0 == 2 || obj->unk9A == 0) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i +
              (other->unk6C + (obj->unk6E - obj->unk6C))) > other->unk6E + obj->unk6E) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->unk70 + (obj->unk72 - obj->unk70))) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk0 = 2;
    other->unk4 = 2;
    other->unk5 = 5;
    other->unk6 = 0;
    obj->unk0 = 2;
    obj->unk4 = 2;
    obj->unk5 = 5;
    obj->unk6 = 0;
    D_1F80019E = 0;
}

extern s32 func_80056284(Obj *obj, Obj *other);

/* Run the object-pair check except for objects of type 0x1C. */
void func_80120C78(Obj *obj, Obj *other) {
    if (obj->unk2 != 0x1C) {
        func_80056284(obj, other);
    }
}

/* Test the facing-side limit and snap to it for small overshoots. */
s32 func_80120CA8(Obj *obj) {
    s16 *bounds = (s16 *)&obj->unkB4;

    if ((obj->unk3 & 0x7F) == 0) {
        Obj *parent = obj->unk90;

        if (obj->unk2E & 1) {
            bounds[4] = parent->x.h.i - parent->unk6C + 20;
        } else {
            bounds[5] = parent->x.h.i + (parent->unk6E - parent->unk6C) - 20;
        }
    }
    if (obj->unk2E & 1) {
        if (obj->x.h.i < bounds[4]) {
            if ((s16)(bounds[4] - obj->x.h.i) < 5) {
                obj->unk40->h.i = bounds[4];
            }
            return 1;
        }
    } else if (obj->x.h.i > bounds[5]) {
        if ((s16)(obj->x.h.i - bounds[5]) < 5) {
            obj->unk40->h.i = bounds[5];
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120D9C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120E90);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80120ECC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121070);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801210A4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801211A0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012137C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121410);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121468);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121748);

extern u8 D_8012A61C[];

/* Pick the next timed action based on camera range and the progress flag. */
void func_801217F0(Obj *obj) {
    s16 kind = obj->unkB4;
    s32 mismatch;
    s32 inRange;
    Fix32 *x;

    if (kind == 3) {
        mismatch = 0;
    } else {
        mismatch = kind != D_8009C619;
    }
    if (mismatch) {
        obj->unk5 = 3;
        goto reset;
    }
    if (obj->unk20 != 0) {
        return;
    }
    x = obj->unk40;
    obj->unk20 = 180;
    if (!((u16)(*(u16 *)0x1F80016A - (u16)x->h.i + 100) < 241)) {
        inRange = 0;
    } else {
        inRange = (u16)(*(u16 *)0x1F80016E - (u16)obj->y.h.i + 80) < 201;
    }
    if (inRange) {
        if (D_8012A61C[func_80022570() & 7] != 0) {
            return;
        }
        obj->unk5 = 7;
    } else {
        if (D_8012A61C[func_80022570() & 7] != 0) {
            return;
        }
        obj->unk5 = 2;
    }
reset:
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121900);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121C00);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121CD4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121CF0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121D5C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121F54);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80121FF4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012224C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122258);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012228C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122538);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801225D8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122734);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122B1C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122B6C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80122E44);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012302C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80123038);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80123168);

/* Advance the animation while substate 6 is zero. */
void func_80123870(Obj *obj) {
    if (obj->unk6 == 0) {
        func_80022A50(obj);
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801238A0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80123A14);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80123C18);

/* Lower the object, wait, then raise it and reset its active state. */
void func_80123FB4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unkA7 == 1) {
            obj->unk34 += 28 << 16;
            func_80116814(obj);
        } else {
            obj->x.w = obj->unk30;
            obj->y.w = obj->unk34 + (28 << 16);
            obj->z.w = obj->unk38;
        }
        obj->unk20 = 1200;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk0 = 5;
            obj->unk20 = 56;
            obj->unk6++;
            if (obj->unkA7 == 1) {
                func_80116814(obj);
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        if (obj->unkA7 == 1) {
            obj->unk34 -= 0x8000;
            func_80116814(obj);
        } else {
            obj->y.w -= 0x8000;
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk0 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80124148);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801244B0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012477C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80124D7C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80125410);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80125504);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801257A8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80125BD8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80126028);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801265D8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80126A14);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80126B64);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801274C8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801276EC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80127C00);

extern SAnimSet D_8012A62C[];

/* Select the animation and its starting frame. */
void func_80127E40(Obj *obj, s16 animation, s16 frame) {
    obj->unk24 = D_8012A62C[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

/* Start the animation and move left until the object becomes inactive. */
void func_80127E94(Obj *obj) {
    Fix32 *x;
    u8 subtype;
    u8 phase;
    s32 dx;
    s32 dy;

    switch (obj->unk6) {
    case 0:
        subtype = obj->unk3;
        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        phase = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = phase + 1;
        /* Fall through. */
    case 1:
        func_80022A50(obj);
        x = obj->unk40;
        dx = obj->unk7C * 256;
        x->w += dx;
        dy = obj->unk7E * 256;
        obj->y.w += dy;
        if (obj->unk1 == 0) {
            obj->unk6 = 2;
        }
        break;
    case 2:
        obj->unk4 = 2;
        break;
    }
}

extern u8 D_8009C134;

/* Run the dialogue interaction and restore the object's saved facing. */
void func_80127F8C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            u8 facing;

            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk24 = D_8012A62C[obj->unk3].anims[32];
            func_80022A24(obj, 0);
            facing = obj->unk68;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = facing & 1;
            if (!D_8009C134) {
                obj->unk90 = func_800307AC(2, 6, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 7, &pos);
            }
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012A62C[obj->unk3].anims[24];
            func_800229FC(obj);
            /* Set the default delay before the progress flag is read. */
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C134) {
                func_8001E220(0x28, 0, 0);
                obj->unk20 = 200;
            }
            D_800A544A = 0;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;

        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C134;

/* Move the sprite between its patrol bounds and advance on contact. */
void func_80128214(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1: {
        Fix32 *position;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        position = obj->unk40;
        obj->unk69 = 0;
        if (position->h.i < 1800) {
            obj->unk6 = 2;
        }
        break;
    }
    case 2: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 0;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = 256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        break;
    }
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        if (obj->unk40->h.i > 1920) {
            obj->unk6 = 0;
        }
        break;
    }
    if (obj->unk68 != 0) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
    if (D_8009C134 == 0xFF && obj->unk1 == 0) {
        obj->unk4 = 3;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_8012843C);

extern SBoxAttr D_8012A624[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012868C(Obj *obj) {
    obj->unk6C = D_8012A624[obj->unk3].box[0];
    obj->unk6E = D_8012A624[obj->unk3].box[1];
    obj->unk70 = D_8012A624[obj->unk3].box[2];
    obj->unk72 = D_8012A624[obj->unk3].box[3];
    obj->unk1E = D_8012A624[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012A624[obj->unk3].idx];
    obj->unk24 = D_8012A624[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk0 = 10;
    obj->unkD = 1;
    obj->unk8 = 0x7C12;
    obj->unk8C = 0;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}
void func_8012843C(Obj *);

/* Initialize, update, advance, or release the object. */
void func_801287FC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_8012868C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012843C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_801288A4);

/* Enter state 1 and clear both substates. */
inline void func_80128C48(Obj *obj) {
    obj->unk4 = 1;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80128C5C);

extern u8 D_800A5401;

/* Check player mode and position before starting the area event. */
inline s32 func_80128E14(void) {
    if (D_8009BCA2 == 0 || D_8009BCA0.unk0 != 0) {
        goto fail;
    }
    if (D_800A5401 == 0 && D_800A5460 == 0) {
        goto fail;
    }
    if ((u32)((u16)D_800A53D8[1] - 0x1034) >= 200) {
        goto fail;
    }
    if (D_800A53AE < -464) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

/* Set the object state to 3. */
inline void func_80128EAC(Obj *obj) {
    obj->unk4 = 3;
}

void func_80128C5C(Obj *obj);

/* Start the area event when the player meets its conditions, or finish the task. */
void func_80128EB8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128C48(obj);
        break;
    case 1:
        if (func_80128E14()) {
            func_80128C5C(obj);
        }
        break;
    case 2:
        func_80128EAC(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80128FE0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09", func_80129240);

void func_80129240(Obj *obj);

/* Run the object update. */
void func_80129A28(Obj *obj) {
    func_80129240(obj);
}

/* Set the object state to 3. */
void func_80129A48(Obj *obj) {
    obj->unk4 = 3;
}

void func_80128FE0(Obj *obj);

/* Initialize, update, close, or release the object according to its state. */
void func_80129A54(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128FE0(obj);
        obj->unk4++;
        break;
    case 1:
        func_80129240(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
