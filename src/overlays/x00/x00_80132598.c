#include "common.h"

extern void *D_8013A4C4[], *D_8013A4CC, *D_8013A4D0;

/* Launch the sprite, change its animation on contact and wait for landing. */
void func_80132598(Obj *obj) {
    u16 area;
    u16 flags;

    switch (obj->unk6) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk0 = 2;
        /* Scalar stores preserve the order of the area and animation loads. */
        *(s16 *)((u8 *)obj + 0x7C) = obj->unk40->h.i;
        *(s16 *)((u8 *)obj + 0x7E) = -1024;
        obj->unk24 = D_8013A4CC;
        func_800229FC(obj);
        area = D_8009BCCA;
#ifndef VERSION_JP
        *(s16 *)((u8 *)obj + 0x78) = 1;
#endif
        obj->unk68 = area;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        flags = ((u16 *)obj->unk24)[2];
        obj->unk2E = flags;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) obj->unk6 = 2;
        break;
    case 2:
        func_80022A50(obj);
        flags = ((u16 *)obj->unk24)[2];
        obj->unk2E = flags;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 32)) {
            *(u16 *)((u8 *)obj + 0x2E) = D_800A53C6 ^ 1;
            obj->unk24 = D_8013A4D0;
            func_800229FC(obj);
            obj->unk6 = 3;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk0 = 1;
            obj->unk6 = 4;
        }
        break;
    case 4:
        if (func_80022A50(obj)) {
            obj->unk24 = D_8013A4C4[0];
            func_800229FC(obj);
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_8009C10F;
extern s32 D_800A53FC;
extern s8 D_80011F0C[][4];
extern void *D_8013A4D4;

typedef struct {
    u8 data[12];
} X00Position;

/* Follow the player using frame offsets, then launch or release the sprite by area. */
void func_801327B8(Obj *obj) {
    X00Position pos;
    s8 *frame;
    u8 *player;
    s16 *playerY;
    s16 angle;
    void *anim;
    u8 visible;
    u16 facing;
    s16 direction, dy;
#ifndef VERSION_JP
    /* Binding the masked result to v0 keeps one sign extension for both facings. */
    register u16 wrapped asm("v0");
#endif

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCEC & 6) {
                obj->unk4 = 3;
                break;
            }
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 24;
            obj->unk72 = 32;
            obj->unk8C = 0;
            obj->unk1E = 11;
            obj->unkD = 0;
            /* Scalar stores preserve the order of the model and animation loads. */
            *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
            anim = D_8013A4CC;
            obj->unkA = 2;
            obj->unk24 = anim;
            func_800229FC(obj);
            obj->unk5++;
            break;
        case 1:
            obj->unk1 = 0;
            func_80018C04(obj);
            break;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                func_80132598(obj);
                break;
            case 1:
                func_801322C4(obj);
                break;
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
#ifdef VERSION_JP
            {
                u32 *flags = &D_8009BCEC;

                *flags |= 2;
            }
            func_8001E220(3, 0, 0);
            func_80029788(1, 1, 1);
            obj->unk5 = 1;
#else
            switch (obj->unk6) {
            case 0:
                player = &D_800A5399;
                *player = 1;
                D_800A5424 = 0;
                {
                    u32 *flags = &D_8009BCEC;

                    *flags |= 2;
                }
                func_800EDDDC((Obj *)(player - 1), 13, 0);
                /* Keep the timer store ahead of the flag load. */
                do {
                    obj->unk20 = 2;
                } while (0);
                if (!D_8009C10F) {
                    obj->unk78 = 1;
                    obj->unk40->h.i = D_800A53D8[1];
                    D_800A53AE = obj->y.h.i - obj->unk70;
                    func_8001E220(3, 0, 0);
                    obj->unk20 = 300;
                    D_8009BCAA = 1;
                    D_8009BCA7 = 1;
                }
                func_80029788(1, 1, 1);
                obj->unk6++;
                /* fall through */
            case 1:
                if (--obj->unk20 <= 0) {
                    D_8009BCAA = 0;
                    D_8009BCA7 = 0;
                    obj->unk5 = 1;
                }
                break;
            }
#endif
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
#ifndef VERSION_JP
            if (obj->unk78) {
                D_8009BCAA = 0;
                D_8009BCA7 = 0;
            }
#endif
            {
                u32 *flags = &D_8009BCEC;

                *flags &= ~2;
            }
            obj->unk5 = 5;
            obj->unk6 = 0;
            break;
        case 3:
            visible = D_800A5399;
            obj->unk0 = 2;
            obj->unk1 = visible;
            facing = D_800A53C6;
            obj->unk1C |= 0x80;
            /* Scalar stores keep the frame and position reads in order. */
            *(u16 *)((u8 *)obj + 0x2E) = facing & 1;
            frame = D_80011F0C[D_80012014[(u16)*D_800A53BC]];
            obj->unk24 = D_8013A4C4[frame[0]];
#ifdef VERSION_JP
            {
                u16 dir;

                if (obj->unk2E & 1) {
                    angle = D_800A5424 + 128;
                    angle -= frame[2];
                    dir = angle & 255;
                } else {
                    angle = frame[2] + D_800A5424;
                    dir = angle & 255;
                }
                obj->unk40->h.i = D_800A53D8[1] + func_8002296C((s16)dir, frame[3]);
                dy = func_8002293C((s16)dir, frame[3]);
                *(s16 *)((u8 *)obj + 0x16) = D_800A53AE + dy;
            }
#else
            if (obj->unk2E & 1) {
                angle = D_800A5424 + 128;
                angle -= frame[2];
                wrapped = angle & 255;
            } else {
                angle = frame[2] + D_800A5424;
                wrapped = angle & 255;
            }
            direction = (s16)wrapped;
            obj->unk40->h.i = D_800A53D8[1] + func_8002296C(direction, frame[3]);
            dy = func_8002293C(direction, frame[3]);
            playerY = &D_800A53AE;
            *(s16 *)((u8 *)obj + 0x16) = *playerY + dy;
#endif
            *(s16 *)((u8 *)obj->unk44 + 2) = D_800A53DC[1];
            obj->unk8C = D_800A5424;
            obj->unkF = D_800A53A7 + frame[1];
            if (D_800A539C == 2) {
                {
                    u32 *flags = &D_8009BCEC;

                    *flags &= ~2;
                }
                obj->unk4 = 2;
                obj->unk5 = 5;
                obj->unk6 = 0;
            }
            if (D_8009BCC8) break;
#ifndef VERSION_JP
            if (!D_8009BCCA && D_800A539D == 32 && D_800A53DC[1] > 0 &&
                *playerY >= -47 && (u16)D_800A53D8[1] - 1024U < 24) {
                D_8009BCEC &= ~2;
                obj->unk4 = 2;
                obj->unk5 = 5;
                obj->unk6 = 0;
            }
#endif
            if (D_8009BCEC & 4) break;
            if (D_8009BCEC & 2) {
                if (D_800A53FC) {
                    obj->unk4 = 2;
                    obj->unk5 = 5;
                    obj->unk6 = 0;
                } else {
                    switch (D_8009BCCA) {
                    case 2:
                        if (D_800A53D8[1] > 2656) obj->unk5 = 6;
                        break;
                    case 5:
#ifdef VERSION_JP
                        if (D_800A53D8[1] > 188) {
                            obj->unk5 = 4;
                        }
#else
                        if (D_800A53D8[1] > 188 && !D_800A543A) {
                            obj->unk5 = 4;
                            D_8009BCAA = 1;
                            D_8009BCA7 = 1;
                        }
#endif
                        break;
                    }
                }
            }
            break;
        case 4:
            switch (obj->unk6) {
            case 0:
                obj->unk0 = 2;
                obj->unk2E = 0;
                /* Keep the rotation reset before the animation load. */
                *(s32 *)((u8 *)obj + 0x8C) = 0;
                func_80029944(1, 1);
                obj->unk24 = D_8013A4D4;
                func_800229FC(obj);
                obj->unk28 = D_80077250;
                obj->unk7E = -640;
                func_80030734(5, 0, 256, 156);
                D_800A53C6 = 0;
#ifdef VERSION_JP
                D_8009BCA6 = 1;
#endif
                obj->unk6++;
                break;
            case 1:
                func_80022A50(obj);
                func_80022684(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (obj->unk7E > 0) obj->unk6++;
                break;
            case 2:
                func_80022A50(obj);
                func_80022684(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (obj->y.h.i >= -239) {
#ifdef VERSION_JP
                    func_8001E31C(3, 0);
                    pos = *(X00Position *)&obj->x;
                    func_800418C8(16, 0, (s32)&pos);
                    func_800418C8(16, 0, (s32)&pos);
                    ((struct { u8 v; } *)&D_8009BCA6)->v = 0;
                    obj->unk4 = 3;
                    func_800EA86C(1, obj->x.h.i, obj->y.h.i - 32, obj->z.h.i);
                    {
                        u32 *flags = &D_8009BCEC;

                        *flags |= 4;
                        *flags &= ~2;
                    }
#else
                    D_800A5399 = 1;
                    pos = *(X00Position *)&obj->x;
                    func_800418C8(16, 0, (s32)&pos);
                    func_800418C8(16, 0, (s32)&pos);
                    func_8001E31C(3, 0);
                    func_800EA86C(1, obj->x.h.i, obj->y.h.i - 32, obj->z.h.i);
                    {
                        u32 *flags = &D_8009BCEC;

                        *flags |= 4;
                        *flags &= ~2;
                    }
                    obj->unk20 = 300;
                    obj->unk6++;
#endif
                }
                break;
#ifndef VERSION_JP
            case 3:
                if (--obj->unk20 <= 0) {
                    D_8009BCAA = 0;
                    D_8009BCA7 = 0;
                    obj->unk4 = 3;
                }
                break;
#endif
            }
            break;
        case 5:
            if (!obj->unk1) obj->unk4 = 3;
            switch (obj->unk6) {
            case 0:
                *(s32 *)((u8 *)obj + 0x8C) = 0;
                obj->unk0 = 2;
                obj->unk24 = D_8013A4D4;
                func_800229FC(obj);
                func_80029944(1, 1);
                obj->unk28 = D_8007725C;
                obj->unk2E = D_800A53D8[1] >= obj->unk40->h.i;
                obj->unk7E = -1024;
                {
                    u32 *flags = &D_8009BCEC;

                    *flags &= ~2;
                }
                func_80031124(16, 2);
                obj->unk6++;
                /* fall through */
            case 1:
                func_80022684(obj);
                func_80022A50(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (obj->unk7E > 0) obj->unk6++;
                break;
            case 2:
                func_80022684(obj);
                func_80022A50(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                    obj->unk24 = D_8013A4D0;
                    func_800229FC(obj);
                    obj->unk6++;
                }
                break;
            case 3:
                func_80022684(obj);
                func_80022A50(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                    obj->unk6++;
                }
                break;
            case 4:
                if (func_80022A50(obj)) obj->unk6++;
                break;
            case 5:
                obj->unk24 = D_8013A4C4[0];
                func_800229FC(obj);
                obj->unk28 = D_8007725C;
                obj->unk7E = -768;
                obj->unk2E = D_800A53D8[1] >= obj->unk40->h.i;
                func_80023020(obj);
                obj->unk6++;
                break;
            case 6:
                func_80022684(obj);
                func_80022A50(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (obj->unk7E > 0) obj->unk6++;
                break;
            case 7:
                func_80022684(obj);
                func_80022A50(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                    obj->unk24 = D_8013A4C4[0];
                    func_800229FC(obj);
                    obj->unk6 = 5;
                }
                break;
            }
            break;
        case 6:
            switch (obj->unk6) {
            case 0:
                obj->unk0 = 2;
                /* Keep the facing reset before the animation load. */
                *(s16 *)((u8 *)obj + 0x2E) = 0;
                obj->unk24 = D_8013A4D4;
                func_800229FC(obj);
                obj->unk28 = D_80077238;
                obj->unk7E = -512;
                func_80029944(1, 1);
                {
                    u32 *flags = &D_8009BCEC;

                    *flags &= ~2;
                }
                func_80030734(5, 1, 256, 156);
                obj->unk6++;
                break;
            case 1:
                func_80022A50(obj);
                func_80022684(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (obj->unk7E > 0) obj->unk6++;
                break;
            case 2:
                func_80022A50(obj);
                func_80022684(obj);
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 32;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) obj->unk4 = 3;
                break;
            }
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn a type-0x12 sprite facing the same way as the player. */
void func_80133408(s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        u16 facing;

        obj->unk0 = 1;
        obj->unk2 = 0x12;
        facing = D_800A53C6;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk2E = facing & 1;
        /* The scalar store keeps the animation load after the model store. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        obj->unk24 = D_8013A4CC;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
    }
}

extern void *D_8013A5B8, *D_8013A5BC;

/* Separate identical cases keep the original switch comparisons. */
/* Choose a random animation and play it for 32 or 64 updates. */
void func_801334D4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch (obj->unk6) {
        case 0:
            if (func_80022570() & 1) {
                obj->unk24 = D_8013A5B8;
                func_800229FC(obj);
                obj->unk20 = 64;
                obj->unk6 = 2;
            } else {
                obj->unk24 = D_8013A5BC;
                func_800229FC(obj);
                obj->unk20 = 32;
                obj->unk6 = 1;
            }
            break;
        case 1:
            func_80022A50(obj);
            if (--obj->unk20 == 0) obj->unk6 = 0;
            break;
        case 2:
            func_80022A50(obj);
            if (--obj->unk20 == 0) obj->unk6 = 0;
            break;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            switch (func_80022570() & 3) {
            case 0:
            case 1:
                obj->unk24 = D_8013A5B8;
                func_800229FC(obj);
                obj->unk20 = 64;
                obj->unk6 = 1;
                break;
            case 2:
                obj->unk24 = D_8013A5BC;
                func_800229FC(obj);
                obj->unk20 = 32;
                obj->unk6 = 1;
                break;
            case 3:
                obj->unk24 = D_8013A5BC;
                func_800229FC(obj);
                obj->unk20 = 32;
                obj->unk6 = 1;
                break;
            }
            break;
        case 1:
            func_80022A50(obj);
            if (--obj->unk20 == 0) obj->unk6 = 0;
            break;
        }
        break;
    }
}

/* Run the launch sequence independently of the event controller. */
void func_8013364C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unk2E = 0;
        obj->unk7C = 0x200;
        obj->unk7E = -0x400;
        obj->unk8 = GetClut(256, 496);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 0x40;
        if (obj->unk7E > 0x780) {
            obj->unk7E = 0x780;
        }
        if (!obj->unk1) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Set up the sprite, cycle its animation and launch it on command. */
void func_80133748(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk1E = 8;
        obj->unk2E = 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unkA = 0;
        obj->unk8 = GetClut(256, 497 - obj->unk3);
        func_800229FC(obj);
        obj->unk8C = 0;
        obj->unk1C |= 0x80;
        obj->unk4++;
        obj->unk5 = obj->unk3;
        if (D_8009C111 == 255) obj->unk4 = 3;
        break;
    case 1:
        func_80022E44(obj);
        if (D_8009C111 == 255) {
            if (!obj->unk1) obj->unk4 = 3;
        } else if (!obj->unk1) {
            break;
        }
        func_801334D4(obj);
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk1) obj->unk5 = 1;
            break;
        case 1:
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                obj->unk24 = D_8013A5B8;
                func_800229FC(obj);
                obj->unk2E = 0;
                obj->unk7C = 0x200;
                obj->unk7E = -0x400;
                obj->unk8 = GetClut(256, 496);
                obj->unk6++;
                /* fall through */
            case 1:
                func_80022A50(obj);
                obj->unk40->w += obj->unk7C << 8;
                obj->y.w += obj->unk7E << 8;
                obj->unk7E += 0x40;
                if (obj->unk7E > 0x780) {
                    obj->unk7E = 0x780;
                }
                if (!obj->unk1) {
                    obj->unk4 = 3;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_80139F74, *D_80139F78;

/* Start with a short jump, then repeat longer jumps after each landing. */
void func_80133A04(Obj *obj) {
    s16 hit;

    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_80139F74;
        func_800229FC(obj);
        obj->unk2E = 1;
        obj->unk7C = -192;
        obj->unk7E = -256;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) obj->unk6++;
        break;
    case 2:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        hit = func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + (obj->unk72 - obj->unk70));
        if (obj->unk69 | hit) {
            obj->unk0 = 4;
            obj->unk24 = D_80139F78;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk24 = D_80139F74;
            func_800229FC(obj);
            obj->unk7C = (obj->unk2E & 1) ? -768 : 768;
            obj->unk7E = -768;
            obj->unk6++;
        }
        break;
    case 4:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) obj->unk6++;
        break;
    case 5:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + (obj->unk72 - obj->unk70))) obj->unk6 = 3;
        break;
    }
    if (!obj->unk1) {
        obj->unk4 = 3;
        obj->unk5 = 0;
        obj->unk6 = 0;
    }
}

#ifndef VERSION_JP
extern void *D_80139F5C, *D_80139F8C;

/* Jump as the player approaches, then move to the fixed event position. */
void func_80133CC4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_80139F5C;
        func_800229FC(obj);
        /* Scalar stores keep the player and progress flag accesses in order. */
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        if (!D_800A53DC[1] && (u16)(D_800A53D8[1] - obj->unk40->h.i + 80) < 160) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk6++;
        }
        break;
    case 1:
        obj->unk24 = D_80139F8C;
        func_800229FC(obj);
        obj->unk2E = 0;
        obj->unk7C = 192;
        obj->unk7E = -1152;
        obj->unk6++;
        /* fall through */
    case 2:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk24 = D_80139F74;
            func_800229FC(obj);
            obj->unk2E = obj->unk40->h.i > 312;
            obj->unk80 = (312 - obj->unk40->h.i) >> 6;
            obj->unk82 = (-284 - obj->y.h.i) >> 6;
            obj->unk7E = -512;
            obj->unk20 = 64;
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->h.i += obj->unk80;
        obj->y.h.i += obj->unk82;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 16;
        if (--obj->unk20 <= 0) {
            obj->unk24 = D_80139F5C;
            func_800229FC(obj);
            obj->unk2E = 0;
            obj->unk3 = 0;
            obj->unk40->h.i = 312;
            *(s16 *)((u8 *)obj + 0x16) = -284;
            D_8009C376 = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
        }
        break;
    }
}
#endif

extern void *D_80139F60, *D_80139F7C, *D_80139F84;

/* Run the type-0x15 sprite's approach, event animations and repeated jumps. */
void func_80133F64(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        /* Keep all setup stores before loading the model from scratchpad. */
        *(s16 *)((u8 *)obj + 0x6C) = 10;
        *(s16 *)((u8 *)obj + 0x6E) = 20;
        *(s16 *)((u8 *)obj + 0x70) = 16;
        *(s16 *)((u8 *)obj + 0x72) = 32;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(u8 *)((u8 *)obj + 0xA) = 2;
        *(s8 *)((u8 *)obj + 0xF) = -8;
        *(u8 *)((u8 *)obj + 0xD) = 0;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D0;
        obj->unk24 = D_80139F60;
        func_800229FC(obj);
#ifdef VERSION_JP
        *(volatile s32 *)&obj->unk8C = 0;
        obj->unk1C |= 128;
        obj->unk4++;
        if (D_8009BCEC & 0x40) obj->unk4 = 3;
#else
        obj->unk8C = 0;
        obj->unk1C |= 128;
        obj->unk4++;
        if (D_8009C1B2 == 255) obj->unk4 = 3;
#endif
        break;
    case 1:
#ifdef VERSION_JP
        if (D_8009BCEC & 0x40) {
            obj->unk0 = 2;
            func_80022E44(obj);
            if (!obj->unk1) obj->unk4 = 3;
        } else {
            func_80022E44(obj);
        }
#else
        if (obj->unk3 == 99) {
            func_80022E44(obj);
            func_80133CC4(obj);
        } else if (D_8009C1B2 == 255) {
            obj->unk0 = 2;
            func_80022E44(obj);
            if (!obj->unk1) obj->unk4 = 3;
        } else {
            func_80022E44(obj);
        }
#endif
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            switch (obj->unk6) {
            case 0:
                obj->unk24 = D_80139F7C;
                func_800229FC(obj);
                obj->unk6++;
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                obj->unk24 = D_80139F84;
                func_800229FC(obj);
                obj->unk6++;
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 2:
            obj->unk4 = 3;
            break;
        case 3:
            func_80133A04(obj);
            break;
        case 4:
            func_80022A50(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
