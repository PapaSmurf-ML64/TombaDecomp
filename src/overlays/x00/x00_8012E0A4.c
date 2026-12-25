#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} X00Vertex;

#define VERTICES(o) ((X00Vertex *)&(o)->unkB4)

extern void *D_8013A56C[];
extern s16 D_8013854C[][4];

void func_80122EA8(Fix32 *);
void func_8012E4F8(Obj *);
void func_8012E6C4(Obj *);
void func_8012EE80(Obj *);
void func_8012F1DC(Obj *);
void func_8012F5E4(Obj *);

/* Set up the linked parts and select a movement handler by proximity and contact. */
void func_8012E0A4(Obj *obj) {
    Fix32 pos[3];
    s16 *box;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 12;
        if (obj->unkC == 1) {
            if (D_8009C3E3 == 2) {
                obj->unk4 = 3;
                break;
            }
            if (D_8009C3E3 == 1) {
                if (!obj->unk3) {
                    pos[0].h.i = obj->unk40->h.i;
                    pos[1].h.i = obj->y.h.i - 16;
                    pos[2].h.i = obj->unk44->h.i;
                    func_80122EA8(pos);
                }
                obj->unk4 = 3;
                break;
            }
        }
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unkA = 2;
        obj->unk24 = D_8013A56C[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        box = D_8013854C[obj->unk3];
        obj->unk6C = *box++;
        obj->unk6E = *box++;
        obj->unk70 = *box++;
        obj->unk72 = *box++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk68 = obj->unk69 = obj->unk6A = obj->unk6B = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk34 = obj->y.h.i;
        obj->unk4++;
        switch (obj->unk3) {
        case 0:
            obj->unk7A = 2;
            break;
        case 1:
            obj->unk7A = -2;
            break;
        case 2:
            obj->unk7A = -1;
            obj->unk0 = 2;
            break;
        }
        break;
    case 1:
        obj->unkF = D_800A5398.unkF + obj->unk7A;
        if (!func_80022E44(obj)) break;
        if (!obj->unk5) {
            if (obj->unkC == 1) {
                s32 nearTarget;
                Obj *target = (Obj *)D_8009BCB0;

                if (!target) nearTarget = 0;
                else if ((u16)(obj->unk44->h.i - target->unk44->h.i + 45) > 90) nearTarget = 0;
                else if ((u16)(obj->y.h.i - target->y.h.i + 126) > 252) nearTarget = 0;
                else nearTarget = (u16)(obj->unk40->h.i - target->unk40->h.i + 16) <= 32;
                if (nearTarget) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                    goto dispatch;
                }
            }
            {
                s32 nearPlayer;
                s16 dy;

                if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                    nearPlayer = 0;
                } else {
                    dy = D_1F80016E - obj->y.h.i;
                    if (dy >= -31 || (u16)(dy + 172) > 172) nearPlayer = 0;
                    else nearPlayer = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
                }
                if (nearPlayer) {
                    if (!(D_8009BCEC & 2) && D_800A5398.unk0 == 1) {
                        obj->unk5 = 1;
                        obj->unk6 = 0;
                    }
                } else if (obj->unk68) {
                    obj->unk5 = 2;
                    obj->unk6 = 0;
                }
            }
        }
dispatch:
        switch (obj->unk5) {
        case 0: func_8012E4F8(obj); break;
        case 1: func_8012E6C4(obj); break;
        case 2: func_8012EE80(obj); break;
        case 3: func_8012F1DC(obj); break;
        case 4: func_8012F5E4(obj); break;
        }
        obj->unk68 = 0;
        obj->unk69 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

void func_8012E56C(Obj *);
void func_8012E6B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012E4F8(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_8012E56C(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_8012E6B0(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Slow and reverse the rotation, then accelerate in the opposite direction. */
void func_8012E56C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk80 = 128;
        obj->unk7C = 4;
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) obj->unk7E -= obj->unk80;
        else obj->unk7E += obj->unk80;
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) obj->unk7E += obj->unk80;
        else obj->unk7E -= obj->unk80;
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 >= 128) {
            obj->unk80 = 128;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void func_8012E6B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012E738(Obj *);
void func_8012EBA8(Obj *);
void func_8012ED24(Obj *);

/* Update the subtype-zero object and its two distinct child parts. */
void func_8012E6C4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_8012E738(obj);
        part = obj->unk94;
        func_8012EBA8(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_8012ED24(part);
        part->unk6 = obj->unk6;
    }
}

/* Stretch the jumping sprite and bounce again when the player is in range. */
void func_8012E738(Obj *obj) {
    X00Vertex *a = &VERTICES(obj)[0];
    X00Vertex *b = &VERTICES(obj)[1];
    X00Vertex *c = &VERTICES(obj)[2];
    X00Vertex *d = &VERTICES(obj)[3];
    s16 dy;
    s32 nearPlayer;

    switch (obj->unk6) {
    case 0:
        obj->unk82 = -2048;
        obj->unk7E = 128;
        obj->unk8C = 0;
        obj->unk69 = 0;
        obj->unk20 = 0;
        obj->unk22 = 0;
        a->x = -4;
        a->y = 0;
        a->z = 0;
        b->x = 4;
        b->y = 0;
        b->z = 0;
        c->x = -4;
        c->y = 32;
        c->z = 0;
        d->x = 4;
        d->y = 32;
        d->z = 0;
        obj->unkA = 4;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        if (obj->unk69 == 2) {
            obj->unk5 = 4;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        c->y -= obj->unk82 >> 9;
        d->y -= obj->unk82 >> 9;
        if (obj->unk82 >= 0) {
            obj->unk6 = 2;
            obj->unk20 = 0;
            obj->unk22 = 0;
            obj->unk82 = 0;
            obj->unk7E = 48;
            obj->unk24 = D_8013A56C[3];
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 6) & 255;
            if (++obj->unk22 >= 4) obj->unk2E = 3;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 6) & 255;
            if (--obj->unk22 < -3) obj->unk2E = 1;
            break;
        }
        break;
    case 2:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        if (obj->unk69 == 2) {
            obj->unk5 = 4;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        c->y -= obj->unk82 >> 10;
        d->y -= obj->unk82 >> 10;
        if (obj->unk82 >= 512) obj->unk24 = D_8013A56C[obj->unk3];
        if (obj->unk34 - obj->y.h.i < 25) obj->unk6 = 3;
        break;
    case 3:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        if (obj->unk69 == 2) {
            obj->unk5 = 4;
            obj->unk6 = 0;
            func_8001FFE8(44);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
            nearPlayer = 0;
        } else {
            dy = D_1F80016E - obj->y.h.i;
            if (dy >= -31 || (u16)(dy + 172) > 172) nearPlayer = 0;
            else nearPlayer = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
        }
        if (nearPlayer) {
            obj->unk82 = -1792;
            obj->unk7E = 128;
            obj->unk6 = 1;
            a->x = -4;
            a->y = 0;
            a->z = 0;
            b->x = 4;
            b->y = 0;
            b->z = 0;
            c->x = -4;
            c->y = 32;
            c->z = 0;
            d->x = 4;
            d->y = 32;
            d->z = 0;
        }
        if (obj->y.h.i >= obj->unk34) {
            Obj *part = obj->unk94;

            obj->unk6++;
            part->unk6A = 0;
            part = part->unk94;
            part->unk6A = 0;
        }
        break;
    case 4:
        obj->y.w = obj->unk34 << 16;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkA = 2;
        break;
    }
}

/* Follow the parent, rotate the first part and expand its bounds at rest. */
void func_8012EBA8(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        break;
    case 1:
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) obj->unk8C = (obj->unk8C + 6) & 255;
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 255;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) obj->unk8C = 0;
            else obj->unk8C = (obj->unk8C - 6) & 255;
        }
        break;
    case 3:
        if (obj->unk90->unk6 == 4) obj->unk6A = 0;
        break;
    case 4:
        obj->unk8C = 0;
        obj->unk70 = 32;
        obj->unk72 = 32;
        break;
    }
}

/* Rotate the second part and play a sound when it returns to zero. */
void func_8012ED24(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        break;
    case 1:
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) obj->unk8C = (obj->unk8C - 6) & 255;
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 255;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) obj->unk8C = 0;
            else obj->unk8C = (obj->unk8C + 6) & 255;
            if (!obj->unk8C) func_8001FFE8(44);
        }
        break;
    case 3:
        break;
    case 4:
        obj->unk8C = 0;
        break;
    }
}

void func_8012EEF4(Obj *);
void func_8012F1C8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012EE80(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_8012EEF4(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_8012F1C8(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Reverse the swing with smaller steps on successive turns. */
void func_8012EEF4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
#ifdef VERSION_JP
        obj->unk20 = 1;
#else
        obj->unk20 = 2;
#endif
        obj->unk6B = obj->unk68 & 1;
        if (obj->unk6B) {
            obj->unk80 = 160;
            obj->unk7C = -32;
            obj->unk6 = 1;
        } else {
            obj->unk80 = -160;
            obj->unk7C = 32;
            obj->unk6 = 2;
        }
        obj->unk68 = 0;
        break;
    case 1:
        if (obj->unk68) obj->unk6 = 0;
#ifdef VERSION_JP
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 < 0) {
                if (obj->unk6B) obj->unk20++;
                obj->unk80 = -160 / obj->unk20;
                obj->unk7C = 32 / obj->unk20;
                obj->unk8C = 0;
                obj->unk6 = 2;
            }
        }
        if (obj->unk20 >= 5) obj->unk6 = 3;
#else
        if (obj->unk20 < 8) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 < 0) {
                if (obj->unk6B) obj->unk20++;
                obj->unk80 = -160 / (obj->unk20 >> 1);
                obj->unk7C = 32 / (obj->unk20 >> 1);
                obj->unk8C = 0;
                obj->unk6 = 2;
            }
        }
        if (obj->unk20 >= 8) obj->unk6 = 3;
#endif
        break;
    case 2:
        if (obj->unk68) obj->unk6 = 0;
#ifdef VERSION_JP
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 > 0) {
                if (!obj->unk6B) obj->unk20++;
                obj->unk80 = 160 / obj->unk20;
                obj->unk7C = -32 / obj->unk20;
                obj->unk8C = 0;
                obj->unk6 = 1;
            }
        }
        if (obj->unk20 >= 5) obj->unk6 = 3;
#else
        if (obj->unk20 < 8) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 > 0) {
                if (!obj->unk6B) obj->unk20++;
                obj->unk80 = 160 / (obj->unk20 >> 1);
                obj->unk7C = -32 / (obj->unk20 >> 1);
                obj->unk8C = 0;
                obj->unk6 = 1;
            }
        }
        if (obj->unk20 >= 8) obj->unk6 = 3;
#endif
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void func_8012F1C8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012F250(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F1DC(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_8012F250(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_8012F250(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Swing the player and object together before lowering the object to its start height. */
void func_8012F250(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk88 = 0;
            break;
        case 1:
            obj->unk88 = 16;
            D_800A53AA = obj->unk40->h.i;
            D_800A53AE = *(s16 *)((u8 *)obj + 0x16) - 10;
            break;
        case 2:
            obj->unk88 = -16;
            break;
        }
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk6B = *(u8 *)&D_800A53C6 & 1;
        /* Scalar stores preserve ordering against the facing read. */
        *(s16 *)((u8 *)obj + 0x80) = 1024;
        *(s16 *)((u8 *)obj + 0x7C) = 64;
        obj->unk6++;
        obj->unk22 = 0;
        obj->unk7E = 0;
        obj->unk20 = 1 - obj->unk6B;
        break;
    case 1:
        /* Keep the speed tests after the player rotation stores. */
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) obj->unk7E -= obj->unk80;
        else obj->unk7E += obj->unk80;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->unk7E >> 8) + obj->unk88) & 255;
        D_800A5424 = obj->unk8C;
        if (*(s16 *)((u8 *)obj + 0x80) <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
            if (obj->unk20) obj->unk22++;
        }
        if (obj->unk22 >= 3) obj->unk6 = 3;
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) obj->unk7E += obj->unk80;
        else obj->unk7E -= obj->unk80;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->unk7E >> 8) + obj->unk88) & 255;
        D_800A5424 = obj->unk8C;
        if (*(s16 *)((u8 *)obj + 0x80) >= 1024) {
            obj->unk80 = 1024;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
            if (!obj->unk20) obj->unk22++;
        }
        if (obj->unk22 >= 3) obj->unk6 = 3;
        break;
    case 3:
        if (!D_8009BCD8) {
            u8 *phase;

            obj->unk6 = 6;
            phase = &D_800A539E;
            (*phase)++;
            break;
        }
        if (obj->unk3 == 1) {
            u8 *phase = &D_800A539E;

            (*phase)++;
            D_800A53C6 = 1 - obj->unk6B;
        }
        obj->unk6++;
        break;
    case 4:
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_8013A56C[0];
            obj->unk8C = 0;
            obj->unkA = 2;
            break;
        case 1:
            obj->unk8C = 0;
            obj->unk6A = 0;
            obj->unk70 = 32;
            obj->unk72 = 32;
            break;
        case 2:
            obj->unk8C = 0;
            break;
        }
        obj->unk6++;
        break;
    case 5:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->unk34) {
            obj->y.w = obj->unk34 << 16;
            obj->unk5 = 0;
            obj->unk6 = 0;
            if (obj->unk3 != 2) obj->unk0 = 1;
        }
        break;
    case 6:
        break;
    }
}

void func_8012F658(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F5E4(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_8012F658(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_8012F658(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Swing the linked parts, lower them, then rotate the side parts and release. */
void func_8012F658(Obj *obj) {
    Fix32 pos[3];
    u8 phase;
    void *anim;
    /* Keep the direction in a0 and the phase in v1 through the setup stores. */
    register u8 direction asm("a0");

    switch (obj->unk6) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk88 = 0;
            D_8009C3E3 = 1;
            break;
        case 1:
            /* Reset the base angle before loading the target. */
            *(s32 *)((u8 *)obj + 0x88) = 0;
            ((Obj *)D_8009BCB0)->unk4 = 3;
            break;
        case 2:
            obj->unk88 = 0;
            break;
        }
        /* Preserve the phase read before clearing and reloading the direction. */
        phase = *(volatile u8 *)&obj->unk6;
        obj->unk6B = 0;
        direction = *(volatile u8 *)&obj->unk6B;
        *(s16 *)((u8 *)obj + 0x80) = 1024;
        *(s16 *)((u8 *)obj + 0x7C) = 64;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk22 = 0;
        obj->unk7E = 0;
        phase++;
        obj->unk20 = 1 - direction;
        obj->unk6 = phase;
        break;
    case 1:
        /* Keep the speed tests after the rotation stores. */
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) obj->unk7E -= obj->unk80;
        else obj->unk7E += obj->unk80;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->unk7E >> 8) + obj->unk88) & 255;
        if (*(s16 *)((u8 *)obj + 0x80) <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
            if (obj->unk20) obj->unk22++;
        }
        if (obj->unk22 >= 3) obj->unk6 = 3;
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) obj->unk7E += obj->unk80;
        else obj->unk7E -= obj->unk80;
        *(s32 *)((u8 *)obj + 0x8C) = ((obj->unk7E >> 8) + obj->unk88) & 255;
        if (*(s16 *)((u8 *)obj + 0x80) >= 1024) {
            obj->unk80 = 1024;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
            if (!obj->unk20) obj->unk22++;
        }
        if (obj->unk22 >= 3) obj->unk6 = 3;
        break;
    case 3:
        switch (obj->unk3) {
        case 0:
            anim = D_8013A56C[0];
            obj->unk8C = 0;
            obj->unkA = 2;
            obj->unk24 = anim;
            break;
        case 1:
            obj->unk8C = 0;
            obj->unk6A = 0;
            obj->unk70 = 32;
            obj->unk72 = 32;
            break;
        case 2:
            obj->unk8C = 0;
            break;
        }
        obj->unk6++;
        break;
    case 4:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->unk34 - 8) {
            obj->y.w = (obj->unk34 - 8) << 16;
            obj->unk20 = 20;
            obj->unk6++;
            if (obj->unk3 == 1) {
                pos[0].h.i = obj->unk40->h.i;
                pos[1].h.i = obj->y.h.i - 16;
                pos[2].h.i = obj->unk44->h.i;
                func_80122EA8(pos);
            }
        }
        break;
    case 5:
        switch (obj->unk3) {
        case 0:
            if (--obj->unk20 == -1) obj->unk4 = 3;
            break;
        case 1:
            obj->unk8C = (obj->unk8C + 4) & 255;
            if (--obj->unk20 == -1) obj->unk4 = 3;
            break;
        case 2:
            obj->unk8C = (obj->unk8C - 4) & 255;
            if (--obj->unk20 == -1) obj->unk4 = 3;
            break;
        }
        break;
    }
}

/* Clear a VRAM slot and upload the selected texture and palette. */
void func_8012FA34(s16 index, s32 slot) {
    TileRect rect;

    rect.x = 448 + slot * 32;
    rect.y = 160;
    rect.w = 32;
    rect.h = 96;
    ClearImage(&rect, 0, 0, 0);
    func_8003A614(D_1F800350, index, D_800D7188, 0xA001C0);
    func_80017498(D_800D7188, (s16)(449 + slot * 32), 160, 224, 496);
}

extern void *D_8013A078;
extern u16 D_80138584[];

/* Choose the next action when the animation timer expires. */
void func_8012FAE4(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = D_8013A078;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk20 == 0) {
            s32 dx;
            s32 dy;
            u16 action = D_80138584[func_80022570() & 15];

            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        }
        break;
    }
    func_80022A50(obj);
}

extern void *D_8013A090, *D_8013A094;

/* Repeat animation six three times before choosing an action. */
void func_8012FC1C(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 138;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 6;
            obj->unk24 = D_8013A090;
            func_800229FC(obj);
            obj->unk22 = 46;
        }
        if (--obj->unk20 == 0) {
            s32 dx;
            s32 dy;
            u16 action = D_80138584[func_80022570() & 15];

            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        }
        break;
    }
    func_80022A50(obj);
}

/* Repeat animation seven with an optional sound at each restart. */
void func_8012FD7C(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 138;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 7;
            obj->unk24 = D_8013A094;
            func_800229FC(obj);
            if (*(u16 *)((u8 *)obj + 0xCA)) func_8001FFE8(19);
            obj->unk22 = 46;
        }
        if (--obj->unk20 == 0) {
            s32 dx;
            s32 dy;
            u16 action = D_80138584[func_80022570() & 15];

            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        }
        break;
    }
    func_80022A50(obj);
}

extern void *D_8013A080, *D_8013A0A4, *D_8013A0B4;
extern s16 *D_80138578[], D_801385A4[];
extern u8 D_800771FC[];

typedef struct { Fix32 x, y, z; } X00Position;

#define FLAP_TIMER(obj) (*(u16 *)&(obj)->padBC[0])
#define START_X(obj) (*(s16 *)&(obj)->unkBE)
#define START_Y(obj) (*(u16 *)&(obj)->padBF[1])
#define FLAP_DIR(obj) (*(u16 *)&(obj)->padC8[0])
#define AUDIBLE(obj) (*(u16 *)&(obj)->padC8[2])

/* Patrol, check for the player and fly back to the starting position. */
void func_8012FEF4(Obj *obj) {
    SVec2 from, to;
    s16 dx, step;
    s16 *limits;
    s32 angle, next, dz;

    switch (obj->unk7) {
    case 0:
        if (obj->unkB4) {
            *(volatile s16 *)&obj->unk22 = 240;
            FLAP_TIMER(obj) = 1;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            /* Share the state write with the transition out of case 6. */
            next = 4;
            goto advance;
        } else {
            *(volatile s16 *)&obj->unk22 = 56;
            *(volatile u16 *)&obj->unkB4 = 1;
            FLAP_TIMER(obj) = 1;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk28 = D_800771FC;
            obj->unk7++;
        }
        break;
    case 1:
        if (--obj->unk22 == 0) {
            obj->unk82 = obj->unk80 = 0;
            FLAP_TIMER(obj) = 1;
            obj->unk7++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        break;
    case 2:
        obj->y.w += obj->unk82 << 8;
        obj->unk82 -= 16;
        if (obj->unk82 <= -512 || func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i - 24)) {
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            FLAP_TIMER(obj) = 1;
            FLAP_DIR(obj) = 0;
            obj->unk7++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        break;
    case 3:
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += 16;
        if (obj->unk82 >= 0 || func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i - 24)) {
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            FLAP_TIMER(obj) = 1;
            FLAP_DIR(obj) = 0;
            obj->unk22 = 240;
            obj->unk7++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        break;
    case 4:
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            FLAP_DIR(obj) ^= 1;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        if (--obj->unk22 == 0) {
            *(volatile s16 *)&obj->unk20 = 240;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk7 = 9;
        }
        if (obj->unk22 == 180 || obj->unk22 == 60) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->unk44->h.i != D_800A53DC[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (random = func_80022570() & 15) < 12) {
                    close = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (random = func_80022570() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->unk5 = 1;
                obj->unk7 = obj->unk6 = 0;
            } else {
                *(X00Position *)&obj->unk30 = *(X00Position *)&obj->x;
                switch (D_801385A4[func_80022570() & 15]) {
                case 0: obj->unk2E = 1; break;
                case 1: obj->unk2E = 0; break;
                case 2:
                default: goto animate;
                }
                *(volatile u16 *)&obj->unkBA = ((func_80022570() & 1) << 5) + 32;
                FLAP_TIMER(obj) = 56;
                *(void *volatile *)&obj->unk28 = D_8007722C;
                *(u16 *)&obj->unkAC = 11;
                obj->unk24 = D_8013A0A4;
                func_800229FC(obj);
                obj->unk22 = 180;
                obj->unk7++;
            }
        }
        break;
    case 5:
        step = obj->unk2E ? -32 : 32;
        dx = ((obj->unk40->w - obj->unk30) >> 16) + obj->unkBA;
        if (--obj->unk22 == 0 || (u16)dx > obj->unkBA * 2 ||
            func_80044620((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i + 24)) {
            *(volatile s16 *)&obj->unk22 = 60;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk7++;
        } else {
            limits = D_80138578[obj->unk3];
            if (obj->unk40->h.i < limits[0] || obj->unk40->h.i > limits[1]) {
                *(u16 *)&obj->unkAC = 2;
                obj->unk24 = D_8013A080;
                func_800229FC(obj);
                obj->unk7 = 9;
            }
        }
        func_80022618(obj, obj->unk2E);
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        break;
    case 6:
        if (--obj->unk22 == 0) {
            *(volatile s16 *)&obj->unk22 = 168;
            FLAP_TIMER(obj) = 1;
            *(void *volatile *)&obj->unk28 = D_800772A4;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_8013A0B4;
            func_800229FC(obj);
            FLAP_DIR(obj) = 0;
            next = obj->unk7 + 1;
advance:
            obj->unk7 = next;
        }
        break;
    case 7:
        if (--obj->unk22 == 0) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->unk44->h.i != D_800A53DC[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (random = func_80022570() & 15) < 12) {
                    close = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (random = func_80022570() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->unk5 = 1;
                obj->unk7 = obj->unk6 = 0;
            } else {
                *(void *volatile *)&obj->unk28 = D_8007722C;
                *(volatile u16 *)&obj->unk2E = obj->unk2E ^ 1;
                *(u16 *)&obj->unkAC = 11;
                obj->unk24 = D_8013A0A4;
                func_800229FC(obj);
                obj->unk7++;
            }
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            FLAP_DIR(obj) ^= 1;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_8013A0B4;
            func_800229FC(obj);
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        func_800225F0(obj, FLAP_DIR(obj));
        break;
    case 8:
        step = obj->unk2E ? -32 : 32;
        dx = ((obj->x.w - obj->unk30) >> 16) + 4;
        if ((u16)dx < 8 || func_80044620((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i + 24)) {
            *(volatile s16 *)&obj->unk22 = 60;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk7++;
        }
        func_80022618(obj, obj->unk2E);
        break;
    case 9:
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = START_X(obj);
        to.y = START_Y(obj) - 56;
        if (from.x > to.x) obj->unk2E = 1;
        else obj->unk2E = 0;
        angle = (func_8002331C(from, to) + 256) & 248;
        obj->unk40->w += func_8002296C(angle, 512) << 8;
        obj->y.w += func_8002293C(angle, 512) << 8;
        dz = (s16)(obj->unk44->h.i % 90);

        if (dz >= 80) obj->unk44->h.i += 90 - dz;
        if (dz <= 10) obj->unk44->h.i -= dz;
        step = START_X(obj) - obj->unk40->h.i + 4;
        if ((u16)step < 8) {
            obj->unk40->h.i = START_X(obj);
            obj->unk20 = 180;
            obj->unk7++;
        }
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        break;
    case 10:
        obj->y.w += ((START_Y(obj) << 16) - obj->y.w) >> 5;
        dz = (s16)(obj->unk44->h.i % 90);

        if (dz >= 80) obj->unk44->h.i += 90 - dz;
        if (dz <= 10) obj->unk44->h.i -= dz;
        if (--FLAP_TIMER(obj) == 0) {
            FLAP_TIMER(obj) = 56;
            if (AUDIBLE(obj)) func_8001FFE8(18);
        }
        if ((u16)(START_Y(obj) - obj->y.h.i + 4) < 8) {
            s32 dx, dy;
            u16 action;

            obj->unkB4 = 0;
            action = D_80138584[func_80022570() & 15];

            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        } else if (--obj->unk20 == 0) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        }
        break;
    default:
        return;
    }
animate:
    func_80022A50(obj);
}

#undef FLAP_TIMER
#undef START_X
#undef START_Y
#undef FLAP_DIR
#undef AUDIBLE

extern void *D_8013A0AC;

/* Repeat animation thirteen and choose the next action based on player distance. */
void func_80130B28(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 168;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 13;
            obj->unk24 = D_8013A0AC;
            func_800229FC(obj);
            obj->unk22 = 84;
        }
        if (--obj->unk20 == 0) {
            s32 selected;
            /* The halfword keeps random rolls separate from the final height test. */
            s16 close;
            s32 dy, random;

            if (obj->unk44->h.i != D_800A53DC[1]) {
                selected = 0;
            } else {
                close = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (random = func_80022570() & 15) < 12) {
                    close = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (random = func_80022570() & 15) < 6) {
                    close = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                selected = close == 1 && (u16)dy < 248;
            }
            if (selected) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
                u16 action = D_80138584[func_80022570() & 15];
                obj->unk7 = 0;
                obj->unk6 = action;
            }
        }
        break;
    }
    func_80022A50(obj);
}

extern void *D_8013A0B8, *D_8013A0C0, *D_8013A0C4;
extern u16 D_801385C4[];

/* Dive toward the player, carry them after contact, then release and rise. */
void func_80130D14(Obj *obj) {
    SVec2 from, to;
    s16 *limits;
    Obj *player;
    s16 dx;

    switch (obj->unk7) {
    case 0:
        if (obj->unk40->h.i >= D_800A53D8[1]) obj->unk2E = 1;
        else obj->unk2E = 0;
        *(u16 *)&obj->padC8[0] = obj->unk2E;
        *(volatile s16 *)&obj->unk22 = 56;
        *(u16 *)&obj->unkAC = 16;
        obj->unk24 = D_8013A0B8;
        func_800229FC(obj);
        if (*(u16 *)&obj->padC8[2]) func_8001FFE8(19);
        obj->unk7++;
        break;
    case 1:
        if (--obj->unk22 == 0) {
            *(volatile s16 *)&obj->unk82 = -1024;
            *(volatile s16 *)&obj->unk22 = 56;
            *(volatile s16 *)&obj->unk80 = 0;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk7++;
        }
        break;
    case 2:
        if (obj->unk82 >= 0) {
            obj->unk22 = 30;
            obj->unk7++;
        }
        obj->unk82 += 32;
        obj->y.w += obj->unk82 << 8;
        break;
    case 3:
        if (--obj->unk22 == 0) {
            from.x = obj->unk40->h.i;
            from.y = obj->y.h.i;
            to.x = D_800A53D8[1];
            to.y = D_800A53AE;
            *(u16 *)&obj->unkCC = func_8002331C(from, to) + 256;
            obj->unkB6 = 0;
            obj->unk22 = 120;
            obj->unk6A = 1;
            obj->unk7++;
        }
        break;
    case 4:
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = D_800A53D8[1];
        to.y = D_800A53AE;
        *(u16 *)&obj->unkCC = func_8002331C(from, to) + 256;
        obj->unk40->w += func_8002296C(*(u16 *)&obj->unkCC & 248, obj->unkB6) << 8;
        obj->y.w += func_8002293C(*(u16 *)&obj->unkCC & 248, obj->unkB6) << 8;
        if (obj->unkB6 < 1024) obj->unkB6 += 32;
        if (obj->unk6A == 2) {
            *(u16 *)&obj->unkAC = 18;
            obj->unk24 = D_8013A0C0;
            func_800229FC(obj);
            obj->y.h.i -= 8;
            obj->unk22 = D_801385C4[func_80022570() & 15];
            func_8001FFE8(20);
            obj->unk7++;
        } else if (--obj->unk22 == 0) {
            obj->unk6A = 0;
            *(u16 *)&obj->unkAC = 2;
            obj->unk24 = D_8013A080;
            func_800229FC(obj);
            obj->unk82 = -1024;
            obj->unk20 = 30;
            obj->unk7 = 11;
        } else {
            s32 blocked;

            if (func_80044620((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i + 24) ||
                func_80044620((u8 *)obj, obj->unk40->h.i - 32, obj->y.h.i + 24)) blocked = 1;
            else blocked = 0;
            if (blocked) {
                obj->unk6A = 0;
                *(u16 *)&obj->unkAC = 2;
                obj->unk24 = D_8013A080;
                func_800229FC(obj);
                obj->unk82 = -1024;
                obj->unk20 = 30;
                obj->unk7 = 11;
            } else {
                limits = D_80138578[obj->unk3];
                if (obj->unk40->h.i < limits[0] || obj->unk40->h.i > limits[1]) {
                    obj->unk6A = 0;
                    *(u16 *)&obj->unkAC = 2;
                    obj->unk24 = D_8013A080;
                    func_800229FC(obj);
                    obj->unk82 = -1024;
                    obj->unk20 = 30;
                    obj->unk7 = 9;
                }
            }
        }
        break;
    case 5:
        if (--obj->unk22 == 0) {
            obj->unk7C = 0;
            obj->unk7E = -256;
            obj->unk22 = 96;
            obj->unk7 = 6;
        } else {
            dx = obj->unk40->h.i - D_800A53D8[1];
            if (dx) {
                if (dx < 0) D_800A53D8[1]--;
                else D_800A53D8[1]++;
            }
        }
        break;
    case 6:
        func_800228D8(obj);
        player = &D_800A5398;
        D_800A53D8[1] = obj->unk40->h.i;
        D_800A53AE = obj->y.h.i + 40;
        if (D_800A539F == 1) {
            obj->unk6A = 0;
            player->unk0 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            *(u16 *)&obj->unkAC = 19;
            obj->unk24 = D_8013A0C4;
            func_800229FC(obj);
            obj->unk7 = 8;
        } else if (--obj->unk22 == 0) {
            obj->unk6A = 0;
            player->unk0 = 2;
            D_800A53C6 = 2;
            D_800A5416 = 0;
            D_800A539C = 2;
            D_800A539D = 0;
            D_800A539E = 1;
            func_800505B0((u8 *)player, 1);
            *(u16 *)&obj->unkAC = 19;
            obj->unk24 = D_8013A0C4;
            func_800229FC(obj);
            obj->unk7 = 8;
        }
        break;
    case 8:
        obj->unk82 = -1024;
        obj->unk20 = 30;
        obj->unk7++;
        /* fall through */
    case 9:
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == 0) {
            obj->unk0 = 1;
            obj->unk20 = 30;
            obj->unk7++;
        }
        break;
    case 10:
        if (--obj->unk20 == 0) {
            obj->unk6 = 3;
            obj->unk5 = 0;
            obj->unk7 = 0;
            obj->unkB4 = 1;
        }
        break;
    case 11:
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == 0) {
            obj->unk20 = 30;
            obj->unk7 = 10;
        }
        break;
    }
    func_80022A50(obj);
}

extern void *D_8013A088, *D_8013A08C;

/* Initialize the bounds or reset the animation for the current action. */
void func_801313EC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 0;
        obj->unk72 = 20;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        func_80029734(0, 6);
        obj->unk6++;
        break;
    case 3:
        *(u16 *)&obj->unkAC = 4;
        obj->unk24 = D_8013A088;
        func_800229FC(obj);
        break;
    case 2:
    case 4:
    case 7:
        *(u16 *)&obj->unkAC = 5;
        obj->unk24 = D_8013A08C;
        func_800229FC(obj);
        break;
    }
}

extern void *D_8013A084;

/* Dispatch flight and hit reactions, alternating texture buffers on each new frame. */
void func_801314B8(Obj *obj) {
    s16 step;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 10;
        obj->unk72 = 30;
        obj->unk0 = 1;
        obj->unk1E = 7;
        obj->unkD = 1;
        *(volatile s16 *)&obj->unk8 = GetClut(224, 496);
        obj->unkA = 6;
        *(volatile s32 *)&obj->unk84 = 0;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(u16 *)&obj->unkAC = 2;
        obj->unk24 = D_8013A080;
        func_800229FC(obj);
        obj->unk3C = D_1F8002DC[0];
        obj->unk28 = D_800771FC;
        obj->unk20 = 1;
        obj->unkF = -9;
        obj->unkC4 = -1;
        obj->unk4++;
        obj->unk6A = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
        obj->unkB4 = 0;
        *(u16 *)&obj->unkC6 = 0;
        *(u16 *)&obj->padC8[2] = 0;
        *(s16 *)&obj->unkBE = obj->unk40->h.i;
        *(s16 *)&obj->padBF[1] = obj->y.h.i;
        *(s16 *)&obj->padBF[3] = obj->unk44->h.i;
        obj->unk64 = 4096;
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                switch (obj->unk6) {
                case 0: func_8012FAE4(obj); break;
                case 1: func_8012FC1C(obj); break;
                case 2: func_8012FD7C(obj); break;
                case 3: func_8012FEF4(obj); break;
                case 4: func_80130B28(obj); break;
                }
                break;
            case 1:
                func_80130D14(obj);
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->unkD2 = obj->unk40->h.i;
            obj->pad9F[0] = 15;
        } else {
            s32 random = func_80022570() & 3;

            obj->unk40->h.i = (s16)(obj->unkD2 - 2) + random;
            if (--obj->pad9F[0] == 0) {
                obj->unk9E = 0;
                obj->unk40->h.i = obj->unkD2;
            }
        }
        if (func_80022E44(obj)) *(u16 *)&obj->padC8[2] = 1;
        else *(u16 *)&obj->padC8[2] = 0;
        if (D_800A53DC[1] >= obj->unk44->h.i) obj->unk8 = GetClut(224, 496);
        else obj->unk8 = GetClut(224, 497);
        break;
    case 2:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        switch (obj->unk5) {
        case 0:
            switch (obj->unk6) {
            case 0:
                *(volatile s16 *)&obj->unk20 = 120;
                *(volatile s16 *)&obj->unk22 = 1;
                *(u16 *)&obj->unkAC = 3;
                obj->unk24 = D_8013A084;
                func_800229FC(obj);
                obj->unk28 = D_800772B0;
                obj->unk6++;
                break;
            case 1:
                if (--obj->unk20 == 0) {
                    *(u16 *)&obj->unkAC = 2;
                    obj->unk24 = D_8013A080;
                    func_800229FC(obj);
                    obj->unk6++;
                }
#ifdef VERSION_JP
                step = obj->unk2E ? -32 : 32;
#else
                step = obj->unk2E ? -8 : 8;
#endif
                if (!func_80044620((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i + 24)) {
                    func_800225B0(obj, 0);
                    obj->unk22++;
                }
                break;
            case 2:
                if (obj->unkB4) {
                    if (--obj->unk22 == 0) {
                        obj->unk0 = 1;
                        obj->unk4 = 1;
                        obj->unk5 = 0;
                        obj->unk6 = 3;
                        obj->unk7 = 0;
                    }
                    func_800225B0(obj, 1);
                } else if (--obj->unk22 == 0) {
                    obj->unk0 = 1;
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    obj->unk7 = 0;
                }
                break;
            }
            if (func_80022E44(obj)) {
                func_80022A50(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 1:
            func_801313EC(obj);
            if (func_80022E44(obj)) {
                func_80022A50(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                obj->unkB = 1;
                obj->unkF = 4;
                *(volatile s16 *)&obj->unk82 = -1024;
                *(u32 *)&obj->unk28 = (u32)D_800771FC;
                obj->unk6++;
                *(u16 *)&obj->unkAC = 5;
                obj->unk24 = D_8013A08C;
                func_800229FC(obj);
                break;
            case 1:
                func_80022618(obj, 1 - obj->unk2E);
                obj->unk82 += 64;
                if (obj->unk82 > 1024) obj->unk82 = 1024;
                obj->y.w += obj->unk82 << 8;
                break;
            }
            if (obj->unk2E & 1) obj->unk8C = (obj->unk8C + 20) & 255;
            else obj->unk8C = (obj->unk8C - 20) & 255;
            if (!func_80022E44(obj)) obj->unk4 = 3;
            func_80022A50(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
    if (*(u16 *)&obj->padC8[2] == 1 && obj->unkC4 != *(u16 *)obj->unk24) {
        obj->unkC4 = *(u16 *)obj->unk24;
        *(u16 *)&obj->unkC6 ^= 1;
        {
            s16 index = obj->unkC4;
            s32 slot = *(u16 *)&obj->unkC6;
            TileRect rect;
            /* Keep the decode destination in the third argument register.
               GCC otherwise saves its address across the call. */
            register u8 *pixels asm("a2");

            rect.x = 448 + slot * 32;
            rect.y = 160;
            rect.w = 32;
            rect.h = 96;
            ClearImage(&rect, 0, 0, 0);
            pixels = D_800D7188;
            func_8003A614(D_1F800350, index, pixels, 0xA001C0);
            func_80017498(D_800D7188, (s16)(449 + slot * 32), 160, 224, 496);
        }
    }
}

extern void *D_8013A594[];
extern void (*D_80138624[])(Obj *);
extern X00Vertex D_80138630[][4];

/* Initialize a four-vertex sprite and restore its shape after contact. */
void func_80131BF8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk6C = 32;
        obj->unk6E = 64;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk0 = 1;
        if (!obj->unkC) obj->unk0 = 2;
        obj->unk1E = 15;
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 486);
        obj->unk24 = D_8013A594[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unk69 = 0;
        obj->unk6B = 0;
        obj->unk5 = 0;
        obj->unk4++;
        VERTICES(obj)[0] = D_80138630[obj->unkC][0];
        VERTICES(obj)[1] = D_80138630[obj->unkC][1];
        VERTICES(obj)[2] = D_80138630[obj->unkC][2];
        VERTICES(obj)[3] = D_80138630[obj->unkC][3];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            D_80138624[obj->unk3](obj);
        } else if (obj->unk5) {
            VERTICES(obj)[0] = D_80138630[obj->unkC][0];
            VERTICES(obj)[1] = D_80138630[obj->unkC][1];
            VERTICES(obj)[2] = D_80138630[obj->unkC][2];
            VERTICES(obj)[3] = D_80138630[obj->unkC][3];
            obj->unk5 = 0;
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

/* Return immediately. */
void func_80131EF4(void) {
}

/* Shift the linked vertices on contact and restore them over time. */
void func_80131EFC(Obj *obj) {
    /* Block-local links keep the timer calculation in its original register. */
    switch (obj->unk5) {
    case 0:
        if (obj->unk69) {
            obj->unk6B = obj->unk69;
            obj->unk20 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        if (!obj->unk69) {
            obj->unk5++;
        } else if (obj->unk20 < 32) {
            Obj *child, *parent;

            obj->unk20 += 4;
            child = obj->unk94;
            parent = obj->unk90;
            if (obj->unk69 == 2) {
                VERTICES(parent)[2].y++;
                VERTICES(obj)[0].y++;
                VERTICES(obj)[2].y++;
                VERTICES(child)[0].y++;
                VERTICES(child)[2].y++;
            } else if (obj->unk69 == 3) {
                VERTICES(parent)[3].y++;
                VERTICES(obj)[1].y++;
                VERTICES(obj)[3].y++;
                VERTICES(child)[1].y++;
                VERTICES(child)[3].y++;
            }
        }
        break;
    case 2:
        obj->unk5++;
        break;
    case 3:
        if (obj->unk20) {
            Obj *child, *parent;

            if (--obj->unk20 & 3) break;
            child = obj->unk94;
            parent = obj->unk90;
            if (obj->unk6B == 2) {
                VERTICES(parent)[2].y--;
                VERTICES(obj)[0].y--;
                VERTICES(obj)[2].y--;
                VERTICES(child)[0].y--;
                VERTICES(child)[2].y--;
            } else if (obj->unk6B == 3) {
                VERTICES(parent)[3].y--;
                VERTICES(obj)[1].y--;
                VERTICES(obj)[3].y--;
                VERTICES(child)[1].y--;
                VERTICES(child)[3].y--;
            }
        } else {
            obj->unk5 = 0;
        }
        break;
    }
}

/* Shift vertices like the linked part, omitting the child. */
void func_80132114(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk69) {
            obj->unk6B = obj->unk69;
            obj->unk20 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        if (!obj->unk69) {
            obj->unk5++;
        } else if (obj->unk20 < 32) {
            Obj *parent;

            obj->unk20 += 4;
            parent = obj->unk90;
            if (obj->unk69 == 2) {
                VERTICES(parent)[2].y++;
                VERTICES(obj)[0].y++;
                VERTICES(obj)[2].y++;
            } else if (obj->unk69 == 3) {
                VERTICES(parent)[3].y++;
                VERTICES(obj)[1].y++;
                VERTICES(obj)[3].y++;
            }
        }
        break;
    case 2:
        obj->unk5++;
        break;
    case 3:
        if (obj->unk20) {
            Obj *parent;

            if (--obj->unk20 & 3) break;
            parent = obj->unk90;
            if (obj->unk6B == 2) {
                VERTICES(parent)[2].y--;
                VERTICES(obj)[0].y--;
                VERTICES(obj)[2].y--;
            } else if (obj->unk6B == 3) {
                VERTICES(parent)[3].y--;
                VERTICES(obj)[1].y--;
                VERTICES(obj)[3].y--;
            }
        } else {
            obj->unk5 = 0;
        }
        break;
    }
}

extern void *D_8013A4C4[], *D_8013A4C8, *D_8013A4D4;

/* Face the player, wait or hop, and release past the area-zero boundary. */
void func_801322C4(Obj *obj) {
    s16 near;
    s16 x;
    s32 origin;
    /* Copy each branch result before extending the probe coordinate into a1. */
    register s16 side asm("v0");
    /* Keep the proximity test in v1 alongside the timer decrement. */
    register s32 close asm("v1");

    near = (u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128;
    switch (obj->unk6) {
    case 0:
        obj->unk2E = obj->unk40->h.i < D_800A53D8[1];
        if (func_80022570() & 1) {
            obj->unk24 = D_8013A4D4;
            func_80022A24(obj, 1);
            obj->unk28 = D_80077214;
            obj->unk7E = -512;
            obj->unk6 = 2;
        } else {
            obj->unk24 = D_8013A4C8;
            func_800229FC(obj);
            obj->unk20 = 64 >> (near * 5);
            obj->unk6 = 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        close = near;
        if (!--obj->unk20 || close) obj->unk6 = 0;
        break;
    case 2:
        func_80022A50(obj);
        origin = obj->unk40->h.i;
        if (obj->unk2E & 1) {
            side = origin - 8;
            x = side;
        } else {
            side = origin + 8;
            x = side;
        }
        if (!func_80043AB0((u8 *)obj, x, obj->y.h.i, 0)) func_80022684(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk24 = D_8013A4D4;
            func_80022A24(obj, 4);
            obj->unk6 = 3;
        }
        goto boundary;
    case 3:
        origin = obj->unk40->h.i;
        if (obj->unk2E & 1) {
            side = origin - 8;
            x = side;
        } else {
            side = origin + 8;
            x = side;
        }
        if (!func_80043AB0((u8 *)obj, x, obj->y.h.i, 0)) func_80022684(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
            obj->unk24 = D_8013A4C4[0];
            func_800229FC(obj);
            obj->unk6 = 0;
        }
boundary:
        if (!obj->unk68 && obj->unk40->h.i >= 1183) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}
