#include "common.h"
#include "agentS_obj.h"

extern void *D_8012CEA0[];

/* Select the sprite by subtype, then animate it relative to the camera. */
void func_80118C2C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        if (obj->unk3 == 5) {
            obj->unkA = 0;
        } else {
            obj->unkA = 7;
        }
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 3:
        case 4:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->z.h.i = 200;
            obj->unkF = 2;
            obj->unk24 = D_8012CEA0[obj->unkC];
            break;
        case 5:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->z.h.i = -100;
            obj->unkF = 2;
            obj->unk24 = D_8012CEA0[obj->unkC];
            break;
        case 6:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->z.h.i = 200;
            /* Read D_8009C436 after the depth store via the game-state array. */
            if (!D_8009BCA0.unk796) {
                obj->unk30 = 76;
            } else {
                obj->unk30 = 152;
            }
            obj->unkF = 2;
            obj->unk24 = D_8012CEA0[obj->unkC];
            break;
        case 7:
        case 8:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->z.h.i = 200;
            obj->unkF = 2;
            obj->unk24 = D_8012CEA0[obj->unkC];
            break;
        case 9:
            obj->unkD = 1;
            obj->unk1E = 14;
            obj->z.h.i = 100;
            obj->unkF = -18;
            obj->unk8 = GetClut(128, 510);
            obj->unk24 = D_8012CEA0[obj->unkC];
            break;
        }
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 5) {
            func_80022E44(obj);
        } else {
            obj->unk1 = 1;
            /* Keep the Y camera load after the X store. */
            *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
            obj->y.h.i = obj->unk34 - D_1F800186;
            func_80018C40(obj);
        }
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
    s16 speed;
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

extern u8 D_800A38B8[];
/* Scratchpad copy of the object position. A struct keeps each store after its load. */
extern struct { s32 x, y, z; } D_1F8000EC;
extern s16 D_1F800256;
extern Obj **D_1F80026C;

/* Move along the path by mode, then turn the object and the D_800A38B8 angles toward the path. */
void func_801192AC(Obj *obj) {
    s32 *cam = (s32 *)D_800A38B8;
    X09PathState *path = (X09PathState *)&obj->unkB4;
    s32 cur;
    s32 next;
    s16 diff; /* The 16-bit difference and its int copy give the original register use. */
    s32 d;
    s32 n;
    Obj **list;
    Obj *other;

    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        path->speed = 0x400;
        path->segment = 2;
        path->remaining = 0;
        obj->x.h.i = D_80129FD0[2].x;
        obj->y.h.i = D_80129FD0[path->segment].y - 8;
        obj->z.h.i = D_80129FD0[path->segment].z;
        func_8011907C(obj);
        break;
    found:
        other->unk0 = 6;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        goto advance;
    case 1:
        path->speed += 0x20;
        if (path->speed > 0xC00) {
            path->speed = 0xC00;
        }
        path->remaining += path->speed;
        if ((u32)path->length < (u32)path->remaining) {
            path->remaining -= path->length;
            path->segment++;
            func_8011907C(obj);
        }
        func_8011919C(obj);
        if (path->segment >= 0x66) {
            n = D_1F800256;
            list = D_1F80026C;
            if (n == 0) {
                goto advance;
            }
        scan:
            other = *list++;
            n--;
            if (other->unk0 & 3) {
                goto found;
            }
            if (n) {
                goto scan;
            }
        advance:
            obj->unk5++;
        }
        break;
    case 2:
        path->speed += 0x20;
        if (path->speed > 0xC00) {
            path->speed = 0xC00;
        }
        path->remaining += path->speed;
        if ((u32)path->length < (u32)path->remaining) {
            path->remaining -= path->length;
            path->segment++;
            func_8011907C(obj);
        }
        func_8011919C(obj);
        if (path->segment >= 0x6C) {
            obj->unk5++;
            D_8009BCA0.unk3D = 3;
            D_8009C0FC = 9;
            D_8009BCA0.unk4 = 0;
            D_8009C0FE = 0;
            D_8009C108 = 2;
        }
        break;
    case 3:
        if (path->segment < 0x77) {
            path->remaining += path->speed;
            if ((u32)path->length < (u32)path->remaining) {
                path->remaining -= path->length;
                path->segment++;
                func_8011907C(obj);
            }
            func_8011919C(obj);
        }
        if (D_8009BCA0.unk3D == 1) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
    D_800A5398.unk0 = 5;
    D_1F8000EC.x = obj->x.w;
    D_1F8000EC.y = obj->y.w;
    D_1F8000EC.z = obj->z.w;

    cur = obj->unk8C;
    diff = (path->pitch - cur) & 0xFFF;
    d = diff;
    if (d == 0) {
        next = cur & 0xFFF;
    } else {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                next = cur + 0x10;
            } else if (d < 0x10) {
                next = cur + 1;
            } else {
                next = cur + 4;
            }
        } else if (d <= 0xFE0) {
            next = cur - 0x10;
        } else if (d <= 0xFF0) {
            next = cur - 4;
        } else {
            next = cur - 1;
        }
        next &= 0xFFF;
    }
    obj->unk8C = next;

    cur = obj->unk88;
    diff = (path->azimuth - cur) & 0xFFF;
    d = diff;
    if (d == 0) {
        next = cur & 0xFFF;
    } else {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                next = cur + 0x10;
            } else if (d < 0x10) {
                next = cur + 1;
            } else {
                next = cur + 4;
            }
        } else if (d <= 0xFE0) {
            next = cur - 0x10;
        } else if (d <= 0xFF0) {
            next = cur - 4;
        } else {
            next = cur - 1;
        }
        next &= 0xFFF;
    }
    obj->unk88 = next;

    cur = cam[9];
    diff = (obj->unk88 - cur) & 0xFFF;
    d = diff;
    if (d != 0) {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                cam[9] = cur + 8;
            } else if (d < 8) {
                cam[9] = cur + 1;
            } else {
                cam[9] = cur + 2;
            }
        } else if (d <= 0xFE0) {
            cam[9] = cur - 8;
        } else if (d <= 0xFF8) {
            cam[9] = cur - 2;
        } else {
            cam[9] = cur - 1;
        }
        cam[9] &= 0xFFF;
    }
    cam[9] &= 0xFFF;

    cur = cam[8];
    diff = (obj->unk8C - cur) & 0xFFF;
    d = diff;
    if (d != 0) {
        if ((u32)diff < 0x800) {
            if (d >= 0x20) {
                cam[8] = cur + 8;
            } else if (d < 8) {
                cam[8] = cur + 1;
            } else {
                cam[8] = cur + 2;
            }
        } else if (d <= 0xFE0) {
            cam[8] = cur - 8;
        } else if (d <= 0xFF8) {
            cam[8] = cur - 2;
        } else {
            cam[8] = cur - 1;
        }
        cam[8] &= 0xFFF;
    }
    cam[8] &= 0xFFF;
}

extern void *D_8012A4D8[], *D_8012A4EC[], *D_80130408;

/* Save the initial coordinates, load two palette rows, then update the sprite. */
void func_801197F8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        D_800A5398.unk0 = 5;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk2E = 0;
        obj->unk5C = obj->x.h.i;
        *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
        obj->unk64 = obj->z.h.i;
        /* Index D_8009C26E through the flag table to keep the load after the saves. */
        if (D_8009C20C[0x62]) {
            func_8001745C(D_8012A4D8[4], 144, 496, 16, 1);
            func_8001745C(D_8012A4EC[4], 144, 497, 16, 1);
#ifndef VERSION_JP
        } else if (D_8009C36E) {
            func_8001745C(D_8012A4D8[4], 144, 496, 16, 1);
            func_8001745C(D_8012A4EC[4], 144, 497, 16, 1);
#endif
        } else {
            func_8001745C(D_8012A4D8[D_8009BCF8], 144, 496, 16, 1);
            func_8001745C(D_8012A4EC[D_8009C61B], 144, 497, 16, 1);
        }
        obj->unk1E = 1;
        obj->unkD = 0x80;
        obj->unk4++;
        obj->unk3C = D_1F8002C8[6];
        obj->unk24 = D_80130408;
        func_800229FC(obj);
        break;
    case 1:
        func_801192AC(obj);
        func_80022A50(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Attach below an active type-10 object within range of the player. */
s32 func_801199F0(Obj *obj) {
    Obj **list = (Obj **)D_1F800260;
    Obj *player = &D_800A5398;
    Obj *other;

    D_1F80019E = D_1F800250;
    if (D_1F80019E == 0) goto done;
    /* Keep the type test in the loop and separate from the subtype mask. */
next:
    other = *list++;
    D_1F80019E--;
    if ((other->unk0 & 1) && *((u8 *)other + 2) == 10 && !(other->unk3 & 0x80) &&
        (u16)(player->unk44->h.i - other->unk44->h.i + 45) <= 90 &&
        (u16)(player->unk40->h.i - other->unk40->h.i + 96) <= 192 &&
        (u16)(player->y.h.i - other->y.h.i + 64) <= 128) {
        obj->x.h.i = other->x.h.i;
        obj->y.h.i = other->y.h.i - 16;
        obj->z.h.i = other->z.h.i;
        obj->unk90 = other;
        return 1;
    }
    if (D_1F80019E) goto next;
done:
    return 0;
}

extern void *D_8012D40C[];

/* Follow a nearby target, flag it after a delay, then clear the event. */
void func_80119B30(Obj *obj) {
    u8 state = obj->unk4;
    Obj *target;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unkF = -11;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_8012D40C[0];
        func_800229FC(obj);
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 0x75 && func_801199F0(obj)) {
                obj->unk20 = 30;
                obj->unk5++;
            }
            break;
        case 1:
            target = obj->unk90;
            obj->x.h.i = target->x.h.i;
            obj->y.h.i = target->y.h.i - 16;
            obj->z.h.i = target->z.h.i;
            func_80022A50(obj);
            if (--obj->unk20 == -1) {
                obj->unk5++;
#ifndef VERSION_JP
                target->unk0 = 2;
#endif
                target->unk5 = 8;
                target->unk6 = 0;
                target->unk3 |= 0x80;
                obj->unk20 = 100;
            }
            func_80022E44(obj);
            break;
        case 2:
            func_80022A50(obj);
            if (--obj->unk20 == -1) {
                obj->unk5 = 0;
#ifdef VERSION_JP
                D_8009BCA6 = 0;
#endif
                D_8009BCAA = 0;
                D_8009BCA7 = 0;
                D_8009BCA8 = 0;
            }
            func_80022E44(obj);
            break;
        }
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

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

extern s16 D_8012A500[][4];
void func_8011A1E4(Obj *);
void func_80116814(Obj *);

/* Load subtype bounds, save the initial position and update the object's range. */
void func_8011A01C(Obj *obj) {
    u8 state = obj->unk4;
    u8 step;
    s16 range;

    switch (state) {
    case 0:
        step = obj->unk5;
        switch (step) {
        case 0:
            obj->unk5 = step + 1;
            obj->unk6C = D_8012A500[obj->unk3][0];
            obj->unk6E = D_8012A500[obj->unk3][1];
            obj->unk70 = D_8012A500[obj->unk3][2];
            obj->unk72 = D_8012A500[obj->unk3][3];
            break;
        case 1:
            obj->unk4++;
            obj->unk5 = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk5C = obj->x.h.i;
            *(s32 *)((u8 *)obj + 0x60) = obj->y.h.i;
            obj->unk64 = obj->z.h.i;
            func_8011A1E4(obj);
            break;
        }
        break;
    case 1:
        if (D_8009BCA0.unk2C == 32 || D_8009BCA2 != 1) {
            func_80116814(obj);
            range = obj->unk6E - obj->unk6C;
            if (range < obj->unk6C) range = obj->unk6C + 16;
            func_80022C08(obj, range);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
