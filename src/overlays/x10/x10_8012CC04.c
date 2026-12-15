#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012CC04", func_8012CC04);

extern u8 D_8009C334;
void func_8012CC04(Obj *);

/* Wait for both progress conditions before activating the substate. */
void func_8012D14C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && D_8009C334 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012CC04(obj);
        break;
    }
}

extern SBoxAttr D_8012E850[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012D1C0(Obj *obj) {
    obj->unk6C = D_8012E850[obj->unk3].box[0];
    obj->unk6E = D_8012E850[obj->unk3].box[1];
    obj->unk70 = D_8012E850[obj->unk3].box[2];
    obj->unk72 = D_8012E850[obj->unk3].box[3];
    obj->unk1E = D_8012E850[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E850[obj->unk3].idx];
    obj->unk24 = D_8012E850[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8 = 0x780A;
    obj->unk0 = 3;
    obj->unk8C = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize, wait for the two progress flags, then run the active substate. */
void func_8012D330(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D1C0(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (D_8009C113 == 1 && D_8009C334 == 0) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_8012CC04(obj);
            break;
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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012CC04", func_8012D434);

extern u8 D_8009C1C3;

/* Start event 0xB7 and reset the player state after a 200-tick delay. */
void func_8012D648(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (!D_8009C1C3) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            D_800A539C = 5;
            D_800A539D = 100;
            D_800A539E = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA0.unk6 = 1;
            func_8001E220(0xB7, 0, 0);
            obj->unk8 = 200;
            obj->unk6++;
            break;
        case 1:
            if (--obj->unk8 <= 0) {
                obj->unk6 = 15;
            }
            break;
        case 2:
            break;
        case 15:
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        break;
    }
}

/* Set the object state to 3. */
void func_8012D7A8(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012D434(Obj *obj);

/* Initialize the task, update while the area is active, and release it. */
void func_8012D7B4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D434(obj);
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_8012D648(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern SpawnRecord *D_8012E8B4;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_8012D870(Obj *parent) {
    SpawnRecord *list = D_8012E8B4;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->variant;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unk0E;
                obj->unk74 = entry->unk06;
                obj->unk76 = entry->unk08;
                obj->unk78 = entry->unk0A;
                obj->unk7A = entry->unk0C;
                obj->unk90 = parent;
            }
        }
    }
}

/* Spawn the actor group and hold the player in the event state for a timed interval. */
void func_8012DA48(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D870(obj);
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
            case 1:
                if (--obj->unk8 <= 0) {
                    obj->unk6 = 15;
                }
                break;
            case 2:
                D_800A539C = 5;
                D_800A539D = 100;
                D_800A539E = 0;
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA0.unk6 = 1;
                func_8001E31C(0xB7, 0);
                obj->unk8 = 200;
                obj->unk6 = 1;
                break;
            case 15:
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                D_8009BCA0.unk6 = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern s16 D_8009BCAC, D_8009BCAE;

/* Reset the vertical position and camera offsets for the area entrance. */
void func_8012DBE8(Obj *input) {
    /* Keep the branch tests and shared position store in the retail registers. */
    register Obj *obj __asm__("$4") = input;
    register s32 area __asm__("$3") = D_8009BCCA;
    register s32 y __asm__("$2");

    {
        register s32 entrance __asm__("$2") = 1;
        if (area == entrance) {
            y = -234;
            goto reset;
        }
    }
    y = D_8009C62B;
    if (!(y &= 0x40)) {
        y = -952;
    } else {
        y = -80;
    }
reset:
    obj->y.w = y;
    D_8009BCAC = 0;
    D_8009BCAE = -64;
}

extern s16 D_800A5410;

/* Clamp the player height against the object and update the player substate. */
inline void func_8012DC38(Obj *obj) {
    Obj *player = &D_800A5398;

    switch (D_800A539D) {
    case 0x3E:
        if (D_800A53AE < obj->y.w) {
            D_800A53AE = obj->y.w;
            D_800A539D = 0x3D;
            D_800A539E = 0;
            D_800A5410 = obj->y.w;
        }
        break;
    case 2:
    case 13:
        {
            s32 height;
            s32 player_y = player->y.h.i;
            s32 y = obj->y.w;

            if (y < player_y) {
                player->y.h.i = y;
                height = obj->y.w;
                player->unk5 = 0x3D;
                player->unk6 = 0;
                player->unk78 = height;
            }
        }
        break;
    }
}

/* Set the object state to 3. */
inline void func_8012DCF4(Obj *obj) {
    obj->unk4 = 3;
}

/* Set the entrance height and camera offsets, then clamp the player until release. */
void func_8012DD00(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009BCCA == 1) {
            obj->y.w = -234;
        } else if (D_8009C62B & 0x40) {
            obj->y.w = -80;
        } else {
            obj->y.w = -952;
        }
        D_8009BCAC = 0;
        D_8009BCAE = -64;
        obj->unk4++;
        break;
    case 1:
        func_8012DC38(obj);
        break;
    case 2:
        func_8012DCF4(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Advance the state and clear both substates. */
void func_8012DE84(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

extern u8 D_8009C187;

/* Enter substate 1 when the progress flag is clear. */
void func_8012DE9C(Obj *obj) {
    if (D_8009C187 == 0) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012CC04", func_8012DEC0);

void func_8012DEC0(Obj *obj);
/* Wait for the progress flag or run the active substate. */
inline void func_8012DFF8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C187 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012DEC0(obj);
        break;
    }
}

/* Set the object state to 3. */
inline void func_8012E058(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the event task, wait for the progress flag, or finish and release it. */
void func_8012E064(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        func_8012DFF8(obj);
        break;
    case 2:
        func_8012E058(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_8012E8B8, D_8012E8BA, D_8012E8BC, D_8012E8BE, D_8012E8C0, D_8012E8C2;

/* Spawn a type-0x32 object from the overlay defaults and advance the spawner. */
void func_8012E138(Obj *o) {
    u8 *child = func_80018354();

    if (child != NULL) {
        child[0] = 3;
        child[2] = 0x32;
        *(u16 *)(child + 0x2E) = D_8012E8B8;
        child[3] = D_8012E8BA;
        child[0xC] = D_8012E8BC;
        *(u16 *)(child + 0x12) = D_8012E8BE;
        *(u16 *)(child + 0x16) = D_8012E8C0;
        *(u16 *)(child + 0x1A) = D_8012E8C2;
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012E1EC(void) {
}

/* Set the object state to 3. */
void func_8012E1F4(Obj *obj) {
    obj->unk4 = 3;
}

/* Preserve the halfword loads for the child defaults, including the byte fields. */
extern volatile u16 D_8012E8B8, D_8012E8BA, D_8012E8BC;
extern volatile u16 D_8012E8BE, D_8012E8C0, D_8012E8C2;

/* Spawn the configured child and advance the spawner. */
void func_8012E200(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        volatile Obj *child = func_80018354();
        u8 state;

        if (child != NULL) {
            child->unk0 = 3;
            child->unk2 = 0x32;
            child->unk2E = D_8012E8B8;
            child->unk3 = D_8012E8BA;
            child->unkC = D_8012E8BC;
            child->x.h.i = D_8012E8BE;
            child->y.h.i = D_8012E8C0;
            child->z.h.i = D_8012E8C2;
        }
        state = obj->unk4;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk4 = state + 1;
        break;
    }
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
