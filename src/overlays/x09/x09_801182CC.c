#include "common.h"

/* Second source file in the x09 overlay's own code: its rodata starts a new
 * object at 0x80115274 (func_801182CC's jump table). The text boundary is
 * provisional: the file starts after func_80118150, at or before func_801182CC. */

extern void (*D_8007C59C[])(Obj *);
extern void (*D_8007C5B8[])(Obj *);
void func_801155C8(Obj *obj);
void func_801158F0(Obj *obj);
void func_80115F20(u8 *obj);
void func_80116B48(Obj *obj);
void func_80116C00(Obj *obj);
void func_80117098(Obj *obj);
void func_80116C7C(Obj *obj);
void func_80116DEC(Obj *obj);
void func_80116F40(Obj *obj);
Obj *func_80117210(Obj *parent, s32 index);
extern void *D_8012DD68[];

extern u8 D_8009C3E6;

/* Wait for the start flag, set up the collision boxes and pose, then hand over to the sprite update. */
void func_801182CC(Obj *obj) {
    s16 *box;

    switch (obj->substate) {
    case 0:
        if (D_8009C3E6) {
            obj->timer = 16;
            obj->substate++;
        }
        if (obj->subtype != 1) {
            Obj_DispatchIfVisible(obj);
        }
        return;
    case 1:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        if (obj->subtype != 1) {
            Obj_DispatchIfVisible(obj);
        }
        return;
    case 2:
        if (obj->subtype == 0) {
            box = (s16 *)&obj->animSelect;
            box[0] = -0x35;
            box[1] = -0x2C;
            box[2] = 0;
            box[4] = 0x34;
            box[5] = -0x2C;
            box[6] = 0;
            box[8] = -0x35;
            box[9] = 0x14;
            box[10] = 0;
            box[12] = 0x34;
            box[13] = 0x14;
            box[14] = 0;
            obj->anim = D_8012DD68[11];
        }
        obj->timer = 8;
        obj->substate++;
        Obj_DispatchIfVisible(obj);
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 4:
        obj->unk1E = 1;
        obj->substate++;
        if (obj->subtype == 0) {
            obj->subtype = 0;
            obj->variant = 0;
            obj->anim = D_8012DD68[0];
            func_80117CC0(obj);
        } else {
            obj->subtype = 1;
            obj->variant = 3;
            obj->anim = D_8012DD68[3];
            Anim_ReloadCountdown(obj);
            func_80117CC0(obj);
            g_GameState.unk8 = 0;
            g_GameState.unk7 = 0;
            g_GameState.eventLock = 0;
            g_GameState.unk6 = 0;
            Inventory_Remove(0x8A, 1);
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 5:
        if (obj->subtype == 1) {
            Anim_Tick(obj);
            func_80118150(obj);
        }
        Obj_DispatchIfVisible(obj);
        break;
    }
}

void func_801182CC(Obj *obj);
void func_8011869C(Obj *obj);

/* Initialize and update the sprite pair, resuming from state 2 in mode 32. */
void func_80118500(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 step = obj->substate;

        switch (step) {
        case 0:
            obj->substate = step + 1;
            break;
        case 1:
            obj->state = state + 1;
            obj->substate = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->rot = 0;
            obj->unk5C = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->scale = obj->z.h.i;
            if (obj->dirFlags & 0x80) {
                func_80117F48(obj);
            } else {
                func_80117DD0(obj);
            }
            break;
        }
        break;
    }
    case 1:
        if (g_GameState.unk2C != 32 && D_8009BCA2 == 1) {
            obj->state = state + 1;
            break;
        }
        func_80116814(obj);
        if (obj->dirFlags & 0x80) {
            func_801182CC(obj);
        } else {
            Obj_DispatchIfVisible(obj);
            if (obj->subtype != 0) {
                func_8011869C(obj);
            }
        }
        break;
    case 2:
        if (g_GameState.unk2C == 32) {
            obj->state = state - 1;
        }
        break;
    case 3:
        Actor_FreeType3(obj);
        break;
    }
}

/* Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. */
void func_8011869C(Obj *obj) {
    u8 mode;

    switch (obj->substate) {
    case 0:
        switch (obj->substate2) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 1) {
                obj->substate2 = 1;
                obj->variant = 4;
                obj->anim = D_8012DD68[4];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->substate2 = 2;
                obj->variant = 9;
                obj->anim = D_8012DD68[9];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->variant = 2;
                obj->anim = D_8012DD68[2];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 2;
                obj->substate2 = 0;
                obj->variant = 3;
                obj->anim = D_8012DD68[3];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 1) {
                if (obj->inView) {
                    Anim_Tick(obj);
                    if (++obj->timer % 240 == 0) {
                        Sound_PlayGetChannel(0x91);
                    }
                }
            } else if (mode == 3) {
                obj->substate2 = 1;
                obj->variant = 5;
                obj->anim = D_8012DD68[5];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->substate2 = 2;
                obj->variant = 6;
                obj->anim = D_8012DD68[6];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->variant = 1;
                obj->anim = D_8012DD68[1];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 2;
                obj->substate2 = 0;
                obj->variant = 3;
                obj->anim = D_8012DD68[3];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            if ((*(Obj **)((u8 *)obj + 0xA8))->scriptControl == 2 && obj->inView) {
                Anim_Tick(obj);
                if (++obj->timer % 240 == 0) {
                    Sound_PlayGetChannel(0x92);
                }
            }
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 3) {
                obj->substate2 = 1;
                obj->variant = 8;
                obj->anim = D_8012DD68[8];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            } else if (mode == 1) {
                obj->substate2 = 2;
                obj->variant = 7;
                obj->anim = D_8012DD68[7];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->variant = 1;
                obj->anim = D_8012DD68[1];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->variant = 2;
                obj->anim = D_8012DD68[2];
                Anim_ReloadCountdown(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    }
}

extern void **D_80129EE8[];
extern u16 D_80129EF4[], D_80129EFC[];

/* Decode scale and rotation from the two nibbles of the sprite parameter. */
void func_80118ABC(Obj *obj) {
    u8 state = obj->state;
    u32 scale, rotation;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->unk1E = 10;
        obj->unkD = 1;
        obj->unk8 = ((D_80129EFC[obj->subtype] + obj->variant) << 6) |
                    ((D_80129EF4[obj->subtype] >> 4) & 0x3F);
        obj->model = D_1F8002C8[3];
        obj->anim = D_80129EE8[obj->subtype][0];
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->scale = 0x1000 + scale * 1024;
        } else {
            obj->scale = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->rot = rotation * 4;
        } else {
            obj->rot = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, 200);
#else
        Obj_DispatchIfVisibleX(obj, 200);
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeType3(obj);
        break;
    }
}
