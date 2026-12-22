#include "common.h"
#include "agentS_obj.h"

void func_801161B0(Obj *obj);
void func_801162D8(Obj *obj);
void func_80116578(Obj *obj);

extern u8 D_8009C368;

/* Dispatch area exits and run the timed camera movement on the first transition. */
void func_801152D8(Obj *obj) {
    Obj *player = &D_800A5398;
    s16 *cameraY;

    switch (obj->unk5) {
    case 0:
        if (D_8009BCA2) {
            obj->unk5++;
        }
        func_8002A334(obj);
#ifndef VERSION_JP
        ((s16 *)obj->unk38)[1] = 0;
#endif
        break;
    case 1:
        D_8007C5D4[obj->unk3](obj);
        switch (D_8009BCCA) {
        case 1:
        case 4:
            if (D_1F800172 > 200) {
                u8 *flag = &D_8009C368;
                if (!*flag) {
                    *flag = 1;
                    player->unk4 = 5;
                    player->unk5 = 0x41;
                    player->unk1 = 0;
                    player->unk6 = 0;
                    obj->unk5 = 3;
                } else {
                    func_80029BD8((u8 *)obj, 1, 0);
                }
#ifdef VERSION_JP
            } else if (D_1F800172 < -260) {
#else
            } else if (D_1F800172 < -89) {
#endif
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 2:
        case 5:
            if (D_1F80016A < 70 && D_1F80016E >= -29) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F80016A > 250 && D_1F80016E < -216) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 3:
        case 6:
            if (D_1F80016A > 260 && D_1F80016E >= -29) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    case 3:
        cameraY = &D_1F8000F2;
        *cameraY -= 2;
        if (*cameraY < (s16)obj->unk30) {
            D_1F8000F0 = (s16)obj->unk30 << 16;
            *(s16 *)obj->pad48 = 30;
            obj->unk5++;
        }
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            *(s16 *)obj->pad48 = 60;
            obj->unk5++;
        }
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            D_8009C0FC = 16;
            D_8009C0FE = 5;
            D_8009C108 = 0;
            D_8009BCA0.unk4 = 0;
            D_8009BCA0.unk3D = 3;
            obj->unk5++;
        }
        /* fall through */
    case 6:
        if (D_8009BCA0.unk3D == 1) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        cameraY = &D_1F8000F2;
        *cameraY += 2;
        if (*cameraY > *(s16 *)((u8 *)obj + 0x32)) {
            D_1F8000F0 = *(s16 *)((u8 *)obj + 0x32) << 16;
        }
        break;
    }
}

extern void *D_8011A7A8[], *D_8011A7B8[], *D_8011A7C4[];

/* Set up the subtype animation and draw it relative to the camera. */
void func_80115620(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
        case 1:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->unkF = 2;
            obj->unk24 = D_8011A7A8[obj->unkC];
            break;
        case 2:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->unkF = 2;
            obj->z.h.i = 200;
            obj->unk24 = D_8011A7A8[obj->unkC];
            break;
        case 3:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->unkF = 2;
            obj->unk24 = D_8011A7B8[obj->unkC];
            break;
        case 4:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->unkF = 2;
            obj->unk24 = D_8011A7C4[obj->unkC];
            break;
        }
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 != 2 || D_8009C16D == 0xFF) {
            obj->unk1 = 1;
            /* A scalar X store keeps GCC from moving the camera Y read before it. */
            *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
            obj->y.h.i = obj->unk34 - D_1F800186;
            func_80018C40(obj);
            func_80022A50(obj);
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

/* Check player overlap while the event is active and interaction is allowed. */
s32 func_8011585C(Obj *obj) {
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

extern u8 D_8009BCA6, D_8009C275;

/* Run the timed transition and activate two linked objects at full scale. */
void func_80115970(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C275 = 1;
        }
        break;
    }
}

/* Start the stage 14 area 2 transition when the player touches the object. */
void func_80115B00(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_8011585C(obj)) {
            s32 x;
            s32 y;

            obj->unk6++;
            D_800A5398.unk0 = 2;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            /* Keep the position reads after the event setup. */
            x = (*(Fix32 *volatile *)&obj->unk40)->w;
            y = *(volatile s32 *)&obj->y.w;
            D_1F800190 = y;
            obj->unk20 = 10;
            D_1F80018C = x;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            u8 next;

            D_800A5398.unk0 = 5;
            D_800A5398.unk4 = 5;
            D_8009BCA6 = 0;
            D_800A5398.unk1 = 0;
            D_800A5398.unk5 = 64;
            next = obj->unk6;
            obj->unk20 = 20;
            obj->unk6 = next + 1;
            D_8009C0FC = 14;
            D_8009C0FE = 2;
            D_8009C108 = 0;
        }
        break;
    case 2: {
        s16 timer = obj->unk20;
        s16 scale;
        s16 secondScale;

        if (timer == 0) {
            D_8009BCA0.unk3D = 3;
            D_8009BCA0.unk4 = 1;
#ifndef VERSION_JP
            D_1F8003D1 = 1;
#endif
            obj->unk6++;
        } else {
            obj->unk20 = timer - 1;
        }
        if ((obj->unk74 += 128) > 0x4000) {
            u8 next = obj->unk6;

            obj->unk74 = 0x4000;
            obj->unk6 = next + 1;
        }
        scale = obj->unk74;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->unk74;
        *(volatile s16 *)&obj->unk76 = scale;
        obj->unk78 = secondScale;
        break;
    }
    case 3: {
        s16 scale;
        s16 secondScale;

        if ((obj->unk74 += 128) > 0x4000) {
            obj->unk74 = 0x4000;
        }
        scale = obj->unk74;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->unk74;
        *(volatile s16 *)&obj->unk76 = scale;
        *(volatile s16 *)&obj->unk78 = secondScale;
        if (D_8009BCA0.unk3D == 1) {
            volatile STask *task = D_1F8001D4;

            task->unk4C = 7;
            task->unk4E = 0;
            D_8009D6DD = 0xFF;
            D_8009D6DE = 0xFF;
            D_8009D6DF = 0xFF;
            D_8009E3ED = 0xFF;
            D_8009E3EE = 0xFF;
            D_8009E3EF = 0xFF;
        }
        break;
    }
    }
}

extern u8 D_8009C433;
extern u16 D_80117FA4[];
extern s16 D_80117FE4[];

/* Animate the linked parts and dispatch the main object's transition. */
void func_80115DB0(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    u8 state = obj->unk4;
    s16 scale;
    s32 dx, dy;

    switch (state) {
    case 0:
        if (!D_8009C433 || (D_8009C62B & 0x40)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4 = state + 1;
        obj->unkA = 19;
        obj->unk6A = 0;
        obj->unk0 = 2;
        if (!obj->unkC) {
            rect[0] = 128;
            rect[1] = 508;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, D_80117FA4);
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 24;
            obj->unk72 = 50;
        } else {
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 14;
            obj->unk72 = 54;
        }
        /* Scalar stores keep the progress flag load after all three writes. */
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s32 *)((u8 *)obj + 0x88) = D_80117FE4[obj->unkC];
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (!D_8009C275) {
            obj->unk5 = 0;
            scale = 0x800;
        } else {
            if (!obj->unkC) {
                obj->unk5 = 2;
                obj->unk0 = 1;
            } else {
                obj->unk5 = 1;
                obj->unk0 = 2;
            }
            scale = 0x1000;
        }
        obj->unk74 = scale;
        obj->unk76 = scale;
        obj->unk78 = scale;
        break;
    case 1:
        if (obj->unkC) {
            parent = obj->unk90;
            if (!parent->unk1) {
                break;
            }
            obj->unk74 = parent->unk74;
            obj->unk76 = parent->unk76;
            obj->unk78 = parent->unk78;
            dx = (obj->unk30 >> 16) * obj->unk74 * 16;
            dy = (obj->unk34 >> 16) * obj->unk74 * 16;
            obj->unk40->w = parent->unk40->w + dx;
            obj->y.w = parent->y.w + dy;
            obj->unk1 = 1;
            func_80018C8C(obj);
            switch (obj->unk5) {
            case 0:
                if (obj->unk6A) {
                    obj->unk5++;
                }
                break;
            case 1:
                if (obj->unkC == 2) {
                    if ((obj->unk88 -= 32) < -0x638) {
                        *(s32 *)((u8 *)obj + 0x88) = -0x638;
                        obj->unk5++;
                    }
                } else if ((obj->unk88 += 32) > 0x638) {
                    *(s32 *)((u8 *)obj + 0x88) = 0x638;
                    obj->unk5++;
                }
                break;
            case 2:
                obj->unk0 = 1;
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0: {
                s32 inView;
                if (!D_8009BCA2 || (u16)(obj->unk40->h.i - D_1F800176) > 300) {
                    inView = 0;
                } else {
                    inView = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                }
                if (inView) {
                    obj->unk5++;
                }
                break;
            }
            case 1:
                func_80115970(obj);
                break;
            case 2:
                func_80115B00(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Return immediately. */
void func_801161A8(void) {
}

/* Set the player mode or adjust the player coordinate by one. */
void func_801161B0(Obj *obj) {
#ifdef VERSION_JP
    switch (obj->unk6) {
    case 0:
        if (D_8009BCEA) {
            if (D_800A53DC[1] < 0x50) {
                func_800EDEBC(&D_800A5398, 0x2C);
                D_800A5398.unk4 = 5;
                D_800A5398.unk5 = 0x65;
                D_800A5398.unk6 = 0;
                D_8009BCA2 = 1;
                obj->unk6 = 1;
            }
        } else {
            if (D_800A53DC[1] < 0x64) {
                func_800EDEBC(&D_800A5398, 0x2B);
                D_800A5398.unk4 = 5;
                D_800A5398.unk5 = 0x65;
                D_8009BCA2 = 1;
                D_800A5398.unk6 = 0;
                obj->unk6 = 2;
            }
        }
        break;
    case 1:
        D_800A53DC[1]--;
        break;
    case 2:
        D_800A53DC[1]++;
        break;
    }
#else
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[16];

    switch (obj->unk6) {
    case 0:
        D_800A5440 = 8;
        break;
    case 1:
        D_800A53DC[1]--;
        break;
    case 2:
        D_800A53DC[1]++;
        break;
    }
#endif
}

/* Set the object's state to 3. */
void func_80116240(Obj *obj) {
    obj->unk4 = 3;
}

/* Advance, update or release the object according to its state. */
void func_8011624C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        break;
    case 1:
        func_801161B0(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern SpawnRecord *D_80118024, *D_80118060;

/* Spawn the first list only when the progress flag is set. */
void func_801162D8(Obj *obj) {
    SpawnRecord *list;
    s16 i;
    SpawnRecord *entry;

    if (D_8009C155 != 0xFF) {
        obj->unk4 = 2;
        return;
    }
    list = D_80118024;
    i = 0;
    entry = &list[i];
    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        /* Scoping the child after the sentinel check keeps the pool flag reload. */
        {
            Obj *child;

            if (entry->flags & 0x80) {
                child = func_80018474();
                if (!child) {
                    continue;
                }
                child->unk0 = 1;
                child->unk2 = 0x1A;
                child->unkA = 0x10;
                child->unk2E = entry->facing;
                child->unk3 = entry->subtype;
                child->unkC = entry->unk1A;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            } else {
                child = func_80018354();
                if (!child) {
                    continue;
                }
                child->unk0 = 3;
                child->unk2 = 0x32;
                child->unkA = 0;
                child->unk2E = entry->facing;
                child->unk3 = entry->subtype;
                child->unkC = entry->unk1A;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->unkB4 = entry->variant;
                child->unkB8 = entry->unk10;
                child->unkBA = entry->unk0E;
                child->unk74 = entry->unk06;
                child->unk76 = entry->unk08;
                child->unk78 = entry->unk0A;
                child->unk7A = entry->unk0C;
                child->unk90 = obj;
            }
        }
    }
}

/* Return immediately. */
void func_801164CC(void) {
}

/* Set the object's state to 3. */
void func_801164D4(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state or release it. */
void func_801164E0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801162D8(obj);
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

/* Spawn objects from the second list until its sentinel. */
void func_80116578(Obj *obj) {
    SpawnRecord *list = D_80118060;
    s16 i = 0;
    SpawnRecord *entry = list;

    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        /* Scoping the child after the sentinel check keeps the pool flag reload. */
        {
            Obj *child;

            if (entry->flags & 0x80) {
                child = func_80018474();
                if (!child) {
                    continue;
                }
                child->unk0 = 1;
                child->unk2 = 0x1A;
                child->unkA = 0x10;
                child->unk2E = entry->facing;
                child->unk3 = entry->subtype;
                child->unkC = entry->unk1A;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            } else {
                child = func_80018354();
                if (!child) {
                    continue;
                }
                child->unk0 = 3;
                child->unk2 = 0x32;
                child->unkA = 0;
                child->unk2E = entry->facing;
                child->unk3 = entry->subtype;
                child->unkC = entry->unk1A;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->unkB4 = entry->variant;
                child->unkB8 = entry->unk10;
                child->unkBA = entry->unk0E;
                child->unk74 = entry->unk06;
                child->unk76 = entry->unk08;
                child->unk78 = entry->unk0A;
                child->unk7A = entry->unk0C;
                child->unk90 = obj;
            }
        }
    }
}

/* Return immediately. */
void func_80116744(void) {
}

/* Set the object's state to 3. */
void func_8011674C(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state or release it. */
void func_80116758(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80116578(obj);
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
