#include "common.h"

/* Try spawning on alternate ticks and report 90 attempts. */
s32 func_80118AA0(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = func_800183E4();
            if (obj != NULL) {
                obj->unk0 = 1;
                obj->unk2 = 0x31;
                obj->unk3 = 1;
                obj->unkC = 0;
                random = func_80022570();
                obj->unk40->w = parent->unk40->w;
                obj->y.w = parent->y.w;
                obj->unk44->w = parent->unk44->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->unk40->w += (D_8007DB88[angle] * radius) >> 4;
                obj->y.w += (D_8007D988[angle] * radius) >> 4;
            }
        }
        return ++parent->unk20 >= 90;
    }
    return 0;
}

extern void *D_8013D8C0;

/* Advance the event through animation, a task change and the final delay. */
void func_80118BC4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D8C0;
        obj->unkF = -12;
        func_800229FC(obj);
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_8009C3E9 == 2) {
                obj->unk5++;
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk20 = 0;
                obj->unk5++;
            }
            func_80022E44(obj);
            break;
        case 2:
            if (func_80118AA0(obj)) {
                D_8009C3E9 = 3;
                obj->unk5++;
            }
            func_80022E44(obj);
            break;
        case 3:
            func_80022E44(obj);
            obj->unk5++;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            break;
        case 4:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = 9;
                D_1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, D_8001F1C0);
                obj->unk5++;
            }
            break;
        case 5:
            D_8009C3E9 = 4;
            D_8009BCA0.unk3D = 4;
            func_8002065C();
            obj->unk5++;
            break;
        case 6:
            func_8001E220(164, 0, 0);
            obj->unk20 = 480;
            obj->unk5++;
            break;
        case 7:
            if (--obj->unk20 == -1) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Try spawning on alternate ticks and report 120 attempts. */
s32 func_80118E20(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        {
            Obj *obj;
            u16 random;
            s32 angle;
            s32 radius;

            obj = func_800183E4();
            if (obj != NULL) {
                obj->unk0 = 1;
                obj->unk2 = 0x31;
                obj->unk3 = 1;
                obj->unkC = 0;
                random = func_80022570();
                obj->unk40->w = parent->unk40->w;
                obj->y.w = parent->y.w;
                obj->unk44->w = parent->unk44->w;
                radius = ((random & 1) << 11) + 0x800;
                angle = random & 0xF0;
                obj->unk40->w += (D_8007DB88[angle] * radius) >> 4;
                obj->y.w += (D_8007D988[angle] * radius) >> 4;
            }
        }
        return ++parent->unk20 >= 120;
    }
    return 0;
}

extern void *D_8013D8B8;

/* Move from the camera toward x = 2910 while spinning and spawning objects. */
void func_80118F44(Obj *obj) {
    /* A field access makes GCC reload the camera after the velocity store. */
    struct CameraX { s16 x; } *camera;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 10;
        obj->unkD = 0;
        /* Scalar writes keep the model and animation reads in order. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        *(void **)((u8 *)obj + 0x24) = D_8013D8B8;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = obj->unk44->h.i;
        obj->unkA = 2;
        obj->unk8C = 0;
        obj->unkF = -10;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 13) {
                /* Keep the camera reads interleaved with the coordinate writes. */
                *(s16 *)((u8 *)obj->unk40 + 2) = D_1F80016A;
                *(s16 *)((u8 *)obj + 0x16) = D_1F80016E - 32;
                obj->unk44->h.i = D_1F800172;
                obj->unk5++;
            }
            break;
        case 1:
            func_80022E44(obj);
            obj->unk20 = 60;
            obj->unk82 = 384;
            obj->unk5++;
            camera = (struct CameraX *)&D_1F80016A;
            obj->unk80 = (s32)((2910U - camera->x) << 8) / 32;
            if (camera->x < 2910) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
            obj->unk88 = 0;
            break;
        case 2:
            func_80022E44(obj);
            if (obj->unk88 <= 64) {
                obj->unk40->w += obj->unk80 * 256;
                obj->y.w -= (D_8007DB88[obj->unk88 & 255] * obj->unk82) >> 4;
                obj->unk88 += 2;
            }
            if (obj->unk2E) {
                obj->unk8C += 4;
            } else {
                obj->unk8C -= 4;
            }
            func_80118E20(obj);
            if (--obj->unk20 == -1) {
                obj->unk5++;
            }
            break;
        case 3:
            D_8009C3E9 = 1;
            func_80029944(13, 1);
            obj->unk4 = 3;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u8 D_800771FC[];
extern void *D_8013D88C, *D_8013D894, *D_8013D89C;
extern void *D_8013D8A0[], *D_8013D8A8, *D_8013D8B0;

/* Set up six animation variants and bob the fourth one vertically. */
void func_8011923C(Obj *obj) {
    u8 state = obj->unk4;
    u8 phase;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 11;
        obj->unk3C = D_1F8002D4[0];
        switch (obj->unkC) {
        case 0:
            obj->unkD = 0;
            obj->unk24 = D_8013D88C;
            break;
        case 1:
            obj->unkD = 0;
            obj->unk24 = D_8013D894;
            break;
        case 2:
            obj->unkD = 0;
            obj->unk24 = D_8013D89C;
            break;
        case 3:
            obj->unkD = 0;
            obj->unk24 = D_8013D8A0[obj->unk3];
            func_800229FC(obj);
            break;
        case 4:
            obj->unkD = 128;
            obj->unk24 = D_8013D8A8;
            break;
        case 5:
            if (D_8009C1C0) {
                obj->unk4 = 3;
                break;
            }
            obj->unk40->h.i = 1720;
            obj->y.h.i = -40;
            obj->unkD = 128;
            obj->unk24 = D_8013D8B0;
            func_800229FC(obj);
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unkC) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            phase = obj->unk6;
            switch (phase) {
            case 0:
                obj->unk6 = phase + 1;
                obj->unk2E = func_80022570() & 1;
                obj->unk28 = D_800771FC;
                obj->unk82 = 128;
                obj->unk88 = func_80022570() & 240;
                obj->unk20 = 4;
                break;
            case 1:
                func_80022684(obj);
                obj->y.w += (D_8007D988[obj->unk88 & 255] * obj->unk82) >> 4;
                obj->unk88 = (obj->unk88 + 2) & 255;
                if (!obj->unk88 && !--obj->unk20) {
                    obj->unk2E = 1 - obj->unk2E;
                    obj->unk20 = 4;
                }
                break;
            }
            func_80022A50(obj);
            break;
        case 5:
            if (D_8009C1C0 == 255) {
                obj->unk4 = 3;
            } else {
                func_80022A50(obj);
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013D934[];

extern void *D_8013D924;
extern u8 D_8013B7B4[];
void func_80119878(Obj *obj);

/* Initialize the linked parts and select their motion from contact flags. */
void func_80119510(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk1E = 8;
        obj->unkD = 0;
#ifndef VERSION_JP
        obj->unkE = obj->unkF;
#endif
        obj->unk3C = D_1F8002D4[0];
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk98 = 0;
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        obj->unk74 = 0;
        obj->unk76 = D_8013B7B4[obj->unkC];
        obj->unk9A = 0;
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_8013D924;
            obj->unk6C = 12;
            obj->unk6E = 24;
            obj->unk70 = 14;
            obj->unk68 = 0;
            obj->unk69 = 0;
            obj->unk6A = 0;
            obj->unk72 = 26;
            break;
        case 1:
#ifdef VERSION_JP
            obj->unkF = 6;
            obj->unk0 = 2;
#else
            obj->unk0 = 2;
            obj->unkF = obj->unkE + 6;
#endif
            obj->unk70 = 0;
            obj->unk6C = 4;
            obj->unk6E = 4;
            break;
        case 2:
            obj->unkF = 2;
            obj->unk0 = 2;
            obj->unk24 = D_8013D934[0];
            obj->unk6C = 4;
            obj->unk6E = 4;
            obj->unk70 = 0;
            {
                GteSVec *v = (GteSVec *)&obj->unkB4;
                Obj *parent;
                s16 dx, dy;

                parent = obj->unk90;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->unk40->h.i - obj->unk40->h.i;
                if (D_1F8001C8 & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->unk6C;
                    v[1].z = dx + obj->unk6E;
                    v[2].z = dx - obj->unk6C;
                    v[3].z = dx + obj->unk6E;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->unk6C;
                    v[1].x = dx + obj->unk6E;
                    v[2].x = dx - obj->unk6C;
                    v[3].x = dx + obj->unk6E;
                }
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA || obj->unk3 == 2) {
            func_80022D3C(obj, 64);
            break;
        }
        if (!obj->unk5) {
            if (!func_80022D3C(obj, 64)) {
                goto clearContact;
            }
            if (obj->unk6A == 1) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            } else if (obj->unk68 == 1) {
                if (((u16)obj->unk2E >> 1) == 2) {
                    obj->unk5 = 3;
                } else {
                    obj->unk5 = 2;
                }
                obj->unk6 = 0;
            } else if (obj->unk69 == 4) {
                obj->unk5 = 3;
                obj->unk6 = 0;
            } else if (obj->unk69 == 1) {
                obj->unk5 = 4;
                obj->unk6 = 0;
            }
        } else {
            func_80022D3C(obj, 64);
        }
        func_80119878(obj);
clearContact:
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk9A = 0;
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern void (*D_8013B784[])(Obj *);
extern void (*D_8013B798[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void func_80119878(Obj *obj) {
    if (obj->unk3 == 0) {
        D_8013B784[obj->unk5](obj);
        D_8013B798[obj->unk5](obj->unk94);
        obj->unk94->unk6 = obj->unk6;
        if (obj->unk94->unk1 == 0) {
            obj->unk94->unk1 = 1;
            func_80018C8C(obj->unk94);
        }
    }
}

/* Restore the starting position and initialize the strip on the linked part. */
void func_8011992C(Obj *obj) {
    if (!obj->unk6) {
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        if (obj->unk3) {
            {
                GteSVec *v = (GteSVec *)&obj->unkB4;
                Obj *parent;
                s16 dx, dy;

                obj->unk24 = D_8013D934[0];
                parent = obj->unk90;
                dy = parent->y.h.i - obj->y.h.i;
                dx = parent->unk40->h.i - obj->unk40->h.i;
                if (D_1F8001C8 & 1) {
                    v[0].y = 0;
                    v[0].x = 0;
                    v[1].y = 0;
                    v[1].x = 0;
                    v[2].y = dy;
                    v[2].x = 0;
                    v[3].y = dy;
                    v[3].x = 0;
                    v[0].z = dx - obj->unk6C;
                    v[1].z = dx + obj->unk6E;
                    v[2].z = dx - obj->unk6C;
                    v[3].z = dx + obj->unk6E;
                } else {
                    v[0].y = 0;
                    v[0].z = 0;
                    v[1].y = 0;
                    v[1].z = 0;
                    v[2].y = dy;
                    v[2].z = 0;
                    v[3].y = dy;
                    v[3].z = 0;
                    v[0].x = dx - obj->unk6C;
                    v[1].x = dx + obj->unk6E;
                    v[2].x = dx - obj->unk6C;
                    v[3].x = dx + obj->unk6E;
                }
            }
        }
        obj->unk6++;
    }
}

/* Oscillate around the saved x position and halve the swing at each full cycle. */
s32 func_80119A7C(Obj *obj) {
    /* Multiplication by -1 keeps both acceleration loads signed. */
    obj->unk40->w = obj->unk30 + D_8007D988[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
    obj->unk84 += obj->unk80;
    obj->unk80 += obj->unk7C;
    if (obj->unk80 == obj->unk74) {
        if (--obj->unk20 == -1) {
            obj->unk74 = 0;
            obj->unk80 = 0;
            obj->unk7C = 0;
            obj->unk84 = 0;
            return 1;
        }
        obj->unk7C = obj->unk7C * -1;
        obj->unk80 /= 2;
        obj->unk74 /= 2;
        obj->unk7C /= 2;
    } else if (obj->unk80 == -obj->unk74) {
        obj->unk7C = obj->unk7C * -1;
    }
    return 0;
}

extern u8 D_8013B7AC[];
void func_80118534(s32 x, s32 y, s32 z);
Obj *func_80135A94(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z);

/* Oscillate, spawn the selected object on the return stroke, then settle. */
void func_80119BAC(Obj *obj) {
    Obj *part;
    u32 angle;

    switch (obj->unk6) {
    case 0:
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        obj->unk82 = 0x340;
        /* Use scalar stores to keep each flag load after the position reset. */
        if (!obj->unk74) {
            *(s32 *)((u8 *)obj + 0x14) = obj->unk34;
            *(s32 *)((u8 *)obj + 0x84) = 0;
            if (!D_800A5414) {
                obj->unk2E = 4;
            } else {
                if ((obj->unk2E >> 1) & 1) {
                    obj->unk74 = 512;
                    obj->unk80 = 512;
                    obj->unk7C = -16;
                } else {
                    obj->unk74 = -512;
                    obj->unk80 = -512;
                    obj->unk7C = 16;
                }
                obj->unkA6 = 32;
                obj->unk20 = 2;
            }
        }
        obj->unk6B = 0;
        obj->unk6++;
        if (!D_8009BCCA) {
            func_8001FFE8(66);
        } else {
            func_8001FFE8(71);
        }
        break;
    case 1:
        if (!obj->unk6A) {
            obj->unk6++;
            break;
        }
        if ((obj->unk2E >> 1) != 2 && func_80119A7C(obj)) {
            obj->unk2E = 4;
        }
        angle = (obj->unk88 >> 8) & 255;
        if (angle > 128) {
            obj->y.w += D_8007DB88[angle] * (obj->unk82 - 256) >> 4;
        } else {
            obj->y.w += D_8007DB88[angle] * obj->unk82 >> 4;
        }
        obj->unk88 += 0x280;
        angle = (u32)obj->unk88 >> 8;
        if (!(angle & 255)) {
            *(s32 *)((u8 *)obj + 0x14) = obj->unk34;
            if (!D_8009BCCA) {
                func_8001FFE8(67);
            } else {
                func_8001FFE8(72);
            }
        }
        break;
    case 2:
        obj->unk88 = 0;
        obj->unk82 = (obj->unk34 - obj->unk94->y.w) / 15 >> 8;
        obj->unk7C = ((obj->unk30 - obj->unk40->w) >> 8) / 64;
        obj->unk74 = 0;
        obj->unk0 = 2;
        obj->unk6++;
        break;
    case 3:
        obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->unk82 >> 4;
        if (obj->unk6A) {
            obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->unk82 >> 4;
        }
        obj->unk40->w += obj->unk7C << 8;
        obj->unk88 += 512;
        if (((obj->unk88 >> 8) & 255) > obj->unk76) {
            switch (obj->unkC) {
            case 1:
                if (!obj->unk98) {
                    part = func_80023928(D_8013B7AC);
                    if (!part) {
                        obj->unk98 = 1;
                        break;
                    }
                    part->unk0 = 5;
                    part->unkF = 3;
                    part->unk2E = 0;
                    part->unk40->w = obj->unk40->w;
                    part->y.w = obj->y.w;
                    part->unk44->w = obj->unk44->w;
                    obj->unk98 = 1;
                    func_80118534(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i);
                    obj->unk6B = 1;
                    if (!D_8009BCCA) {
                        func_8001FFE8(68);
                    } else {
                        func_8001FFE8(73);
                    }
                }
                break;
            case 0:
                break;
            case 3:
            case 4:
                if (!obj->unk98) {
                    obj->unk90 = func_80135A94(0, 0, obj->unkC, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                    obj->unk98 = 1;
                    if (obj->unk90) {
                        func_80118534(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i);
                        obj->unk6B = 1;
                        if (!D_8009BCCA) {
                            func_8001FFE8(68);
                        } else {
                            func_8001FFE8(73);
                        }
                    }
                }
                break;
            }
        }
        if (((obj->unk88 >> 8) & 255) > 64) {
            if (!obj->unk6B) {
                func_80118534(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i);
                obj->unk6B = 1;
                if (!D_8009BCCA) {
                    func_8001FFE8(68);
                } else {
                    func_8001FFE8(73);
                }
            }
            obj->unk0 = 1;
            obj->unk80 = 0;
            obj->unk7C = 0;
            obj->unk74 = 0;
            obj->unk84 = 0;
            obj->unk40->w = obj->unk30;
            if (obj->y.w >= obj->unk34) {
                obj->unk6++;
                obj->y.w = obj->unk34;
                obj->unk40->w = obj->unk30;
                obj->unk80 = 0;
                obj->unk82 = 0;
                obj->unk7C = 0;
                obj->unk7E = 0;
                obj->unk84 = 0;
                obj->unk88 = 0;
                obj->unk74 = 0;
                obj->unk82 = 512;
            }
        }
        break;
    case 4:
        obj->unk88 += 1024;
        if ((obj->unk88 >> 8) & 128) {
            obj->unk6++;
        } else {
            obj->y.w -= D_8007DB88[(obj->unk88 >> 8) & 255] * obj->unk82 >> 4;
            if (obj->unk69) {
                obj->unk69 = 0;
            }
            if (obj->unk6A) {
                obj->unk6 = 0;
            }
        }
        break;
    case 5:
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk68 = 0;
        break;
    }
}

/* Choose the strip width and animation from the parent angle and movement phase. */
void func_8011A24C(Obj *obj) {
    s32 angle;

    switch (obj->unk6) {
    case 0:
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent;
            s16 dx, dy;

            parent = obj->unk90;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->unk40->h.i - obj->unk40->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        obj->unk88 = obj->unk90->unk88;
        angle = (obj->unk88 >> 8) & 255;
        if (angle < 96) {
            obj->unk6C = 3;
            obj->unk6E = 3;
        } else if (angle < 160) {
            obj->unk6C = 4;
            obj->unk6E = 3;
        } else {
            obj->unk6C = 4;
            obj->unk6E = 4;
        }
        /* fall through */
    case 2:
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 3:
        obj->unk6C = 4;
        obj->unk6E = 4;
        *(s16 *)&obj->unkAC = 3;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 4:
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 5:
        *(s16 *)&obj->unkAC = 0;
        break;
    }
    obj->unk24 = D_8013D934[*(s16 *)&obj->unkAC];
}

/* Swing around the saved position and damp the motion each cycle. */
#if defined(VERSION_EU) || defined(VERSION_JP)
void func_eu0_x01_8011AC20(Obj *obj) {
#else
void func_8011A4B4(Obj *obj) {
#endif
    switch (obj->unk6) {
    case 0:
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        if (obj->unk9A) {
            if ((obj->unk2E >> 1) & 1) {
                obj->unk74 = 768;
                obj->unk80 = 768;
                obj->unk7C = -24;
            } else {
                obj->unk74 = -768;
                obj->unk80 = -768;
                obj->unk7C = 24;
            }
            obj->unk20 = 3;
        } else {
            if ((obj->unk2E >> 1) & 1) {
                obj->unk74 = 512;
                obj->unk80 = 512;
                obj->unk7C = -16;
            } else {
                obj->unk74 = -512;
                obj->unk80 = -512;
                obj->unk7C = 16;
            }
            obj->unk20 = 2;
        }
        obj->unkA6 = 64;
        obj->unk68 = 0;
        obj->unk6++;
        break;
    case 1:
        obj->unk40->w = obj->unk30 + D_8007D988[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
        obj->y.w = obj->unk34 - (s8)obj->unkA6 * 65536 +
                   D_8007DB88[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
        obj->unk84 += obj->unk80;
        obj->unk80 += obj->unk7C;
        if (obj->unk80 == obj->unk74) {
            if (--obj->unk20 == -1) {
                obj->unk6++;
                break;
            }
            obj->unk7C *= -1;
            obj->unk80 /= 2;
            obj->unk74 /= 2;
            obj->unk7C /= 2;
        } else if (obj->unk80 == -obj->unk74) {
            obj->unk7C *= -1;
        }
        if (obj->unk6A) {
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk82 = 832;
            obj->unk88 = 0;
            obj->unkA6 = 32;
            obj->unk6B = 0;
            if (!D_8009BCA0.unk2A) {
                func_8001FFE8(66);
            } else {
                func_8001FFE8(71);
            }
        }
        if (obj->unk68) {
            obj->unk6 = 0;
        }
        break;
    case 2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        break;
    }
}

/* Initialize the strip once, then update its far end. */
void func_8011A7E8(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent;
            s16 dx, dy;

            obj->unk24 = D_8013D934[0];
            parent = obj->unk90;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->unk40->h.i - obj->unk40->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Move through a vertical arc and return to the saved position. */
void func_8011A974(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        obj->unk82 = 512;
        break;
    case 1:
        obj->unk88 += 4;
        if (obj->unk88 & 128) {
            obj->unk6++;
        } else {
            obj->y.w -= (D_8007DB88[obj->unk88 & 255] * obj->unk82) >> 4;
        }
        break;
    case 2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        break;
    }
}

/* Update the strip and select its animation from the current state. */
void func_8011AA9C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        *(s16 *)&obj->unkAC = 3;
        obj->unk6++;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent;
            s16 dx, dy;

            parent = obj->unk90;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->unk40->h.i - obj->unk40->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        *(s16 *)&obj->unkAC = 3;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    }
    obj->unk24 = D_8013D934[*(s16 *)&obj->unkAC];
}

/* Apply one cycle of vertical motion, stopping early on contact. */
void func_8011ACA8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        obj->unk82 = 512;
        obj->unk7E = -128;
        obj->unk20 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk20 > 0) {
            obj->unk6 = 2;
            break;
        }
        obj->unk88 += 4;
        if (!(obj->unk88 & 255)) {
            obj->unk82 += obj->unk7E;
            obj->y.w = obj->unk34;
            obj->unk20++;
        }
        obj->y.w += (D_8007DB88[obj->unk88 & 255] * obj->unk82) >> 4;
        if (obj->unk6A == 1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->y.w = obj->unk34;
        obj->unk40->w = obj->unk30;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk74 = 0;
        obj->unk20 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Clear the animation index when starting this strip. */
void func_8011AE2C(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        *(s16 *)&obj->unkAC = 0;
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent;
            s16 dx, dy;

            obj->unk24 = D_8013D934[0];
            parent = obj->unk90;
            dy = parent->y.h.i - obj->y.h.i;
            dx = parent->unk40->h.i - obj->unk40->h.i;
            if (D_1F8001C8 & 1) {
                v[0].y = 0;
                v[0].x = 0;
                v[1].y = 0;
                v[1].x = 0;
                v[2].y = dy;
                v[2].x = 0;
                v[3].y = dy;
                v[3].x = 0;
                v[0].z = dx - obj->unk6C;
                v[1].z = dx + obj->unk6E;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[0].y = 0;
                v[0].z = 0;
                v[1].y = 0;
                v[1].z = 0;
                v[2].y = dy;
                v[2].z = 0;
                v[3].y = dy;
                v[3].z = 0;
                v[0].x = dx - obj->unk6C;
                v[1].x = dx + obj->unk6E;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 1:
        {
            GteSVec *v = (GteSVec *)&obj->unkB4;
            Obj *parent = obj->unk90;
            s16 dy = parent->y.h.i - obj->y.h.i;
            s16 dx = parent->unk40->h.i - obj->unk40->h.i;

            if (D_1F8001C8 & 1) {
                v[2].y = dy;
                v[3].y = dy;
                v[2].z = dx - obj->unk6C;
                v[3].z = dx + obj->unk6E;
            } else {
                v[2].y = dy;
                v[3].y = dy;
                v[2].x = dx - obj->unk6C;
                v[3].x = dx + obj->unk6E;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Rotate the linked pair near the camera and reset once both parts leave view. */
void func_8011AFBC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (D_8009BCCA) {
        case 0:
        case 1:
            obj->unk6++;
            break;
        case 2:
            obj->unk88 = 2048;
            obj->unk6 = 4;
            break;
        }
        break;
    case 1:
        if (D_1F80016E >= -320 && (u32)((u16)D_1F80016A - 2851) < 149) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk88 = (obj->unk88 + 8) & 0xFFF;
        if (obj->unk88 >= 1536) {
            obj->unk6++;
        }
        break;
    case 3:
        if (!obj->unk1 && !obj->unk94->unk1) {
            obj->unk88 = 0;
            obj->unk6 = 1;
        }
        break;
    case 4:
        break;
    }
}

/* Rotate each subtype according to area, progress and parent state. */
void func_8011B0D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
#ifndef VERSION_JP
        if (!obj->unk3) {
            obj->unk6B = obj->unkF;
        }
#endif
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            switch (obj->unk6) {
            case 0:
                if (!D_8009C11D) {
                    obj->unk6 = 3;
                } else if (D_1F80016E >= -320 && (u16)(obj->unk40->h.i - D_1F80016A + 64) < 128) {
                    obj->unk6++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 16) & 0xFFF;
                if (obj->unk88 <= 0xC00) {
                    obj->unk6++;
                }
                break;
            case 2:
                if (!obj->unk1) {
                    obj->unk88 = 0;
                    obj->unk6 = 0;
                }
                break;
            }
#ifndef VERSION_JP
            obj->unkF = obj->unk6B - 4;
#endif
            break;
        case 1:
            func_8011AFBC(obj);
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                switch (D_8009BCCA) {
                case 0:
                case 1:
                    obj->unk6++;
                    break;
                case 2:
                    obj->unk88 = 0x800;
                    obj->unk6 = 4;
                    break;
                }
                break;
            case 1:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 2:
                obj->unk88 = (obj->unk88 - 8) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->unk6++;
                }
                break;
            case 3:
                if (!obj->unk1 && !obj->unk90->unk1) {
                    obj->unk88 = 0;
                    obj->unk6 = 1;
                }
                break;
            case 4:
                break;
            }
            break;
        case 3:
            switch (obj->unk6) {
            case 0:
                if (D_8009C0FE != 2 && D_8009C10A) {
                    obj->unk6++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 24) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 4:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 24) & 0xFFF;
                if (obj->unk88 >= 0x600) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 5:
            switch (obj->unk6) {
            case 0:
                if (D_8009C0FE != 4 && D_8009C10A) {
                    obj->unk6++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 24) & 0xFFF;
                if (obj->unk88 >= 0x600) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            }
            break;
        case 6:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 24) & 0xFFF;
                if (obj->unk88 <= 0xA00) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u16 D_8013B7BC, D_8013B7BE, D_8013B7C0, D_8013B7C2;


/* Initialize collision bounds and update the sprite while its progress flags permit. */
void func_8011B4A8(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -D_8013B7BC;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + D_8013B7BE;
        top = -D_8013B7C0;
        *(s16 *)(obj + 0x70) = top;
        height = D_8013B7C2;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (D_8009C1B0 != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (D_8009C3E9 >= 4) {
        close:
            obj[4] = 3;
        } else {
#ifdef VERSION_JP
            func_80022C08((Obj *)obj, 0x5C);
#else
            func_80022C08((Obj *)obj, 0x92);
#endif
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void func_8011B5C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        if (subtype == 0) {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 68;
            obj->unk72 = 96;
        } else {
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 0;
            obj->unk72 = 80;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Accelerate the rotation on contact and update the offset position. */
void func_8011B6A4(Obj *obj) {
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 10;
        obj->unk70 = 10;
        obj->unk6E = 20;
        obj->unk72 = 20;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            obj->unkB4 = 0;
            obj->unk8C = 0;
            obj->unk69 = 0;
            /* fall through */
        case 1:
            if (func_80022D3C(obj, 96)) {
                if (obj->unk69) {
                    if (!obj->unkB4) {
                        func_8001FFE8(75);
                    }
                    if (obj->unk8C > -112) {
                        obj->unk8C -= obj->unkB4 >> 8;
                        obj->unkB4 += 16;
                    }
                }
#ifdef VERSION_JP
                offset = func_800229CC(((obj->unk8C >> 4) + 64) & 255, 410);
#else
                offset = func_800229CC(((obj->unk8C >> 4) + 64) & 255, 410) + 16;
#endif
                obj->unk30 = obj->unk40->h.i + offset;
                /* Store Y before reading the player depth. */
                *(s32 *)((u8 *)obj + 0x34) = obj->y.h.i + func_8002299C(((obj->unk8C >> 4) + 64) & 255, 410);
                obj->unk38 = D_800A53DC[1];
            }
            if (D_800A53D8[1] < 1340) {
                obj->unk5++;
            }
            break;
        case 2:
            if (func_80022D3C(obj, 36)) {
                obj->unk5 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

typedef struct SwingPoint {
    s16 x, y, z;
    s16 centerX, centerY, centerZ;
    s16 radius;
    s16 count, span;
    s16 tilt;
    s16 unk14, amplitude;
    s16 minAngle, angle, maxAngle;
    s16 speed, unk20;
} SwingPoint;

extern SwingPoint D_800A37D8[], D_800A37FA[];

typedef struct SwingSample {
    s16 step, count, index, activeIndex, pivot;
    s16 x, y, z;
} SwingSample;

extern s16 D_800A37F2[][17];
extern SwingPoint D_8013B7D0[];
/* The split names individual fields in the array of 34-byte swing points. */
extern s16 D_800A37E6[][17], D_800A37E4[][17], D_800A37E2[][17];
extern s16 D_800A37DC[][17], D_800A37E0[][17], D_800A37DA[][17];
extern s16 D_800A37DE[][17], D_800A37F6[][17], D_800A384C;
extern SwingSample D_800A5820;
/* Keep the active index store ahead of the child lookup. */
extern struct { s16 index; } D_800A5826;
extern u8 D_8013B7C8[];

void func_8011C218(SwingSample *sample);
void func_8011C5DC(Obj *obj);

/* Build a linked path across the swing points and carry the player on contact. */
void func_8011B8C4(Obj *obj) {
    Obj *part;
    Obj *prev;
    Obj *extra;
    SwingSample *sample;
    s32 i, j;
    s16 dy;
    SVec2 start, end;

    switch (obj->unk4) {
    case 0:
        for (i = 0; i < 6; i++) {
            D_800A37D8[i] = D_8013B7D0[i];
        }
        sample = &D_800A5820;
        obj->unkA5 = 16;
        obj->unkA6 = 8;
        if (!obj->unk90) {
            prev = obj;
            for (j = 0; j < 6; j++) {
                D_800A37DC[j][0] = D_800A37E2[j][0];
                D_800A37DA[j][0] = D_800A37E0[j][0] - func_8002296C((u8)D_800A37F2[j][0], D_800A37E4[j][0]);
                D_800A37D8[j].x = D_800A37DE[j][0] + func_8002293C((u8)D_800A37F2[j][0], D_800A37E4[j][0]);
                for (i = 0; i < D_800A37E6[j][0]; i++) {
                    if (i == 0 && j == 0) {
                        obj->unkA = 17;
                        obj->unkC = 0;
                        obj->unkF = 0;
                        obj->unk0 = 2;
                        sample->step = 0;
                        sample->count = D_800A37D8[0].count;
                        sample->index = 0;
                        sample->activeIndex = -1;
                        sample->pivot = 0;
                        func_8011C218(sample);
                        obj->x.w = (D_800A37D8[0].z + sample->z) << 16;
                        obj->y.w = (D_800A37D8[0].y + sample->y) << 16;
                        obj->z.w = (D_800A37D8[0].x + sample->x) << 16;
                        obj->unkB4 = D_800A37D8[0].y + sample->y;
                        obj->unkB6 = D_800A37D8[0].y + sample->y;
                        obj->unkB8 = 0;
                        obj->unkBA = 0;
                        *(u16 *)&obj->unkC2 = 0xFFFF;
                    } else {
                        part = func_80018474();
                        if (part) {
                            s32 data = *(s32 *)((u8 *)obj + 0xA0);
                            part->unk1C = 4;
                            part->unk0 = 1;
                            part->unk2 = 15;
                            part->unkA4 = 0;
                            part->unk6B = 0;
                            part->unk3 = j;
                            part->unkC = i;
                            part->unk2E = 0;
                            part->unkA = 17;
                            part->unkF = 0;
                            *(s32 *)((u8 *)part + 0xA0) = data;
                            sample->step = i;
                            sample->count = D_800A37E6[j][0];
                            sample->index = j;
                            sample->activeIndex = -1;
                            sample->pivot = 0;
                            func_8011C218(sample);
                            part->x.w = (D_800A37DC[j][0] + sample->z) << 16;
                            part->y.w = (D_800A37DA[j][0] + sample->y) << 16;
                            part->z.w = (D_800A37D8[j].x + sample->x) << 16;
                            part->unk90 = prev;
                            prev->unk94 = part;
                            prev = part;
                            part->unkB4 = D_800A37DA[j][0] + sample->y;
                            part->unkB6 = D_800A37DA[j][0] + sample->y;
                            part->unkB8 = 0;
                            part->unkBA = 0;
                            *(s16 *)part->padBC = part->x.h.i;
                            *(s16 *)&part->unkBE = part->y.h.i;
                            *(s16 *)((u8 *)part + 0xC0) = part->z.h.i;
                        }
                        /* The original assumes the last allocation succeeded here. */
                        if (j == 3 && i == D_800A384C - 1) {
                            extra = func_80023928(D_8013B7C8);
                            if (extra) {
                                extra->unk0 = 1;
                                extra->x.w = part->x.w;
                                extra->y.w = part->y.w;
                                extra->z.w = part->z.w;
                                extra->unk90 = part;
                            }
                        }
                    }
                }
            }
            part->unk94 = NULL;
        }
        obj->unk4++;
        break;
    case 1:
        sample = &D_800A5820;
        if (!obj->unk90) {
            D_800A5826.index = -1;
            for (part = obj->unk94; part; part = part->unk94) {
                if ((part->unk69 || (part->unk3 >= 4 && D_800A53D8[1] >= 1456)) &&
                    part->unkC >= 3 && D_800A37E6[part->unk3][0] - part->unkC >= 4) {
                    sample->activeIndex = part->unk3;
                    if (sample->activeIndex != *(u16 *)&obj->unkC2) {
                        s32 k;
                        for (k = 5 * sizeof(SwingPoint); k >= 0; k -= sizeof(SwingPoint)) {
                            *(s16 *)((u8 *)D_800A37F6 + k) = 1;
                        }
                    }
                    sample->pivot = part->unkC;
                    func_8011C5DC(part);
                    break;
                }
            }
            *(u16 *)&obj->unkC2 = sample->activeIndex;
        }
#ifdef VERSION_JP
        if (func_80022E44(obj)) {
#else
        func_80022D3C(obj, 160);
        if (obj->unk1) {
            if (!func_80022F6C(obj)) {
                obj->unk1 = 0;
            }
            if (obj->unk1) {
#endif
                sample->step = obj->unkC;
                sample->count = D_800A37E6[obj->unk3][0];
                sample->index = obj->unk3;
                func_8011C218(sample);
                obj->unkB6 = D_800A37DA[obj->unk3][0] + sample->y;
                if (obj->unkB4 != obj->unkB6) {
                    obj->unkB4 += (obj->unkB6 - obj->unkB4) >> 2;
                }
                obj->unk40->w = (D_800A37D8[obj->unk3].x + sample->x) << 16;
                obj->y.w = obj->unkB4 << 16;
                /* Reuse the loop counter to keep the X delta across the sound call. */
                i = (u16)obj->unk40->h.i - *(u16 *)obj->padBC;
                dy = obj->y.h.i - *(s16 *)&obj->unkBE;
                *(s16 *)obj->padBC = obj->unk40->h.i;
                *(s16 *)&obj->unkBE = obj->y.h.i;
                if (sample->activeIndex != -1 && obj->unk3 == sample->activeIndex) {
                    if (obj->unk69) {
                        if (!*(u16 *)&obj->unkB8) {
                            (*(u16 *)&obj->unkB8)++;
                            if (!obj->unkBA) {
                                func_8001FFE8(77);
                            } else {
                                func_8001FFE8(78);
                            }
                            obj->unkBA ^= 1;
                        }
                        if (!D_800A5434) {
                            /* The X store must precede the Y load. */
                            *(s16 *)((u8 *)D_800A53D8 + 2) += i;
                            D_800A53AE += dy;
                        }
                        obj->unk69 = 0;
                    } else {
                        obj->unkB8 = 0;
                    }
                }
                start.x = obj->unk40->h.i;
                start.y = obj->y.h.i;
                part = obj->unk94;
                if (part) {
                    end.x = part->unk40->h.i;
                    end.y = part->y.h.i;
                } else {
                    end.x = obj->unk40->h.i + 16;
                    end.y = obj->y.h.i;
                }
                obj->unk8C = func_8002331C(start, end) << 4;
                obj->unk30 = end.x;
                obj->unk34 = end.y;
                obj->unk6C = 0;
                obj->unk70 = start.y - end.y;
                if (obj->unk70 < 0) {
                    obj->unk70 = 0;
                }
                obj->unk6E = end.x - start.x;
                obj->unk72 = end.y - start.y + 12;
                if (obj->unk72 < 12) {
                    obj->unk72 = obj->unk70 + 12;
                }
            }
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Compute a position along the arc between two swing points. */
void func_8011C218(SwingSample *sample) {
    SwingPoint *point = &D_800A37D8[sample->index];
    s32 step = sample->step;
    s32 scale = (sample->count - step) * point->unk20 / sample->count;
    s16 xDelta = sample->step * point->span / sample->count;
    s16 yDelta = sample->step * point->span * (100 - scale) / 100 / sample->count;
    s16 dy = (D_800A37D8 + 1)[sample->index].y - point->y;
    s16 dx = (D_800A37D8 + 1)[sample->index].x - point->x;
    s16 angle = (2048 - point->span) / 2;
    s16 offset;
    s16 phase;
    s16 xAngle = angle + xDelta;
    s16 yAngle = angle + yDelta;

    dx = (dx << 12) / rcos(angle);
    sample->x = (rcos(angle) - rcos(xAngle)) * (dx / 2) / 4096;
    offset = -((rsin(angle) - rsin(yAngle)) * (dx / 2) / 4096);
    if (sample->activeIndex == sample->index) {
        if (sample->step < sample->pivot) {
            phase = (sample->step - sample->pivot) * 64 / sample->pivot;
        } else {
            phase = (sample->step - sample->pivot) * 64 / (sample->count - sample->pivot);
        }
        offset += func_800229CC(phase & 255, point->amplitude);
    }
    sample->y = sample->step * dy / sample->count + offset * point->tilt / 100;
    sample->z = 0;
}

/* Negate the selected table angle and wrap it to 12 bits. */
s32 func_8011C5B4(s32 index) {
    return -D_800A37F2[index][0] & 0xFFF;
}

/* Advance each point while its angle remains within the corresponding limit. */
void func_8011C5DC(Obj *obj) {
    SwingPoint *point = &D_800A37D8[obj->unk3];

    if (point->angle < point->maxAngle) {
        if (point->speed == 1) {
            func_8001FFE8(75);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle += point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
    point = &D_800A37FA[obj->unk3];
    if (point->angle > point->minAngle) {
        if (point->speed == 1) {
            func_8001FFE8(76);
        }
        if (point->speed < 32) {
            point->speed++;
        }
        point->angle -= point->speed >> 2;
        point->y = point->centerY - rcos(point->angle) * point->radius / 4096;
        point->x = point->centerX + rsin(point->angle) * point->radius / 4096;
        point->tilt = (point->angle - 4096) / 2 + 100;
    }
}

extern void *D_8013DA3C[];

/* Build a vertical chain of nineteen objects and link each to its neighbors. */
void func_8011C820(Obj *obj) {
    Obj *parts[19];
    Obj *prev;
    Obj *part;
    s32 i;

    switch (obj->unk4) {
    case 0:
        if (!obj->unk3) {
            parts[0] = obj;
            for (i = 1; i < 19; i++) {
                prev = func_80018474();
                if (!prev) {
                    break;
                }
                parts[i] = prev;
            }
            /* The original sorts all entries even on an early allocation failure. */
            func_80023840(19, (u32 *)parts);
            obj = parts[0];
            obj->unk6C = 4;
            obj->unk6E = 8;
            obj->unk70 = 10;
            obj->unk72 = 20;
            obj->unk1E = 10;
            obj->unkD = 0;
            obj->unk3C = D_1F8002D4[0];
            obj->unkC = 0;
            obj->unk24 = D_8013DA3C[0];
            *(s16 *)&obj->unkAC = 0;
            obj->unk8C = 0;
            obj->unk4++;
            prev = obj;
            for (i = 1; i < 19; i++) {
                part = parts[i];
                part->unk0 = 1;
                part->unk2 = 16;
                part->unk2E = 1;
                part->unk3 = 1;
                *(s16 *)&part->unkAC = i;
                part->unkC = i % 4;
                part->unkA = prev->unkA;
                part->unk3C = D_1F8002D4[0];
                part->unk24 = D_8013DA3C[obj->unkC];
                part->unk1E = prev->unk1E;
                part->unk6C = 4;
                part->unk6E = 8;
                part->unk70 = 10;
                part->unk72 = 20;
                part->unkD = 0;
                part->unk8C = 0;
                part->unk30 = 0;
                part->unk34 = 16 << 16;
                part->unk38 = 0;
                part->unk40->w = prev->unk40->w + part->unk30;
                part->y.w = prev->y.w + part->unk34;
                part->unk44->w = prev->unk44->w + part->unk38;
                part->unk90 = prev;
                prev->unk94 = part;
                prev = part;
            }
            part->unk94 = NULL;
        } else {
            obj->unk4++;
        }
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u8 D_8009BCDD, D_8009C1A8;
/* This alias of D_8009BCA0.unk75A keeps the two first-visit stores distinct. */
extern u8 D_8009C3FA[];

/* Start an interaction and remember whether the selected event has run. */
void func_8011CA8C(Obj *obj) {
    u8 state = obj->unk4;
    u8 step;

    switch (state) {
    case 0:
        if (D_8009C122 < 2) {
            obj->unk4 = 2;
            break;
        }
        obj->x.w = 4178 << 16;
        obj->y.w = -1773 * 65536;
        obj->z.w = 1344 << 16;
#ifdef VERSION_JP
        obj->unk0 = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk69 = 0;
#else
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 24;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk0 = 1;
        obj->unk69 = 0;
#endif
        obj->unk4++;
        if (obj->unk3 == 1) {
            obj->unk5 = 1;
        } else {
            obj->unk5 = 0;
        }
        obj->unk6 = 0;
        break;
    case 1:
        func_80022E44(obj);
        step = obj->unk5;
        switch (step) {
        case 0:
#ifdef VERSION_JP
            if (obj->unk69) {
#else
            if (D_8009C618 == 1 && obj->unk69 && (D_1F8001FC & 16)) {
#endif
                obj->unk5 = step + 1;
                obj->unk6 = 0;
                obj->unk69 = 0;
            }
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                func_80020C00(1);
#ifdef VERSION_JP
                D_800A539C = 5;
                D_800A539D = 98;
                D_8009BCA7 = 1;
                D_8009BCDD = 3;
#else
                D_8009BCA7 = 1;
                D_8009BCDD = 3;
#endif
                obj->unk6++;
                /* fall through */
            case 1:
                if (D_8009BCDD == 1) {
                    func_80020FAC();
                    D_1F8001CC = 1;
#ifdef VERSION_JP
                    if (D_8009C1A8) {
                        D_1F8001CD = 8;
                    } else {
                        D_1F8001CD = 5;
                    }
#else
                    if (D_8009C1A8) {
                        D_1F8001CD = 8;
                        if (!D_8009BCA0.unk75A[1]) {
                            D_1F8003D0 = 0;
                            D_8009C3FA[1] = 1;
                        } else {
                            D_1F8003D0 = 1;
                        }
                    } else {
                        D_1F8001CD = 5;
                        if (!D_8009BCA0.unk75A[0]) {
                            D_1F8003D0 = 0;
                            D_8009C3FA[0] = 1;
                        } else {
                            D_1F8003D0 = 1;
                        }
                    }
#endif
                    D_1F8001C6 = 2;
                    func_80017154(1, D_8001F1C0);
                    obj->unk5++;
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                D_8009BCDD = 4;
                func_8002065C();
                obj->unk6++;
                /* fall through */
            case 1:
                if (!D_8009BCDD) {
                    D_800A544A = 0;
#ifdef VERSION_JP
                    D_800A539C = 1;
                    D_800A539D = 0;
                    D_800A539E = 0;
#endif
                    D_8009BCA7 = 0;
                    func_8001E31C(22, 0);
                    obj->unk5 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* The wider variant uses only the signed low byte of the initial facing. */
void func_8011CDD8(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        obj->unk6C = 118;
        obj->unk6E = 238;
        obj->unk70 = 4;
        obj->unk72 = 8;
        obj->unkA = 17;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk7A = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk38 = (s8)obj->unk2E * 4096;
        obj->unk2E = 2;
        obj->unk69 = 0;
        obj->unk4++;
        break;
    case 1:
        obj->unk6C = 118;
        obj->unk6E = 236;
        obj->unk70 = 4;
        obj->unk72 = 8;
        obj->unkA = 17;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk38 = obj->unk2E * 4096;
        obj->unk2E = 2;
        obj->unk69 = 0;
        obj->unk4++;
        break;
    }
}

/* Tilt under contact, then slow to a stop when the center is unloaded. */
void func_8011CEAC(Obj *obj) {
    s16 speed;

    obj->unk2E = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->unk7C + 8) < 16) {
            obj->unk2E = 2;
        } else {
            obj->unk2E = 0;
            if (obj->unk7C < 0) {
                obj->unk2E = 1;
            }
        }
    }
    switch (obj->unk2E) {
    case 0:
        speed = obj->unk80 - 10;
        obj->unk80 = speed - (obj->unk7C >> 1);
        if (obj->unk80 < -1536) {
            obj->unk80 = -1536;
        }
        break;
    case 1:
        speed = obj->unk80 + 10;
        obj->unk80 = speed - (obj->unk7C >> 1);
        if (obj->unk80 > 1536) {
            obj->unk80 = 1536;
        }
        break;
    case 2:
        if (obj->unk80) {
            if (obj->unk80 > 0) {
                obj->unk80 -= 16;
                if (obj->unk80 < 0) {
                    obj->unk80 = 0;
                }
            } else {
                obj->unk80 += 16;
                if (obj->unk80 > 0) {
                    obj->unk80 = 0;
                }
            }
        }
        break;
    }
    switch (obj->unk3) {
    case 0:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > 0x38E00) {
                obj->unk38 = 0x38E00;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < -0x38E00) {
                obj->unk38 = -0x38E00;
                obj->unk80 = 0;
            }
        }
        break;
    case 1:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > 0x80000) {
                obj->unk38 = 0x80000;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < 0) {
                obj->unk38 = 0;
                obj->unk80 = 0;
            }
        }
        break;
    }
    obj->unk8C = (obj->unk38 >> 8) & 4095;
}

extern struct SpawnDesc D_8013B89C;

/* Initialize the wide object and advance its rotation during the event. */
void func_8011D0E4(Obj *obj) {
    Fix32 position[3];
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk6C = 118;
            obj->unk6E = 238;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 17;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk7A = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk7C = 0;
            obj->unk38 = (s8)obj->unk2E * 4096;
            obj->unk2E = 2;
            obj->unk69 = 0;
            obj->unk4++;
            break;
        case 1:
            obj->unk6C = 118;
            obj->unk6E = 236;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 17;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk7C = 0;
            obj->unk38 = obj->unk2E * 4096;
            obj->unk2E = 2;
            obj->unk69 = 0;
            obj->unk4++;
            break;
        }
        if (obj->unkC && D_8009BCA0.unk576 == 4) {
            position[0].h.i = obj->unk40->h.i;
            position[1].h.i = obj->y.h.i - 24;
            position[2].h.i = obj->unk44->h.i;
            func_8003FC18(&D_8013B89C, (s32)position, 1, 0, 0);
        }
        break;
    case 1:
        func_80022C08(obj, 120);
        if (!obj->unkC) {
            if (!D_8009BCAA) {
                func_8011CEAC(obj);
            }
            break;
        }
        switch (obj->unk5) {
        case 0:
            func_8011CEAC(obj);
            if (D_8009BCA0.unk576 == 1) {
                obj->unk8C = 0;
                obj->unk80 = 0;
                obj->unk38 = 0;
                obj->unk69 = 0;
                obj->unk5++;
            }
            break;
        case 1:
            if (D_8009BCA0.unk576 >= 2) {
                obj->unk38 += 64;
                if (obj->unk38 > 910) {
                    obj->unk38 = 910;
                }
                obj->unk8C = obj->unk38 & 4095;
                if (obj->unk8C >= 512) {
                    D_8009BCA0.unk576 = 3;
                    obj->unk5++;
                }
            }
            break;
        case 2:
            obj->unk38 += 32;
            if (obj->unk38 > 910) {
                obj->unk38 = 910;
            }
            obj->unk8C = obj->unk38 & 4095;
            if (D_8009BCA0.unk576 == 4) {
                obj->unk8C = 0;
                obj->unk80 = 0;
                obj->unk38 = 0;
                obj->unk5 = 0;
                obj->unk69 = 0;
                obj->unkC = 0;
            }
            break;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern s16 D_8013BA08[][2], D_8013BA34[], D_8013BA4C[];

/* Start a swing on contact and attenuate its rotation over 48 ticks. */
void func_8011D424(Obj *obj) {
    u8 state = obj->unk4;
    s16 radius;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->unk6C = 12;
        obj->unk6E = 24;
        bounds = D_8013BA08[obj->unk3];
        obj->unk70 = *bounds++;
        obj->unk72 = *bounds;
        obj->unk4++;
        obj->unk38 = D_8013BA34[obj->unk3];
        obj->unk34 = obj->y.h.i - 24;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk68 = 0;
        obj->unk0 = 3;
        obj->unkF = 4;
        break;
    case 1:
        if (obj->unk6C > obj->unk70) {
            radius = obj->unk6C + 32;
        } else {
            radius = obj->unk70 + 32;
        }
        if (D_8009BCAA) {
            func_80022C08(obj, radius);
            break;
        }
        func_80022C08(obj, radius);
        if (!obj->unk5) {
            if (obj->unk0 == 1) {
                obj->unk0 = 3;
            }
            if (!obj->unk94) {
                obj->unk0 = 1;
                obj->unk5++;
            }
        }
        switch (obj->unk6) {
        case 0:
            if (obj->unk68) {
                obj->unk7C = 128;
                if (obj->unk2E & 1) {
                    obj->unk7C = 0;
                }
                obj->unk68 = 0;
                obj->unk20 = 0;
                obj->unk6++;
                obj->unk7E = D_8013BA4C[0];
            }
            break;
        case 1:
            if (obj->unk68) {
                if (obj->unk2E & 1) {
                    if ((u8)(obj->unk7C - 64) < 128) {
                        obj->unk7C = (~obj->unk7C - 127) & 255;
                    }
                } else {
                    if ((u8)(obj->unk7C - 64) > 128) {
                        obj->unk7C = (~obj->unk7C - 127) & 255;
                    }
                }
                obj->unk68 = 0;
                obj->unk20 = ((obj->unk7C >> 4) & 15) - 15;
            }
            obj->unk7C = (obj->unk7C + 16) & 255;
            obj->unk80 = D_8007D988[obj->unk7C];
            obj->unk8C = (obj->unk80 >> obj->unk7E) & 4095;
            if (++obj->unk20 == 48) {
                obj->unk8C = 0;
                obj->unk6--;
            }
            if (obj->unk20 < 0) {
                obj->unk7E = D_8013BA4C[0];
            } else {
                obj->unk7E = D_8013BA4C[(obj->unk20 >> 3) & 15];
            }
            break;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

void func_8011D874(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void func_8011D75C(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->unk4) {
    case 0:
#ifdef VERSION_JP
        {
            u8 *p = *(u8 **)((u8 *)obj + 0xA0);

            p += 4;
            count = *(u16 *)p;
            p += 4;
            do {
                *(s16 *)(p + 34) = 0;
                p += 52;
            } while (--count);
        }
#else
        flags = &obj->unkA5;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
#endif
        obj->unk68 = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk82 = 0;
        obj->unk34 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        if (D_1F8000EE < 1200) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        }
        func_8011D874(obj, (s16)(D_1F80016A - obj->x.h.i) >> 4);
        obj->unk68 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
