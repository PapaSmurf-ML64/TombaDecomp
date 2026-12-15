#include "common.h"
#include "agentS_obj.h"

extern void *D_8011EEEC[];
extern u8 D_8009C352;

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02_motion", func_801179D4);

/* Start the subtype animation, then wait for the event to advance the state. */
static inline void update_progress_animation(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8011EEEC[obj->unk3];
        func_800229FC(obj);
        obj->unk6++;
        break;
    case 1:
        if (D_8009C352 == 2) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

void func_80118340(Obj *obj) {
    update_progress_animation(obj);
}

extern Obj *D_8009E694[];

/* Wait for the timer, then move vertically and signal the linked object. */
static inline void update_progress_motion(Obj *obj) {
    Obj *linked = D_8009E694[obj->unk3];

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 <= 0) {
            obj->unk7E = 0;
            obj->unk6++;
        }
        break;
    case 1: {
        s16 velocity = obj->unk7E;

        obj->y.w += velocity * 256;
        if ((obj->unk7E -= 0x10) == -0x80) {
            func_80115C78(linked, 1, 0);
        }
        if (obj->unk7E < -0x600) {
            obj->unk7E = -0x600;
        }
        if (obj->unk1 == 0) {
            obj->unk4 = 3;
        }
        break;
    }
    }
}

void func_801183D8(Obj *obj) {
    update_progress_motion(obj);
}

/* Advance the object through the event flags, animation, and vertical motion. */
void func_801184C8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C352 == 1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        update_progress_animation(obj);
        break;
    case 2:
        update_progress_motion(obj);
        break;
    }
}

extern void *D_8011EF08[];

/* Set a subtype-specific delay and update motion until the object closes. */
void func_80118680(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C1A9) {
            obj->unk4 = 2;
            break;
        }
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_8011EF08[obj->unk3];
        func_800229FC(obj);
        if (obj->unk3 >= 4) {
            obj->unk2E = 1;
        }
        switch (obj->unk3) {
        case 0:
            obj->unk20 = 120;
            break;
        case 1:
            obj->unk20 = 180;
            break;
        case 2:
            obj->unk20 = 60;
            break;
        case 3:
            obj->unk20 = 240;
            break;
        case 4:
            obj->unk20 = 30;
            break;
        case 5:
            obj->unk20 = 0;
            break;
        case 6:
            obj->unk20 = 150;
            break;
        }
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        func_801184C8(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
