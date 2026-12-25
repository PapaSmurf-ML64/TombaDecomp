#include "common.h"

extern u8 D_8009C11A, D_8009C213, D_8009C426;

/* Turn onto a wall and switch to floor or ceiling movement at its end. */
void func_8012F908(Obj *obj) {
    s16 wallHit;
    s16 *data;
    s32 dx, dy, hit, target, angle;

    func_80022A50(obj);
    data = (s16 *)&obj->unkB4;
    switch (obj->unk6) {
    case 0:
        if (data[1]) {
            if (!obj->unkB0) {
                obj->unk6 = 5;
            } else {
                obj->unk6++;
            }
        } else {
            if (!obj->unkB0) {
                obj->unk6++;
            } else {
                obj->unk6 = 5;
            }
        }
        break;
    case 1:
        if (obj->unk2E & 1) {
            target = 192;
            angle = obj->unk8C - 2;
        } else {
            target = 64;
            angle = obj->unk8C + 2;
        }
        obj->unk8C = angle & 255;
        if (obj->unk8C == target) {
            obj->unk6++;
        }
        /* fall through */
    case 2:
        if (obj->unk8C & 128) {
            if (obj->unk2E & 1) {
                dy = -256;
                obj->unkB0 = 0;
            } else {
                dy = 256;
                obj->unkB0 = 1;
            }
            dx = -768;
        } else {
            if (obj->unk2E & 1) {
                dy = 256;
                obj->unkB0 = 1;
            } else {
                dy = -256;
                obj->unkB0 = 0;
            }
            dx = 768;
        }
        obj->y.w += dy << 8;
        obj->unk40->w += dx << 8;
        {
            s16 offset, side;

            if (*(s16 *)&obj->unkB6) {
                if (!obj->unkB0) {
                    if (obj->unk2E & 1) {
                        offset = -16;
                        side = 1;
                    } else {
                        offset = 16;
                        side = 0;
                    }
                } else {
                    if (obj->unk2E & 1) {
                        offset = 16;
                        side = 0;
                    } else {
                        offset = -16;
                        side = 1;
                    }
                }
            } else if (obj->unk8C & 128) {
                offset = -16;
                side = 1;
            } else {
                offset = 16;
                side = 0;
            }
            wallHit = func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, side);
        }
        if (!wallHit) {
            if (obj->unkB0 & 1) {
                obj->unk20 = 16;
                obj->unk6 = 6;
            } else {
                obj->unk6 = 3;
            }
        } else if (obj->unkB0 & 1) {
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
                data[1] = 0;
                obj->unk20 = 16;
                obj->unk6 = 4;
            }
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            data[1] = 1;
            obj->unk20 = 16;
            obj->unk6 = 4;
        }
        break;
    case 3:
        func_80022714(obj, D_80077214);
        obj->y.w -= 0xC000;
        if (obj->unk2E & 1) {
            obj->unk8C += 2;
        } else {
            obj->unk8C -= 2;
        }
        obj->unk8C &= 255;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
            hit = 1;
            obj->unk84 = (-D_1F80027E * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk8C = obj->unk84;
        }
        break;
    case 4:
        if (data[1]) {
            obj->unk28 = D_80077208;
            func_80022618(obj, 1 - obj->unk2E);
            obj->y.w -= 0x10000;
            if (obj->unk2E & 1) {
                obj->unk8C -= 4;
            } else {
                obj->unk8C += 4;
            }
            obj->unk8C &= 255;
            if (obj->unk20) {
                obj->unk20--;
            }
            if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
                obj->unk84 = (-D_1F80027E * 4 + 128) & 255;
                if (!obj->unk20 || obj->unk8C == obj->unk84) {
                    obj->unk5 = 3;
                    obj->unk6 = 0;
                }
            } else if (!obj->unk20) {
                obj->unk5 = 3;
                obj->unk6 = 0;
            }
        } else {
            func_80022714(obj, D_80077214);
            obj->y.w += 0xC000;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
                obj->unk84 = (-D_1F80027E * 4) & 255;
            }
            if (obj->unk2E & 1) {
                obj->unk8C = (obj->unk8C - 2) & 255;
                if (obj->unk8C == 128) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                }
            } else {
                obj->unk8C = (obj->unk8C + 2) & 255;
                if (!obj->unk8C) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                }
            }
        }
        break;
    case 5:
        if (obj->unk2E & 1) {
            obj->unk8C += 2;
        } else {
            obj->unk8C -= 2;
        }
        obj->unk8C &= 255;
        if (data[1]) {
            obj->unk28 = D_80077214;
            func_80022618(obj, 1 - obj->unk2E);
            obj->y.h.i--;
        } else {
            func_80022714(obj, D_80077214);
            obj->y.h.i++;
        }
        {
            s16 offset, side;

            if (*(s16 *)&obj->unkB6) {
                if (!obj->unkB0) {
                    if (obj->unk2E & 1) {
                        offset = -16;
                        side = 1;
                    } else {
                        offset = 16;
                        side = 0;
                    }
                } else {
                    if (obj->unk2E & 1) {
                        offset = 16;
                        side = 0;
                    } else {
                        offset = -16;
                        side = 1;
                    }
                }
            } else if (obj->unk8C & 128) {
                offset = -16;
                side = 1;
            } else {
                offset = 16;
                side = 0;
            }
            wallHit = func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, side);
        }
        if (wallHit) {
            obj->unk6 = 2;
            if (data[1]) {
                data[1] = 0;
                if (obj->unk2E & 1) {
                    obj->unk8C = 192;
                } else {
                    obj->unk8C = 64;
                }
            } else if (obj->unk2E & 1) {
                obj->unk8C = 64;
            } else {
                obj->unk8C = 192;
            }
        }
        break;
    case 6:
        obj->unk28 = D_80077208;
        func_80022618(obj, 1 - obj->unk2E);
        obj->y.w += 0xC000;
        if (obj->unk2E & 1) {
            obj->unk8C -= 4;
        } else {
            obj->unk8C += 4;
        }
        obj->unk8C &= 255;
        if (obj->unk20) {
            obj->unk20--;
        }
        if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk84 = (-D_1F80027E * 4 + 128) & 255;
            if (!obj->unk20 || obj->unk8C == obj->unk84) {
                obj->unk5 = 3;
                obj->unk6 = 0;
            }
        } else if (!obj->unk20) {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Follow the ceiling and change state at a wall, a gap or the end of the route. */
void func_801300FC(Obj *obj) {
    s16 facing;
    s32 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_8007725C;
        obj->unkB6 = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->y.h.i < -1493 && obj->unk40->h.i < 1829) {
            obj->unk5 = 4;
            obj->unk6 = 0;
            break;
        }
        func_80022618(obj, 1 - obj->unk2E);
        obj->y.h.i -= 3;
        facing = obj->unk2E;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
        } else {
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 0;
        }
        break;
    }
}


/* Advance the fall and enter the landing state on contact. */
void func_80130284(Obj *obj) {
    s32 hit;

    switch (obj->unk6) {
    case 0:
        obj->unkB6 = 0;
        obj->unk82 = 0;
        obj->unk6++;
        break;
    case 1:
        obj->unk8C += 8;
        if (obj->unk8C > 256) {
            obj->unk8C = 0;
            obj->unk6++;
        }
        /* Fall through. */
    case 2:
        func_80022A50(obj);
        obj->unk82 += 48;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            hit = 1;
            obj->unk84 = (-*(s16 *)0x1F80027E * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk2E = 1;
        }
        break;
    }
}

extern void *D_8013DAB8, *D_8013DAC4, *D_8013DAC8;

/* Wait, climb into position and follow the slope to the stopping point. */
void func_801303D4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        /* Scalar stores keep each state change ahead of the animation read. */
        obj->unk40->h.i = 1346;
        *(s16 *)((u8 *)obj + 0x16) = -1557;
        *(s16 *)((u8 *)obj + 0x2E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s16 *)((u8 *)obj + 0x20) = 10;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        /* fall through */
    case 1:
        if (--obj->unk20 == -1) {
            *(s16 *)&obj->unkAC = 4;
            obj->unk6++;
            obj->unk24 = D_8013DAC8;
            func_800229FC(obj);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->y.h.i < -1757) {
            *(s16 *)((u8 *)obj + 0x16) = -1756;
            *(s16 *)&obj->unkAC = 3;
            obj->unk6++;
            obj->unk24 = D_8013DAC4;
            func_800229FC(obj);
        }
        break;
    case 3:
        func_80022A50(obj);
        func_80022644(obj);
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk84 = (-D_1F80027E * 4) & 255;
        }
        if (obj->unk40->h.i < 1278) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk2E = 0;
        obj->y.h.i += 4;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk84 = (-D_1F80027E * 4) & 255;
        }
        *(s32 *)((u8 *)obj + 0x8C) = obj->unk84;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        {
            u8 *flag = &D_8009C247;
            *flag += 254;
        }
        break;
    case 5:
        break;
    }
}

void func_8012F284(Obj *);
void func_8012F44C(Obj *);
void func_8012F5D0(Obj *);
void func_8012F758(Obj *);

/* Set up the object and dispatch the movement mode for its subtype. */
void func_80130630(Obj *obj) {
    /* Keep the state in a0 and the active flag in s1 across setup.
       Reuse v0 for the three constants so their stores stay interleaved. */
    register u32 state asm("a0");
    register u32 active asm("s1");
    register s32 value asm("v0");
    s32 model;
    u8 priority;

    switch (obj->unk4) {
    case 0:
        /* Reload the state independently of the switch. The two blocks
           keep the field stores between that read and the increment. */
        do {
            value = 18;
            model = D_1F8002D4[0];
            state = *(volatile u8 *)&obj->unk4;
            active = 1;
        } while (0);
        do {
            obj->unk1E = value;
            value = 0x7813;
            obj->unk8 = value;
            value = 48;
            obj->unkD = active;
        } while (0);
        state++;
        obj->unk3C = model;
        priority = D_800A5398.unkF;
        obj->unk68 = 0;
        /* Scalar stores keep the resets and bounds ahead of the state write. */
        *(s16 *)((u8 *)obj + 0xB6) = 0;
        *(s16 *)((u8 *)obj + 0xB4) = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s16 *)((u8 *)obj + 0x6C) = 24;
        *(s16 *)((u8 *)obj + 0x6E) = value;
        *(s16 *)((u8 *)obj + 0x70) = 24;
        *(s16 *)((u8 *)obj + 0x72) = value;
        obj->unk4 = state;
        *(s16 *)&obj->unkAC = 0;
        obj->unkF = priority + 1;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        switch (D_8009C1C1) {
        case 1:
        case 3:
            obj->unk5 = 0;
            break;
        case 2:
            obj->unk5 = active;
            break;
        }
        break;
    case 1:
        if (obj->unk3) {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0:
                func_8012F5D0(obj);
                break;
            case 1:
                func_8012F758(obj);
                break;
            case 2:
                func_8012F908(obj);
                break;
            case 3:
                func_801300FC(obj);
                break;
            case 4:
                func_80130284(obj);
                break;
            case 5:
                func_801303D4(obj);
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0:
                if (!obj->unk6) {
                    obj->unk24 = D_8013DAB8;
                    func_800229FC(obj);
                    obj->y.h.i += 4;
                    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                        obj->unk84 = (-D_1F80027E * 4) & 255;
                    }
                    obj->unk6++;
                }
                break;
            case 1:
                func_8012F284(obj);
                break;
            case 3:
                func_8012F44C(obj);
                break;
            }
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

extern void **D_8013BCB4[];
extern void *D_8013D9EC, *D_8013D9F8;

/* Spawn the second part on progress step two, then play each part's final animation. */
void func_80130914(Obj *obj) {
    Obj *part;
    Fix32 position[3];
    /* Only the second progress pointer must survive an allocation. */
    u8 *progress, *savedProgress;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 8;
        obj->unkD = 128;
        obj->unk24 = *D_8013BCB4[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        obj->unk6C = 11;
        obj->unk6E = 22;
        obj->unk70 = 16;
        obj->unk72 = 32;
        func_800229FC(obj);
        progress = &D_8009C1BD;
        if (*progress >= 3) {
            obj->unk3 = 1;
            obj->unk1E = 7;
            obj->unkD = 0;
            position[0].h.i = obj->x.h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->z.h.i;
            if (*progress == 3) {
                func_80041754(15, 0, (s32)position);
            }
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
            savedProgress = &D_8009C1BD;
            if (*savedProgress == 2) {
                part = func_80018354();
                if (part) {
                    part->unk0 = 1;
                    part->unk2 = 15;
                    part->unk3 = 1;
                    part->x.w = obj->x.w;
                    part->y.w = obj->y.w;
                    part->z.w = obj->z.w;
                    part->unk1E = 7;
                    part->unkD = 0;
                    part->unk24 = *D_8013BCB4[part->unk3];
                    part->unk3C = D_1F8002D4[0];
                    part->unk6C = 11;
                    part->unk6E = 22;
                    part->unk70 = 16;
                    part->unk72 = 32;
                    part->unk4 = 2;
                    part->unk5 = 0;
                    part->unk6 = 0;
                }
                *savedProgress = 3;
                obj->unk1E = 7;
                obj->unkD = 128;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    case 2:
        if (func_80022E44(obj)) {
            switch (obj->unk3) {
            case 0:
                switch (obj->unk6) {
                case 0:
                    obj->unk24 = D_8013D9EC;
                    func_800229FC(obj);
                    obj->unk6++;
                    /* fall through */
                case 1:
                    if (func_80022A50(obj)) {
                        obj->unk4 = 3;
                    }
                    break;
                }
                break;
            case 1:
                if (!obj->unk6) {
                    obj->unk24 = D_8013D9F8;
                    func_800229FC(obj);
                    obj->unk0 = 2;
                    obj->y.h.i += 8;
                    obj->unk6++;
                }
                break;
            }
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_8013DA08;

/* Set the bounds, model and animation, then update or release the object. */
void func_80130C3C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unkD = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 0;
        obj->unk72 = 12;
        obj->unk1E = 8;
        obj->unk24 = D_8013DA08;
        obj->unk3C = D_1F8002D4[0];
        obj->unk4++;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_800771FC[];

/* Follow the parent until release, then spread the model faces and blink while falling. */
void func_80130D00(Obj *obj) {
    Obj *parent;
    s32 count, amount, i;
    s16 *vertex;
    /* Keep the model pointer in a0 for the face count load. */
    register u8 *source __asm__("$4");

    switch (obj->unk4) {
    case 0:
        parent = obj->unk90;
        obj->unk28 = D_800771FC;
        obj->unk4++;
        obj->x.h.i = parent->x.h.i;
        obj->y.h.i = parent->y.h.i;
        obj->z.h.i = parent->z.h.i;
        /* Keep both reads of the model base. */
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)*(u8 *volatile *)&D_1F800334)[11] + *(u8 *volatile *)&D_1F800334;
        obj->unkA4 = 1;
        break;
    case 1:
        parent = obj->unk90;
        if (parent->unk1) {
            obj->unk1 = 1;
            func_80018CC8(obj);
            obj->x.h.i = parent->x.h.i;
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
            obj->unk8C = parent->unk8C;
        }
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            obj->unkA = 18;
            obj->unk8C = 0;
            *(u8 **)obj->padA8 = D_800E3188;
            obj->unk82 = -1024;
            func_80028638(*(u8 **)((u8 *)obj + 0xA0), D_800E3188);
            obj->unk20 = 60;
            obj->unk5++;
            /* fall through */
        case 1:
#ifdef VERSION_JP
            {
                s16 *p0 = (s16 *)D_800E3188;
                s16 *p1;
                s32 k = 0;

                amount = 0;
                source = *(u8 **)((u8 *)obj + 0xA0);
                p1 = p0 + 9;
                count = *(s32 *)(source + 16);
                do {
                    if (*p0 < 0) {
                        (*p0)--;
                        p1[k - 5]--;
                        p1[k - 1]--;
                        p1[k - 8] += amount >> 16;
                        p1[k - 4] += amount >> 16;
                        p1[k] += amount >> 16;
                    } else {
                        (*p0)++;
                        p1[k - 5]++;
                        p1[k - 1]++;
                        p1[k - 8] += amount >> 16;
                        p1[k - 4] += amount >> 16;
                        p1[k] += amount >> 16;
                    }
                    amount += 8192;
                    k += 16;
                    p0 += 16;
                } while (--count);
            }
#else
            amount = 0;
            source = *(u8 **)((u8 *)obj + 0xA0);
            count = *(s32 *)(source + 16);
            /* Index from the third Y component in each 40-byte record. */
            vertex = (s16 *)(D_800E3188 + 0x16);
            i = 0;
            do {
                /* Keep the vertical adjustments in each branch for scheduling. */
                if (vertex[i - 9] < 0) {
                    vertex[i - 9]--;
                    vertex[i - 5]--;
                    vertex[i - 1]--;
                    vertex[i - 8] += amount >> 16;
                    vertex[i - 4] += amount >> 16;
                    vertex[i] += amount >> 16;
                } else {
                    vertex[i - 9]++;
                    vertex[i - 5]++;
                    vertex[i - 1]++;
                    vertex[i - 8] += amount >> 16;
                    vertex[i - 4] += amount >> 16;
                    vertex[i] += amount >> 16;
                }
                amount += 8192;
                i += 20;
            } while (--count);
#endif
            obj->unk82 += 40;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 << 8;
            if (obj->unk20 >= 30 || ((D_1F8001F8 + D_1F800198) & 1)) {
                func_80022E44(obj);
            }
            if (--obj->unk20 == -1) {
                obj->unk4++;
            }
            break;
        }
        break;
    case 3:
        func_80018828((PoolObj *)obj);
        break;
    }
}

extern s16 D_8013BCBC[];

typedef struct X01RollState {
    s16 x, y, z, unk6;
    s32 nextSound;
} X01RollState;

/* Follow the slope, bounce at the edge and advance the event when the object settles. */
void func_80130FDC(Obj *obj) {
    s32 nearby;
    X01RollState *state = (X01RollState *)&obj->unkB4;
    Obj *child;
    Fix32 position[3];
    s16 speed, change;
    u8 *progress;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk28 = D_800771FC;
        obj->unk7E = 512;
        obj->unk98 = 3;
        obj->unk9A = 3;
        obj->unk84 = 0;
        obj->unk88 = -1024;
        obj->unk8C = 0;
        state->nextSound = 0;
        obj->unk6A = 0;
        obj->unk7C = 0;
        obj->unk69 = 0;
        obj->unk4++;
        state->x = obj->x.h.i;
        state->y = obj->y.h.i;
        state->z = obj->z.h.i;
        progress = &D_8009C218;
        if (*progress) {
            obj->unk40->h.i = 1720;
            obj->y.h.i = -20;
            obj->unk0 = 3;
            obj->unk4 = 2;
            obj->unk94 = NULL;
            if (*progress == 2) {
                obj->unk5 = 5;
            } else {
                obj->unk5 = 3;
            }
        } else {
            child = (Obj *)func_80018594();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 5;
                child->unk84 = 0;
                child->unk88 = -1024;
                child->unk8C = 0;
                child->unkA = obj->unkA;
                child->unk1D = obj->unk1D;
                child->unk90 = obj;
                obj->unk94 = child;
            } else {
                obj->unk94 = NULL;
            }
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk1) {
                obj->unk5++;
            }
            break;
        case 1:
            if (obj->unk69) {
                obj->unk69 = 0;
                obj->unk5++;
                obj->unk78 = ((obj->unk38 + 2048) & 4095) >> 4;
                obj->unk7C = D_8013BCBC[((obj->unk78 - 64u) >> 3) & 15];
            } else {
                obj->y.h.i += 5;
                if (obj->y.h.i > D_1F80017A[0]) {
                    if ((u16)(D_1F800176 - 320) > 760) {
                        obj->unk4 = 1;
                        obj->unk5 = 0;
                        obj->x.h.i = obj->unkB4;
                        obj->y.h.i = obj->unkB6;
                        obj->z.h.i = obj->unkB8;
                    }
                }
            }
            break;
        case 2:
            if (!obj->unk1) {
                if ((u16)(D_1F800176 - 320) > 760) {
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->x.h.i = obj->unkB4;
                    obj->y.h.i = obj->unkB6;
                    obj->z.h.i = obj->unkB8;
                }
            } else {
                obj->y.h.i += 5;
                if ((u16)(D_1F80016A - obj->unk40->h.i + 120) < 185) {
                    obj->unk69 = 0;
                    obj->unk5++;
                }
            }
            break;
        case 3:
            if (!obj->unk1) {
                if (obj->unk40->h.i < 1428) {
                    if ((u16)(D_1F800176 - 320) > 760) {
                        obj->unk4 = 1;
                        obj->unk5 = 0;
                        obj->x.h.i = obj->unkB4;
                        obj->y.h.i = obj->unkB6;
                        obj->z.h.i = obj->unkB8;
                    }
                } else {
                    obj->unk40->h.i = 1600;
                    obj->y.h.i = -178;
                    goto settle;
                }
                break;
            }
            if (obj->unk98) {
                if (obj->unk40->h.i < 578) {
                    obj->unk7E = -768;
                    obj->unk5++;
                    break;
                }
            } else if (obj->unk6A) {
                if (obj->unk6A & 1) {
                    obj->unk7C -= 32;
                } else {
                    obj->unk7C += 32;
                }
            }
            if (obj->unk69) {
                obj->unk78 = ((obj->unk38 + 2048) & 4095) >> 4;
                obj->unk69 = 0;
                obj->unk7E = 256;
                change = D_8013BCBC[((obj->unk78 - 64u) >> 3) & 15];
                if (!change) {
                    s16 magnitude;
                    if (obj->unk7C < 0) {
                        change = 4;
                        magnitude = -obj->unk7C;
                    } else {
                        change = -4;
                        magnitude = obj->unk7C;
                    }
                    if (magnitude <= 4) {
                        obj->unk7C = 0;
                        change = 0;
                    }
                }
                obj->unk7C += change;
                if (obj->unk7C) {
                    if (obj->unk7C < 0) {
                        if (!obj->unk98 && obj->unk7C < -640) {
                            obj->unk7C = -640;
                        }
                        speed = -obj->unk7C;
                        obj->unk8C += speed >> 2;
                        if (obj->unk8C > state->nextSound) {
                            func_8001FFE8(80);
                            state->nextSound = obj->unk8C + 1536;
                        }
                    } else {
                        obj->unk8C -= obj->unk7C >> 2;
                        if (!obj->unk98 && obj->unk7C > 640) {
                            obj->unk7C = 640;
                        }
                        speed = -obj->unk7C;
                        if (obj->unk8C < state->nextSound) {
                            func_8001FFE8(80);
                            state->nextSound = obj->unk8C - 1536;
                        }
                    }
                    obj->unk82 = speed * D_8007D788[obj->unk78] >> 12;
                    obj->unk80 = speed * D_8007DB88[obj->unk78] >> 12;
                } else {
                    obj->unk82 = 0;
                    obj->unk80 = 0;
                }
            } else {
                obj->unk7E += 32;
                if (obj->unk7E > 1280) {
                    obj->unk7E = 1280;
                }
            }
            obj->unk82 += obj->unk7E;
            obj->unk40->w += obj->unk80 << 8;
            obj->y.w += obj->unk82 << 8;
            if (!obj->unk98 && obj->unk40->h.i < 288) {
                obj->unk40->h.i = 287;
                if (obj->unk7C < 0) {
                    obj->unk7C = 0;
                }
            }
            if (obj->unk40->h.i >= 1426 && obj->y.h.i >= -184) {
            settle:
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 1;
            }
            break;
        case 4:
            if (!obj->unk1) {
                if ((u16)(D_1F800176 - 320) > 760) {
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->x.h.i = obj->unkB4;
                    obj->y.h.i = obj->unkB6;
                    obj->z.h.i = obj->unkB8;
                }
            } else {
                func_80022618(obj, 0);
                obj->unk7E += 48;
                if (obj->unk7E > 1280) {
                    obj->unk7E = 1280;
                } else if (obj->unk7E > 0) {
                    obj->unk69 = 0;
                    obj->unk5++;
                }
                obj->y.w += obj->unk7E << 8;
            }
            break;
        case 5:
            if (!obj->unk1) {
                if ((u16)(D_1F800176 - 320) > 760) {
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->x.h.i = obj->unkB4;
                    obj->y.h.i = obj->unkB6;
                    obj->z.h.i = obj->unkB8;
                }
            } else if (obj->unk69) {
                obj->unk5 = 3;
                obj->unk7C = 512;
            } else {
                func_80022618(obj, 0);
                obj->unk7E += 48;
                if (obj->unk7E > 1280) {
                    obj->unk7E = 1280;
                }
                obj->y.w += obj->unk7E << 8;
            }
            break;
        }
        child = obj->unk94;
        if (child && !obj->unk98) {
            child->unk4 = 2;
            child->unk5 = 0;
            obj->unk94 = NULL;
        }
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            func_8002367C(obj->unk6B);
            position[0].h.i = obj->unk40->h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->unk44->h.i;
            func_80041820(0, 0, (s32)position, 128, -1024);
            func_80041820(2, 1, (s32)position, -128, -1024);
            obj->unk4++;
            child = obj->unk94;
            if (child) {
                child->unk4 = 2;
                child->unk5 = 0;
                obj->unk94 = NULL;
            }
            break;
        case 1:
            func_8001FFE8(80);
            func_8001E220(180, 0, 0);
            obj->unk5++;
            /* fall through */
        case 2:
            func_80022E44(obj);
            obj->unk8C -= 8;
            obj->unk40->w += 0x8000;
            obj->y.w += 0x4000;
            if (obj->y.h.i >= -149) {
                obj->unk5++;
                D_8009C218 = 1;
            }
            break;
        case 3:
            func_80022E44(obj);
            obj->unk8C -= 8;
            obj->unk40->w += 0x8000;
            if (obj->unk40->h.i > 1720) {
                obj->unk40->h.i = 1720;
            }
            obj->y.w += 0x4000;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
                obj->unk0 = 3;
                obj->unk5++;
            }
            break;
        case 4:
            {
                /* GCC otherwise swaps the axis pointer and player X registers. */
                register Fix32 *axis asm("v1") = obj->unk40;
                s16 dx = D_1F80016A - axis->h.i;
                if ((u16)(dx + 100) >= 201) {
                    nearby = 0;
                } else {
                    nearby = (u16)(D_1F80016E - obj->y.h.i + 80) < 121;
                }
            }
            if (nearby) {
                D_8009C218 = 2;
                func_8001E31C(180, 0);
                obj->unk5++;
            }
            /* fall through */
        case 5:
            func_80022E44(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_8013BCDC[];

/* Spawn the seven indexed objects, advancing the offset table on each successful allocation. */
void func_801319D0(x, y, z)
    s16 x;
    s16 y;
    s16 z;
{
    s16 *offsets = D_8013BCDC;
    s32 i = 0;

    for (; i < 7; i++) {
        Obj *obj = func_800183E4();
        if (obj != NULL) {
            s32 offset;

            obj->unk0 = 2;
            obj->unk2 = 0x21;
            obj->unk3 = i;
            offset = *offsets++;
            obj->unk40->w = (x + offset) * 65536;
            offset = *offsets++;
            obj->y.w = (y + offset) * 65536;
            obj->unk44->w = z * 65536;
        }
    }
}

extern s16 D_8013BCF8[][2];
extern void *D_8013DA5C[];

/* Spin and fall with the selected velocity, blinking for the last thirty ticks. */
void func_80131A98(Obj *obj) {
    s16 *params;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkF = -20;
        obj->unkA = 2;
        /* Keep the timer store before the subtype read. */
        *(volatile s16 *)&obj->unk20 = 60;
        obj->unk28 = D_80077214;
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk2E = 0;
        params = D_8013BCF8[*(volatile u8 *)&obj->unk3];
        obj->unk22 = *params++;
        obj->unk82 = *params;
        obj->unk1E = 10;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013DA5C[obj->unk3];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk82 += 40;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk22 & 1) {
            obj->unk8C = (obj->unk8C + 8) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 8) & 255;
        }
        if (obj->unk22 != 2) {
            func_80022618(obj, obj->unk22);
        }
        if (obj->unk20 >= 30 || ((D_1F8001F8 + D_1F800198) & 1)) {
            func_80022E44(obj);
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 2;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Adjust the angle if byte 0x69 is set, otherwise run the collision probes. */
s32 func_80131C9C(Obj *obj) {
    u8 facing = (u32)obj->unk88 - 64 < 128;

    if (obj->unk69) {
        obj->unk88 = facing ? obj->unk88 - 16 : obj->unk88 + 16;
#ifndef VERSION_JP
        obj->unk88 = (u8)obj->unk88;
#endif
        return 1;
    }
    if (obj->unk88 <= 128) {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
    } else {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            return 1;
        }
    }
    return 0;
}

/* Oscillate the angle until it reaches the target after the delay. */
void func_80131D74(Obj *obj) {
    s32 unused; /* Preserve the local frame. */

    switch (obj->unk7) {
    case 0:
        obj->unk22 = 16;
        obj->unk7++;
        /* fall through */
    case 1:
        obj->unk84 = (obj->unk84 + 1) & 255;
        if (--obj->unk22 == -1) {
            obj->unk22 = 32;
            obj->unk7++;
        }
        break;
    case 2:
        obj->unk84 = (obj->unk84 - 1) & 255;
        if (--obj->unk22 == -1) {
            obj->unk22 = 32;
            obj->unk7--;
        }
        break;
    }
    if (obj->unk20) {
        obj->unk20--;
    } else if (obj->unk88 == obj->unk84) {
        obj->unk6++;
        obj->unk7 = 0;
    }
}

extern void *D_8013E3AC[], *D_8013E3EC[], *D_8013E3DC;

/* Steer the moving chain around contacts and reverse at the two X limits. */
void func_80131E9C(Obj *obj) {
    s32 contact;

    switch (obj->unk6) {
    case 0:
        {
            Obj *part;

            /* Use scalar stores to finish setup before loading the animation. */
            *(u8 *)obj = 1;
            *(s16 *)((u8 *)obj + 0x7A) = 16;
            *(s16 *)((u8 *)obj + 0x74) = 32;
            *(s32 *)((u8 *)obj + 0x84) = 192;
            *(s32 *)((u8 *)obj + 0x88) = 192;
#ifdef VERSION_JP
            *(s16 *)((u8 *)obj + 0x20) = 60;
#else
            *(s16 *)((u8 *)obj + 0x20) = 110;
#endif
            *(s16 *)((u8 *)obj + 0x80) = 256;
            obj->unk7 = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->unk6++;
            obj->unk24 = D_8013E3DC;
            func_800229FC(obj);
            for (part = obj->unk94; part; part = part->unk94) {
                part->unk84 = 192;
                part->unk20 = 16;
                part->unk0 = 1;
            }
        }
        break;
    case 1:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 2:
        obj->unk30 = 0;
        obj->unk6++;
        /* fall through */
    case 3:
        {
            u8 delta;

            switch (obj->unk7) {
            case 0:
                delta = obj->unk30 - obj->unk88;
                if (!delta) {
                    obj->unk7 = 3;
                } else if (delta < 128u) {
                    obj->unk7++;
                } else {
                    obj->unk7 = 2;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 3:
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
            obj->unk84 = obj->unk88;
            obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
            obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        }
        break;
    case 4:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 5:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->unk40->h.i > 1360) {
            if (obj->y.h.i >= -320) {
                obj->unk6 = 27;
            } else {
                obj->unk6 = 21;
            }
            obj->unk7 = 0;
        }
        contact = func_80131C9C(obj);
        if (contact == 1) {
            obj->unk6 = 6;
            obj->unk7 = 0;
        } else if (contact == 2) {
            if (obj->y.h.i >= -320) {
                obj->unk6 = 27;
            } else {
                obj->unk6 = 21;
            }
            obj->unk7 = 0;
        }
        break;
    case 6:
        obj->unk30 = (obj->unk88 + 16) & 255;
        obj->unk6++;
        /* fall through */
    case 7:
        {
            u8 delta;

            switch (obj->unk7) {
            case 0:
                delta = obj->unk30 - obj->unk88;
                if (!delta) {
                    obj->unk7 = 3;
                } else if (delta < 128u) {
                    obj->unk7++;
                } else {
                    obj->unk7 = 2;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 3:
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
            obj->unk84 = obj->unk88;
            obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
            obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        }
        break;
    case 8:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 9:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->y.h.i < -320) {
            obj->unk6 = 18;
            obj->unk7 = 0;
        }
        break;
    case 10:
        obj->unk30 = (obj->unk88 - 16) & 255;
        obj->unk6++;
        /* fall through */
    case 11:
        {
            u8 delta;

            switch (obj->unk7) {
            case 0:
                delta = obj->unk30 - obj->unk88;
                if (!delta) {
                    obj->unk7 = 3;
                } else if (delta < 128u) {
                    obj->unk7++;
                } else {
                    obj->unk7 = 2;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 3:
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
            obj->unk84 = obj->unk88;
            obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
            obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        }
        break;
    case 12:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 13:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->y.h.i < -320) {
            obj->unk6++;
            obj->unk7 = 0;
        }
        break;
    case 14:
        obj->unk30 = 128;
        obj->unk6++;
        /* fall through */
    case 15:
        {
            u8 delta;

            switch (obj->unk7) {
            case 0:
                delta = obj->unk30 - obj->unk88;
                if (!delta) {
                    obj->unk7 = 3;
                } else if (delta < 128u) {
                    obj->unk7++;
                } else {
                    obj->unk7 = 2;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 3:
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
            obj->unk84 = obj->unk88;
            obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
            obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        }
        break;
    case 16:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 17:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->unk40->h.i < 280) {
            if (obj->y.h.i >= -320) {
                obj->unk6 = 18;
            } else {
                obj->unk6 = 24;
            }
            obj->unk7 = 0;
        }
        contact = func_80131C9C(obj);
        if (contact == 1) {
            obj->unk6 = 10;
            obj->unk7 = 0;
        } else if (contact == 2) {
            if (obj->y.h.i >= -320) {
                obj->unk6 = 18;
            } else {
                obj->unk6 = 24;
            }
            obj->unk7 = 0;
        }
        break;
    case 18:
        obj->unk30 = 0;
        obj->unk6++;
        /* fall through */
    case 19:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 - 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 20:
        obj->unk6 = 4;
        obj->unk7 = 0;
        break;
    case 21:
        obj->unk30 = 128;
        obj->unk6++;
        /* fall through */
    case 22:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 - 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 24:
        obj->unk30 = 0;
        obj->unk6++;
        /* fall through */
    case 25:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 + 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 26:
        obj->unk6 = 4;
        obj->unk7 = 0;
        break;
    case 27:
        obj->unk30 = 128;
        obj->unk6++;
        /* fall through */
    case 28:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 + 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 23:
    case 29:
        obj->unk6 = 16;
        obj->unk7 = 0;
        break;
    }
}

/* Initialize the linked pieces and steer the head between two X limits. */
void func_80132814(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        {
            Obj *part;

            /* Use scalar stores to finish setup before loading the animation. */
            *(u8 *)obj = 1;
            *(s16 *)((u8 *)obj + 0x7A) = 16;
            *(s16 *)((u8 *)obj + 0x74) = 32;
            *(s32 *)((u8 *)obj + 0x84) = 192;
            *(s32 *)((u8 *)obj + 0x88) = 192;
            *(s16 *)((u8 *)obj + 0x20) = 60;
            *(s16 *)((u8 *)obj + 0x80) = 256;
            obj->unk7 = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->unk6++;
            obj->unk24 = D_8013E3DC;
            func_800229FC(obj);
            for (part = obj->unk94; part; part = part->unk94) {
                part->unk84 = 192;
                part->unk20 = 16;
                part->unk0 = 1;
            }
        }
        break;
    case 1:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 2:
        obj->unk30 = 0;
        obj->unk6++;
        /* fall through */
    case 3:
        {
            u8 delta;

            switch (obj->unk7) {
            case 0:
                delta = obj->unk30 - obj->unk88;
                if (!delta) {
                    obj->unk7 = 3;
                } else if (delta < 128u) {
                    obj->unk7++;
                } else {
                    obj->unk7 = 2;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 1) & 255;
                if (obj->unk88 == obj->unk30) {
                    obj->unk7 = 3;
                }
                break;
            case 3:
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
            obj->unk84 = obj->unk88;
            obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
            obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        }
        break;
    case 4:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 5:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->unk40->h.i > 1360) {
            obj->unk7 = 0;
            obj->unk6++;
        }
        break;
    case 6:
        obj->unk30 = 128;
        obj->unk6++;
        /* fall through */
    case 7:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 - 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 8:
        obj->unk30 = 128;
        obj->unk6++;
        /* fall through */
    case 9:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 + 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    case 10:
        obj->unk20 = -4096;
        obj->unk6++;
        /* fall through */
    case 11:
        func_80131D74(obj);
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        if (obj->unk40->h.i < 280) {
            obj->unk7 = 0;
            obj->unk6++;
        }
        break;
    case 12:
        obj->unk30 = 0;
        obj->unk6++;
        /* fall through */
    case 13:
        switch (obj->unk7) {
        case 0:
            if (obj->unk30 != obj->unk88) {
                obj->unk7++;
            } else {
                obj->unk7 = 2;
            }
            break;
        case 1:
            obj->unk88 = (obj->unk88 - 1) & 255;
            if (obj->unk88 == obj->unk30) {
                obj->unk7 = 2;
            }
            break;
        case 2:
            obj->unk7 = 0;
            obj->unk6++;
            break;
        }
        obj->unk84 = obj->unk88;
        obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
        *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        break;
    }
}

/* Follow the parent angle, limiting separation until the delay expires. */
void func_80132D5C(Obj *obj) {
    s32 unused[1]; /* Keep the original local frame. */
    Obj *settings = *(Obj **)&obj->padA8;
    s16 delay = settings->unk7A;
    s16 limit = settings->unk74;
    u8 delta = (obj->unk90->unk84 - obj->unk84) & 255;

    if (!delta) {
        obj->unk6 = 0;
    }
    switch (obj->unk6) {
    case 0:
        if (delta) {
            obj->unk6 = delta < 128u ? 1 : 2;
            obj->unk20 = delay;
        }
        break;
    case 1:
        if (delta >= 128u) {
            obj->unk6 = 2;
            obj->unk84 = (obj->unk84 - 1) & 255;
        } else if (obj->unk20) {
            obj->unk20--;
            if (delta > limit) {
                obj->unk84 = (obj->unk90->unk84 - limit) & 255;
                obj->unk20 = 0;
            }
        } else {
            obj->unk84 = (obj->unk84 + 1) & 255;
        }
        break;
    case 2:
        if (delta < 128u) {
            obj->unk6 = 1;
            obj->unk84 = (obj->unk84 + 1) & 255;
        } else if (obj->unk20) {
            obj->unk20--;
            if (delta < 256 - limit) {
                obj->unk84 = (obj->unk90->unk84 + limit) & 255;
                obj->unk20 = 0;
            }
        } else {
            obj->unk84 = (obj->unk84 - 1) & 255;
        }
        break;
    }
}

extern void *D_8013E578, *D_8013E57C, *D_8013E580, *D_8013E584;
extern void *D_8013E534;

/* Move the chain until contact, rock the head and return the pieces to normal movement. */
void func_80132EDC(Obj *obj) {
    Obj *part;
    void **animation;

    switch (obj->unk6) {
    case 0:
        obj->unk7E = 16;
        obj->unk82 = 0;
        obj->unk6++;
        if (obj->unk2E & 1) {
            obj->unk80 = -1024;
            obj->unk7C = -32;
        } else {
            obj->unk80 = 1024;
            obj->unk7C = 32;
        }
        obj->unk84 = obj->unk88;
        obj->unk44->h.i = D_1F80017A[2];
        break;
    case 1:
        obj->unk20 = 300;
        obj->unk7A = 8;
        obj->unk7 = 0;
        obj->unk6A = 1;
        obj->unk6++;
        obj->unk24 = D_8013E578;
        obj->unk74 = 16;
        func_800229FC(obj);
        for (part = obj->unk94; part; part = part->unk94) {
            part->unk6A = 1;
            part->unk24 = D_8013E580;
            func_800229FC(part);
        }
        /* fall through */
    case 2:
        func_80022A50(obj);
        for (part = obj->unk94; part; part = part->unk94) {
            func_80022A50(part);
        }
        if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
            obj->unk6++;
        } else {
            if (obj->unk80) {
                obj->unk40->w += D_8007DB88[obj->unk88 & 255] * obj->unk80 >> 4;
                obj->y.w += D_8007D988[obj->unk88 & 255] * obj->unk80 >> 4;
                obj->unk80 -= obj->unk7C;
            }
            obj->y.w += obj->unk82 << 8;
            if (obj->unk82 < 768) {
                obj->unk82 += obj->unk7E;
            }
        }
        break;
    case 3:
        if (!obj->unk1) {
            obj->unk20 = 0;
            obj->unk6++;
            break;
        }
        func_80022A50(obj);
        for (part = obj->unk94; part; part = part->unk94) {
            func_80022A50(part);
        }
        switch (obj->unk7) {
        case 0:
            obj->unk22 = 16;
            obj->unk7++;
            /* fall through */
        case 1:
            obj->unk84 = (obj->unk84 + 4) & 255;
            if (--obj->unk22 == -1) {
                obj->unk22 = 32;
                obj->unk7++;
            }
            break;
        case 2:
            obj->unk84 = (obj->unk84 - 4) & 255;
            if (--obj->unk22 == -1) {
                obj->unk22 = 32;
                obj->unk7--;
            }
            break;
        }
        if (obj->unk20 == 48) {
            obj->unk24 = D_8013E57C;
            func_800229FC(obj);
            for (part = obj->unk94; part; part = part->unk94) {
                part->unk24 = D_8013E584;
                func_800229FC(part);
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk80 = 256;
        if ((u32)(obj->unk88 - 64) < 128) {
            obj->unk6 = 18;
        } else {
            obj->unk6 = 27;
        }
        obj->unk7A = 16;
        obj->unk74 = 32;
        obj->unk7 = 0;
        obj->unk0 = 1;
        obj->unk6A = 0;
        for (part = obj->unk94; part; part = part->unk94) {
            part->unk0 = 1;
            part->unk6A = 0;
            /* Hoist the address while reloading the animation for each piece. */
            animation = &D_8013E534;
            part->unk24 = *animation;
        }
        break;
    }
    if ((u32)(obj->unk88 - 64) < 128) {
        obj->unk2E = 1;
    } else {
        obj->unk2E = 0;
    }
}

/* Curl the two halves of the chain around the current piece. */
void func_801333A8(Obj *obj) {
    Obj *prev, *part;
    s16 step;

    if (!obj->unk6) {
        obj->unk6++;
        obj->unk84 = 0;
        func_80029734(2, 6);
        func_8001FFE8(84);
    }
    obj->unk44->h.i = D_1F80017A[2];
    step = 16;
#ifdef VERSION_JP
    if ((u32)(obj->unk88 - 64) < 128) {
#else
    if ((u32)((*(Obj **)obj->padA8)->unk88 - 64) < 128) {
#endif
        obj->unk2E = 1;
    } else {
        obj->unk2E = 0;
    }
    if (!obj->unkC) {
        *(s16 *)&obj->unkAC = ((obj->unk84 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
    } else {
        *(s16 *)&obj->unkAC = ((obj->unk84 + 8) & 255) >> 4;
        obj->unk24 = D_8013E3EC[*(s16 *)&obj->unkAC];
    }
    prev = obj;
    for (part = prev->unk90; part; part = part->unk90) {
        part->unk40->w = prev->unk40->w;
        part->y.w = prev->y.w;
        part->unk44->h.i = D_1F80017A[2];
        part->unk2E = obj->unk2E;
        if (!part->unk2E) {
            part->unk84 = (prev->unk84 + step) & 255;
            part->unk40->w += D_8007DB88[part->unk84 & 255] * 192;
            part->y.w += D_8007D988[part->unk84 & 255] * 192;
            if (!part->unkC) {
                *(s16 *)&part->unkAC = ((part->unk84 + 8) & 255) >> 4;
                part->unk24 = D_8013E3AC[*(s16 *)&part->unkAC];
            } else {
                *(s16 *)&part->unkAC = ((part->unk84 + 8) & 255) >> 4;
                part->unk24 = D_8013E3EC[*(s16 *)&part->unkAC];
            }
        } else {
            part->unk84 = (prev->unk84 - step) & 255;
            part->unk40->w -= D_8007DB88[part->unk84 & 255] * 192;
            part->y.w -= D_8007D988[part->unk84 & 255] * 192;
            if (!part->unkC) {
                *(s16 *)&part->unkAC = ((-part->unk84 - 8) & 255) >> 4;
                part->unk24 = D_8013E3AC[*(s16 *)&part->unkAC];
            } else {
                *(s16 *)&part->unkAC = ((-part->unk84 - 8) & 255) >> 4;
                part->unk24 = D_8013E3EC[*(s16 *)&part->unkAC];
            }
        }
        prev = part;
    }
    prev = obj;
    for (part = prev->unk94; part; part = part->unk94) {
        part->unk40->w = prev->unk40->w;
        part->y.w = prev->y.w;
        part->unk44->h.i = D_1F80017A[2];
        part->unk2E = obj->unk2E;
        if (!part->unk2E) {
            part->unk84 = (prev->unk84 - step) & 255;
            part->unk40->w -= D_8007DB88[part->unk84 & 255] * 192;
            part->y.w -= D_8007D988[part->unk84 & 255] * 192;
            *(s16 *)&part->unkAC = ((-part->unk84 - 8) & 255) >> 4;
            part->unk24 = D_8013E3EC[*(s16 *)&part->unkAC];
        } else {
            part->unk84 = (prev->unk84 + step) & 255;
            part->unk40->w += D_8007DB88[part->unk84 & 255] * 192;
            part->y.w += D_8007D988[part->unk84 & 255] * 192;
            *(s16 *)&part->unkAC = ((part->unk84 + 8) & 255) >> 4;
            part->unk24 = D_8013E3EC[*(s16 *)&part->unkAC];
        }
        prev = part;
    }
}

extern void *D_8013E574;

/* Remove the linked pieces and spin the remaining piece under gravity. */
void func_80133834(Obj *obj) {
    Obj *link;
    void *animation;
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        animation = D_8013E574;
        obj->unk28 = D_8007722C;
        obj->unk82 = -1024;
        obj->unkA = 2;
        obj->unk2E &= 1;
        obj->unk24 = animation;
        obj->unkF -= 30;
        for (link = obj->unk90; link; link = link->unk90) {
            link->unk4 = 3;
        }
        for (link = obj->unk94; link; link = link->unk94) {
            link->unk4 = 3;
        }
#ifndef VERSION_JP
        (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
#endif
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 255;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 255;
    }
}

/* Fan out the linked pieces and apply horizontal deceleration and gravity. */
void func_801339AC(Obj *obj) {
    Obj *part;
    /* Keep the initial speed in v1 so the priority byte loads before both stores. */
    register s32 velocity __asm__("$3");

    switch (obj->unk6) {
    case 0:
#ifdef VERSION_JP
        for (part = obj->unk94; part; part = part->unk94) {
            part->unk4 = 2;
            part->unk5 = 5;
            part->unk6 = 0;
        }
        obj->unk6++;
        obj->unk0 = 2;
        velocity = -1024;
        obj->unk80 = velocity;
        obj->unk82 = velocity;
        obj->unk7C = 16;
        obj->unk7E = 64;
        obj->unkF -= 30;
        func_8001FFE8(84);
        if (!obj->unkC) {
            obj->unk88 = (obj->unk88 + 128) & 255;
            obj->unk84 = obj->unk88;
            if ((u32)(obj->unk88 - 64) < 128) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        } else {
#else
        obj->unk6++;
        obj->unk0 = 2;
        obj->unk7C = 16;
        obj->unk7E = 64;
        velocity = -1024;
        obj->unk80 = velocity;
        obj->unk82 = velocity;
        obj->unkF -= 30;
        if (!obj->unkC) {
            for (part = obj->unk94; part; part = part->unk94) {
                part->unk4 = 2;
                part->unk5 = 5;
                part->unk6 = 0;
            }
            func_8001FFE8(84);
            obj->unk84 = obj->unk88;
            if ((u32)(obj->unk88 - 64) < 128) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            *(s16 *)&obj->unkAC = ((obj->unk88 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3AC[*(s16 *)&obj->unkAC];
        } else {
#endif
            obj->unk2E = obj->unk90->unk2E;
            if (!obj->unk2E) {
                obj->unk84 = (obj->unk90->unk84 + 16) & 255;
            } else {
                obj->unk84 = (obj->unk90->unk84 - 16) & 255;
            }
            obj->unk40->w = obj->unk90->unk40->w;
            obj->y.w = obj->unk90->y.w;
            obj->unk44->w = obj->unk90->unk44->w;
            obj->unk40->w -= D_8007DB88[obj->unk84 & 255] * 192;
            obj->y.w -= D_8007D988[obj->unk84 & 255] * 192;
            *(s16 *)&obj->unkAC = ((obj->unk84 + 8) & 255) >> 4;
            obj->unk24 = D_8013E3EC[*(s16 *)&obj->unkAC];
        }
        break;
    case 1:
        if (obj->unk80) {
            if (obj->unk2E) {
                obj->unk40->w += obj->unk80 << 8;
            } else {
                obj->unk40->w -= obj->unk80 << 8;
            }
            obj->unk80 += obj->unk7C;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        break;
    }
}

/* Dispatch linked movement, fall and removal for the head and its pieces. */
void func_80133C7C(Obj *obj) {
    Obj *part;

    switch (obj->unk5) {
    case 0:
        func_80022E44(obj);
        if (!obj->unkC) {
            if (!obj->unk98) {
                obj->unk4 = 2;
                obj->unk5 = 5;
                obj->unk6 = 0;
            } else {
                func_80132EDC(obj);
            }
        } else {
            func_80132D5C(obj);
            obj->unk44->w = obj->unk90->unk44->w;
            obj->unk40->w = obj->unk90->unk40->w;
            obj->unk40->w -= D_8007DB88[obj->unk84 & 255] << 8;
            if (obj->unk69) {
                obj->y.w = obj->unk90->y.w;
                obj->y.w -= D_8007D988[(u8)(*(Obj **)obj->padA8)->unk74] << 8;
            } else {
                obj->y.w = obj->unk90->y.w;
                obj->y.w -= D_8007D988[obj->unk84 & 255] << 8;
            }
#ifndef VERSION_JP
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i);
#endif
        }
        break;
    case 1:
        func_80022E44(obj);
        func_801333A8(obj);
        break;
    case 2:
        if (!func_80022E44(obj)) {
#ifdef VERSION_JP
            Obj *child;

            obj->unk4 = 3;
            for (child = obj->unk94; child; child = child->unk94) {
                child->unk4 = 3;
            }
            (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
#else
            obj->unk4 = 3;
#endif
        } else {
            func_80133834(obj);
        }
        break;
    case 3:
        func_80022E44(obj);
        break;
    case 4:
        obj->unk4 = 3;
        (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
        for (part = obj->unk90; part; part = part->unk90) {
            part->unk4 = 3;
        }
        for (part = obj->unk94; part; part = part->unk94) {
            part->unk4 = 3;
        }
        break;
    case 5: {
        Obj *child;

        if (!func_80022E44(obj)) {
#ifndef VERSION_JP
            if (!obj->unkC) {
#endif
                obj->unk4 = 3;
                for (child = obj->unk94; child; child = child->unk94) {
                    child->unk4 = 3;
                }
                (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
#ifndef VERSION_JP
            }
#endif
        } else {
            func_801339AC(obj);
        }
        break;
    }
    }
}

void func_80134220(Obj *obj);

/* Build and move the chain, shaking the head briefly when requested. */
void func_80133F38(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (D_8009C62B & 1) {
                obj->unk4 = 3;
            } else {
                func_80134220(obj);
            }
            break;
        case 1:
            if (!func_80022F6C(obj)) {
                obj->unk5 = 0;
                obj->unk4++;
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
#ifdef VERSION_JP
        func_80022E44(obj);
#endif
        if (!obj->unkC) {
            if (!obj->unk9E) {
                /* Separate cases keep the subtype checks before the common call. */
                switch (obj->unk3) {
                case 0:
                case 1:
                    func_80131E9C(obj);
                    break;
                case 2:
                    func_80131E9C(obj);
                    break;
                case 3:
                    func_80131E9C(obj);
                    break;
                }
                if ((u32)(obj->unk88 - 64) < 128) {
                    obj->unk2E = 1;
                } else {
                    obj->unk2E = 0;
                }
            } else if (!obj->pad9F[0]) {
                obj->unkD2 = obj->unk40->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = func_80022570() & 3;
                s16 left = obj->unkD2 - 2;
                obj->unk40->h.i = left + jitter;
                if (!--obj->pad9F[0]) {
                    Fix32 *position = obj->unk40;
                    s16 x = obj->unkD2;
                    obj->unk9E = 0;
                    position->h.i = x;
                }
            }
        } else {
            func_80132D5C(obj);
            obj->unk40->w = obj->unk90->unk40->w;
            obj->unk44->w = obj->unk90->unk44->w;
            obj->y.w = obj->unk90->y.w;
            obj->unk40->w -= D_8007DB88[obj->unk84 & 255] << 8;
            obj->y.w -= D_8007D988[obj->unk84 & 255] << 8;
        }
        obj->unk69 = 0;
#ifndef VERSION_JP
        if (!func_80022D3C(obj, 160) && obj->y.h.i >= -400) {
            obj->y.h.i = -400;
        }
#endif
        break;
    case 2:
        func_80133C7C(obj);
        obj->unk69 = 0;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_1F800238;
extern void *D_8013E4AC;

/* Allocate four or six linked pieces and give each a reference to the head. */
void func_80134220(Obj *obj) {
    Obj *parts[6];
    Obj *part;
    s16 count;
    s32 i;
    u8 type;

    if (obj->unkC) {
        return;
    }
    if (!obj->unk3) {
        count = 6;
    } else {
        count = 4;
    }
    if (D_1F800238 < count - 1) {
        obj->unk4 = 3;
        (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
        return;
    }
    type = obj->unk3;
    parts[0] = obj;
    for (i = 1; i < count; i++) {
        parts[i] = func_80018354();
    }
    func_80023840(count, (u32 *)parts);
    obj = parts[0];
    /* Scalar 0x1E writes precede the model loads for both head and pieces. */
    obj->unk0 = 2;
    obj->unk2 = 19;
    *(s16 *)((u8 *)obj + 0x1E) = 1;
    obj->unkD = 0;
    obj->unk3C = D_1F8002E8;
    obj->unk24 = D_8013E4AC;
    obj->unk4 = 0;
    obj->unk5 = 1;
    obj->unk6 = 0;
    obj->unk3 = type;
    obj->unkC = 0;
    obj->unk6A = 0;
    obj->unk68 = 0;
    obj->unk69 = 0;
    obj->unk6B = 0;
    obj->unk98 = 2;
    obj->unk9A = 2;
    obj->unk2E = 0;
    obj->unk6C = 8;
    obj->unk6E = 16;
    obj->unk70 = 8;
    obj->unk72 = 16;
    obj->unk90 = NULL;
    obj->unk94 = parts[1];
    for (i = 1; i < count; i++) {
        part = parts[i];
        part->unk0 = 2;
        part->unk2 = 19;
        *(s16 *)((u8 *)part + 0x1E) = 1;
        part->unkD = 0;
        part->unk3C = D_1F8002E8;
        part->unk24 = D_8013E534;
        part->unk2E = 0;
        part->unk4 = 0;
        part->unk5 = 1;
        part->unk6 = 0;
        part->unk3 = obj->unk3;
        part->unkC = i;
        part->unkA = obj->unkA;
        part->unk6A = 0;
        part->unk68 = 0;
        part->unk69 = 0;
        part->unk98 = 2;
        part->unk9A = 2;
        part->x.w = obj->x.w;
        part->y.w = obj->y.w;
        part->z.w = obj->z.w;
        part->unk6C = 8;
        part->unk6E = 16;
        part->unk70 = 8;
        part->unk72 = 16;
        *(Obj **)part->padA8 = obj;
        part->unk90 = parts[i - 1];
        if (i == count - 1) {
            part->unk94 = NULL;
        } else {
            part->unk94 = parts[i + 1];
        }
    }
}

extern void *D_8013D170[], *D_8013D1C4[];

/* Follow the player and run event 12 at the limits in areas one and three. */
void func_8013449C(Obj *obj) {
    PlayerFrameOffset *offset;
    s16 angle, dx, dy;

    /* Scalar stores keep each player field load after the preceding object update. */
    obj->unk1 = D_800A5399;
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        *(u16 *)((u8 *)obj + 0x2E) = D_800A53C6 & 1;
        *((u8 *)obj + 0x1C) |= 128;
        offset = D_80011F38 + D_80012014[*(u16 *)D_800A53BC];
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D1C4[offset->frame];
        } else {
            obj->unk24 = D_8013D170[offset->frame];
        }
        if (obj->unk2E & 1) {
            angle = D_800A5424 + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5424 + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        D_800A5412 = dy;
        *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1] + dx;
        *(s16 *)((u8 *)obj + 0x16) = D_800A53AE + dy;
        *(s16 *)((u8 *)obj->unk44 + 2) = D_800A53DC[1];
        *(s32 *)((u8 *)obj + 0x8C) = D_800A5424;
        obj->unkF = D_800A53A7 + offset->layer;
        if (D_8009BCA0.unk0) {
            break;
        }
        switch (D_8009BCCA) {
        case 1:
            if (D_800A53D8[1] < 4096) {
                D_800A53D8[1] = 4096;
                goto startEvent;
            }
            break;
        case 3:
            if ((u16)(D_800A53AE + 726) < 72) {
                if ((u32)((u16)D_800A53D8[1] - 2032) < 32) {
                    D_800A53D8[1] = 2030;
                    goto startEvent;
                }
            } else if (D_800A53D8[1] > 2770) {
                D_800A53D8[1] = 2770;
            startEvent:
                D_800A539C = 5;
                D_800A539D = 0;
                D_800A539E = 0;
                obj->unk6 = 1;
            }
            break;
        }
        break;
    case 1:
        {
            /* Keep the base load separate and the lookup index in v1. */
            s32 frame;
            register s32 index asm("v1");
            PlayerFrameOffset *base;

            frame = *(u16 *)D_800A53BC;
            do {
                base = D_80011F38;
            } while (0);
            index = D_80012014[frame];
            index *= sizeof(PlayerFrameOffset);
            offset = (PlayerFrameOffset *)((u8 *)base + index);
        }
        if (offset->frame < 2 && !(func_80022570() & 3)) {
            offset->frame = func_80022570() & 1;
        }
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D1C4[offset->frame];
        } else {
            obj->unk24 = D_8013D170[offset->frame];
        }
        if (obj->unk2E & 1) {
            angle = D_800A5424 + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = D_800A5424 + offset->angle;
            angle &= 255;
        }
        dx = func_8002296C(angle, offset->distance);
        dy = func_8002293C(angle, offset->distance);
        *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1] + dx;
        *(s16 *)((u8 *)obj + 0x16) = D_800A53AE + dy;
        *(s16 *)((u8 *)obj->unk44 + 2) = D_800A53DC[1];
        *(s32 *)((u8 *)obj + 0x8C) = D_800A5424;
        obj->unkF = D_800A53A7 + offset->layer;
        if (D_800A5401) {
            D_8009BCAA = 1;
            obj->unk90 = func_80030734(2, 12, 128, 108);
            obj->unk6 = 2;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            D_8009BCA7 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_8013D180, *D_8013D0C8;
extern void *D_8013D1B0, *D_8013D1AC, *D_8013D154, *D_8013D150;
extern volatile u32 D_1F8002E4;
extern u16 D_8009C628;

/* Select the area animation and retire both objects if the progress bit is set. */
void func_801349F8(Obj *obj) {
    /* Scalar bounds stores keep the stage read after the writes. */
    *(s16 *)((u8 *)obj + 0x6C) = 8;
    *(s16 *)((u8 *)obj + 0x6E) = 16;
    *(s16 *)((u8 *)obj + 0x70) = 8;
    *(s16 *)((u8 *)obj + 0x72) = 16;
    if (*(s32 *)&D_8009BCC8 == 0x20001) {
        obj->unk1E = 2;
    } else {
        obj->unk1E = 1;
    }
    if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
        obj->unk3C = D_1F8002D0;
        switch (obj->unk3) {
        case 2:
            obj->unk24 = D_8013D1B0;
            break;
        case 3:
            obj->unk24 = D_8013D1AC;
            break;
        default:
            obj->unk24 = D_8013D180;
            break;
        }
    } else {
        obj->unk3C = D_1F8002E4;
        switch (obj->unk3) {
        case 2:
            obj->unk24 = D_8013D154;
            break;
        case 3:
            obj->unk24 = D_8013D150;
            break;
        default:
            obj->unk24 = D_8013D0C8;
            break;
        }
    }
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    func_800229FC(obj);
    obj->unk4++;
    if ((D_8009C628 >> (obj->unkC - 1)) & 1) {
        obj->unk4 = 3;
        obj->unk94->unk4 = 3;
    }
}

extern void *D_8013D168, *D_8013D16C;

/* Walk for sixty ticks before turning, or face the player when interrupted. */
void func_80134B88(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            break;
        }
        switch (obj->unk6) {
        case 0:
            /* Keep both writes ahead of the animation pointer read. */
            *(s16 *)((u8 *)obj + 0x20) = 60;
            *(void **)((u8 *)obj + 0x28) = D_800771FC;
            obj->unk24 = D_8013D168;
            func_800229FC(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            func_80022A50(obj);
            func_80022684(obj);
            if (--obj->unk20 <= 0) {
                obj->unk24 = D_8013D16C;
                func_800229FC(obj);
                obj->unk6++;
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk6 = 0;
                obj->unk2E ^= 1;
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            break;
        }
        if (!obj->unk6) {
            obj->unk6B = obj->unk2E;
            /* Store facing before loading the turn animation. */
            *(s16 *)((u8 *)obj + 0x2E) = obj->unk40->h.i > D_800A53D8[1];
            obj->unk24 = D_8013D16C;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }
}

extern u8 D_8009C229[], D_8009C234[], D_8009C235[];

/* Claim the first unused slot and replace references to this variant in the other slots. */
void func_80134D4C(Obj *obj) {
    s32 unused[4]; /* Keep the original local frame. */
    s16 i;

    for (i = 0; D_8009C229[i] && i < 7; i++) {
    }
    if (i >= 7) {
        D_8009C234[obj->unkC] = (func_80022570() & 1) - 100;
    } else {
        /* Assign the variant before marking the slot occupied. */
        *(volatile u8 *)&D_8009C234[obj->unkC] = i - 108;
        *(volatile u8 *)&D_8009C229[i] = 1;
    }
    for (i = 0; i < 7; i++) {
        if (D_8009C235[i] == obj->unkC + 147) {
            D_8009C235[i] = (func_80022570() & 1) - 100;
        }
    }
}

/* Record the variant, cap the progress counter and assign the next available slot. */
void func_80134E80(Obj *obj) {
    u8 *progress;
    u8 variant = obj->unkC;

    if (variant) {
        u16 *flags = &D_8009C628;
        *flags |= 1 << (variant - 1);
    }
    progress = &D_8009C11D;
    if (++(*progress) > 8) {
        *progress = 8;
    } else {
        func_80031124(*progress - 1, 2);
    }
    switch (obj->unkC) {
    case 1:
        D_8009C229[1] = 1;
        break;
    case 2:
        D_8009C229[0] = 1;
        break;
    case 3:
        D_8009C229[3] = 1;
        break;
    case 4:
        D_8009C229[2] = 1;
        break;
    case 5:
        D_8009C229[4] = 1;
        break;
    case 6:
        D_8009C229[5] = 1;
        break;
    case 7:
        D_8009C229[6] = 1;
        break;
    }
    func_80134D4C(obj);
}

extern void *D_8013D1A4, *D_8013D140, *D_8013D184, *D_8013D128;

/* Pause at the first jump's peak, turn on landing and continue jumping. */
void func_80134FC8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        obj->unk2E = obj->unk40->h.i > D_800A53D8[1];
        switch (obj->unk3) {
        case 2:
        case 3:
            obj->unk94->unk4 = 3;
            break;
        }
        func_80134E80(obj);
        obj->unk0 = 4;
        /* Keep the pointer store ahead of the stage read. */
        *(void **)((u8 *)obj + 0x28) = D_800771FC;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D184;
        } else {
            obj->unk24 = D_8013D128;
        }
        func_800229FC(obj);
        obj->unk69 = 0;
        obj->unk7C = obj->unk2E & 1 ? -288 : 288;
        obj->unk7E = -256;
        obj->unk20 = 60;
        obj->unk6 = 1;
        break;
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 1280) {
            obj->unk7E = 1280;
        }
        if (obj->unk69 | func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + (obj->unk72 - obj->unk70)))) {
            if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
                obj->unk24 = D_8013D1A4;
            } else {
                obj->unk24 = D_8013D140;
            }
            func_800229FC(obj);
            obj->unk2E = D_800A53D8[1] < obj->unk40->h.i;
            obj->unk6++;
        }
        break;
    case 4:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 5:
        obj->unk0 = 4;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D184;
        } else {
            obj->unk24 = D_8013D128;
        }
        func_800229FC(obj);
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 4:
            obj->unk2E = 0;
            break;
        case 2:
        case 3:
        case 5:
            obj->unk2E = 1;
            break;
        }
        obj->unk7C = obj->unk2E & 1 ? -512 : 512;
        obj->unk7E = -768;
        obj->unk6++;
        /* fall through */
    case 6:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + (obj->unk72 - obj->unk70)))) {
            obj->unk6 = 5;
        }
        break;
    }
    if (!obj->unk1) {
        D_8009BCA6 = 0;
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        obj->unk4 = 3;
        obj->unk5 = 0;
        obj->unk6 = 0;
    }
}

/* Advance the event, wait for the animation and jump repeatedly until inactive. */
void func_8013549C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (obj->unk3) {
        case 2:
        case 3:
            obj->unk94->unk4 = 3;
            break;
        }
        func_80134E80(obj);
        obj->unk0 = 4;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D1A4;
        } else {
            obj->unk24 = D_8013D140;
        }
        func_800229FC(obj);
        obj->unk2E = obj->unk40->h.i > D_800A53D8[1];
        obj->unk20 = 60;
        obj->unk6 = 1;
        break;
    case 1:
        if (--obj->unk20 <= 0) {
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            obj->unk6++;
        }
        break;
    case 2:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk0 = 4;
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 4:
            obj->unk2E = 0;
            break;
        case 2:
        case 3:
        case 5:
            obj->unk2E = 1;
            break;
        }
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            obj->unk24 = D_8013D184;
        } else {
            obj->unk24 = D_8013D128;
        }
        func_800229FC(obj);
        obj->unk7C = obj->unk2E & 1 ? -512 : 512;
        obj->unk7E = -768;
        obj->unk6++;
        /* fall through */
    case 4:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6++;
        }
        break;
    case 5:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + (obj->unk72 - obj->unk70)))) {
            obj->unk6 = 3;
        }
        break;
    }
    if (!obj->unk1) {
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_8009BCA6 = 0;
        obj->unk4 = 3;
        obj->unk5 = 0;
        obj->unk6 = 0;
    }
}

extern void *D_8013D1B4, *D_8013D15C;

/* Choose the stage-specific model and dispatch animation and movement by subtype. */
void func_801357D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (!obj->unk3) {
            /* Scalar stores keep the stage and animation reads after each setup step. */
            *(s16 *)((u8 *)obj + 0x6C) = 8;
            *(s16 *)((u8 *)obj + 0x6E) = 16;
            *(s16 *)((u8 *)obj + 0x70) = 8;
            *(s16 *)((u8 *)obj + 0x72) = 16;
            *(s16 *)((u8 *)obj + 0x1E) = 1;
            *((u8 *)obj + 0xD) = 0;
            if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
                *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D0;
                obj->unk24 = D_8013D1B4;
            } else {
                *(s32 *)((u8 *)obj + 0x3C) = D_1F8002E4;
                obj->unk24 = D_8013D15C;
            }
            obj->unk1C |= 0x80;
            func_800229FC(obj);
            obj->unk4++;
        } else {
            func_801349F8(obj);
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            if (!obj->unk3) {
                func_80134B88(obj);
            } else {
                if (*(s32 *)&D_8009BCC8 == 0x20001) {
                    obj->unk1E = 2;
                } else {
                    obj->unk1E = 1;
                }
                switch (obj->unk3) {
                case 1:
                case 4:
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    break;
                case 2:
                case 3:
                    func_80022A50(obj);
                    break;
                }
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        if (*(s32 *)&D_8009BCC8 == 0x20001) {
            obj->unk1E = 2;
        } else {
            obj->unk1E = 1;
        }
        switch (obj->unk3) {
        case 0:
            switch (obj->unk5) {
            case 0:
                obj->unk5 = 1;
                break;
            case 1:
                func_80022A50(obj);
                break;
            case 3:
                func_8013449C(obj);
                break;
            case 4:
                if (obj->unk1) {
                    break;
                }
                /* fall through */
            case 2:
                obj->unk4 = 3;
                break;
            }
            break;
        case 1:
        case 2:
            func_80134FC8(obj);
            break;
        case 3:
        case 4:
            func_8013549C(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}


/* Spawn a numbered type 0x16 object if its progress bit is clear. */
Obj *func_80135A94(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z) {
    Obj *obj;

    if (number && !((D_8009C628 >> (number - 1)) & 1)) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x16;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unk2E = flags & 1;
            obj->unk3 = (flags >> 1) + 1;
            obj->unk38 = value;
            /* Keep these scalar stores ahead of the stage check. */
            *(u16 *)((u8 *)obj + 0x1E) = 1;
            obj->unkC = number;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->unkD = 0;
            obj->unkA = 2;
            if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
                obj->unk3C = *(s32 *)0x1F8002D0;
                obj->unk24 = D_8013D180;
            } else {
                obj->unk3C = *(s32 *)0x1F8002E4;
                obj->unk24 = D_8013D0C8;
            }
            func_800229FC(obj);
            return obj;
        }
    }
    return NULL;
}


/* Spawn a type 0x16 object and select its model and animation by area. */
void func_80135C0C(s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x16;
        /* Scalar stores preserve the order of the stage and animation reads. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->unk3 = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002D0;
            obj->unk24 = D_8013D1B4;
        } else {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002E4;
            obj->unk24 = D_8013D15C;
        }
        obj->unkD = 0;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
        obj->unk1C |= 0x80;
    }
}

extern void *D_8013D8E8;

/* Initialize the sprite only in progress modes 1 and 2. */
void func_80135D30(Obj *obj) {
    u32 mode = D_8009C213;

    if (mode && mode < 3) {
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 24;
        obj->unk72 = 32;
        obj->unk8C = 0;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk1C |= 0x80;
        /* Store the model before loading the animation. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        obj->unk24 = D_8013D8E8;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unkF = -10;
        obj->unk4 = 1;
    } else {
        obj->unk4 = 3;
    }
}

#ifndef VERSION_JP
/* Occasionally play the area sound, with volume based on player height. */
void func_80135DE4(void) {
    if ((u32)((u16)D_800A53D8[1] - 0x8AE) < 0x200 && !(func_80022570() & 0x3F)) {
        s32 y = D_800A53AE;
        s32 volume;

        if (y < -400) {
            volume = 0x7F;
        } else {
            volume = 0x60;
            if (y < -200) {
                volume = 0x70;
            }
        }
        func_800200EC(0x41, volume);
    }
}
#endif

/* Advance the object animation. */
void func_80135E64(Obj *obj) {
    func_80022A50(obj);
}
