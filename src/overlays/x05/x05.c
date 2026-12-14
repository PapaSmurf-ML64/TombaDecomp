#include "common.h"
#include "agentS_obj.h"

typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u16 unk4;
    s16 unk6;
    void **animations;
} X05ObjectConfig;

extern u8 D_8009C370;
extern void func_80029788(s32, s32, s32);
extern X05ObjectConfig D_80116A14[];
extern void func_8001891C(s32 *obj);

/* Dispatch the area update and advance the sequence at the camera threshold. */
void func_80115234(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009BCA2) {
            obj->unk5++;
        }
        func_8002A334(obj);
        break;
    case 1:
        D_8007C5D4[obj->unk3](obj);
        if (D_1F80016A < 20 && D_1F80016E >= -59) {
            func_80029BD8((u8 *)obj, 1, 0);
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

extern void *D_801193B8[];

/* Set up a subtype animation, then update it relative to the camera. */
void func_80115330(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unk8 = GetClut(128, 511);
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unkD = 0x81;
            obj->z.h.i = 130;
            obj->unkF = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        case 1:
            obj->unkD = 1;
            obj->z.h.i = 130;
            obj->unkF = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        case 2:
            obj->unkD = 1;
            obj->unkF = 1;
            obj->z.h.i = 0;
            obj->unk1E = 4;
            obj->unk24 = D_801193B8[obj->unk3];
            break;
        }
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        /* The scalar X store keeps the camera Y load after it. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801197E0[];

/* Initialize and animate the object when the progress counter reaches six. */
void func_801154F8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C3E9 < 6) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[10];
        obj->unk24 = D_801197E0[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Lock the player and save the object's facing for the contact. */
static inline void start_contact(Obj *obj) {
    u16 facing;
    u8 substate;
    u16 flags;

    D_8009BCA0.unkA = 1;
    D_8009C618 = 2;
    D_800A5398.unk4 = 5;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
    facing = obj->unk68 & 1;
    substate = obj->unk6 + 1;
    flags = obj->unk2E;
    *(u16 *)obj->padBC = flags;
    obj->unk2E = facing;
    obj->unk6 = substate;
}

/* Restore the saved facing and clear the interaction state. */
static inline void finish_contact(Obj *obj) {
    u16 flags;

    D_1F8001C6 = 0;
    D_8009BCA0.unkA = 0;
    D_800A5398.unkB2 = 0;
    if (!D_8009BCA0.unk7) {
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
    }
    flags = *(u16 *)obj->padBC;
    obj->unk68 = 0;
    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk2E = flags;
}

extern u8 D_8009C13A, D_8009C255;

/* Choose a contact helper, then handle its animation and release the player. */
void func_80115604(Obj *obj) {
    SPos pos;
    u16 facing;
    u16 flags;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            if (D_8009C13D == 2) {
                if (D_8009C268 && D_8009C26C) {
                    obj->unk90 = func_800307AC(2, 0x32, &pos);
                    obj->unk6 = 5;
                }
            } else if (D_8009C13D == 1) {
                obj->unk90 = func_800307AC(2, 0x29, &pos);
                obj->unk6++;
            } else {
                switch (D_8009C13A) {
                case 0:
                case 1:
                    obj->unk90 = func_800307AC(2, 0x27, &pos);
                    obj->unk6++;
                    break;
                case 2:
                    obj->unk90 = func_800307AC(2, 0x28, &pos);
                    obj->unk6 = 2;
                    break;
                default:
                    obj->unk90 = func_800307AC(2, 0x29, &pos);
                    obj->unk6++;
                    break;
                }
            }
            D_8009BCA0.unkA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            facing = obj->unk68 & 1;
            flags = obj->unk2E;
            *(u16 *)obj->padBC = flags;
            goto set_facing;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_1F8001C6 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            if (!D_8009BCA0.unk7) {
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            facing = *(u16 *)obj->padBC;
            obj->unk68 = 0;
            goto clear_step;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk2E = 1;
            obj->unk0 = 4;
            obj->unk24 = D_80116A14[obj->unk3].animations[1];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->w -= 0x20000;
        if (!obj->unk1) {
            obj->unk6++;
        }
        break;
    case 4:
        func_8001E31C(0x2E, 0);
        D_1F8001C6 = 0;
        D_8009C255 = 2;
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        if (!D_8009BCA0.unk7) {
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
        }
        facing = *(u16 *)obj->padBC;
        obj->unk68 = 0;
        goto clear_step;
        break;
    case 5:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80116A14[obj->unk3].animations[0];
            func_800229FC(obj);
            func_8001E31C(0x31, 0);
            obj->unk6++;
        }
        break;
    case 6:
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        D_8009BCA0.unk7 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        facing = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->unk68 = 0;
clear_step:
        obj->unk5 = 0;
        obj->unk6 = 0;
set_facing:
        obj->unk2E = facing;
        break;
    }
}

/* Spawn the helper when triggered and restore the saved flags when it finishes. */
inline void func_801159E0(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 0x33, &pos);
            start_contact(obj);
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            finish_contact(obj);
        }
        break;
    }
}

/* Select the contact helper from the mode bit and progress flag. */
void func_80115B40(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            if (D_8009C62B & 0x10) {
                obj->unk90 = func_800307AC(2, 0x58, &pos);
            } else if (D_8009C13D == 0xFF) {
                obj->unk90 = func_800307AC(2, 0x4E, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 0x3C, &pos);
            }
            start_contact(obj);
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            finish_contact(obj);
        }
        break;
    }
}

extern u8 D_8009C145;

/* Select the contact helper from the mode bit and two progress values. */
void func_80115CDC(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            if (D_8009C62B & 0x10) {
                obj->unk90 = func_800307AC(2, 0x59, &pos);
            } else if (D_8009C145 == 0xFF) {
                obj->unk90 = func_800307AC(2, 0x52, &pos);
            } else if (D_8009C255 >= 2) {
                obj->unk90 = func_800307AC(2, 0x43, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 0x3D, &pos);
            }
            start_contact(obj);
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            finish_contact(obj);
        }
        break;
    }
}

/* Select a helper by the event flag and set the flag when the helper finishes. */
void func_80115E94(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            if (D_8009C370) {
                obj->unk90 = func_800307AC(2, 0x66, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 0x65, &pos);
            }
            start_contact(obj);
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            u8 *flag = &D_8009C370;

            obj->unk90->unk4 = 3;
            if (!*flag) {
                func_80029788(0x41, 1, 1);
                *flag = 1;
            }
            finish_contact(obj);
        }
        break;
    }
}

extern u8 D_8009C17F;

/* Start helper 0x62 and play the cue on completion if its flag is clear. */
void func_80116048(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 0x62, &pos);
            start_contact(obj);
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (!D_8009C17F) {
                func_8001E220(0x73, 0, 0);
            }
            finish_contact(obj);
        }
        break;
    }
}

/* Select the interaction handler from the spawn record's mode. */
void func_801161C8(Obj *obj) {
    switch (obj->unkBA) {
    case 0:
        func_80115604(obj);
        break;
    case 1:
        func_80115B40(obj);
        break;
    case 2:
        func_80115CDC(obj);
        break;
    case 3:
        func_801159E0(obj);
        break;
    case 5:
        func_80116048(obj);
        break;
    case 6:
        func_80115E94(obj);
        break;
    }
}

/* Load the object's subtype configuration and start its selected animation. */
void func_801163A0(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80116A14[obj->unk3].unk0;
    obj->unk6E = D_80116A14[obj->unk3].unk1;
    obj->unk70 = D_80116A14[obj->unk3].unk2;
    obj->unk72 = D_80116A14[obj->unk3].unk3;
    obj->unk1E = D_80116A14[obj->unk3].unk4;
    obj->unk3C = D_1F8002C8[D_80116A14[obj->unk3].unk6];
    obj->unk24 = D_80116A14[obj->unk3].animations[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkF = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
}

/* Initialize, animate, advance or remove the object according to its state. */
void func_801164F4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801163A0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801161C8(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SpawnRecord *D_80116E18[];
extern u8 D_8009C146, D_8009C174;

/* Apply the alternate subtype and height for this mode. */
static inline void adjust_spawn(Obj *child) {
    if (D_8009C62B & 0x10) {
        child->unk3 += 2;
        child->y.h.i -= 12;
    }
}

/* Copy the facing, subtype and integer coordinates from a spawn record. */
static inline void set_spawn_position(Obj *child, SpawnRecord *entry) {
    child->unk2E = entry->facing;
    child->unk3 = entry->subtype;
    child->unkC = entry->unk1A;
    child->x.h.i = entry->x;
    child->y.h.i = entry->y;
    child->z.h.i = entry->z;
}

/* Copy the extended record fields and link the child to its parent. */
static inline void set_spawn_parameters(Obj *child, SpawnRecord *entry, Obj *obj) {
    child->unkB4 = entry->variant;
    child->unkB8 = entry->unk10;
    child->unkBA = entry->unk0E;
    child->unk74 = entry->unk06;
    child->unk76 = entry->unk08;
    child->unk78 = entry->unk0A;
    /* Scalar stores keep the mode test after the final parameter and link. */
    *(s16 *)((u8 *)child + 0x7A) = entry->unk0C;
    *(Obj **)((u8 *)child + 0x90) = obj;
}

/* Create one object from the pool selected by bit 7. */
static inline void spawn_entry(Obj *obj, SpawnRecord *entry) {
    if (entry->flags & 0x80) {
        Obj *child = func_80018474();
        if (!child) {
            return;
        }
        child->unk0 = 1;
        child->unk2 = 0x1A;
        child->unkA = 0x10;
        set_spawn_position(child, entry);
    } else {
        Obj *child = func_80018354();
        if (!child) {
            return;
        }
        child->unk0 = 3;
        child->unk2 = 0x32;
        child->unkA = 0;
        set_spawn_position(child, entry);
        set_spawn_parameters(child, entry, obj);
        adjust_spawn(child);
    }
}

/* Initialize a fixed-position child with a contact selector. */
static inline void init_contact_child(Obj *child, s16 x, s16 y, s16 z, u16 selector) {
    child->unk0 = 3;
    child->unk2 = 0x32;
    child->unkA = 0;
    /* Scalar halfword stores preserve setup order before the mode check. */
    *(s16 *)((u8 *)child + 0x2E) = 1;
    child->unk3 = 0;
    child->unkC = 0;
    *(s16 *)((u8 *)child + 0x12) = x;
    *(s16 *)((u8 *)child + 0x16) = y;
    *(s16 *)((u8 *)child + 0x1A) = z;
    *(s16 *)((u8 *)child + 0xB4) = 0;
    *(s16 *)((u8 *)child + 0xB8) = 0;
    *(s16 *)((u8 *)child + 0xBA) = selector;
    *(s16 *)((u8 *)child + 0x74) = 0;
    *(s16 *)((u8 *)child + 0x76) = 0;
    *(s16 *)((u8 *)child + 0x78) = 0;
    *(s16 *)((u8 *)child + 0x7A) = 0;
}

/* Spawn the selected list and two additional contact objects. */
void func_8011659C(Obj *obj) {
    SpawnRecord *list = D_80116E18[D_8009C255];
    s16 i = 0;
    SpawnRecord *entry = &list[i];
    Obj *child;

    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        if (*(s16 *)&entry->unk0E == 3 && !D_8009C442) {
            continue;
        }
        spawn_entry(obj, entry);
    }
    child = func_80018354();
    if (child) {
        init_contact_child(child, 256, -48, 0, 5);
        *(Obj **)((u8 *)child + 0x90) = obj;
        adjust_spawn(child);
        if (!D_8009C146) {
            child->unk4 = 2;
        }
    }
    child = func_80018354();
    if (child) {
        init_contact_child(child, 242, -144, 90, 6);
        *((u8 *)child + 0x68) = 0;
        *(Obj **)((u8 *)child + 0x90) = obj;
        adjust_spawn(child);
        if (!D_8009C174) {
            child->unk4 = 2;
        }
        if (D_8009C370) {
            child->unk4 = 2;
        }
    }
}

/* Return immediately. */
void func_80116968(void) {
}

/* Set the object's state to 3. */
void func_80116970(Obj *obj) {
    obj->unk4 = 3;
}

/* Spawn the object's dependents, advance its state, or release it. */
void func_8011697C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8011659C(obj);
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
