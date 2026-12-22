#include "common.h"

typedef struct {
    u8 unk00[3];
    u8 state;
    const u8 *data;
} X13DataState;

typedef struct {
    s32 unk00;
    s32 dataOffset;
} X13DataHeader;

extern void (*D_8007C59C[])(Obj *);

/* Update area zero and run the timed transition to stage 1, area 4. */
void func_80115304(Obj *obj) {
    switch (obj->unk5) {
    case 0: {
        u8 *flag = &D_8009C10A;

        if (*flag) {
            if (func_8002AF44((u8 *)obj) & func_8002B664((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->unk3 = 0;
            obj->unk5++;
        }
        break;
    }
    case 1:
        if (D_8009BCA2) {
            obj->unk5++;
        }
        func_8002A798((u8 *)obj);
        func_8002A480((u8 *)obj);
        func_8002A31C((u8 *)obj);
        func_8002BB9C((u8 *)obj);
        D_8009BCEA = 0;
        break;
    case 2:
        D_8007C59C[obj->unk3](obj);
        if (D_800A543A == 2) {
            func_80029C80(160);
#ifdef VERSION_JP
            if (D_1F800172 >= 90) {
#else
            if (D_1F800172 >= 80) {
#endif
                D_800A5398.unk4 = 5;
                D_800A5398.unk1 = 0;
                D_800A5398.unk5 = 0x41;
                D_800A5398.unk6 = 0;
                obj->unk5++;
            }
        }
        break;
    case 3:
        *(s16 *)obj->pad48 = 45;
        obj->unk5++;
        D_800A5416 = 0;
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            D_8009C0FC = 1;
            D_8009C0FE = 4;
            D_8009C108 = 4;
            D_8009BCA0.unk4 = 0;
            D_8009BCA0.unk3D = 3;
            obj->unk5++;
        }
        /* Fall through. */
    case 5: {
        s16 *speed = &D_800A5416;
        /* Keep the scratchpad base for both the read and the write. */
        volatile s32 *y;

        if ((*speed += 32) > 1280) {
            *speed = 1280;
        }
        y = &D_1F8000F0;
        *y += *speed * 256;
        if (D_8009BCA0.unk3D == 1) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
    }
}

/* Clamp both copied coordinates to the object's bounds. */
void func_80115584(Obj *obj) {
    Fix32 *x;
    Obj *player;

    ((Fix32 *)obj->unk34)->w = *(s32 *)D_800A53D8;
    player = &D_800A5398;
    x = (Fix32 *)obj->unk34;
    if (x->h.i > *(s16 *)&obj->unk2E) {
        x->w = *(s16 *)&obj->unk2E << 16;
    } else if (x->h.i < *(s16 *)&obj->unk2C) {
        x->w = *(s16 *)&obj->unk2C << 16;
    }

    /* Volatile stores keep the scratchpad address in one register here. */
    *(volatile s32 *)&D_1F8000F0 = player->y.w;
    if (((Fix32 *)&D_1F8000F0)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
        *(volatile s32 *)&D_1F8000F0 = *(s16 *)((u8 *)obj + 0x32) << 16;
    } else if (((Fix32 *)&D_1F8000F0)->h.i < (s16)obj->unk30) {
        *(volatile s32 *)&D_1F8000F0 = (s16)obj->unk30 << 16;
    }
}

/* Run the area-zero update or clamp player coordinates to the object's bounds. */
void func_80115620(Obj *obj) {
    if (D_8009BCCA == 0) {
        func_80115304(obj);
    } else {
        Fix32 *x;
        Obj *player;

        ((Fix32 *)obj->unk34)->w = *(s32 *)D_800A53D8;
        player = &D_800A5398;
        x = (Fix32 *)obj->unk34;
        if (x->h.i > *(s16 *)&obj->unk2E) {
            x->w = *(s16 *)&obj->unk2E << 16;
        } else if (x->h.i < *(s16 *)&obj->unk2C) {
            x->w = *(s16 *)&obj->unk2C << 16;
        }

        /* A scalar bound load keeps it after the scratchpad copy. */
        D_1F8000F0 = player->y.w;
        if (((Fix32 *)&D_1F8000F0)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
            D_1F8000F0 = *(s16 *)((u8 *)obj + 0x32) << 16;
        } else if (((Fix32 *)&D_1F8000F0)->h.i < (s16)obj->unk30) {
            D_1F8000F0 = (s16)obj->unk30 << 16;
        }
    }
}

/* Move the player with the object until landing, then run the timed dismount. */
void func_801156E8(Obj *obj) {
    Obj *player;

    func_80022E44(obj);
    player = &D_800A5398;
    switch (obj->unk6) {
    case 0:
        if ((*(u32 *)&player->unk4 & 0xFFFFFF) == 0x30405) {
            obj->unk40->h.i = player->unk40->h.i;
            player->unk40->h.i = obj->unk40->h.i;
            player->y.h.i = obj->y.h.i - 20;
            obj->unkF = -10;
            player->unk0 = 5;
            player->unk1 = 1;
            player->unk4 = 5;
            player->unk5 = 0x41;
            player->unk6 = 0;
            func_800EDDDC(player, 44, 0);
            func_80057C3C((u8 *)obj, 1);
            obj->unk82 = 1280;
            obj->unk6++;
        }
        break;
    case 1:
        if ((obj->unk82 -= 8) < 256) {
            obj->unk82 = 256;
        }
        obj->y.w += obj->unk82 * 256;
        player->y.w += obj->unk82 * 256;
        if (obj->y.h.i >= *(s16 *)(OBJ_PAD_E4(player) + 14) - 30 &&
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk20 = 30;
            obj->unk6++;
            func_80057C3C((u8 *)obj, 0);
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 3:
        player->y.w += 0x8000;
        if (func_800436CC((u8 *)player, player->unk40->h.i, player->y.h.i + 20)) {
            obj->unk6++;
            func_80057C3C((u8 *)obj, 0);
        }
        break;
    case 4:
        obj->unk20 = 30;
        player->unk2E = 1;
        func_800EDDDC(player, 1, 0);
        obj->unk6++;
        D_8009C361 = 0;
        obj->unk0 = 2;
        break;
    case 5:
        func_80022A50(player);
        player->unk40->h.i--;
        if (--obj->unk20 == -1) {
            obj->unk20 = 30;
            obj->unk6++;
            player->unk2E = 1;
            func_800EDDDC(player, 0, 0);
        }
        break;
    case 6:
        if (--obj->unk20 == -1) {
            obj->unk6++;
            D_8009C618 = 0;
            player->unk4 = 5;
            player->unk5 = 0x65;
            player->unk6 = 0;
        }
        break;
    case 7:
        if (D_8009BCA0.unk3D == 1) {
            obj->unk4 = 3;
        }
        break;
    }
}

/* Set the state to 1 and resolve the data pointer from the header. */
void func_80115A30(X13DataState *state, const X13DataHeader *header) {
    s32 offset = header->dataOffset;

    state->state = 1;
    state->data = (const u8 *)header + offset;
}

extern void *D_80119C8C, *D_80119C90, *D_80119C94[], *D_80119CA0;
extern void *D_80119CA4, *D_80119CA8, *D_80119CAC;
extern void *D_80119CB0, *D_80119CB8, *D_80119CD8, *D_80119CE0;
extern void *D_80119CE8, *D_80119CF0, *D_80119CF8, *D_80119D00;

/* Initialize a sprite, then position it relative to the camera and update its animation. */
void func_80115A48(Obj *obj) {
    u8 state = obj->unk4;
    u8 index;
    void *animation;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkD = 0x80;
        obj->unk2E = 1;
        obj->unk1E = 11;
        obj->unkA = 7;
        obj->z.h.i = 200;
        obj->unkF = 0;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk3C = D_1F8002C8[3];
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_80119C8C;
            break;
        case 1:
            obj->unkD = 1;
            obj->unk20 = 10;
            obj->unk22 = 0;
            obj->unk24 = D_80119C90;
            break;
        case 2:
            obj->unk24 = D_80119C94[obj->unkC];
            break;
        case 3:
            obj->unkD = 0x81;
            obj->unk20 = 10;
            obj->unk22 = 0;
            obj->unk24 = D_80119CA0;
            break;
        case 5:
            obj->z.h.i = 0;
            animation = D_80119CA4;
            obj->unkD = 1;
            obj->unk24 = animation;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 6:
            /* A scalar Z store keeps this setup separate from subtype 5. */
            *(s16 *)((u8 *)obj + 0x1A) = 0;
            animation = D_80119CA8;
            obj->unkD = 1;
            obj->unk24 = animation;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 7:
            animation = D_80119CAC;
            obj->unkD = 1;
            obj->unk24 = animation;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            break;
        case 8:
            obj->unk1E = 1;
            obj->unkD = 1;
            obj->unk2E = 0;
            obj->unk8 = GetClut(192, 480);
            obj->unk24 = D_80119CB0;
            obj->unk3C = D_1F8002C8[3];
            break;
        case 9:
            obj->unkD = 0;
            obj->unk1E = 9;
            obj->unk2E = 1;
            obj->unk24 = D_80119CD8;
            obj->unk3C = D_1F8002C8[5];
            break;
        case 10:
            obj->unkD = 0;
            obj->unk1E = 10;
            obj->unk2E = 1;
            obj->unk24 = D_80119CE8;
            obj->unk3C = D_1F8002C8[6];
            break;
        case 11:
            obj->unkD = 0;
            obj->unk1E = 12;
            obj->unk2E = 1;
            obj->unk24 = D_80119CF8;
            obj->unk3C = D_1F8002C8[7];
            break;
        }
        func_800229FC(obj);
        break;
    case 1: {
        u8 *updated;
        u8 *flags = &D_8009C3F0;

        if (*flags == 0xFF) {
            break;
        }
        obj->unk1 = 1;
        /* Keep the scalar X store before the camera Y load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        index = *flags & 15;
        switch (obj->unk3) {
        case 1:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(208, obj->unk22 + 493);
            }
            break;
        case 3:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(224, obj->unk22 + 493);
            }
            break;
        case 8:
            if (obj->x.h.i + 32 < D_800A53AA) {
                obj->unk2E = 0;
            }
            if (!(D_8009C3F0 & 0x10)) {
                if (index == 0) {
                    obj->unk24 = D_80119CB8;
                } else {
                    obj->unk24 = D_80119CB0;
                }
                updated = &D_8009C3F0;
                *updated |= 0x10;
                func_800229FC(obj);
            }
            break;
        case 9:
            if (!D_800A53C6 && obj->x.h.i + 32 < D_800A53AA) {
                obj->unk2E = 0;
            }
            if (!(D_8009C3F0 & 0x20)) {
                if (index == 1) {
                    obj->unk24 = D_80119CE0;
                } else {
                    obj->unk24 = D_80119CD8;
                }
                updated = &D_8009C3F0;
                *updated |= 0x20;
                func_800229FC(obj);
            }
            break;
        case 10:
            if (obj->x.h.i + 32 < D_800A53AA) {
                obj->unk2E = 0;
            }
            if (!(D_8009C3F0 & 0x40)) {
                if (index == 2) {
                    obj->unk24 = D_80119CF0;
                } else {
                    obj->unk24 = D_80119CE8;
                }
                updated = &D_8009C3F0;
                *updated |= 0x40;
                func_800229FC(obj);
            }
            break;
        case 11:
            if (obj->x.h.i + 32 < D_800A53AA) {
                obj->unk2E = 0;
            }
            if (!(D_8009C3F0 & 0x80)) {
                if (index == 3) {
                    obj->unk24 = D_80119D00;
                } else {
                    obj->unk24 = D_80119CF8;
                }
                updated = &D_8009C3F0;
                *updated |= 0x80;
                func_800229FC(obj);
            }
            break;
        }
        func_80022A50(obj);
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u8 D_800B07D0[], D_800B07D4[];
extern void *D_8013A420, *D_80134090, *D_80131064;

/* Set up the item by subtype and update the stage counters on collection. */
void func_8011602C(Obj *obj) {
    s32 slot;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0: {
            u8 *pending = &D_8009BCA8;

            if (*pending) {
                if (D_8009BCA9 == 0x7E) {
                    *pending = 0;
                    /* Scalar stores keep the bounds ahead of the activation flag. */
                    *(s16 *)((u8 *)obj + 0x6C) = 8;
                    *(s16 *)((u8 *)obj + 0x6E) = 16;
                    *(s16 *)((u8 *)obj + 0x70) = 8;
                    *(s16 *)((u8 *)obj + 0x72) = 16;
                    obj->unk0 = 1;
                    obj->unk69 = 0;
                    obj->unkA = 0;
                    switch (D_8009BCC8) {
                    case 0:
                        obj->unkD = 1;
                        obj->unk1E = 6;
                        obj->unk8 = 0x7C0F;
                        obj->unk24 = D_8013A420;
                        obj->unk3C = D_1F8002C8[3];
                        break;
                    case 4:
                        obj->unkD = 1;
                        obj->unk1E = 9;
                        obj->unk8 = 0x7A0E;
                        obj->unk24 = D_80134090;
                        obj->unk3C = D_1F8002C8[3];
                        break;
                    case 10:
                        obj->unkD = 1;
                        obj->unk1E = 12;
                        obj->unk8 = 0x7ACC;
                        obj->unk24 = D_80131064;
                        obj->unk3C = D_1F8002C8[3];
                        break;
                    }
                    func_800229FC(obj);
                    obj->unk4++;
                }
            } else {
                obj->unk0 = 2;
            }
            break;
        }
        case 1: {
            /* Reuse the width register for the activation flag after both stores. */
            register s32 width asm("v1") = 8;

            *(s16 *)((u8 *)obj + 0x6C) = width;
            *(s16 *)((u8 *)obj + 0x70) = width;
            obj->unk0 = 1;
            obj->unk69 = 0;
            obj->unkA = 0;
            obj->unk6E = 16;
            obj->unk72 = 16;
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->unk8 = 0x7C0F;
            obj->unk24 = D_8013A420;
            obj->unk3C = D_1F8002C8[3];
            func_800229FC(obj);
            break;
        }
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        if (!obj->unk3) {
            func_8001E31C(0x77, 0);
            /* The original leaves slot unset outside these four stages. */
            switch (D_8009BCC8) {
            case 0:
                slot = 0;
                break;
            case 10:
                slot = 2;
                break;
            case 4:
            case 12:
                slot = 1;
                break;
            }
            D_8009C100[slot] = 9;
            D_8009C104[slot] = 60;
#ifdef VERSION_JP
            D_800B07D4[slot] = 1;
            D_800B07CC[slot] = 0;
            D_800B07D0[slot] = 30;
#else
            D_800B07CC[slot] = 60;
            D_800B07D4[slot] = 1;
            D_800B07D0[slot] = 30;
#endif
            obj->unk4++;
        }
        /* Fall through. */
    case 3:
        func_8001887C(obj);
        break;
    }
}
