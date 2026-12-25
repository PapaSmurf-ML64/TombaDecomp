#include "common.h"

extern u8 D_8009C124;

typedef struct {
    s16 flags;
    u16 unk2;
    u16 animation;
    s16 unk6, unk8, unkA, unkC;
    u16 unkE;
    s16 unk10;
    s16 x, y, z;
    s16 subtype, variant;
} X17Spawn;

extern X17Spawn *D_80118D50;

/* Spawn the actor list and apply the release flags to linked actors. */
void func_80117C5C(Obj *parent) {
    X17Spawn *list = D_80118D50;
    X17Spawn *entry;
    Obj *obj;
    s16 i;
    u8 *flags;
    s32 active;

    i = 0;
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    active = 1;
    flags = &D_8009C1A9;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj != NULL) {
                obj->type = 0x1A;
                obj->active = active;
                obj->unkA = 0x10;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj != NULL) {
                obj->active = 3;
                obj->type = 0x32;
                obj->unkA = 0;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->animation;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unkE;
                obj->animIndex = entry->unk6;
                obj->animStartFrame = entry->unk8;
                obj->unk78 = entry->unkA;
                obj->unk7A = entry->unkC;
                obj->parent = parent;
                if (obj->unkBA == active) {
                    if (flags[0] != obj->unkBA) {
                        obj->state = 2;
                    }
                    if (flags[0x1A0]) {
                        obj->state = 2;
                    }
                }
            }
        }
    }
}

/* Clear byte 0x1E of D_8009B698 when the player value is in range. */
void func_80117E80(void) {
    if ((u32)((u16)D_800A53D8[1] - 0x100) < 0x90 && D_8009C33E == 0) {
        D_8009B698[0x1E] = 0;
    }
}

/* Set the object's state to 3. */
void func_80117ED0(Obj *obj) {
    obj->state = 3;
}

/* Initialize the object, apply its range check, advance or release it. */
void func_80117EDC(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80117C5C(obj);
        obj->state++;
        break;
    case 1:
        if ((u32)((u16)D_800A53D8[1] - 0x100) < 0x90 && D_8009C33E == 0) {
            D_8009B698[0x1E] = 0;
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern X17Spawn *D_80118DA8;

/* Spawn each list entry, registering type-0x32 actors in the script slots. */
void func_80117FBC(Obj *parent) {
    X17Spawn *list = D_80118DA8;
    X17Spawn *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj != NULL) {
                obj->type = 0x1A;
                obj->active = 1;
                obj->unkA = 0x10;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj != NULL) {
                obj->active = 3;
                obj->type = 0x32;
                obj->unkA = 0;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->animation;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unkE;
                obj->animIndex = entry->unk6;
                obj->animStartFrame = entry->unk8;
                obj->unk78 = entry->unkA;
                obj->unk7A = entry->unkC;
                D_8009E640[i] = obj;
                /* Keep the parent store ahead of the position override check. */
                *(Obj *volatile *)&obj->parent = parent;
                if (D_8009C1A2) {
                    switch (obj->subtype) {
                    case 0:
                        obj->x.h.i = 100;
                        obj->dirFlags = 0;
                        break;
                    case 1:
                        obj->x.h.i = 160;
                        obj->dirFlags = 0;
                        break;
                    }
                }
            }
        }
    }
}

extern u8 D_80010974[];
void func_8011740C(Obj *obj, u16 animation, s16 frame);

/* Sequence the player movement, movie and two actors' interactions. */
void func_801181F0(Obj *obj) {
    Obj *first = D_8009E640[0];
    Obj *second = D_8009E640[1];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (!D_8009C1A2 && D_8009BCA2) {
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
            D_800A5398.state = 5;
            D_800A5398.substate = 100;
            D_800A5398.substate2 = 0;
            D_800A5398.anim = D_80010974;
            func_800229FC(&D_800A5398);
            obj->substate2++;
        }
        break;
    case 1:
        D_800A5398.xRef->w -= 0x12800;
        if (D_800A5398.xRef->h.i < 74) {
            func_800EDDDC(&D_800A5398, 0, 0);
            obj->unk8 = 20;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->unk8 <= 0) {
            D_800A5398.dirFlags = 1;
            D_8009B698[9] = 5;
            D_800A5398.unk9C = 1;
            D_800A5398.state = 6;
            D_800A5398.unk69 = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.velX = 0;
            D_800A5398.velY = 0;
            D_800A5398.velX2 = 0;
            D_800A5398.velY2 = 0;
            D_800A5398.substate = 4;
            D_800A5398.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 3:
        if (D_800A5398.unk69) {
            D_800A5398.state = 5;
            D_800A5398.substate = 100;
            D_800A5398.substate2 = 0;
            func_800EDDDC(&D_800A5398, 0, 0);
            obj->unk8 = 30;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->unk8 <= 0) {
            D_800A5398.dirFlags = 0;
            D_800A5398.anim = D_80010974;
            func_800229FC(&D_800A5398);
            D_800A5398.state = 5;
            D_800A5398.substate = 100;
            D_800A5398.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 5:
        D_800A5398.xRef->w += 0x12800;
        if (D_800A5398.xRef->h.i > 120) {
            func_800EDDDC(&D_800A5398, 0, 0);
            obj->unk8 = 30;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->unk8 <= 0) {
            obj->substate2 = 10;
        }
        break;
    case 10:
        func_8001F158(11);
        D_800A5398.state = 5;
        D_800A5398.substate = 98;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unk3D = 3;
        obj->substate2++;
        break;
    case 11:
        if (D_8009BCA0.unk3D == 1) {
            D_1F8001CC = 1;
            D_1F8001CD = 12;
            D_1F8001C6 = 2;
            func_80020C00(0);
            func_80017154(1, D_8001F1C0);
            obj->substate2++;
        }
        break;
    case 12:
        D_8009BCA0.unk3D = 4;
        func_8002065C();
        D_8009C159 = 0xFF;
        obj->substate2++;
        /* fall through */
    case 13:
        if (!D_8009BCA0.unk3D) {
            obj->unk8 = 300;
            func_8001E31C(0x49, 0);
            obj->substate2++;
        }
        break;
    case 14:
        if (--obj->unk8 <= 0) {
            obj->unk8 = 1;
            obj->substate2 = 15;
        }
        break;
    case 15:
        if (--obj->unk8 <= 0) {
            func_8011740C(first, 1, 0);
            func_8011740C(second, 1, 0);
            first->substate = 0;
            second->substate = 0;
            obj->unk8 = first->xRef->h.i - 192;
            obj->substate2++;
        }
        break;
    case 16:
        first->xRef->h.i--;
        second->xRef->h.i--;
        if (--obj->unk8 <= 0) {
            func_8011740C(first, 0, 0);
            func_8011740C(second, 0, 0);
            obj->unk8 = 80;
            obj->substate2++;
        }
        break;
    case 17:
        if (--obj->unk8 <= 0) {
            func_8011740C(first, 1, 0);
            obj->unk8 = 16;
            obj->substate2++;
        }
        break;
    case 18:
        first->xRef->h.i--;
        if (--obj->unk8 <= 0) {
            func_8011740C(first, 0, 0);
            obj->unk8 = 30;
            obj->substate2++;
        }
        break;
    case 19:
        if (--obj->unk8 <= 0) {
            obj->substate2++;
        }
        break;
    case 20:
        pos = *(SPos *)&first->x;
        first->parent = func_800307AC(2, 0x20, &pos);
        func_8011740C(first, 2, 0);
        obj->substate2++;
        break;
    case 21:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = func_800307AC(2, 0x23, &pos);
            obj->substate2++;
        }
        break;
    case 22:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            func_8001E220(0x76, 0, 0);
            func_8011740C(first, 0, 0);
            obj->unk8 = 300;
            obj->substate2++;
        }
        break;
    case 23:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = func_800307AC(2, 0x26, &pos);
            func_8011740C(second, 2, 0);
            obj->substate2++;
        }
        break;
    case 24:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            func_80029788(0x9B, 1, 1);
            func_8011740C(second, 0, 0);
            obj->unk8 = 120;
            obj->substate2++;
        }
        break;
    case 25:
        if (--obj->unk8 <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = func_800307AC(2, 0x27, &pos);
            func_8011740C(second, 2, 0);
            obj->substate2++;
        }
        break;
    case 26:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            func_8001E220(0x96, 0, 0);
            func_8011740C(second, 0, 0);
            obj->unk8 = 300;
            obj->substate2 = 99;
        }
        break;
    case 99:
        if (--obj->unk8 <= 0) {
            D_1F8001C6 = 0;
            D_8009BCA0.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.eventLock = 0;
            first->substate = 1;
            second->substate = 1;
            D_800A5398.state = 1;
            D_800A5398.dirFlags = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->state = 3;
        }
        break;
    }
}

/* Set the object's state to 3. */
void func_80118A90(Obj *obj) {
    obj->state = 3;
}

/* Manage the object list through initialization, update and release. */
void func_80118A9C(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80117FBC(obj);
        obj->state++;
        if (D_8009C124 != 0xFF) {
            goto done;
        }
        goto release_next_update;
    case 1:
        func_801181F0(obj);
        break;
    case 2:
    release_next_update:
        obj->state = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
done:
    return;
}
