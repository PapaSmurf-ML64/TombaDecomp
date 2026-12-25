#include "common.h"

extern SAnimSet D_80118CE0[];
extern SAnimSet D_80118CEC[];
extern u8 D_8009C182, D_8009C349, D_8009C4A7;

extern void *D_8011B4E0;
extern void *D_8011B4E8;
extern void *D_8011B4EC;
extern void *D_8011B4F0;
extern void *D_8011B4F4[];
extern void *D_8011B4FC;
extern void *D_8011B500;
extern void *D_8011B504[];
extern void *D_8011B508;
extern void *D_8011B50C[];
extern void *D_8011B514;
extern void *D_8011B518;
extern void *D_8011B51C[];
extern void *D_8011B524;
extern void *D_8011B528;
extern void *D_8011B52C;
extern void *D_8011B530;

/* Set up a scenery sprite by subtype and update its camera-relative position. */
void func_80116068(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->substate = 0;
        obj->dirFlags = 1;
        obj->state++;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->unkD = 1;
            /* Scalar stores keep layer and depth before priority in each case. */
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            if (D_8009C33E) {
                obj->anim = D_8011B4E8;
            } else {
                obj->anim = D_8011B4E0;
            }
            break;
        case 1:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B4EC;
            break;
        case 2:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 8;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B4F0;
            break;
        case 3:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 2;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B4F4[obj->variant];
            break;
        case 4:
            obj->unkD = 1;
            obj->unk1E = 2;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = D_8011B4FC;
            break;
        case 5:
            obj->unkD = 1;
            obj->unk1E = 4;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = D_8011B500;
            break;
        case 6:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 4;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B504[obj->variant];
            break;
        case 7:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 4;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B50C[obj->variant];
            break;
        case 8:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->depth = -10;
            obj->z.h.i = 100;
            obj->anim = D_8011B514;
            break;
        case 9:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 100;
            obj->depth = -10;
            obj->anim = D_8011B518;
            break;
        case 10:
            obj->unkD = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = D_8011B51C[obj->variant];
            break;
        case 11:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = D_8011B528;
            break;
        case 12:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->depth = 2;
            obj->z.h.i = 300;
            obj->anim = D_8011B52C;
            break;
        case 13:
            obj->unkD = 1;
            obj->unk1E = 6;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = D_8011B530;
            break;
        }
        obj->model = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        obj->inView = 1;
        /* Scalar stores keep each coordinate update with its camera load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        *(s16 *)((u8 *)obj + 0x16) = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        if (D_8009BCCA == 5) {
            switch (obj->substate) {
            case 0:
                if (D_8009C159 == 0xFF) {
                    switch (obj->subtype) {
                    case 6:
                        obj->anim = D_8011B508;
                        func_800229FC(obj);
                        break;
                    case 10:
                        obj->anim = D_8011B524;
                        func_800229FC(obj);
                        break;
                    }
                    obj->substate++;
                }
                break;
            case 1:
                func_80022A50(obj);
                break;
            }
        } else {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Select the object's animation and set its starting frame. */
void func_80116520(Obj *obj, u16 animation, s16 frame) {
    obj->anim = D_80118CE0[obj->subtype].anims[animation];
    func_80022A24(obj, frame);
}

/* Run the contact interaction or switch to walking on the pending event. */
void func_80116574(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009BCA0.eventLock = 1;
            D_8009C618 = 2;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = D_80118CE0[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->parent = func_800307AC(2, 0x2C, &pos);
            obj->substate2++;
        } else if (D_8009BCA0.unk8) {
            if (D_8009BCA0.unk9 == 60 && D_8009C172 == 1) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            D_8009BCA0.unk8 = 0;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80118CE0[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            D_8009BCA0.eventLock = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the initial timer store before the flag check. */
            *(volatile s16 *)&obj->timer = 4;
            D_1F8001C6 = 0;
            if (D_8009C172 == 0) {
                func_8001E220(0x66, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_8009BCA0.eventLock = 0;
        D_800A5398.unkB2 = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->anim = D_80118CE0[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run one of two contact interactions and restore the actor and player. */
void func_8011685C(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009BCA0.eventLock = 1;
            D_8009BCA0.unk7 = 1;
            D_8009C618 = 2;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->anim = D_80118CE0[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            *(u16 *)obj->padBC = obj->dirFlags;
            /* Keep the facing store before the interaction flag check. */
            *(volatile u16 *)&obj->dirFlags = obj->onFlaggedCell & 1;
            if (D_8009C182 == 1) {
                obj->parent = func_800307AC(2, 0x26, &pos);
                obj->substate2 = 3;
            } else {
                obj->parent = func_800307AC(2, 0x23, &pos);
                obj->substate2++;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_1F8001C6 = 0;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.eventLock = 0;
            D_800A5398.unkB2 = 0;
            obj->timer = 4;
            obj->anim = D_80118CE0[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_1F8001C6 = 0;
            D_8009BCA0.eventLock = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkB2 = 0;
            obj->timer = 4;
            obj->anim = D_80118CE0[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            if (!D_8009C4A7) {
                func_80029788(0x9B, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 9:
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk7 = 0;
        D_800A5398.unkB2 = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->anim = D_80118CE0[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Walk left, switching the player state after 60 updates. */
void func_80116BB4(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        D_8009BCA0.eventLock = 1;
        D_8009BCA0.unk7 = 1;
        D_8009C618 = 2;
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->anim = D_80118CE0[obj->subtype].anims[1];
        func_80022A24(obj, 0);
        obj->dirFlags = 1;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        obj->xRef->h.i -= 2;
        func_80022A50(obj);
        if (--obj->timer <= 0) {
            func_80029944(60, 1);
            D_8009C33E = 1;
            D_800A5398.state = 1;
            D_800A5398.substate = 0x31;
            D_800A5398.substate2 = 0;
            func_80029944(60, 1);
            obj->substate2++;
        }
        break;
    case 2:
        obj->xRef->h.i -= 2;
        func_80022A50(obj);
        break;
    }
}

/* Start a scripted interaction on contact and restore the actor and player afterward. */
void func_80116D3C(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.eventLock = 1;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = D_80118CE0[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->parent = func_800307AC(2, 0x30, &pos);
            if (!D_8009C349) {
                D_8009C349 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 0x32, 2);
            obj->substate2++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80118CE0[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_8009BCA0.eventLock = 0;
        D_800A5398.unkB2 = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->anim = D_80118CE0[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Dispatch actor interactions and handle the timed player state change. */
void func_80116FD4(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (D_8009BCA0.unk8) {
            if (D_8009BCA0.unk9 == 60 && D_8009C172 == 1) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            D_8009BCA0.unk8 = 0;
            break;
        }
        if (obj->onFlaggedCell && obj->unkBA == 1) {
            obj->substate = 5;
            obj->substate2 = 0;
        }
        if (D_8009C172 != 0xFF) {
            if (D_8009C33E == 1) {
                obj->substate = 4;
            } else {
                obj->substate = 1;
            }
            obj->substate2 = 0;
        }
        break;
    case 1:
        func_80116574(obj);
        break;
    case 2:
        func_8011685C(obj);
        break;
    case 3:
        func_80116BB4(obj);
        break;
    case 4:
        switch (obj->substate2) {
        case 0:
            if (D_8009BCA0.unk2) {
                D_8009BCA0.eventLock = 1;
                D_8009BCA0.unk7 = 1;
                D_8009C618 = 2;
                D_800A5398.state = 5;
                D_800A5398.substate = 0;
                D_800A5398.substate2 = 0;
                func_8001E31C(0x66, 0);
                obj->timer = 300;
                obj->substate2++;
            }
            break;
        case 1:
            if (--obj->timer <= 0) {
                D_8009C33E = 1;
                D_800A5398.state = 1;
                D_800A5398.substate = 0x20;
                D_800A5398.substate2 = 0;
                obj->substate2++;
            }
            break;
        }
        break;
    case 5:
        func_80116D3C(obj);
        break;
    }
}

typedef struct {
    u8 bounds[4];
    s16 unk4;
    s16 texture;
    void **anims;
} X17Setup;

extern X17Setup D_80118CD8[];

/* Initialize bounds and animation, then request release if unkBA is zero and the flag is 0xFF. */
void func_801171EC(Obj *obj) {
    obj->unk6C = D_80118CD8[obj->subtype].bounds[0];
    obj->unk6E = D_80118CD8[obj->subtype].bounds[1];
    obj->unk70 = D_80118CD8[obj->subtype].bounds[2];
    obj->unk72 = D_80118CD8[obj->subtype].bounds[3];
    obj->unk1E = D_80118CD8[obj->subtype].unk4;
    obj->model = D_1F8002C8[D_80118CD8[obj->subtype].texture];
    obj->anim = D_80118CE0[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    obj->rot = 0;
    obj->unkD = 0;
    obj->depth = 0;
    obj->unkA = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (obj->unkBA == 0 && D_8009C155 == 0xFF) {
        obj->state = 3;
    }
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_80117364(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_801171EC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80116FD4(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Select the object's animation from the second table and set its starting frame. */
void func_8011740C(Obj *obj, u16 animation, s16 frame) {
    obj->anim = D_80118CEC[obj->subtype].anims[animation];
    func_80022A24(obj, frame);
}

/* Start the subtype's interaction, wait for completion and restore the actor's facing. */
void func_80117460(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009BCA0.eventLock = 1;
            D_8009C618 = 2;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->anim = D_80118CEC[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            switch (obj->subtype) {
            case 0:
                obj->parent = func_800307AC(2, 0x23, &pos);
                break;
            case 1:
                obj->parent = func_800307AC(2, 0x27, &pos);
                break;
            }
            obj->substate2 = 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.eventLock = 0;
        D_800A5398.unkB2 = 0;
        obj->anim = D_80118CEC[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        obj->dirFlags = *(u16 *)obj->padBC;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 1;
        obj->substate2 = 0;
        break;
    }
}

/* Return immediately. */
void func_80117680(void) {
}

/* Advance the animation or run the secondary state handler. */
void func_80117688(Obj *obj) {
    switch (obj->substate) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80117460(obj);
        break;
    }
}

extern X17Setup D_80118CE4[];

/* Initialize the second actor type and choose its starting substate. */
void func_801176D8(Obj *obj) {
    obj->unk6C = D_80118CE4[obj->subtype].bounds[0];
    obj->unk6E = D_80118CE4[obj->subtype].bounds[1];
    obj->unk70 = D_80118CE4[obj->subtype].bounds[2];
    obj->unk72 = D_80118CE4[obj->subtype].bounds[3];
    obj->unk1E = D_80118CE4[obj->subtype].unk4;
    obj->model = D_1F8002C8[D_80118CE4[obj->subtype].texture];
    obj->anim = D_80118CEC[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    /* Keep the rotation reset before the substate flag load. */
    *(volatile s32 *)&obj->rot = 0;
    obj->unkD = 0;
    obj->depth = 0;
    obj->unkA = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (D_8009C182) {
        obj->substate = 1;
    }
}

/* Initialize, update or release the actor using the second animation table. */
void func_8011784C(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_801176D8(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->substate) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            func_80117460(obj);
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Return immediately. */
void func_8011792C(void) {
}

extern u8 D_8009C36F;

/* Shake the camera, switch player animations and move the player right. */
void func_80117934(Obj *obj) {
    s32 jitter;
    s16 base;
    s16 *cameraX;

#ifdef VERSION_JP
    switch (obj->substate2) {
    case 0:
        if (D_8009BCEA) {
            if (D_800A53DC[1] < 0x50) {
                func_800EDEBC(&D_800A5398, 0x2C);
                D_800A539C = 5;
                D_800A539D = 0x65;
                D_800A539E = 0;
                obj->substate2 = 1;
                if (D_8009C33E && !D_8009C36F) {
                    *(s16 *)((u8 *)obj + 8) = 30;
                    *(s32 *)((u8 *)obj + 0x10) = D_1F8000EE;
                    obj->y.w = D_1F8000F2;
                    D_8009BCA0.unk1 = 1;
                    func_800200EC(0x28, 0x7F);
                    obj->substate2 = 3;
                    D_8009C36F = 1;
                }
                D_8009BCA2 = 1;
            }
        } else {
            if (D_800A53DC[1] < 0x64) {
                func_800EDEBC(&D_800A5398, 0x2B);
                D_800A539C = 5;
                D_800A539D = 0x65;
                D_8009BCA2 = 1;
                D_800A539E = 0;
                obj->substate2 = 2;
            }
        }
        break;
    case 1:
        D_800A53DC[1] -= 3;
        break;
    case 2:
        D_800A53DC[1] += 3;
        break;
    case 3:
        jitter = func_80022570();
        base = obj->x.w - 4;
        cameraX = &D_1F8000EE;
        *cameraX = base + (jitter & 7);
        jitter = func_80022570();
        base = obj->y.w - 2;
        D_1F8000F2 = base + (jitter & 3);
        if (--*(s16 *)((u8 *)obj + 8) <= 0) {
            *cameraX = *(s32 *)((u8 *)obj + 0x10);
            D_1F8000F2 = obj->y.w;
            D_8009BCA0.unk1 = 0;
            obj->substate2 = 1;
        }
        break;
    }
#else
    switch (obj->substate2) {
    case 0:
        if (D_8009BCEA) {
            if (D_800A53DC[1] < 100) {
                obj->substate2 = 2;
                if (D_8009C33E && !D_8009C36F) {
                    D_800A539C = 5;
                    D_800A539D = 100;
                    D_800A539E = 0;
                    D_8009C377 = 2;
                    /* Scalar accesses preserve the order of timer and camera stores. */
                    *(s16 *)((u8 *)obj + 8) = 30;
                    *(s32 *)((u8 *)obj + 0x10) = D_1F8000EE;
                    obj->y.w = D_1F8000F2;
                    D_8009BCA0.unk1 = 1;
                    func_800200EC(0x28, 0x7F);
                    obj->substate2 = 3;
                    D_8009C36F = 1;
                    D_8009BCA7 = 1;
                    D_8009BCAA = 1;
                }
            }
            break;
        }
        /* fall through */
    case 1:
    case 2:
        D_800A5440 = 8;
        break;
    case 3:
        jitter = func_80022570();
        base = obj->x.w - 4;
        cameraX = &D_1F8000EE;
        *cameraX = base + (jitter & 7);
        jitter = func_80022570();
        base = obj->y.w - 2;
        D_1F8000F2 = base + (jitter & 3);
        /* Keep the timer and saved X accesses after the scratchpad writes. */
        if (--*(s16 *)((u8 *)obj + 8) <= 0) {
            D_8009C377 = 0;
            *cameraX = *(s32 *)((u8 *)obj + 0x10);
            D_1F8000F2 = obj->y.w;
            D_8009BCA2 = 1;
            D_8009BCA0.unk1 = 0;
            obj->substate2 = 4;
            *(s16 *)((u8 *)obj + 8) = 60;
        }
        break;
    case 4:
        if (--obj->unk8 <= 0) {
            func_800EDDDC(&D_800A5398, 0x24, 0);
            obj->unk8 = 60;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->unk8 <= 0) {
            func_800EDEBC(&D_800A5398, 0x2B);
            obj->substate2++;
        }
        break;
    case 6:
        D_800A53DC[1] += 3;
        break;
    }
#endif
}

/* Set the object's state to 3. */
void func_80117BC4(Obj *obj) {
    obj->state = 3;
}

/* Advance the task, run its update in state 1 and release it in state 3. */
void func_80117BD0(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        func_80117934(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
