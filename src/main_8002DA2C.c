#include "common.h"
extern u8 D_8009BCCE, D_8009C10E, D_8009BCA6;
extern void func_8002ABC0(u8 *);
typedef struct { u8 pad[0x6C]; s8 unk6C, unk6D, unk6E, unk6F; } TurnA;
extern s16 D_1F8000E6;
extern void func_8002A9FC(u8 *);
extern void func_8002AD74(u8 *);
extern u8 D_800B0B88[];
extern void (*D_8007C68C[])(u8 *);

extern s32 D_8009BCBC;
extern u8 D_80014C94[], D_80014C8C[];
extern void func_800E80E0(void);
extern void func_80115310(void);
extern void func_800E821C(void);
extern void func_801152D8(void);
extern void func_800E8388(void);
extern void func_8011546C(void);
extern void func_80115584(void);
extern void func_80115628(void);
extern void func_801151F8(void);
extern void func_800E84BC(void);
extern void func_800E7E70(void);
extern void func_80115234(void);
extern void func_800E7FE0(void);

/* Update the camera speed from the player's state and facing. */

extern u8 D_800B00FB, D_800B00F9;
extern s32 D_1F800330;
extern void (*D_8007C640[])(u8 *, s32);

/* Run the stage callback when the area permits it and save the resulting flag. */
void func_8002DA2C(void)
{
    D_800B00FB = 0;
    switch (D_8009BCC8) {
    case 5:
    case 8:
    case 11:
    case 16:
    case 17:
    case 19:
        return;
    case 13:
        if (D_8009BCCA != 0) return;
        break;
    case 2:
        if (D_8009BCCA != 3) return;
        break;
    case 6:
        if (D_8009BCCA >= 2) return;
        break;
    case 9:
        if (D_8009BCCA != 0 && D_8009BCCA != 6) return;
        break;
    case 18:
        if (D_8009BCCA != 1) return;
        break;
    case 0:
    default:
        break;
    }
    D_8007C640[D_8009BCC8](D_800B00F8, D_1F800330);
    D_800B00F9 = D_8009C10A;
}

/* Empty stub. */
void func_8002DB34(void) {
}

/* Runs the update handler D_8007C68C[type] for each active entry of D_800B0B88 (45 entries of 0xD4 bytes), index kept in scratchpad D_1F800198. */
void func_8002DB3C(void) {
    u8 *p = D_800B0B88;
    void (**tbl)(u8 *) = D_8007C68C;
    for (D_1F800198 = 0; D_1F800198 < 0x2D; D_1F800198++, p += 0xD4) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

/* Empty stub. */
void func_8002DBD0(void) {
}

typedef struct {
    u8 pad0[0xBC];
    u16 imageId, imageSlot;
    u16 secondId, secondSlot;
    s16 baseX, baseY;
    u16 targetX, targetY, unkCC;
    u16 flags, unkD0, sound;
} SpriteResources;

typedef union {
    Obj obj;
    PoolObj pool;
    SpriteResources res;
} SpriteObject;

void func_8002DEC4(Obj *obj);

/* Acquire sprite resources, update the object, then release its cell and pool slot. */
void func_8002DBD8(SpriteObject *sprite) {
    s32 state = sprite->obj.unk4;

    switch (state) {
    case 0: {
        s16 slot;
        s32 u, v, right, bottom;

        sprite->obj.unkA = 20;
        sprite->obj.unkA4 = 1;
        sprite->res.secondSlot = func_8001EA40(sprite->res.secondId);
#ifdef VERSION_EU
        if (sprite->obj.unk0 == 1) {
#endif
        slot = func_8001EA40(sprite->res.imageId);
        sprite->res.imageSlot = slot;
        u = D_800AFF18[slot].u << 2;
        v = D_800AFF18[slot].v << 8;
        right = u + D_800AFF18[slot].w;
        bottom = v + (D_800AFF18[slot].h << 8);
        sprite->obj.unk6E = u | v;
        sprite->obj.unk72 = v | right;
        sprite->obj.unk6C = u | bottom;
        sprite->obj.unk70 = right | bottom;
#ifdef VERSION_EU
        }
#endif
        sprite->obj.unk4++;
        break;
    }
    case 1:
        if (D_8009C10A != 1) {
            func_8002DEC4(&sprite->obj);
        }
#ifdef VERSION_EU
        if (sprite->obj.unk0 & 1) {
            sprite->obj.unk1 = 1;
            func_80018CC8(sprite);
        }
#else
        sprite->obj.unk1 = 1;
        func_80018CC8(sprite);
#endif
        break;
    case 2:
#ifdef VERSION_JP
        D_8009BC9B = 0;
        if (--D_800AFF18[*(u16 *)((u8 *)sprite + 0xBE)].unk2 == 0) {
            D_800AFF18[sprite->res.imageSlot].unk0 = -1;
        }
#elif defined(VERSION_EU)
        if (sprite->obj.unk0 == 1) {
            if (--D_800AFF18[sprite->res.imageSlot].unk2 == 0) {
                D_800AFF18[sprite->res.imageSlot].unk0 = -1;
            }
        }
#else
        if (--D_800AFF18[sprite->res.imageSlot].unk2 == 0) {
            D_800AFF18[sprite->res.imageSlot].unk0 = -1;
        }
#endif
#ifdef VERSION_JP
        if (sprite->res.flags) {
            if (sprite->res.sound) {
                func_8001E220(sprite->res.sound, 0, 3);
            }
            if (sprite->res.flags == 2) {
                return;
            }
            if (!sprite->res.unkD0 || sprite->res.flags == 3) {
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                if (!D_800A5398.unk9E || D_800A5398.unkAC < 2) {
                    D_800A5398.unk4 = 1;
                    D_800A5398.unk5 = 0;
                    D_800A5398.unk6 = 0;
                    D_800A5398.unk7 = 0;
                } else {
                    D_8009BCA6 = 0;
                }
            }
        }
#else
        if (D_8009C618 != 3) {
            if (sprite->res.flags & 0x7FFF) {
                if (sprite->res.sound) {
                    func_8001E220(sprite->res.sound, 0, 3);
                }
                if ((sprite->res.flags & 0x7FFF) == 2) {
                    return;
                }
                if (!sprite->res.unkD0 || (sprite->res.flags & 0x7FFF) == 3) {
                    D_8009BCA7 = 0;
                    D_8009BCAA = 0;
                    /* Reload the flags after clearing the two interaction bytes. */
                    if ((*(volatile u16 *)&sprite->res.flags & 0x7FFF) != 4 &&
                        (!D_800A5398.unk9E || D_800A5398.unkAC < 2)) {
                        D_800A5398.unk4 = 1;
                        D_800A5398.unk5 = 0;
                        D_800A5398.unk6 = 0;
                        D_800A5398.unk7 = 0;
                    } else {
                        D_8009BCA6 = 0;
                    }
                }
            }
            if ((sprite->res.flags & 0x8000) && (sprite->res.flags & 0x7FFF) != 2) {
                D_8009BC9B = 0;
            }
        }
#endif
        sprite->obj.unk4++;
        break;
    case 3:
        func_80018828(&sprite->pool);
        break;
    }
}

/* Advance the sprite through its launch, hover and exit phases. */
void func_8002DEC4(Obj *obj)
{
    s16 slot;
    s32 u, v, right, bottom;

    switch (obj->unk5) {
    case 0:
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk5++;
        break;
    case 1:
        if (--obj->unk20 == 0) {
#ifdef VERSION_EU
            if (obj->unk0 == 1) {
                /* Keep pos/distance in v0/v1 so the two divisions keep EU0 schedule. */
                register s32 pos __asm__("v0");
                register s32 distance __asm__("v1");
                pos = obj->x.h.i - 160;
                distance = ((SpriteResources *)obj)->baseX;
                distance -= pos;
                distance <<= 8;
                obj->unk80 = distance / 30;
                pos = obj->y.h.i + 120;
                distance = ((SpriteResources *)obj)->baseY;
                distance -= pos;
                distance <<= 8;
                obj->unk82 = distance / 30;
            } else {
                obj->unk80 = 0;
                obj->unk82 = 0;
            }
#else
            s32 pos;
            /* Without v1 GCC schedules the second distance before the first division. */
            register s32 distance __asm__("v1");
            s32 scaled;
            pos = obj->x.h.i - 160;
            distance = ((SpriteResources *)obj)->baseX - pos;
            scaled = distance << 8;
            obj->unk80 = scaled / 30;
            pos = obj->y.h.i + 120;
            distance = ((SpriteResources *)obj)->baseY - pos;
            scaled = distance << 8;
            obj->unk82 = scaled / 30;
#endif
            obj->unk7E = -0x800;
            obj->unk20 = 30;
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk30 += obj->unk80 << 8;
        obj->unk34 += obj->unk82 << 8;
        obj->unk34 += obj->unk7E << 8;
        obj->unk7E += 0x88;
        if (--obj->unk20 == 0) {
            if (obj->unk3 == 0) obj->unk20 = 180;
            else obj->unk20 = 90;
            obj->unkB4 = 0;
            obj->unkB6 = (func_80022570() & 3) + 3;
            obj->unkB8 = 0;
            obj->unkBA = (func_80022570() & 7) + 3;
            obj->unk5++;
        }
        break;
    case 3:
        if (obj->unk3 == 0) {
            obj->unk34 = (*(u16 *)&((SpriteResources *)obj)->baseY + func_8002293C(obj->unkB4, 4)) << 16;
        }
        obj->unk8C = func_8002293C(obj->unkB8, 128);
        obj->unkB4 += obj->unkB6;
        obj->unkB8 += obj->unkBA;
        obj->unkB4 &= 0xFF;
        obj->unkB8 &= 0xFF;
        if (--obj->unk20 == 0) {
            obj->unk8C = 0;
            if (obj->unk3 == 0) {
                obj->unk5++;
            } else {
                obj->unk20 = 1;
                obj->unk5 = 5;
            }
        }
        break;
    case 4:
        obj->unk30 += 8 << 16;
        if (obj->unk30 > 320 << 16) obj->unk4++;
        break;
    case 5:
        if (--obj->unk20 == 0) {
            obj->unk20 = 30;
            obj->unk84 = 0;
            obj->unk5++;
        }
        break;
    case 6:
#ifndef VERSION_JP
#ifdef VERSION_EU
        obj->unk30 += ((((SpriteResources *)obj)->targetX << 16) - obj->unk30) >> 2;
        obj->unk34 += ((((SpriteResources *)obj)->targetY << 16) - obj->unk34) >> 2;
#else
        obj->unk30 += ((((SpriteResources *)obj)->targetX << 16) - obj->unk30) >> 3;
        obj->unk34 += ((((SpriteResources *)obj)->targetY << 16) - obj->unk34) >> 3;
#endif
#endif
        obj->unk84 += 64;
        if (obj->unk84 >= 0x400) {
            if (((SpriteResources *)obj)->unkCC < 128) {
                obj->unk4++;
            } else {
                slot = ((SpriteResources *)obj)->secondSlot;
                u = D_800AFF18[slot].u << 2;
                v = D_800AFF18[slot].v << 8;
                right = u + D_800AFF18[slot].w;
                bottom = v + (D_800AFF18[slot].h << 8);
                obj->unk6E = u | v;
                obj->unk72 = v | right;
                obj->unk6C = u | bottom;
                obj->unk70 = right | bottom;
                obj->unk84 = 0xC00;
                obj->unk5++;
#ifdef VERSION_EU
                obj->unk0 = 1;
#endif
            }
        }
        break;
    case 7:
        obj->unk84 += 64;
        if (obj->unk84 == 0x1000) {
            obj->unk20 = (func_80022570() & 31) + 90;
            obj->unk5++;
        }
        /* fall through */
    case 8:
        if (--obj->unk20 == 0) {
            obj->unkB6 = (func_80022570() & 127) - 64;
            obj->unkBA = (func_80022570() & 127) - 64;
            obj->unkB8 = (func_80022570() & 127) - 64;
            obj->unk7E = func_80022570() & 19;
            obj->unk5++;
        }
        break;
    case 9:
        obj->unk84 = (obj->unk84 + obj->unkB6) & 0xFFF;
        obj->unk88 = (obj->unk88 + obj->unkBA) & 0xFFF;
        obj->unk8C = (obj->unk8C + (u16)obj->unkB8) & 0xFFF;
        obj->unk7E += 2;
        obj->unk34 += obj->unk7E << 12;
        if (obj->unk34 > 272 << 16) obj->unk4++;
        break;
    }
    obj->x.h.i = (obj->unk30 >> 16) + 160;
    obj->y.h.i = (obj->unk34 >> 16) - 120;
    obj->z.h.i = (obj->unk38 >> 16);
}

#ifndef VERSION_JP
/* Empty stub. */
void func_8002E3A8(void) {
}
#endif

/* If D_8009BCBC == 0, allocate an entry via func_800183E4 and init it as type 0xD with param a0 at +0xC. */
void func_8002E3B0(u8 a0) {
    u8 *e;
    if (D_8009BCBC == 0) {
        e = func_800183E4();
        if (e != NULL) {
            e[0] = 1;
            e[2] = 0xD;
            e[0xC] = a0;
        }
    }
}

#ifndef VERSION_JP
/* Spawns a type-0xD child object of `src` (one depth layer in front), copying its position and variant. */
void func_8002E404(u8 *src) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0xD;
        o[3] = 1;
        o[0xC] = src[2];
        o[0xF] = src[0xF] - 1;
        *(u8 **)(o + 0x90) = src;
        *(s16 *)(o + 0x12) = *(s16 *)(src + 0x12);
        *(s16 *)(o + 0x16) = *(s16 *)(src + 0x16);
        *(s16 *)(o + 0x1A) = *(s16 *)(src + 0x1A);
        *(s16 *)(o + 0xAC) = *(s16 *)(src + 0xAC);
    }
}
#endif

extern void *D_800123CC;
extern void **D_8007C838[];

/* Update a type-0x0D sprite relative to its parent or the camera.
   Unhandled placements retain the incoming offset registers. Scalar writes
   through byte offsets preserve the order of model and camera reads. */
void func_8002E494(Obj *obj, s32 dx, s32 dy)
{
    s32 state = obj->unk4;
    Obj *parent;

    switch (state) {
    case 0:
#ifndef VERSION_JP
        if (obj->unk3 != 0) {
            *(s16 *)((u8 *)obj + 0x1E) = 20;
            obj->unkD = 1;
            obj->unk8 = 0x7ED7;
            obj->unk2E = 0;
            *(void **)((u8 *)obj + 0x24) = D_800123CC;
            *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D8;
            obj->unk4++;
            *(s16 *)((u8 *)obj + 0x20) = 120;
            func_800229FC(obj);
        } else {
#endif
            D_8009BCBC = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 21;
            obj->unkF = -9;
            /* Keep the separate clear before setting the facing bit. */
            *(volatile u16 *)&obj->unk2E = 0;
            obj->unk2E = 1;
            obj->unkD = 0;
            obj->unkA = 0;
            obj->unk4++;
            *(void **)((u8 *)obj + 0x24) = *D_8007C838[obj->unkC];
            *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D8;
            *(s16 *)((u8 *)obj + 0x12) = D_1F80016A;
            *(s16 *)((u8 *)obj + 0x16) = D_1F80016E - 30;
            *(s16 *)((u8 *)obj + 0x1A) = D_1F800172;
            if (D_8009BCC8 == 2 && (D_8009BCCA == 0 || D_8009BCCA == 3)) {
                obj->unk82 = -0x3E0;
#ifndef VERSION_JP
                obj->unkF = -18;
#endif
            } else {
                obj->unk82 = -0x380;
#ifndef VERSION_JP
                obj->unkF = -9;
#endif
            }
            obj->unk20 = 120;
            obj->unk34 = 0;
            func_800229FC(obj);
            func_8001FFE8(26);
#ifndef VERSION_JP
        }
#endif
        break;
    case 1:
#ifndef VERSION_JP
        if (obj->unk3 != 0) {
            parent = obj->unk90;
            if (*(u16 *)&parent->unk4 == 2) {
                switch (obj->unkC) {
                case 0:
                    if (*(s16 *)&parent->unkAC != 15) obj->unk4 = 3;
                    dx = 0;
                    dy = -16;
                    break;
                case 2:
                    dx = 0;
                    dy = 0;
                    switch (parent->unk6) {
                    case 4:
                        dx = (parent->unk2E & 1) ? -12 : 12;
                        dy = -16;
                        break;
                    case 5:
                    case 6:
                    case 7:
                        dy = -38;
                        break;
                    default:
                        obj->unk4 = 3;
                        break;
                    }
                    break;
                case 8:
                    dx = 0;
                    dy = -32;
                    break;
                case 30:
                    dx = (parent->unk2E & 1) ? -12 : 12;
                    dy = -28;
                    break;
                case 19:
                    dx = 0;
                    dy = -16;
                    break;
                case 56:
                    switch (parent->unk6) {
                    case 3:
                    case 4:
                    case 5:
                        dx = (parent->unk2E & 1) ? -20 : 20;
                        dy = -16;
                        break;
                    case 6:
                        dx = (parent->unk2E & 1) ? -12 : 12;
                        dy = -24;
                        break;
                    default:
                        obj->unk4 = 3;
                        break;
                    }
                    break;
                }
                obj->unk40->h.i = parent->unk40->h.i + dx;
                *(s16 *)((u8 *)obj + 0x16) = parent->y.h.i + dy;
                *(s16 *)((u8 *)obj->unk44 + 2) = parent->unk44->h.i;
                if (!D_8009BCAA) func_80022A50(obj);
                if (obj->unk4 == 1) func_80022E44(obj);
            } else {
                obj->unk4 = 3;
            }
        } else {
#endif
            obj->unk1 = 1;
            func_80018C40(obj);
            switch (obj->unk5) {
            case 0:
                obj->unk82 += 32;
                if (obj->unk82 > 256) obj->unk5++;
                obj->unk34 += obj->unk82 << 8;
                break;
            case 1:
                if (--obj->unk20 == -1) obj->unk4++;
                break;
            }
            *(s16 *)((u8 *)obj + 0x12) = D_1F80016A;
            *(s32 *)((u8 *)obj + 0x14) = D_1F80016C + obj->unk34;
            *(s16 *)((u8 *)obj + 0x1A) = D_1F800172;
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        D_8009BCBC = 0;
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80012194[], *D_800123C8;
extern u8 D_8007C840[];

/* Animate the subtype, positioning subtype 2 beside the player. */
void func_8002E964(Obj *obj) {
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 21;
        if (obj->unk3 == 0 || obj->unk3 == 3) {
            obj->unk1E = 20;
        }
        obj->unkD = 0;
        obj->unkF = -30;
        obj->unkA = 0;
        obj->unk2E = 0;
        /* The scalar store keeps the model read after the animation write. */
        *(void **)((u8 *)obj + 0x24) = D_80012194[obj->unk3];
        obj->unk3C = D_1F8002D8;
        obj->unk4++;
        func_800229FC(obj);
        if (obj->unk3 == 2) {
#ifdef VERSION_JP
            func_8001FFE8(D_8007C840[2]);
#else
            obj->unkD = 0x80;
            obj->unk1E = 19;
            obj->unk24 = D_800123C8;
            func_8001FFE8(D_8007C840[obj->unk3]);
#endif
        }
        break;
    case 1:
        if (obj->unk3 == 2) {
            obj->unk1 = 1;
            func_80018C40(obj);
            offset = 14;
            if (D_800A53C6 & 1) {
                offset = -14;
            }
            /* Keep the player Y read after this X update. */
            *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1] + offset;
#ifdef VERSION_JP
            obj->y.h.i = D_800A53AE;
#else
            obj->y.h.i = D_800A53AE - 14;
#endif
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
        } else if (func_80022E44(obj)) {
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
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

/* Object init: set data pointer +0x24 to D_80014C94, call func_800229FC, set bytes 4/5/6 = 1/0/0. */
void func_8002EB3C(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C94;
    func_800229FC((Obj *)obj);
    obj[4] = 1;
    obj[5] = 0;
    obj[6] = 0;
}

/* Object init: set data pointer +0x24 to D_80014C8C, call func_800229FC, set bytes 4/5/6 = 1/1/0. */
void func_8002EB80(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C8C;
    func_800229FC((Obj *)obj);
    obj[4] = 1;
    obj[5] = 1;
    obj[6] = 0;
}
