#include "common.h"
#include "agentS_obj.h"

/* Scratchpad words without a linker symbol are indexed from the base. */
extern u16 D_1F8003C8;
extern u16 D_1F8003C6;

void func_80113610(Obj *);
void func_8011068C(Obj *);
void func_8011070C(Obj *);
void func_800EEF64(Obj *);
extern Obj *D_8009C650;
extern u8 D_80010DB0[];

extern u8 D_800108A8[];
extern u8 D_80114570[];
extern u8 D_80114578[];
extern s16 D_80113D98[];

/* Select the variant's animation index and run its update until released. */
void func_800E9120(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unk4++;
        o->unk6C = D_80113D98[o->unkC];
        if (o->unk2E) {
            o->unk88 = -0x400;
            o->unkA = 0x11;
        }
        break;
    case 1:
        if (!o->unkC)
            func_80022D3C(o, o->unk6C);
        else
            func_80022C08(o, o->unk6C);
        break;
    case 2:
        break;
    case 3:
        func_80018828((PoolObj *)o);
        break;
    }
}


void func_80116FFC(ScoreDisplay *);
void func_801172E8(ScoreDisplay *);
void func_801178B8(ScoreDisplay *);
void func_80119404(ScoreDisplay *);
void func_80115D0C(ScoreDisplay *);
void func_80115214(ScoreDisplay *);
void func_801173FC(Obj *);
void func_80116C78(ScoreDisplay *);
void func_80115274(ScoreDisplay *);
void func_801158DC(ScoreDisplay *);

/* Dispatch the display update to the current stage. */
void func_800E91F8(ScoreDisplay *o) {
    switch (D_8009BCC8) {
    case 0:
        func_80116FFC(o);
        break;
    case 1:
        func_801172E8(o);
        break;
    case 3:
        func_801178B8(o);
        break;
    case 4:
        func_80119404(o);
        break;
    case 6:
        func_80115D0C(o);
        break;
    case 7:
        func_80115214(o);
        break;
    case 9:
        func_801173FC(&o->obj);
        break;
    case 10:
        func_80116C78(o);
        break;
    case 12:
        func_80115274(o);
        break;
    case 17:
        func_801158DC(o);
        break;
    }
}

void func_80117390(s32, s16, s16, s16, s16);
void func_8011767C(s32, s16, s16, s16, s16);
void func_80117C4C(s32, s16, s16, s16, s16);
void func_80119798(s32, s16, s16, s16, s16);
void func_801160A0(s32, s16, s16, s16, s16);
void func_801155A8(s32, s16, s16, s16, s16);
void func_80117790(s32, s16, s16, s16, s16);
void func_8011700C(s32, s16, s16, s16, s16);
void func_80115608(s32, s16, s16, s16, s16);
void func_80115C70(s32, s16, s16, s16, s16);

/* Spawn the current stage's score display at the given position. */
void func_800E92D4(s32 value, s32 x, s32 y, s32 z) {
    switch (D_8009BCC8) {
    case 0:
        func_80117390(value, x, y, z, 1);
        break;
    case 1:
        func_8011767C(value, x, y, z, 1);
        break;
    case 3:
        func_80117C4C(value, x, y, z, 1);
        break;
    case 4:
        func_80119798(value, x, y, z, 1);
        break;
    case 6:
        func_801160A0(value, x, y, z, 1);
        break;
    case 7:
        func_801155A8(value, x, y, z, 1);
        break;
    case 9:
        func_80117790(value, x, y, z, 1);
        break;
    case 10:
        func_8011700C(value, x, y, z, 1);
        break;
    case 12:
        func_80115608(value, x, y, z, 1);
        break;
    case 17:
        func_80115C70(value, x, y, z, 1);
        break;
    }
}

void func_800E9580(Obj *);

/* Initialize the actor, advance its animation and release it at state three. */
void func_800E94C8(Obj *o) {
    switch (o->unk4) {
    case 0:
        func_800E9580(o);
        o->unk4++;
        o->unk2E = 0;
        /* fall through */
    case 1:
        func_80022E44(o);
        if (o->unk5 == 0)
            o->unk5++;
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

extern void *D_8013A458[];

/* Reset the actor and select its draw priority and animation by subtype. */
void func_800E9580(Obj *o) {
    s32 priority = -10;

    o->unk1E = 10;
    o->unkD = 0;
    o->unkA = 0;
    if (o->unk3 == 0)
        priority = 1;
    o->unkF = priority;
    o->unk3C = D_1F8002D4[0];
    o->unk24 = D_8013A458[o->unk3];
    func_800229FC(o);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E95E4);

extern s8 D_80113DD0[][4];

/* Spawn up to six effects at signed offsets and copy the source model. */
void func_800E98A4(src, x, y, z) u8 *src; s16 x; s16 y; s16 z; {
    Obj *o = (Obj *)src;
    s32 i;
    for (i = 0; i < 6; i++) {
        Obj *p = func_800183E4();
        if (p) {
            s8 *offset = D_80113DD0[i];
            p->unk0 = 2;
            p->unk2 = 5;
            p->unk2E = 0;
            p->x.w = (x + *offset++) * 65536;
            p->y.w = (y + *offset++) * 65536;
            p->z.w = (z + *offset) * 65536;
            p->unkB8 = offset[1];
            p->unkF = -2;
            p->unkD = 0;
            p->unkA = 2;
            p->unk3 = i;
            p->unk8C = 4096;
            p->unk3C = o->unk3C;
            p->unk1E = o->unk1E;
            p->unk1D = o->unk1D;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E99DC);

void func_80113CB8(s32, s32, s32, s32, s32);

/* Spawn a short effect and occasionally a second object within the area limits. */
void func_800EA16C(s32 x, s32 y, s32 z, s32 suppress) {
    /* Keep the narrowed coordinates alive across allocation and reuse the stage pointer. */
    register s16 px asm("s6") = x;
    register s16 py asm("s7") = y;
    s16 pz = z;
    s32 option = suppress;
    register u16 *stage asm("v1");
    Obj *p;
    s32 limit;

    stage = &D_8009BCC8;
    if (*stage < 2 || *(s32 *)stage == 9) {
        if (*stage != 1 || !(D_8009C62B & 1)) {
            p = func_800183E4();
            if (p != NULL) {
                p->unk0 = 1;
                p->unk2 = 12;
                p->unk3 = 0;
                p->unk40->w = x << 16;
                p->y.w = y << 16;
                p->unk44->w = z << 16;
                p->unk20 = 4;
                p->unk22 = func_80022570() & 15;
            }
        }
        if (!(u8)option && !D_8009BC9B && D_8009BCC8 == 1 && D_8009BCCA < 2) {
            s32 left = D_8009C217;
            s32 right = D_8009C41C;

            if (right + left >= 30)
                return;
            limit = 25 - D_8009C272;
            if (limit > 0 && D_8009BCC1 < limit && !(func_80022570() & 15)) {
                /* Keep depth separate from the two coordinates passed in registers. */
                register s32 depth asm("v0") = pz;
                /* If allocation was skipped, p is unset. The callee ignores it. */
                func_80113CB8((s32)p, 0, px, py, depth);
            }
        }
    }
}


/* Probably: in stage 1 areas 0-1 (unless flag D_8009C62B&1), spawn a type-0xC/2 object at (x, y, z) for 8 frames. */
void func_800EA35C(s32 x, s32 y, s32 z) {
    Obj *p;
    if (D_8009BCA0.unk28 == 1 && D_8009BCA0.unk2A < 2 && !(D_8009C62B & 1)) {
        p = func_800183E4();
        if (p != NULL) {
            p->unk0 = 1;
            p->unk2 = 0xC;
            p->unk3 = 2;
            p->unk40->w = x << 16;
            p->y.w = y << 16;
            p->unk44->w = z << 16;
            p->unk20 = 8;
        }
    }
}

extern u8 D_800771FC[];
extern u8 D_80113E08[], D_80113E10[];
extern void **D_80113E18[];

/* Animate a stage effect and release it when finished or outside the camera. */
void func_800EA428(Obj *o) {
    /* Load the model and subtype before the initial property stores. */
    register u32 model asm("a0");
    register s32 subtype asm("v1");

    switch (o->unk4) {
    case 0:
        o->unk4++;
        model = D_1F8002D0;
        subtype = o->unk3;
        o->unk1E = 1;
        o->unkF = -30;
        o->unkA = 0;
        o->unk28 = D_800771FC;
        o->unk3C = model;
        if (!subtype) {
            o->unkC = D_80113E08[D_8009BCC8];
            o->unk20 = 90;
            func_8001FFE8(16);
        } else {
            o->unkC = D_80113E10[D_8009BCC8];
            func_8001FFE8(39);
        }
        o->unk24 = D_80113E18[D_8009BCC8][o->unkC];
        func_800229FC(o);
        break;
    case 1:
        if (!o->unk3) {
            if (func_80022A50(o))
                o->unk4 = 3;
            func_80022618(o, 1 - o->unk2E);
            if (--o->unk20 == -1)
                o->unk4 = 3;
        } else if (func_80022A50(o)) {
            o->unk4 = 3;
        }
        if (!func_80022E44(o))
            o->unk4 = 3;
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}


/* Probably: simple sub-type driven actor (0x3): type 1/2 fire event 0xE (arg 4/0)
   once, then wait for the animation (func_80022A50) before setting 0x4 = 2. */
void func_800EA5FC(Obj *o) {
    switch (o->unk3) {
    case 0:
        switch (o->unk6) {
        case 0:
            o->unk6++;
            break;
        case 1:
            func_80022A50(o);
            break;
        }
        break;
    case 1:
        switch (o->unk6) {
        case 0:
            func_80020058(0xE, 4);
            o->unk6++;
            break;
        case 1:
            if (func_80022A50(o)) {
                o->unk4 = 2;
            }
            break;
        }
        break;
    case 2:
        switch (o->unk6) {
        case 0:
            func_80020058(0xE, 0);
            o->unk6++;
            break;
        case 1:
            if (func_80022A50(o)) {
                o->unk4 = 2;
            }
            break;
        }
        break;
    }
}

/* Run the subtype animation while visible, then advance and release the object. */
void func_800EA6F4(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unk4++;
        break;
    case 1:
        func_80022E44(o);
        if (o->unk1) {
            switch (o->unk3) {
            case 0:
                switch (o->unk6) {
                case 0:
                    o->unk6++;
                    break;
                case 1:
                    func_80022A50(o);
                    break;
                }
                break;
            case 1:
                switch (o->unk6) {
                case 0:
                    func_80020058(0xE, 4);
                    o->unk6++;
                    break;
                case 1:
                    if (func_80022A50(o)) {
                        o->unk4 = 2;
                    }
                    break;
                }
                break;
            case 2:
                switch (o->unk6) {
                case 0:
                    func_80020058(0xE, 0);
                    o->unk6++;
                    break;
                case 1:
                    if (func_80022A50(o)) {
                        o->unk4 = 2;
                    }
                    break;
                }
                break;
            }
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

extern s16 D_80113E34[][6], D_80113E36[][6];
extern void **D_80113E38[][3];

/* Spawn a stage-specific effect and retain the first variant for later updates. */
void func_800EA86C(s32 type, s16 x, s16 y, s16 z) {
    s32 depth;
    /* Keep the variant separate from the signed index and reload the stage for each table. */
    register s32 pos asm("s0");
    register s16 variant asm("s2") = type;
    register volatile u16 *stage asm("a0");
    Obj *p = func_800183E4();

    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 27;
        p->x.w = x << 16;
        p->y.w = y << 16;
        depth = z << 16;
        /* Form the stage pointer between the depth calculation and the subtype store. */
        do {
            stage = &D_8009BCC8;
        } while (0);
        p->unk3 = variant;
        p->z.w = depth;
        p->unk1E = D_80113E34[*stage][0];
        p->unk3C = D_1F8002C8[D_80113E36[*stage][0]];
        if ((s16)type == 2 && *(s32 *)stage == 0x50000) {
            variant = 3;
        }
        pos = (s16)variant;
        p->unk24 = D_80113E38[D_8009BCC8][0][pos];
        func_800229FC(p);
        p->unkD = 0;
        p->unkA = 2;
        p->unk68 = 0;
        p->unk1C |= 128;
        p->unkF = D_800A53A7 - 1;
        if (!pos) {
            D_800A547C = p;
        }
    }
}

extern s16 D_80113F2C[][4];
extern void **D_80114D58[];
extern void **D_80114C98[];

/* Start a stage-specific animation, then fall and spin with intermittent drawing near expiry. */
void func_800EAA0C(Obj *o) {
    s16 *p;
    s32 angle;

    switch (o->unk4) {
    case 0:
        o->unk4++;
        o->unk20 = 60;
        o->unk28 = D_800771FC;
        o->unk8C = 0;
        o->unkD = 0;
        o->unk2E = 0;
        p = D_80113F2C[o->unk3];
        o->unk22 = *p++;
        o->unk6B = *p++;
        /* Reload the stage halfword after the combined stage and area test. */
        if (*(s32 *)&D_8009BCC8 == 0x30009)
            o->unk24 = D_80114D58[o->unkC][o->unk6B];
        else
            o->unk24 = D_80114C98[*(volatile u16 *)&D_8009BCC8 * 4 + o->unkC][o->unk6B];
        o->unk82 = *p;
        func_800229FC(o);
        break;
    case 1:
        o->unk82 += 40;
        if (o->unk82 > 1024)
            o->unk82 = 1024;
        o->y.w += o->unk82 * 256;
        if (o->unk22 & 1)
            angle = o->unk8C + 8;
        else
            angle = o->unk8C - 8;
        /* Finish the angle store before preparing the call arguments. */
        do {
            o->unk8C = angle & 255;
        } while (0);
        func_80022618(o, o->unk22);
        if (o->unk20 >= 30 || ((D_1F8001F8 + D_1F800198) & 1))
            func_80022E44(o);
        if (--o->unk20 == -1)
            o->unk4 = 2;
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

extern s16 D_80113F58[];

/* Probably: burst into 5 type-0x1E debris objects around (x, y, z) using offsets D_80113F58, inheriting 0xC/0x1E/0x3C/0xF. */
void func_800EAC50(Obj *o, s16 x, s16 y, s16 z) {
    s16 *d = D_80113F58;
    s32 i;
    Obj *p;
    for (i = 0; i < 5; i++) {
        p = func_800183E4();
        if (p != NULL) {
            p->unk0 = 1;
            p->unk2 = 0x1E;
            p->unkC = o->unkC & 0x7F;
            p->x.w = (x + *d++) << 16;
            p->y.w = (y + *d) << 16;
            p->z.w = z << 16;
            p->unk1E = o->unk1E;
            p->unkA = 2;
            p->unk3 = i;
            p->unk3C = o->unk3C;
            p->unkF = o->unkF;
            d++;
        }
    }
}

/* Initialize the sprite, update it, then blink for thirty ticks before release. */
void func_800EAD50(Obj *o) {
    /* Separate the state load and its increment across the dispatch. */
    register s32 state asm("a0") = o->unk4;
    s32 index;
    /* Keep the table index live while loading the sprite attributes. */
    register u32 texture asm("v1");

    switch ((u8)state) {
    case 0:
        {
            register s32 next asm("v0") = state + 1;
            o->unk4 = next;
        }
        o->unk1E = 20;
        o->unkF = -20;
        do {
            o->unk2E = 1;
        } while (0);
        index = o->unkC;
        o->unkD = 0;
        texture = D_1F8002D8;
        o->unk3C = texture;
        o->unk24 = (void *)D_800122B0[index];
        func_800229FC(o);
        break;
    case 1:
        func_80022E44(o);
        break;
    case 2:
        switch (o->unk5) {
        case 0:
            o->unk20 = 30;
            o->unk5++;
            break;
        case 1:
            if ((*(u16 *)&D_1F8001F8 >> 2) & 1) {
                func_80022E44(o);
            }
            if (--o->unk20 == -1) {
                o->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Follow the parent with the child, then signal the child and release the link. */
void func_800EAEA8(Obj *o) {
    Obj *parent = o->unk90;
    Obj *child = o->unk94;
    s32 step;

    switch (o->unk4) {
    case 0:
        if ((parent->unk0 && parent->unk4 == 1) || parent->unk4 == 2) {
            child->x.h.i = parent->x.h.i;
            child->y.h.i = parent->y.h.i;
            child->z.h.i = parent->z.h.i;
            step = parent->unk6;
            if (step >= 7)
                goto release;
            if (step >= 2) {
                if (child->unk0 || child->unk4 == 1)
                    break;
                o->unk4++;
                break;
            }
        }
    release:
        if (child->unk0 && child->unk4 == 1) {
            child->unk68 = 1;
            child->unk2E = 2;
        }
        o->unk4++;
        break;
    case 1:
        func_80018780(o);
        break;
    }
}

typedef struct OvlSpawnDef {
    s16 slot;    /* index into the scratchpad pointer table D_1F8002C8 */
    s16 pad2;
    void **anims; /* animation table, indexed by obj 0xC */
    s32 pad8;
} OvlSpawnDef;
extern OvlSpawnDef D_80113F70[];

/* Probably: init an object from its spawn definition (id 0x3): resource pointer, animation, face like the player, state 2. */
void func_800EAFC4(Obj *o) {
    u16 f;
    *(s16 *)((u8 *)o + 0x1E) = 0x13;
    *(s32 *)((u8 *)o + 0x3C) = D_1F8002C8[D_80113F70[o->unk3].slot];
    o->unk24 = D_80113F70[o->unk3].anims[o->unkC];
    func_800229FC(o);
    f = D_800A5398.unk2E;
    o->unkA = 2;
    *((u8 *)o + 0xD) = 0x80;
    o->unkF = -7;
    o->unk8C = 0;
    o->unk6B = 0;
    o->unk2E = f & 1;
    *((u8 *)o + 0x1C) |= 0x80;
    o->unk4++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB0A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB2C8);

void func_800EB0A0(Obj *);
void func_800EB2C8(Obj *);

/* Update the subtype and follow the player's draw order for subtype nine. */
void func_800EB6D8(Obj *o) {
    func_80022E44(o);
    switch (o->unk3) {
    case 0:
    case 1:
    case 2:
        func_800EB0A0(o);
        break;
    case 3:
    case 4:
        func_800EB2C8(o);
        break;
    case 9:
        o->unk1 = D_800A5399;
        o->unkF = D_800A53A7 - 1;
        if (func_80022A50(o))
            o->unk4 = 3;
        break;
    }
}

/* Initialize from the spawn table and dispatch animation updates by subtype. */
void func_800EB780(Obj *o) {
    u16 f;

    switch (o->unk4) {
    case 0:
        if (o->unk3 == 9) {
            o->unk4++;
            break;
        }
        o->unk1E = 0x13;
        o->unk3C = D_1F8002C8[D_80113F70[o->unk3].slot];
        o->unk24 = D_80113F70[o->unk3].anims[o->unkC];
        func_800229FC(o);
        f = D_800A53C6;
        o->unkA = 2;
        o->unkD = 0x80;
        o->unkF = -7;
        o->unk8C = 0;
        o->unk6B = 0;
        o->unk2E = f & 1;
        o->unk1C |= 0x80;
        o->unk4++;
        break;
    case 1:
        func_80022E44(o);
        switch (o->unk3) {
        case 0:
        case 1:
        case 2:
            func_800EB0A0(o);
            break;
        case 3:
        case 4:
            func_800EB2C8(o);
            break;
        case 9:
            o->unk1 = D_800A5399;
            o->unkF = D_800A53A7 - 1;
            if (func_80022A50(o))
                o->unk4 = 3;
            break;
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Probably: spawn a type-0x5C (id 9) copy of this object offset by (dx, dy, dz), sharing its resources and animation. */
void func_800EB954(Obj *o, s16 dx, s16 dy, s16 dz) {
    Obj *p = func_800183E4();
    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 0x5C;
        p->unk3 = 9;
        p->x = o->x;
        p->y = o->y;
        p->z = o->z;
        p->unk40->h.i += dx;
        p->y.h.i += dy;
        p->unk44->h.i += dz;
        p->unk1E = o->unk1E;
        p->unk3C = o->unk3C;
        p->unk24 = o->unk24;
        p->unk2C = o->unk2C;
        p->unk2E = o->unk2E;
        p->unkA = 2;
        *((u8 *)p + 0xD) = 0x80;
        p->unk8C = 0;
        p->unk6B = 0;
        p->unkF = -7;
        p->unk1C |= 0x80;
    }
}

/* Spawn the requested group of children at their parent's position. */
void func_800EBA70(s16 kind, Obj *parent) {
    s16 subtype, count, i;
    Obj *child;

    /* Only the six group IDs below define a subtype and count. */
    switch (kind) {
    case 0:
        subtype = 0;
        count = 1;
        break;
    case 8:
        subtype = 1;
        count = 1;
        break;
    case 9:
        subtype = 2;
        count = 1;
        break;
    case 5:
        subtype = 0;
        count = 0;
        break;
    case 6:
        subtype = 3;
        count = 2;
        break;
    case 7:
        subtype = 4;
        count = 4;
        break;
    }
    for (i = 0; i < count; i++) {
        child = func_800183E4();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 92;
            child->unk3 = subtype;
            child->unkC = i;
            child->x.w = parent->x.w;
            child->y.w = parent->y.w;
            child->z.w = parent->z.w;
            child->unk90 = parent;
        }
    }
}

/* Spawn eight evenly spaced particles in one of three colors. */
void func_800EBBAC(s32 color) {
    s32 i;
    u8 r, g, b;
    Obj *p;

    /* The caller maps three consecutive values to color indices 0 through 2. */
    switch (color) {
    case 0:
        r = 255;
        g = 48;
        b = 48;
        break;
    case 1:
        r = 48;
        g = 48;
        b = 255;
        break;
    case 2:
        r = 48;
        g = 255;
        b = 48;
        break;
    }
    for (i = 0; i < 8; i++) {
        p = func_800183E4();
        if (p != NULL) {
            p->unk0 = 1;
            p->unk2 = 0x5F;
            p->unk3 = color;
            p->unkA = 19;
            p->unkC = i;
            p->unk20 = 90;
            p->unk6B = 0;
            p->unkA5 = 12;
            p->unk2E = i << 5;
            p->unk84 = 176;
            switch (D_1F8001C8 & 1) {
            case 0:
                p->unk88 = ((p->unk2E - 64) & 255) << 4;
                break;
            case 1:
                p->unk88 = ((p->unk2E - 128) & 255) << 4;
                break;
            }
            p->unk30 = r;
            p->unk34 = g;
            p->unk8C = 0;
            p->unk38 = b;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBD20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC0E8);

extern u32 D_8009BCE0, D_8009BCE4;
extern void (*D_80113FA8[])(Obj *);

/* Set bounds and orientation, then choose a handler from the contact flags. */
void func_800EC384(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unkA4 = 0;
        o->unk6C = 21;
        o->unk6E = 42;
        o->unk68 = 0;
        o->unk69 = 0;
        o->unk5 = 0;
        o->unk6 = 0;
        o->unk4++;
        o->unk70 = 54;
        o->unk72 = 54;
        o->unk1E = o->unk6B;
        switch ((s16)D_1F8001C8) {
        case 0:
            o->unkA7 = 16;
            o->unk84 = 0;
            o->unk88 = 0;
            o->unk8C = 0;
            break;
        case 1:
            o->unkA7 = 17;
            o->unk84 = 0;
            o->unk88 = -1024;
            o->unk8C = 0;
            break;
        case 2:
            o->unkA7 = 17;
            o->unk84 = 0;
            o->unk88 = 2048;
            o->unk8C = 0;
            break;
        case 3:
            o->unkA7 = 17;
            o->unk84 = 0;
            o->unk88 = 1024;
            o->unk8C = 0;
            break;
        }
        o->unkF = 0;
        o->unkA = o->unkA7;
        if (o->unk3 < 32) {
            if (D_8009BCE0 & (1u << o->unk3)) {
                o->unkE = 1;
                o->unkD = 32;
            } else {
                o->unkE = 0;
            }
        } else {
            if (D_8009BCE4 & (1u << (o->unk3 - 32))) {
                o->unkE = 1;
                o->unkD = 32;
            } else {
                o->unkE = 0;
            }
        }
        o->unk98 = 0;
        break;
    case 1:
        if (func_80022E44(o) && !o->unk6) {
            if (o->unk69)
                o->unk5 = 1;
            else if (o->unk68)
                o->unk5 = 2;
        }
        if (o->unk5)
            D_80113FA8[o->unk5](o);
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_800187D4(o);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC5B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ECAB0);

/* Return immediately. */
void func_800ECF6C(void) {
}

extern u16 D_800A544E;

/* Project offsets from the player angle, then restore the saved offsets and wait ten ticks. */
void func_800ECF74(Obj *o) {
    /* Keep the angle across both projections and finish saving X after the other coordinates. */
    s32 length;
    register s32 angle asm("s0");

    switch (o->unk6) {
    case 0:
        {
            register Fix32 *p asm("v0");
            register s32 x asm("a1");
            register s32 y asm("v1");
            register s32 dy asm("a0");

            p = o->unk40;
            x = (u16)p->h.i;
            y = (u16)o->y.h.i;
            dy = o->unk88;
            o->unk7E = y;
            y = o->unk84;
            o->unk80 = 1;
            o->unk76 = dy;
            o->unk84 = 0;
            o->unk88 = 0;
            o->unk74 = y;
            do {
                o->unk7C = x;
            } while (0);
        }
        if (D_800A53C6 & 1)
            o->unk6 = 2;
        else
            o->unk6 = 1;
        break;
    case 1:
        angle = D_800A544E >> 4;
        length = o->unk80;
        goto project;
    case 2:
        angle = 256;
        angle -= (s16)D_800A544E >> 4;
        length = o->unk80;
    project:
        angle &= 255;
        o->unk84 = func_8002296C(angle, length) << 4;
        /* Store the projected offset before the optional reset. */
        *(volatile s32 *)&o->unk88 = func_8002293C(angle, o->unk80) << 4;
        if (!D_800A5436) {
            o->unk0 = 2;
            o->unk20 = 10;
            o->unk69 = 0;
            o->unk6 = 3;
            o->unk84 = o->unk74;
            o->unk88 = o->unk76;
        }
        break;
    case 3:
        if (--o->unk20 <= 0) {
            o->unk0 = 1;
            o->unk20 = 0;
            o->unk69 = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
    switch ((s16)D_800A544A) {
    case 0:
        o->unk80 = 1;
        break;
    case 1:
        o->unk80 = 2;
        break;
    case 2:
        o->unk80 = 3;
        break;
    default:
        o->unk80 = 4;
        break;
    }
}

/* Copy the child's visibility and follow its rotation after contact. */
void func_800ED15C(Obj *obj) {
    /* Preserve the parent and child separately across visibility checks. */
    register Obj *o asm("s0") = obj;
    register Obj *child asm("s1");

    switch (o->unk5) {
    case 0:
        child = o->unk94;
        func_80022E44(child);
        o->unk1 = child->unk1;
        if (!o->unk6)
            o->unk6++;
        if (o->unk69 & 2) {
            child = o->unk94;
            child->unk5 = 1;
            child->unk6 = 0;
            o->unk5 = 1;
            o->unk6 = 0;
        }
        break;
    case 1:
        child = o->unk94;
        func_80022E44(child);
        o->unk1 = child->unk1;
        switch (o->unk6) {
        case 0:
            o->unk7C = o->unk40->h.i;
            o->unk7E = o->y.h.i;
            o->unk80 = 0;
            o->unk8C = 4096;
            o->unk6++;
            /* fall through */
        case 1:
            {
                register s32 flags asm("v0") = D_800A53C6;
                flags &= 1;
                if (!flags) {
                    flags = -1;
                } else {
                    flags = 1;
                }
                /* Complete the direction store before reloading the substate. */
                do {
                    o->unk7A = flags;
                } while (0);
            }
            o->unk6++;
            /* fall through */
        case 2:
            child = o->unk94;
            /* Write the rotation even if the reset below clears it. */
            *(volatile s32 *)&o->unk8C = ((child->unk84 >> 3) + 4096) & 4095;
            if (!D_800A5436) {
                o->unk8C = 0;
                o->unk69 = 0;
                o->unk5 = 0;
                o->unk6 = 0;
            }
            break;
        }
        break;
    }
}

/* NONMATCHING: 0/126 code words differ, but jump-table alignment shifts the linked area overlays by eight bytes. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED2F4);


/* Probably: generic object lifecycle: 0 activate (state 0x10), 1 run (stages 4/12 use func_80018C8C), 2 advance, 3 free. */
void func_800ED4EC(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unk0 = 2;
        o->unkA = 0x10;
        o->unk4++;
        break;
    case 1:
        if (D_8009BCA0.unk28 == 4 || D_8009BCA0.unk28 == 12) {
            o->unk1 = 1;
            func_80018C8C(o);
        } else {
            func_80022E44(o);
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_800187D4(o);
        break;
    }
}

void func_80121468(void);
void func_8011B91C(void);

/* Probably: stage-dependent hook (stage 0 / stage 9). */
void func_800ED5BC(void) {
    if (D_8009BCA0.unk28 == 0) {
        func_80121468();
    } else if (D_8009BCA0.unk28 == 9) {
        func_8011B91C();
    }
}

/* Initialize the variant's bounds, update the animation and release the actor. */
void func_800ED604(Obj *o) {
    switch (o->unk4) {
    case 0:
        o->unk4++;
        if (o->unkC == 0) {
            o->unk6C = 4;
            o->unk6E = 8;
            o->unk70 = 170;
            o->unk72 = 340;
            o->unk3 = 1;
        } else if (o->unkC == 1) {
            o->unk6C = 6;
            o->unk6E = 8;
            o->unk70 = 170;
            o->unk72 = 340;
        } else if (o->unkC == 2) {
            o->unk6C = 6;
            o->unk6E = 8;
            o->unk70 = 40;
            o->unk72 = 180;
        } else if (o->unkC == 3) {
            o->unk6C = 6;
            o->unk6E = 8;
            o->unk70 = 100;
            o->unk72 = 200;
        }
        *(s32 *)((u8 *)o + 0xA0) = 0;
        break;
    case 1:
        func_80022D3C(o, 0x40);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(o);
        break;
    }
}

/* Probably: reset HUD block counters/markers and the object's motion state. */
void func_800ED734(Obj *o) {
    D_8009B698[8] = 0;
    D_8009B698[9] = 0;
    *(s16 *)(D_8009B698 + 0xC) = 0;
    *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
    *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
    o->unk80 = 0;
    o->unk82 = 0;
    o->unkB0 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
}

/* Probably: init a 10-frame state; heading 0x10 or 0xF0 depending on facing bit. */
void func_800ED788(Obj *o) {
    s32 a = 0x10;
    o->unk20 = 10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk88 = a;
    o->unk8C = 0;
}

/* Approach the target angle with steps of four, two or one. */
void func_800ED7B4(Obj *o) {
    register s32 angle __asm__("a1") = o->unk8C;
    /* Test the signed distance and its unsigned copy in separate registers. */
    register u32 diff __asm__("v0") = (u8)(D_80114638[o->unkB0] - angle);
    register s32 distance __asm__("v1");
    register u32 delta __asm__("a2");
    do {
        distance = diff;
    } while (0);
    delta = diff;
    if (distance) {
        diff = delta < 128;
        if (diff) {
            if (distance >= 4) diff = angle + 4;
            else if ((diff = distance < 2)) diff = angle + 1;
            else diff = angle + 2;
        } else {
            if (distance < 253) diff = angle - 4;
            else if ((diff = distance < 255)) diff = angle - 2;
            else diff = angle - 1;
        }
        o->unk8C = diff;
        o->unk8C = *(u8 *)&o->unk8C;
    }
}

extern u8 D_8011465C[];

/* Probably: set 0x8C from one of two per-index byte tables, chosen by flag. */
void func_800ED840(Obj *o, s16 flag) {
    if (flag) {
        o->unk8C = D_8011465C[o->unkB0];
    } else {
        o->unk8C = D_80114638[o->unkB0];
    }
}

/* Step the angle using the wrapped difference from the table entry. */
void func_800ED87C(Obj *o) {
    s32 angle = o->unk8C;
    /* Keep the low byte in v0 for the zero test, then compare the copy in a1. */
    register u32 diff __asm__("v0") = (u8)(D_8011465C[o->unkB0] - angle);
    register u32 delta __asm__("a1") = diff;
    if (diff) {
        diff = delta <= 128;
        o->unk8C = !diff ? angle + 1 : angle - 1;
    }
}

/* Probably: play sound 0x1C, start animation D_80010DB0, reset and enter sub-state 5. */
void func_800ED8C0(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unk24 = D_80010DB0;
    func_80022A24(o, 4);
    o->unk30 = 0;
    o->unk34 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
    o->unkAA = 0;
    o->unk6 = 5;
}

/* Probably: advance angle 0xB6 by HUD 0xE and toggle HUD byte 8 when crossing quadrant ranges. */
void func_800ED928(Obj *o) {
    u8 *h = D_8009B698;
    o->unkB6 += *(u16 *)(h + 0xE);
    if ((u16)o->unkB6 < 0x800) {
        h[8] = 1;
    }
    if ((u16)(o->unkB6 - 0x800) < 0x800) {
        D_8009B698[8] = 0;
    }
    if ((u16)(o->unkB6 + 0x7FF) < 0x800) {
        D_8009B698[8] = 0;
    }
    if ((u16)(o->unkB6 + 0xFFF) < 0x800) {
        D_8009B698[8] = 1;
    }
}

void func_8010DE48(Obj *);
void func_8010E444(Obj *);

/* Probably: move x by velocity 0x7C between two helper calls, then finish. */
void func_800ED9E0(Obj *o) {
    func_8010DE48(o);
    o->unk40->w += o->unk7C << 8;
    func_8010E444(o);
    func_80022924(o);
}

/* Steer one step toward the held direction and add a periodic rotation. */
void func_800EDA30(Obj *o) {
    /* Copy the masked delta before reusing its register for the unsigned comparison. */
    volatile u16 *pad = D_8009C9D8;
    s32 amplitude = 10;
    register u32 raw asm("v0");
    register u32 delta asm("a0");

    s32 current;
    s16 wave;

    if (!(*pad & 0xA0))
        o->unk76 = 0;
    if (*pad & 0x40)
        amplitude = 8;
    if (*pad & 0x80)
        o->unk76 = 0xF0;
    if (*pad & 0x20)
        o->unk76 = 0x10;
    current = o->unk88;
    raw = ((u16)o->unk76 - current) & 0xFF;
    delta = raw;
    if (raw) {
        if ((raw = delta < 128))
            o->unk88 = current + 1;
        else
            o->unk88 = current - 1;
    }
    if (D_8009BCC8 == 3)
        o->unk84 += 6;
    else
        o->unk84 += 4;
    wave = func_800229CC((u8)o->unk84, amplitude);
    o->unk8C = (o->unk88 + wave) & 0xFF;
}

/* Probably: animate, drift by D_8009BCAC/AE and x velocity 0x7C; on timer expiry finish. */
void func_800EDB40(Obj *o) {
    func_80022A50(o);
    o->unk40->w += D_8009BCA0.unkC << 7;
    o->y.w += D_8009BCA0.unkE << 7;
    func_8011068C(o);
    o->unk40->w += o->unk7C << 8;
    if (--o->unk20 <= 0) {
        o->unk20 = 0;
        func_8011070C(o);
        func_80022924(o);
    }
}

/* Probably: lift y by an amount depending on sub-type (0x3) and whether |index 0xB0| <= 5. */
void func_800EDBEC(Obj *o) {
    if (o->unkAD == 0) {
        if (o->unk3 != 0) {
            if ((u16)(o->unkB0 + 5) >= 11) {
                o->y.w += 0x50000;
            } else {
                o->y.w += 0x30000;
            }
        } else {
            if ((u16)(o->unkB0 + 5) >= 11) {
                o->y.w += 0xC0000;
            } else {
                o->y.w += 0x80000;
            }
        }
    }
}

/* Probably: unless flag 0xAD is set, push the actor down by 0x7C000 (gravity step). */
void func_800EDC80(Obj *o) {
    if (o->unkAD == 0) {
        o->y.w += 0x7C000;
    }
}

extern s16 D_8007D5D0[];

/* Spawn another object while the type-specific count is below its limit. */
void func_800EDCA8(Obj *o, s32 mode) {
    /* Reserve the unused local space below the saved registers. */
    s32 unused[2];
    /* Preserve the type pointer and mode, then reuse the count for the limit test. */
    register u8 *type asm("s1") = &D_8009C61A;
    register s32 saved asm("s0") = mode;
    register s32 count asm("v1") = o->unkE3;
    register s32 previous asm("a1") = count;
    Obj *child;

    if ((count = count < D_8007D5D0[*type])) {
        register s32 next asm("v0") = previous + 1;
        o->unkE3 = next;
        child = func_80018248();
        if (child) {
            child->unk0 = 1;
            child->unk2 = *type;
            child->unk5 = saved;
            child->unk6 = 0;
        }
    }
}

void func_800227A4(Obj *, s32, s32);

/* Probably: move by (0xB6, 0xB2), drift with the wind/scroll vector, then commit position. */
void func_800EDD2C(Obj *o) {
    func_800227A4(o, *(s16 *)&o->unkB6, o->unkB2);
    o->unk40->w += D_8009BCA0.unkC << 8;
    o->y.w += D_8009BCA0.unkE << 8;
    func_80022874(o);
}

/* Convert a signed turn to a wrapped byte angle. */
void func_800EDD9C(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    /* Keep the signed test separate from the scaled angle. */
    register s32 turn asm("v1");
    s32 angle;

    turn = o->unkB0;
    angle = turn;
    if (turn < 0) {
        angle = angle * 4 + 256;
        goto store;
    } else if (turn > 0) {
        angle *= 4;
    store:
        o->unkB6 = angle & 255;
    } else {
        o->unkB6 = 0;
        return;
    }
}

/* Probably: set HUD animation id (0x2C), call func_800EEF64, start anim, latch 0x2C into 0x2E. */
void func_800EDDDC(Obj *o, s16 id, s16 arg) {
    *(s16 *)(D_8009B698 + 0x2C) = id;
    func_800EEF64(o);
    func_80022A24(o, arg);
    *(s16 *)(D_8009B698 + 0x2E) = *(s16 *)(D_8009B698 + 0x2C);
}

/* Start the requested animation at the given frame when its id changes. */
void func_800EDE44(void *o, s32 id, s32 frame) {
    /* Keep the status pointer separate from the third argument until the frame is saved. */
    register u8 *h asm("a3") = D_8009B698;

    *(u16 *)(h + 0x2C) = id;
    if (*(u16 *)(h + 0x2E) != (u16)id) {
        *(u16 *)(h + 0x2C) = id;
        func_800EEF64(o);
        func_80022A24(o, frame);
        *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
    }
}

/* Probably: set HUD animation id (0x2C); if it differs from the current one (0x2E), restart the
   animation (inlined func_800EDDDC body, hence the second store). */
void func_800EDEBC(Obj *o, s32 id) {
    u8 *h = D_8009B698;
    *(u16 *)(h + 0x2C) = id;
    if (*(u16 *)(h + 0x2E) != (u16)id) {
        *(u16 *)(h + 0x2C) = id;
        func_800EEF64(o);
        func_80022A24(o, 0);
        *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
    }
}

extern u8 D_80011440[];
extern u8 D_80010C48[];

/* Probably: pick idle animation; a windy variant in stage 3 when D_8009BCAC != 0. */
void func_800EDF24(Obj *o) {
    if (D_8009BCA0.unk28 == 3 && D_8009BCA0.unkC != 0) {
        o->unk24 = D_80011440;
        func_800229FC(o);
    } else {
        o->unk24 = D_80010C48;
        func_80022A24(o, 3);
    }
    o->unk8C = 0;
}

/* Tilt according to the current frame and facing, then restore the idle animation. */
void func_800EDFA0(Obj *o) {
    switch (*(u16 *)o->unk24) {
    case 71:
        o->unk8C = 0;
        break;
    case 250 ... 252:
        if (o->unk2E & 1) {
            if (o->unk8C > 0)
                o->unk8C = -o->unk8C;
            o->unk8C -= 4;
            if (o->unk8C < -32)
                o->unk8C = -32;
        } else {
            if (o->unk8C < 0)
                o->unk8C = -o->unk8C;
            o->unk8C += 4;
            if (o->unk8C > 32)
                o->unk8C = 32;
        }
        break;
    default:
        if (o->unk2E & 1) {
            if (o->unk8C > 128)
                o->unk8C = (256 - o->unk8C) & 255;
            o->unk8C = (o->unk8C + 4) & 255;
            if (o->unk8C > 64) {
                if (D_8009BCC8 == 3 && D_8009BCAC) {
                    o->unk24 = D_80011440;
                    func_800229FC(o);
                } else {
                    o->unk24 = D_80010C48;
                    func_80022A24(o, 3);
                }
                o->unk8C = 0;
            }
        } else {
            if (o->unk8C < 128)
                o->unk8C = (256 - o->unk8C) & 255;
            o->unk8C = (o->unk8C - 4) & 255;
            if (o->unk8C < 192) {
                if (D_8009BCC8 == 3 && D_8009BCAC) {
                    o->unk24 = D_80011440;
                    func_800229FC(o);
                } else {
                    o->unk24 = D_80010C48;
                    func_80022A24(o, 3);
                }
                o->unk8C = 0;
            }
        }
        break;
    }
}

extern Obj *D_800A547C;

/* Probably: if 0xAC >= 2, make D_800A547C the current object (D_8009C650) and set its state 2/0. */
void func_800EE1A0(Obj *o) {
    if (o->unkAC >= 2) {
        D_8009C650 = D_800A547C;
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 2;
        D_8009C650->unk6 = 0;
    }
    o->unkAC = 0;
}

extern s32 D_8009BC9C;

/* Probably: like func_800EE1A0 (hand control to D_800A547C), then clear more state; sets 0xC7. */
void func_800EE1F0(Obj *o) {
    if (o->unkAC >= 2) {
        D_8009C650 = D_800A547C;
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 2;
        D_8009C650->unk6 = 0;
    }
    o->unkAC = 0;
    D_8009BC9C = 0;
    o->unkC7 = 1;
    o->unk9D = 0;
    o->unkC6 = 0;
    o->unkE3 = 0;
    D_8009B698[0] = 0;
}

extern s16 D_1F800238;
extern s16 D_80114530[2][8][2];

/* Choose an effect by player preset and spawn it at a frame-dependent offset. */
s16 func_800EE26C(void) {
    s32 effect = 0;
    Obj *p;
    s16 *d;
    Fix32 *x;

    switch (D_8009BCF8) {
    case 1:
        effect = 5;
        break;
    case 2:
        effect = (*(u16 *)&D_1F8001F8 & 1) + 5;
        break;
    case 3:
        effect = 1;
        break;
    }
    if (effect) {
        if (D_1F800238 < 6) {
            return 0;
        }
        p = func_800183E4();
        if (p) {
            p->unk0 = 1;
            p->unk2 = 78;
            /* Load the X pointer first and preserve the order of the three coordinate stores. */
            x = *(Fix32 *volatile *)&p->unk40;
            p->unk3 = D_8009BCF8 - 1;
            p->unkC = effect;
            d = D_80114530[0][(*(u16 *)&D_1F8001F8 + 2) & 7];
            *(volatile s16 *)&p->x.h.i = D_800A53AA;
            *(volatile s16 *)&p->y.h.i = D_800A53AE;
            *(volatile s16 *)&p->z.h.i = D_800A53B2;
            x->h.i += d[0];
            p->y.h.i += d[1];
            p->unk5 = 1;
        }
    }
    return effect;
}

/* Probably: spawn a type-0x31 effect at (x, y, z) with a random offset from D_80114530 (bank chosen by flag bit 0). */
void func_800EE3BC(s32 flag, s16 x, s16 y, s16 z) {
    Obj *p;
    s16 *d;
    if (func_800EE26C() == 0 && D_1F800238 >= 6) {
        p = func_800183E4();
        if (p != NULL) {
            p->unk0 = 1;
            p->unk2 = 0x31;
            p->unk3 = 1;
            p->x.h.i = x;
            p->y.h.i = y;
            p->z.h.i = z;
            d = D_80114530[flag & 1][*(u16 *)&D_1F8001F8 & 7];
            p->unk40->h.i += d[0];
            p->y.h.i += d[1];
        }
    }
}

/* Probably: play sound 0x1C, clear HUD byte 8 and the object's state bytes. */
void func_800EE4B0(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    D_8009B698[8] = 0;
    o->unkA7 = 0;
    o->unkAC = 0;
    o->unk9C = 0;
    o->unk9E = 0;
    o->unkAA = 0;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Reset movement on contact and choose a release animation by facing direction. */
void func_800EE50C(Obj *o) {
    Obj *e;
    u8 *h;

    if (o->unk69) {
        o->unkAA = 0;
        o->unk9E = 0;
        o->unkA7 = 0;
        o->unkAC = 0;
        o->unk9C = 0;
        o->unk8C = D_80114638[o->unkB0];
        if (o->unkBE & 8) {
            D_8009B698[8] = *(u8 *)&o->unk2E & 1;
            if ((o->unkBE & 1) != o->unk2E) {
                h = D_8009B698;
                *(u16 *)(h + 0x2C) = 8;
                if (*(u16 *)(h + 0x2E) != 8) {
                    *(u16 *)(h + 0x2C) = 8;
                    func_800EEF64(o);
                    func_80022A24(o, 0);
                    *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
                }
                func_80022A24(o, 2);
            } else {
                h = D_8009B698;
                *(u16 *)(h + 0x2C) = 17;
                if (*(u16 *)(h + 0x2E) != 17) {
                    *(u16 *)(h + 0x2C) = 17;
                    func_800EEF64(o);
                    func_80022A24(o, 0);
                    *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
                }
            }
            o->unk5 = 27;
        } else {
            func_800200EC(28, 127);
            D_8009B698[8] = 0;
            o->unk5 = 0;
        }
        o->unk6 = 0;
    }
    e = D_8009E454;
    if (e != NULL && e->unk2 == 0x14 && func_800431CC(o, 0, 0)) {
        func_800200EC(0x1C, 0x7F);
        D_8009B698[8] = 0;
        o->unkA7 = 0;
        o->unkAC = 0;
        o->unk9C = 0;
        o->unk9E = 0;
        o->unkAA = 0;
        o->unk5 = 0;
        o->unk6 = 0;
    }
}


/* Probably: release a held/grab state (sound 0x1C, clear grab fields) when flag 0x69
   is set, or when the held object (D_8009E454, type 0x14) reports contact. */
void func_800EE6E8(Obj *o) {
    Obj *e;

    if (o->unk69) {
        func_800200EC(0x1C, 0x7F);
        D_8009B698[8] = 0;
        o->unkA7 = 0;
        o->unkAC = 0;
        o->unk9C = 0;
        o->unk9E = 0;
        o->unkAA = 0;
        o->unk5 = 0;
        o->unk6 = 0;
    }
    e = D_8009E454;
    if (e != NULL && e->unk2 == 0x14 && func_800431CC(o, 0, 0)) {
        func_800200EC(0x1C, 0x7F);
        D_8009B698[8] = 0;
        o->unkA7 = 0;
        o->unkAC = 0;
        o->unk9C = 0;
        o->unk9E = 0;
        o->unkAA = 0;
        o->unk5 = 0;
        o->unk6 = 0;
    }
}

/* Apply velocity (0x80, 0x82, 8.8) to the actor position. */
void func_800EE7C0(Obj *o) {
    o->unk44->w += o->unk80 << 8;
    o->y.w += o->unk82 << 8;
}


/* Probably: keep facing bit of 0x2E, then set it from pad input D_8009C9D8 (0x20 / 0x80). */
void func_800EE7F0(Obj *o) {
    u16 f = o->unk2E & 1;
    volatile u16 *pad = D_8009C9D8;
    o->unk2E = f;
    if (*pad & 0x20) {
        o->unk2E = 0;
    } else if (*pad & 0x80) {
        o->unk2E = 1;
    } else {
        o->unk2E = f | 2;
    }
}

/* Probably: func_800EE7F0 plus flags 8 (pad 0x10) and 4 (pad 0x40). */
void func_800EE844(Obj *o) {
    u16 f = o->unk2E & 1;
    volatile u16 *pad = D_8009C9D8;
    volatile u16 *pad2;
    o->unk2E = f;
    if (*pad & 0x20) {
        o->unk2E = 0;
    } else if (*pad & 0x80) {
        o->unk2E = 1;
    } else {
        o->unk2E = f | 2;
    }
    pad2 = D_8009C9D8;
    if (*pad2 & 0x10) {
        o->unk2E |= 8;
    }
    if (*pad2 & 0x40) {
        o->unk2E |= 4;
    }
}

/* Probably: like func_800EEA38 but derives 0x2E from up/left/right input and the old facing bit. */
void func_800EE8E8(Obj *o) {
    volatile u16 *pad = D_8009C9D8;
    u16 f = o->unk2E & 1;
    o->unk2E = f;
    if (*pad & 0x10) {
        if (*pad & 0x80) {
            o->unk2E = 5;
        } else if (*pad & 0x20) {
            o->unk2E = 4;
        } else if (f) {
            o->unk2E = 7;
        } else {
            o->unk2E = 6;
        }
    } else {
        if (*pad & 0x80) {
            o->unk2E = 3;
        } else if (*pad & 0x20) {
            o->unk2E = 2;
        } else if (f) {
            o->unk2E = 3;
        } else {
            o->unk2E = 2;
        }
    }
}

/* Probably: variant of func_800EE8E8 (directional flags from pad input and facing). */
void func_800EE98C(Obj *o) {
    volatile u16 *pad = D_8009C9D8;
    u16 f = o->unk2E & 1;
    o->unk2E = f;
    if (*pad & 0x10) {
        if (*pad & 0x80) {
            o->unk2E = 5;
        } else if (*pad & 0x20) {
            o->unk2E = 4;
        } else if (f) {
            o->unk2E = 7;
        } else {
            o->unk2E = 6;
        }
    } else {
        if (*pad & 0x80) {
            o->unk2E = 1;
        } else if (*pad & 0x20) {
            o->unk2E = 0;
        } else if (f) {
            o->unk2E = 3;
        } else {
            o->unk2E = 2;
        }
    }
}

/* Probably: compute 0x2E direction flags from pad input D_8009C9D8 and current facing. */
void func_800EEA38(Obj *o) {
    volatile u16 *pad;
    if (o->unk2E & 1) {
        pad = D_8009C9D8;
        if (!(*pad & 0x10)) {
            o->unk2E = 3;
        } else if (*pad & 0x80) {
            o->unk2E = 5;
        } else {
            o->unk2E = 7;
        }
    } else {
        pad = D_8009C9D8;
        if (!(*pad & 0x10)) {
            o->unk2E = 2;
        } else if (*pad & 0x20) {
            o->unk2E = 4;
        } else {
            o->unk2E = 6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEAC0);

void func_800EEAC0(Obj *, u16);

/* Select a movement animation from speed and input and start it when it changes. */
void func_800EEDE0(u8 *data) {
    Obj *o = (Obj *)data;
    s32 speed;

    if (!o->unkB2) {
        *(u16 *)(D_8009B698 + 0x2C) = 0;
    } else {
        if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4) && o->unk4 == 1) {
            *(u16 *)(D_8009B698 + 0x2C) = 33;
        } else {
            speed = o->unkB2;
            if (speed < -323) {
                *(u16 *)(D_8009B698 + 0x2C) = 3;
            } else if (speed < -132) {
                *(u16 *)(D_8009B698 + 0x2C) = 2;
            } else if (speed < 0) {
                *(u16 *)(D_8009B698 + 0x2C) = 1;
            } else if (speed >= 324) {
                *(u16 *)(D_8009B698 + 0x2C) = 3;
            } else if (speed >= 133) {
                *(u16 *)(D_8009B698 + 0x2C) = 2;
            } else if (speed > 0) {
                *(u16 *)(D_8009B698 + 0x2C) = 1;
            }
        }
        if (o->unk3) {
            *(u16 *)(D_8009B698 + 0x2C) = 33;
        }
    }
    if (*(u16 *)(D_8009B698 + 0x2E) != *(u16 *)(D_8009B698 + 0x2C)) {
        func_800EEAC0(o, *(u16 *)(D_8009B698 + 0x2C));
        *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
    }
}

typedef struct {
    void *animation[90];
} CommonAnimations;

/* The shared animation table precedes the area jump tables. */
extern CommonAnimations D_800E7764;
INCLUDE_RODATA("asm/overlays/x00/nonmatchings/x00_common", D_800E7764);

/* Set the animation indexed by the current status entry. */
void func_800EEF64(Obj *o) {
    CommonAnimations table = D_800E7764;
    o->unk24 = table.animation[*(u16 *)(D_8009B698 + 0x2C)];
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEFEC);

/* NONMATCHING: 3/100 words differ. GCC computes response one from the flags on both speed branches. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF27C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF40C);

/* Apply vertical acceleration until contact or the transition speed is reached. */
s32 func_800EF6D4(Obj *o) {
    /* Keep the completion flag in the return register through the reset. */
    register s32 done asm("v0");

    o->unkAD = 0;
    func_800431CC(o, 0, 0);
    if (!(o->unk69 | o->unk9C | o->unk9E | o->pad9F[0] | o->unkBE)) {
        o->unkAD = 1;
        o->unk7E += 0x223;
        o->y.w += o->unk7E * 256;
        *(u16 *)(D_8009B698 + 0x20) = 0x21;
        if (o->unk7E >= 0x447) {
            done = 1;
            o->padCD[0] = 0;
            o->padCD[1] = 0;
            o->unkAD = 0;
            o->unk7E = 0;
            o->unk9C = 2;
            o->padC3 = 0;
            o->unk8C = 0;
        } else {
            return 0;
        }
    } else {
        o->unk7E = 0;
        o->unk9C = 0;
        do {
            done = 0;
        } while (0);
    }
    return done;
}


/* Probably: if flag 0x69 set nudge y down 2 px, then call func_800431CC(o, 0, 0). */
void func_800EF7B0(Obj *o) {
    if (o->unk69) {
        o->y.h.i += 2;
    }
    func_800431CC(o, 0, 0);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF7F0);

extern u8 D_8009C11D;
extern u8 D_8009C436;

/* Probably: returns 1 unless the current stage/area forbids something (stage 1/9 area 1 checks story flags and player x). */
s16 func_800EFEBC(void) {
    s16 r = 0;
    switch (D_8009BCA0.unk28) {
    case 1:
        if (D_8009BCA0.unk2A == 1) {
            if (D_8009C11D) {
                r = 1;
            }
        } else {
            r = 1;
        }
        break;
    case 9:
        if (D_8009BCA0.unk2A == 1) {
            if (D_8009C436 == 0) {
                if (D_800A5398.unk40->h.i >= 0x73) {
                    r = 1;
                }
            } else if (D_800A5398.unk40->h.i < 0x72) {
                r = 1;
            }
        } else {
            r = 1;
        }
        break;
    default:
        r++;
        break;
    }
    return r;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EFF88);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F01DC);

int rand(void);

/* Update the selected animation, occasionally restarting animation 76 in mode one. */
void func_800F0668(Obj *o) {
    u8 *h;

    switch (D_8009C377) {
    case 1:
        if (!(rand() & 63)) {
            h = D_8009B698;
            *(u16 *)(h + 0x2C) = 76;
            if (*(u16 *)(h + 0x2E) != 76) {
                *(u16 *)(h + 0x2C) = 76;
                func_800EEF64(o);
                func_80022A24(o, 0);
                *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
            }
        }
        if (func_80022A50(o)) {
            *(u16 *)(D_8009B698 + 0x2E) = 255;
        }
        break;
    case 2:
        h = D_8009B698;
        *(u16 *)(h + 0x2C) = 77;
        if (*(u16 *)(h + 0x2E) != 77) {
            *(u16 *)(h + 0x2C) = 77;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(o);
        break;
    case 3:
        h = D_8009B698;
        *(u16 *)(h + 0x2C) = 78;
        if (*(u16 *)(h + 0x2E) != 78) {
            *(u16 *)(h + 0x2C) = 78;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(o);
        break;
    case 4:
        h = D_8009B698;
        *(u16 *)(h + 0x2C) = 79;
        if (*(u16 *)(h + 0x2E) != 79) {
            *(u16 *)(h + 0x2C) = 79;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(o);
        break;
    case 5:
        h = D_8009B698;
        *(u16 *)(h + 0x2C) = 75;
        if (*(u16 *)(h + 0x2E) != 75) {
            *(u16 *)(h + 0x2C) = 75;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(o);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F07D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F10A4);

void func_8010E678(Obj *);

/* Probably: variable-height jump: while the jump button is held extend HUD timer 0x20 (up to 14, or 5 once released), re-pick velocity via func_8010E678. */
void func_800F198C(Obj *o) {
    u8 *h;
    u16 t;
    if (o->unk7E >= 0) {
        D_8009B698[8] = 1;
        o->unk6 = 2;
    }
    if (D_8009C9D8[0] & D_1F8003C6) {
        h = D_8009B698;
        if (h[8] != 0) {
            return;
        }
        if (++*(u16 *)(h + 0x20) >= 14) {
            h[8] = 1;
            o->unk6 = 2;
        }
    } else {
        u8 *h2;
        D_8009B698[8] = 1;
        h2 = D_8009B698;
        t = *(u16 *)(h2 + 0x20);
        if (t >= 5) {
            o->unk6 = 2;
            return;
        }
        *(u16 *)(h2 + 0x20) = t + 1;
    }
    func_8010E678(o);
}

/* Start animation four, optionally spawn a trailing effect and advance movement. */
void func_800F1A84(Obj *o) {
    u8 *h = D_8009B698;

    *(u16 *)(h + 0x2C) = 4;
    if (*(u16 *)(h + 0x2E) != 4) {
        *(u16 *)(h + 0x2C) = 4;
        func_800EEF64(o);
        func_80022A24(o, 0);
        *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
    }
    if (o->unkA7) {
        s16 x = o->x.h.i;
        s16 y = o->y.h.i;
        s16 z = o->z.h.i;
        Obj *p;
        s16 *d;

        if (func_800EE26C() == 0 && D_1F800238 >= 6) {
            p = func_800183E4();
            if (p != NULL) {
                p->unk0 = 1;
                p->unk2 = 0x31;
                p->unk3 = 1;
                p->x.h.i = x;
                p->y.h.i = y;
                p->z.h.i = z;
                d = D_80114530[0][*(u16 *)&D_1F8001F8 & 7];
                p->unk40->h.i += d[0];
                p->y.h.i += d[1];
            }
        }
    }
    func_800EDFA0(o);
    func_8010DE48(o);
    o->unk40->w += o->unk7C << 8;
    func_8010E444(o);
    func_80022924(o);
}

/* Select the wind animation, apply drift and steer. */
void func_800F1C00(Obj *o) {
    /* Keep the call argument in a0 while applying the two drift components. */
    register Obj *actor asm("a0");
    if (D_8009BCC8 == 3 && D_8009BCAC != 0) {
        *(u16 *)(D_8009B698 + 0x2C) = 0x35;
        if (*(u16 *)(D_8009B698 + 0x2E) != 0x35) {
            *(u16 *)(D_8009B698 + 0x2C) = 0x35;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
    } else {
        o->unk24 = D_80010C48;
        func_80022A24(o, 3);
    }
    func_80022A50(o);
    actor = o;
    do {
        o->unk40->w += D_8009BCAC * 128;
    } while (0);
    o->y.w += D_8009BCAE * 128;
    func_8011068C(actor);
    o->unk40->w += o->unk7C * 256;
    if (--o->unk20 <= 0) {
        o->unk20 = 0;
        func_8011070C(o);
        func_80022924(o);
    }
    func_800EDA30(o);
}

/* Probably: flag HUD byte 8, stop vertical motion, 10-frame heading state, sub-state 3. */
void func_800F1D3C(Obj *o) {
    s32 a = 0x10;
    D_8009B698[8] = 1;
    o->unk7E = 0;
    o->unk82 = 0;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk20 = 10;
    o->unk9C = 2;
    o->unk88 = a;
    o->unkAC = 1;
    o->unk6 = 3;
}

extern u8 D_8009C1C9;

/* Slow the horizontal movement, save the remaining speed and clear the held state. */
void func_800F1D90(Obj *o) {
    if (o->padC8[1]) {
        *(u16 *)(D_8009B698 + 0x2E) = 255;
    }
    o->unkA7 = 0;
    D_8009B698[8] = 0;
    func_800200EC(28, 127);
    o->unk9C = 0;
    if (o->unkAC >= 2) {
        D_8009C650 = D_800A547C;
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 2;
        D_8009C650->unk6 = 0;
    }
    o->unkAC = 0;
    if (o->unk7C > 0) {
        o->unk7C -= 208;
        if (o->unk7C < 0) {
            o->unk7C = 0;
        }
    } else {
        o->unk7C += 208;
        if (o->unk7C > 0) {
            o->unk7C = 0;
        }
    }
    o->unkB2 = o->unk7C;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unkA5 = 0;
    *(u16 *)(D_8009B698 + 0x20) = 0;
    if (D_8009C26E && o->unk3 != 1) {
        o->unk3 = 1;
        if (D_8009C1C9 != 255) {
            func_8001E31C(189, 1);
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1EF8);


/* Probably: play sound 0x1C, reset; if flag 0xBE&0x20, play sound 0x3E and spawn two effects at the object. */
void func_800F2940(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    D_8009B698[8] = 0;
    o->unk5 = 3;
    o->unk6 = 1;
    o->unkA7 = 0;
    o->unkAC = 0;
    o->unk9C = 0;
    o->unk8C = D_80114638[o->unkB0];
    if (o->unkBE & 0x20) {
        func_8001FFE8(0x3E);
        func_800EA16C(o->unk40->h.i, o->y.h.i, o->unk44->h.i, 0);
        func_800EA16C(o->unk40->h.i, o->y.h.i, o->unk44->h.i, 0);
    }
}

/* Probably: init a 10-frame state (heading by facing) and enter sub-state 3. */
void func_800F29FC(Obj *o) {
    s32 a = 0x10;
    o->unk20 = 10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unkAC = 1;
    o->unk9C = 2;
    o->unk88 = a;
    o->unk8C = 0;
    o->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F2A40);

/* Probably: flag HUD block (byte 8 = 1, byte 7 = facing flags) and enter sub-state 4/3. */
void func_800F324C(Obj *o) {
    D_8009B698[8] = 1;
    D_8009B698[7] = o->unk2E;
    o->unk9C = 2;
    o->unk20 = 10;
    o->unk5 = 4;
    o->unk7E = 0;
    o->unkAC = 1;
    o->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F329C);

/* Probably: play sound 0x1C, reset, then state 0x1F/1 if flag 0xBE&0x20 else 1/0. */
void func_800F36AC(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unkA7 = 0;
    o->unkAC = 0;
    o->unk9D = 0;
    o->unk8C = D_80114638[o->unkB0];
    if (o->unkBE & 0x20) {
        o->unk5 = 0x1F;
        o->unk6 = 1;
    } else {
        o->unk5 = 1;
        o->unk6 = 0;
    }
}

/* Probably: offset the held object according to the release direction. */
void func_800F3730(Obj *o) {
    switch ((s8)D_8009B698[7]) {
    case 0:
    case 2:
        o->unk40->h.i += 16;
        o->y.h.i += 4;
        break;
    case 1:
    case 3:
        o->unk40->h.i -= 16;
        o->y.h.i += 4;
        break;
    case 4:
        o->unk40->h.i -= 12;
        o->y.h.i -= 12;
        break;
    case 5:
        o->unk40->h.i -= 12;
        o->y.h.i -= 12;
        break;
    case 6:
    case 7:
        o->y.h.i -= 16;
        break;
    }
    o->unk69 = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F3810);

/* Probably: set two fields of the D_8009B698 block from byte-pair table D_80114570[unkB2]. */
void func_800F41C8(Obj *o) {
    u8 *t = &D_80114570[o->unkB2 * 2];
    *(u16 *)(D_8009B698 + 0xE) = t[0];
    *(u16 *)(D_8009B698 + 0x2) = t[1];
}

/* Same as func_800F41C8 with table D_80114578. */
void func_800F41FC(Obj *o) {
    u8 *t = &D_80114578[o->unkB2 * 2];
    *(u16 *)(D_8009B698 + 0xE) = t[0];
    *(u16 *)(D_8009B698 + 0x2) = t[1];
}

/* Position the object around its origin and advance the signed rotation. */
void func_800F4230(Obj *o, s32 phase, s32 angle) {
    s32 ang;
    u8 *h;
    s32 rotation, next;

    if (o->unk2E & 1) {
        ang = (0x1BF - angle) & 255;
        o->unk40->h.i = func_8002296C(ang, D_8009B698[1]) + o->unk30;
        o->y.h.i = func_8002293C(ang, D_8009B698[1]) + o->unk34;
        o->unk84 = 0;
        o->unk8C = 256 - (s16)phase * 4;
    } else {
        ang = (angle + 192) & 255;
        o->unk40->h.i = func_8002296C(ang, D_8009B698[1]) + o->unk30;
        o->y.h.i = func_8002293C(ang, D_8009B698[1]) + o->unk34;
        o->unk84 = 0;
        o->unk8C = (s16)phase * 4;
    }
    h = D_8009B698;
    rotation = *(s16 *)(h + 14);
    if (h[8]) {
        next = rotation - *(s16 *)(h + 2);
    } else {
        next = rotation + *(s16 *)(h + 2);
    }
    *(s16 *)(h + 14) = next;
}


/* Probably: start a fade, play sound 3 with arg, copy a byte of D_8009E454 into the HUD block. */
void func_800F4374(s16 a) {
    func_80028A74(0, 0, 0xFF, 2);
    func_80020058(3, a);
    D_8009B698[0xA] = D_8009E454->unkC;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F43D8);

/* Probably: start a hurt/knockback: HUD anim 4, timer 10, push away from facing (0x88/0x8C), sub-state 2/3. */
void func_800F5A44(Obj *o) {
    s32 vx;
    s32 vy;
    u8 *h = D_8009B698;
    *(u16 *)(h + 0x2C) = 4;
    if (*(u16 *)(h + 0x2E) != 4) {
        *(u16 *)(h + 0x2C) = 4;
        func_800EEF64(o);
        func_80022A24(o, 1);
        *(s16 *)(D_8009B698 + 0x2E) = *(s16 *)(D_8009B698 + 0x2C);
    }
    o->unkAC = 1;
    o->unk9C = 2;
    o->unk20 = 10;
    D_8009B698[8] = 1;
    o->unk7E = 0;
    o->unk82 = 0;
    o->unk84 = 0;
    vx = 0x10;
    if (o->unk2E & 1) {
        vx = 0xF0;
    }
    o->unk88 = vx;
    vy = 0xE8;
    if (o->unk2E & 1) {
        vy = 0x18;
    }
    o->unk8C = vy;
    o->unk5 = 2;
    o->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F5B1C);

/* Release the held object and select the next state from the direction buttons. */
void func_800F5F94(Obj *o) {
    volatile u16 *pad = D_8009C9D8;
    if (*pad & D_1F8003C6) {
        D_8009C618 = 0;
        D_8009B698[9] = 0;
        o->unk5 = 11;
        o->unk6 = 0;
        D_8009E454->unk69 = 0;
    }
    if (*pad & 0x10) {
        D_8009B698[9] = 0;
        o->unk5 = 11;
        o->unk6 = 0;
        D_8009E454->unk69 = 0;
    }
    if (*pad & 0x40) {
        s32 angle;
        Fix32 *p;
        s32 x;

        D_8009B698[9] = 0;
        o->unkAC = 1;
        o->unk9E = 0;
        o->unkB2 = 0;
        o->unk80 = 0;
        o->unk82 = 0;
        o->unk30 = 0;
        o->unk34 = 0;
        o->unk7C = 0;
        o->unk7E = 0;
        p = o->unk40;
        x = p->h.i;
        p->h.i = o->unk2E & 1 ? x + 14 : x - 14;
        angle = 16;
        o->unk20 = 10;
        o->unk84 = 0;
        if (o->unk2E & 1) {
            angle = 240;
        }
        o->unk5 = 2;
        o->unk6 = 3;
        o->unk88 = angle;
        o->unk8C = 0;
        D_8009E454->unk69 = 0;
    }
}

/* Probably: enter a 10-frame heading state, stop all motion, and step x 14 px in the facing direction. */
void func_800F60E0(Obj *o) {
    s32 a = 0x10;
    D_8009B698[9] = 0;
    o->unkAC = 1;
    o->unk9E = 0;
    o->unkB2 = 0;
    o->unk80 = 0;
    o->unk82 = 0;
    o->unk30 = 0;
    o->unk34 = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk20 = 10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk88 = a;
    o->unk8C = D_80114638[o->unkB0];
    {
        Fix32 *p = o->unk40;
        s32 x = p->h.i;
        p->h.i = (o->unk2E & 1) ? x + 14 : x - 14;
    }
    D_8009E454->unk69 = 0;
}

/* Probably: record the grabbed/target object (D_8009E454) position and test per-type whether it can be held; returns 1 if so. */
s16 func_800F6188(Obj *o) {
    Obj *e = D_8009E454;
    s16 r;
    o->unk30 = e->unk40->h.i;
    o->unk34 = e->y.h.i;
    r = 0;
    switch (e->unk2) {
    case 0xE:
        o->unkB8 = e->unk30 - e->unk40->h.i;
        o->unkBA = e->unk34 - e->y.h.i;
        break;
    case 0x14:
        r = func_80121FF4(o);
        break;
    case 0x34:
        r = func_8011BD20(o);
        break;
    case 0x1F:
        if (e->unk6A && (e->unk2E & 1) == (o->unk2E & 1)) {
            o->unk69 = 1;
            r = 1;
        }
        break;
    }
    return r;
}


/* Probably: place the actor on a circle around its origin (0x30/0x34 + 0xB8/0xBA)
   at angle `a` (mirrored when facing left), radius from the HUD block byte 1. */
void func_800F6298(Obj *o, s32 a) {
    s32 ang;

    if (o->unk2E & 1) {
        ang = (0x1BF - a) & 0xFF;
        o->unk40->h.i = func_800229CC(ang, D_8009B698[1]) + (o->unkB8 + o->unk30);
        o->y.h.i = func_8002299C(ang, D_8009B698[1]) + (o->unkBA + o->unk34);
        o->unk84 = 0;
        o->unk8C = 0x100 - (u8)a;
    } else {
        ang = (a + 0xC0) & 0xFF;
        o->unk40->h.i = func_800229CC(ang, D_8009B698[1]) + (o->unkB8 + o->unk30);
        o->y.h.i = func_8002299C(ang, D_8009B698[1]) + (o->unkBA + o->unk34);
        o->unk84 = 0;
        o->unk8C = (u8)a;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F63BC);

/* Probably: play sound 0x1C, start animation D_80010DB0, set 0x8C from index table, next sub-state. */
void func_800F6D98(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unkAA = 0;
    o->unk24 = D_80010DB0;
    func_80022A24(o, 4);
    o->unk88 = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F6E0C);

/* Probably: play sound 0x1C, start animation D_80010DB0, set 0x8C from index table, sub-state 5. */
void func_800F738C(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unkAA = 0;
    o->unk24 = D_80010DB0;
    func_80022A24(o, 1);
    o->unk88 = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unk6 = 5;
}

/* Probably: start an attack state (sound 0x1C, anim D_80010DB0, nudge x by 12 in facing direction). */
void func_800F73FC(Obj *o) {
    s32 x;
    Fix32 *p;
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unkAA = 0;
    o->unk24 = D_80010DB0;
    func_80022A24(o, 1);
    p = o->unk40;
    x = p->h.i;
    p->h.i = (o->unk2E & 1) ? x - 0xC : x + 0xC;
    o->unk88 = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F7490);

extern u8 D_80010E00[];

/* Probably: play sound 0x1C, start animation D_80010E00, set 0x8C from index table, next sub-state. */
void func_800F79C0(Obj *o) {
    if (o->unk5 != 0x49) {
        o->unkA2 = 1;
    }
    o->unkAC = 0;
    func_800200EC(0x1C, 0x7F);
    o->unkF = -8;
    o->unk24 = D_80010E00;
    func_80022A24(o, 4);
    o->unk8C = D_80114638[o->unkB0];
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F7A48);

/* Position the actor around the held object and advance the rotation angle. */
void func_800F7EDC(Obj *obj, s32 unused, s32 rotation) {
    /* Save the angle across the trig calls and keep each base separate from its offset. */
    register Obj *o asm("s1") = obj;
    register s32 angle asm("s2");
    register Obj *held asm("a0") = D_8009E454;
    register s16 phase asm("s0");
    register s16 result asm("v0");
    register u8 *h asm("v1");
    register s32 current asm("a0");

    angle = rotation;
    o->unk30 = held->unk40->h.i + o->unkB8;
    {
        register s32 y asm("v0") = held->y.h.i;
        register s32 dy asm("a0") = (s16)o->unkBA;
        register u32 flags asm("v1") = o->unk2E;
        o->unk34 = y + dy;
        if (flags & 1) {
            phase = (447 - angle) & 255;
            o->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + o->unk30;
            phase = func_8002299C(phase, D_8009B698[1]);
            result = func_8002299C(((D_8009E454->unk8C >> 4) + 112) & 255, D_8009E454->unk6C);
            {
                register u32 turn asm("a0") = (u8)angle;
                register s32 base asm("a1") = o->unk34;
                phase += base;
                o->unk84 = 0;
                o->unk8C = 256 - turn;
            }
        } else {
            phase = (angle + 192) & 255;
            o->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + o->unk30;
            phase = func_8002299C(phase, D_8009B698[1]);
            result = func_8002299C(((D_8009E454->unk8C >> 4) + 16) & 255, D_8009E454->unk6C);
            {
                register u32 turn asm("v1") = (u8)angle;
                register s32 base asm("a0") = o->unk34;
                phase += base;
                o->unk84 = 0;
                o->unk8C = turn;
            }
        }
    }
    /* Finish the Y store before reading the next angle and its signed step. */
    do {
        o->y.h.i = result + phase;
    } while (0);
    h = D_8009B698;
    current = *(s16 *)(h + 14);
    {
        register s32 next asm("v0");
        register s32 step asm("v0");
        if (h[8]) {
            step = *(s16 *)(h + 2);
            next = current - step;
        } else {
            step = *(s16 *)(h + 2);
            next = current + step;
        }
        *(s16 *)(h + 14) = next;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F808C);

/* Position the object around its origin and advance the signed rotation. */
void func_800F88A8(Obj *o, s32 phase, s32 angle) {
    s32 ang;
    u8 *h;
    s32 rotation, next;

    if (o->unk2E & 1) {
        ang = (0x1BF - angle) & 255;
        o->unk40->h.i = func_800229CC(ang, D_8009B698[1]) + o->unk30;
        o->y.h.i = func_8002299C(ang, D_8009B698[1]) + o->unk34;
        o->unk84 = 0;
        o->unk8C = 256 - (u8)angle;
    } else {
        ang = (angle + 192) & 255;
        o->unk40->h.i = func_800229CC(ang, D_8009B698[1]) + o->unk30;
        o->y.h.i = func_8002299C(ang, D_8009B698[1]) + o->unk34;
        o->unk84 = 0;
        o->unk8C = (u8)angle;
    }
    h = D_8009B698;
    rotation = *(s16 *)(h + 14);
    if (h[8]) {
        next = rotation - *(s16 *)(h + 2);
    } else {
        next = rotation + *(s16 *)(h + 2);
    }
    *(s16 *)(h + 14) = next;
}

s16 func_800450FC(u8 *, s16, s16);

/* Choose the landing animation or continue moving down and forward. */
void func_800F89E4(Obj *o) {
    u8 *h;

    if (o->unk69 || func_800431CC(o, 0, 0)) {
        if (o->unkBE & 8) {
            D_8009B698[8] = o->unk2E & 1;
            o->unk5 = 27;
            o->unk6 = 0;
            if ((o->unkBE & 1) != o->unk2E) {
                h = D_8009B698;
                *(u16 *)(h + 0x2C) = 8;
                if (*(u16 *)(h + 0x2E) != 8) {
                    *(u16 *)(h + 0x2C) = 8;
                    func_800EEF64(o);
                    func_80022A24(o, 0);
                    *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
                }
                func_80022A24(o, 2);
            } else {
                h = D_8009B698;
                *(u16 *)(h + 0x2C) = 17;
                if (*(u16 *)(h + 0x2E) != 17) {
                    *(u16 *)(h + 0x2C) = 17;
                    func_800EEF64(o);
                    func_80022A24(o, 0);
                    *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
                }
            }
        } else {
            o->unkA4 = 0;
            o->unkAA = 0;
            o->unk9E = 0;
            *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
            *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
            *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
            o->unk8C = D_80114638[o->unkB0];
            o->unk5 = 0;
            o->unk6 = 0;
        }
    } else {
        D_8009B698[9] = 0;
        o->y.h.i += 9;
        o->unk40->h.i += (o->unk2E & 1) ? -2 : 2;
        func_800450FC((u8 *)o, o->unk40->h.i, o->y.h.i);
        h = D_8009B698;
        *(u16 *)(h + 0x2C) = 10;
        if (*(u16 *)(h + 0x2E) != 10) {
            *(u16 *)(h + 0x2C) = 10;
            func_800EEF64(o);
            func_80022A24(o, 0);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        o->unk5 = 13;
        o->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F8C08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F937C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F96BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F9C7C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA14C);

/* Set 0x84 from 0x7A, mirrored (0x100 - x) when facing bit is set. */
void func_800FA3F4(Obj *o) {
    if (o->unk2E & 1) {
        o->unk84 = 0x100 - o->unk7A;
    } else {
        o->unk84 = o->unk7A;
    }
}

/* Accelerate the vertical adjustment with held input and limit the setting to 40 through 120. */
void func_800FA420(Obj *o) {
    u8 *h;
    s32 value;

    if (!(D_8009C9D8[0] & 16))
        *(u16 *)(D_8009B698 + 32) = 0;
    if (!(D_8009C9D8[0] & 64))
        *(u16 *)(D_8009B698 + 34) = 0;
    if (!D_8009B698[10]) {
        if ((D_8009C9D8[0] & 16) && !func_80042F20(o)) {
            h = D_8009B698;
            o->unk38 -= *(u16 *)(h + 32) << 8;
            *(u16 *)(h + 32) += 8;
            if (*(u16 *)(h + 32) > 512)
                *(u16 *)(h + 32) = 512;
            if (o->unk38 < (40 << 16))
                o->unk38 = 40 << 16;
        }
        if (D_8009C9D8[0] & 64) {
            h = D_8009B698;
            o->unk38 += *(u16 *)(h + 34) << 8;
            *(u16 *)(h + 34) += 8;
            if (*(u16 *)(h + 34) > 512)
                *(u16 *)(h + 34) = 512;
            if (o->unk38 > (120 << 16))
                o->unk38 = 120 << 16;
        }
    }
    value = *((s16 *)&o->unk38 + 1);
    o->unkB4 = value;
    if (value < 40)
        o->unkB4 = 40;
    if (*(s16 *)&o->unkB4 > 120)
        o->unkB4 = 120;
}

/* Probably: classify the player's current hold/charge level (0xB2 mode, 0xB4 amount) into 0/2/3, or 4 when HUD byte 0xA is set. */
s32 func_800FA5E0(void) {
    s32 r = 0;
    switch (D_800A5398.unkB2) {
    case 1:
        if (*(s16 *)&D_800A5398.unkB4 > 0x50) {
            r = 2;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0x28) {
            r = 2;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0) {
            r = 3;
        }
        break;
    case 2:
        if (*(s16 *)&D_800A5398.unkB4 > 0x50) {
            r = 2;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0x28) {
            r = 3;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0) {
            r = 3;
        }
        break;
    case 3:
        if (*(s16 *)&D_800A5398.unkB4 > 0x50) {
            r = 2;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0x28) {
            r = 3;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0) {
            r = 3;
        }
        break;
    case 4:
        if (*(s16 *)&D_800A5398.unkB4 > 0x50) {
            r = 2;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0x28) {
            r = 3;
        } else if (*(s16 *)&D_800A5398.unkB4 > 0) {
            r = 3;
        }
        break;
    }
    if (D_8009B698[0xA]) {
        r = 4;
    }
    return r;
}

/* Probably: set HUD animation 0x31; animation frame from 0x84 when 0xB4 > 0x28, else 15. */
void func_800FA6D0(Obj *o) {
    if (*(s16 *)&o->unkB4 > 0x28) {
        s32 fr = (o->unk84 >> 3) & 0xF;
        *(s16 *)(D_8009B698 + 0x2C) = 0x31;
        func_800EEF64(o);
        func_80022A24(o, fr);
    } else {
        *(s16 *)(D_8009B698 + 0x2C) = 0x31;
        func_800EEF64(o);
        func_80022A24(o, 0xF);
    }
    *(s16 *)(D_8009B698 + 0x2E) = *(s16 *)(D_8009B698 + 0x2C);
}

/* Copy byte 0x88 into word 0x8C. */
void func_800FA774(u8 *o) {
    *(s32 *)(o + 0x8C) = o[0x88];
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA780);

/* Probably: set jump velocity (0x7C x, 0x7E y) from facing and pad input (0x80 = stronger, 0x20 = weaker). */
void func_800FB04C(Obj *o) {
    if (o->unk2E & 1) {
        o->unk7C = -0x300;
        o->unk7E = -0x600;
        if (D_8009C9D8[0] & 0x80) {
            o->unk7C = -0x480;
            o->unk7E = -0x800;
        }
        if (D_8009C9D8[0] & 0x20) {
            o->unk7C = -0x200;
            o->unk7E = -0x400;
        }
    } else {
        o->unk7C = 0x300;
        o->unk7E = -0x600;
        if (D_8009C9D8[0] & 0x80) {
            o->unk7C = 0x200;
            o->unk7E = -0x400;
        }
        if (D_8009C9D8[0] & 0x20) {
            o->unk7C = 0x480;
            o->unk7E = -0x800;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB114);

/* Probably: hand control back (as func_800EE1F0) and reset the player's action state. */
void func_800FB38C(Obj *o) {
    o->unk9C = 1;
    if (o->unkAC >= 2) {
        D_8009C650 = D_800A547C;
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 2;
        D_8009C650->unk6 = 0;
    }
    o->unkAC = 0;
    D_8009BC9C = 0;
    o->unkC7 = 1;
    o->unk9D = 0;
    o->unkC6 = 0;
    o->unkE3 = 0;
    D_8009B698[0] = 0;
    o->unk8C = 0;
    if (o->unk9E) {
        D_8009E454->unk6A = 0;
    }
    o->unk9E = 0;
    o->unkAA = 0;
    o->unkA7 = 0;
    o->unkB0 = 0;
    D_8009B698[8] = 0;
    o->unkF = -8;
    o->unkA4 = 0;
    o->unk69 = 0;
    o->unk82 = 0;
    o->unk6++;
}


/* Probably: when the counter 0x98 changes, mirror it to the HUD/game state; at <= 0 trigger game over. */
void func_800FB464(Obj *o) {
    if (((u8 *)&D_1F800000)[0x1A4] == 0 && o->unk9A != o->unk98) {
        o->unk9A = o->unk98;
        D_8009B698[8] = 1;
        D_8009BCA0.unk38 = o->unk98;
        if (o->unk98 <= 0) {
            D_8009BCA0.unkA = 1;
            D_8009BCA0.unk0 = 1;
            func_80020C00(0);
            func_80020DDC(3);
        }
    }
}


/* Record the height limit and clamp Y or report a crossing beyond the margin. */
s32 func_800FB4EC(Obj *o) {
    s32 result = 0;
    if (D_8009C62B & 0x40) {
        if (o->y.h.i > -140) {
            result = 1;
            o->unk56 = -140;
            if (o->y.h.i > -124) {
                if (D_8009C1A5 == 255) {
                    result = 2;
                } else {
                    o->y.h.i = -140;
                }
            }
        }
    } else {
        if (o->y.h.i > -960) {
            result = 1;
            o->unk56 = -960;
            if (o->y.h.i > -944) {
                if (D_8009C1A5 == 255) {
                    result = 2;
                } else {
                    o->y.h.i = -960;
                }
            }
        }
    }
    return result;
}

/* Start the fast fall response and select a substate from the area and height limit. */
s32 func_800FB5A0(Obj *o) {

    if (D_8009BCA0.unk0)
        return 0;
    if (o->unk7E < 1664)
        return 0;
    D_8009B698[8] = 0;
    o->unkD1 = 0;
    o->unk0 = 3;
    /* Finish these state writes in order before testing the area. */
    *(volatile s16 *)&o->unkE0 = 140;
    *(volatile s16 *)&o->unkB2 = 0;
    *(volatile u8 *)&o->unk4 = 1;
    if (*(s32 *)&D_8009BCC8 == 0x2000E) {
        o->unk5 = 62;
        o->unk6 = 0;
        o->unk7 = 0;
    } else if ((*(s32 *)&D_8009BCC8 & 0x3FFFF) == 0x3000A) {
        /* Keep the height result and the switch operand separate. */
        register s32 result asm("a1") = 0;
        register s32 mode asm("v1");
        if (D_8009C62B & 0x40) {
            if (o->y.h.i > -140) {
                result = 1;
                o->unk56 = -140;
                if (o->y.h.i > -124) {
                    if (D_8009C1A5 == 255) {
                        result = 2;
                    } else {
                        o->y.h.i = -140;
                    }
                }
            }
        } else {
            if (o->y.h.i > -960) {
                result = 1;
                o->unk56 = -960;
                if (o->y.h.i > -944) {
                    if (D_8009C1A5 == 255) {
                        result = 2;
                    } else {
                        o->y.h.i = -960;
                    }
                }
            }
        }
        mode = result;
        switch (mode) {
        case 0:
            o->unk9C = 2;
            o->unkAC = 1;
            o->unk5 = 2;
            o->unk6 = 3;
            o->unk7 = 0;
            break;
        case 1:
            o->unk5 = 61;
            o->unk6 = 0;
            o->unk7 = 0;
            break;
        case 2:
            o->unk5 = 62;
            o->unk6 = 0;
            o->unk7 = 0;
            break;
        }
    } else {
        o->unk9C = 2;
        o->unkAC = 1;
        o->unk5 = 2;
        o->unk6 = 3;
        o->unk7 = 0;
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB774);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FC6B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FCEDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FD49C);

/* Start a transition and wait 180 frames before clearing the player flags. */
void func_800FDABC(Obj *o) {
    switch (o->unk6) {
    case 0:
        if (o->unk9E && (o->unk9E == 4 || o->unk9E == 7)) {
            D_8009E454->unk0 = 1;
        }
        if (D_8009BCA0.unk0 != 1) {
            D_8009BCAA = 1;
            D_8009BCA0.unk0 = 1;
            func_80020C00(0);
            func_80020DDC(3);
        }
        o->unk20 = 180;
        o->unkF = -8;
        o->unk1 = 1;
        o->unk6++;
        break;
    case 1:
        if (--o->unk20 == 0) {
            D_8009C619 = 0;
            D_8009C26E = 0;
            if (D_8009BCC8 != 10 || D_8009BCCA != 0) {
                D_8009BCA0.unk0 = 2;
            }
            o->unk6++;
        }
        break;
    case 2:
        break;
    }
}

/* Probably: (re)activate the object in a 10-frame heading state, state 1/2/3/0. */
void func_800FDBEC(Obj *o) {
    s32 a = 0x10;
    D_8009B698[8] = 0;
    o->unkE0 = 0x8C;
    o->unk0 = 3;
    o->unk9C = 2;
    o->unkAC = 1;
    o->unkD1 = 0;
    o->unk20 = 10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk88 = a;
    o->unk8C = 0;
    o->unk4 = 1;
    o->unk5 = 2;
    o->unk6 = 3;
    o->unk7 = 0;
}

/* Probably: apply wind drift, update 0x1 from frame parity unless HUD busy, then apply velocity. */
void func_800FDC58(Obj *o) {
    o->unk40->w += D_8009BCA0.unkC << 8;
    o->y.w += D_8009BCA0.unkE << 8;
    if (D_8009B698[8] == 0) {
        o->unk1 = D_1F8001F8 & 1;
    }
    o->unk40->w += o->unk7C << 8;
    o->y.w += o->unk7E << 8;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FDCEC);


/* Count two flags unless the current area or mode suppresses them. */
s32 func_800FE3D4(void) {
    /* Keep the first flag in a separate register while accumulating the result. */
    register s32 count asm("a0");
    s32 first = D_8009C363 != 0;

    count = first;
    if (D_8009C114 == 0xFF)
        count = first + 1;
    if (D_8009BCC8 == 0 && D_8009BCCA < 2)
        count = 0;
    if (D_8009BCF8 == 1)
        count = 0;
    return count;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE448);

/* Select a value by mode, stage and horizontal position in stage ten. */
s16 func_800FE764(Obj *o, s16 value) {
    switch (D_8009BCF8 & 3) {
    case 0:
        value = 1;
        if (*(s32 *)&D_8009BCC8 == 0x20003)
            value = 2;
        if (*(s32 *)&D_8009BCC8 == 10)
            value = o->unk40->h.i < 3200 ? 2 : 0;
        if (*(s32 *)&D_8009BCC8 == 0x3000A)
            value = 2;
        break;
    case 1:
        value = 2;
        if (*(s32 *)&D_8009BCC8 == 0x20000)
            value = 1;
        if (*(s32 *)&D_8009BCC8 == 0x30001)
            value = 1;
        if (*(s32 *)&D_8009BCC8 == 0x20003)
            value = 0;
        if (*(s32 *)&D_8009BCC8 == 10 && o->unk40->h.i > 3200)
            value = 0;
        if (*(s32 *)&D_8009BCC8 == 0x3000A)
            value = 2;
        break;
    case 2:
        value = 0;
        if (*(s32 *)&D_8009BCC8 == 0x20000)
            value = 1;
        if (*(s32 *)&D_8009BCC8 == 0x30001)
            value = 1;
        if (*(s32 *)&D_8009BCC8 == 0x20003)
            value = 6;
        if (*(s32 *)&D_8009BCC8 == 10 && o->unk40->h.i < 3200)
            value = 2;
        if (*(s32 *)&D_8009BCC8 == 0x3000A)
            value = 1;
        break;
    case 3:
        value = 2;
        if (*(s32 *)&D_8009BCC8 == 0x20003)
            value = 4;
        if (*(s32 *)&D_8009BCC8 == 10 && o->unk40->h.i < 3200)
            value = 4;
        if (*(s32 *)&D_8009BCC8 == 0x3000A)
            value = 4;
        break;
    }
    return value;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE970);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FF224);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FFAE8);

void func_800FC6B8(Obj *);
void func_800FCEDC(Obj *);
void func_800FD49C(Obj *);
void func_800FDABC(Obj *);
void func_800FDCEC(Obj *);

/* Dispatch the substate and skip the final update for two state-five modes. */
void func_80100AE0(Obj *o) {
    /* Keep the first comparison separate from the final skip count. */
    register s32 skip asm("a0");

    switch (o->unk5) {
    case 0:
        func_800FC6B8(o);
        break;
    case 1:
        func_800FCEDC(o);
        break;
    case 2:
        func_800FD49C(o);
        break;
    case 3:
        func_800FDABC(o);
        break;
    case 4:
        func_800FDCEC(o);
        break;
    }
    skip = 0;
    o->padA8[0] = 0;
    o->unkA6 = 0;
    if (!o->unk9E && o->unk4 == 5) {
        s32 first = o->unk5 == 0x40;
        skip = first;
        if (o->unk5 == 0x65)
            skip = first + 1;
    }
    if (!skip)
        func_80042C20(o);
}


/* Probably: reset state, start animation D_800108A8, invalidate HUD ids, set first-time flag D_8009C617, next sub-state. */
void func_80100BCC(Obj *o) {
    u8 *f;
    D_8009B698[8] = 0;
    o->unkA4 = 0;
    o->unkA5 = 0;
    o->unk9C = 0;
    o->unkAC = 0;
    o->unkB2 = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk8C = D_80114638[o->unkB0];
    *(s16 *)(D_8009B698 + 0x20) = 0;
    o->unk24 = D_800108A8;
    func_80022A24(o, 0);
    *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
    *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
    *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
    f = &D_8009C617;
    if (*f == 0) {
        *f = 1;
        D_8009BCA0.unk2 = 1;
    }
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80100C98);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801010D4);

void func_800F7490(Obj *);
void func_800F937C(Obj *);
void func_80108C70(Obj *);
void func_8010A3A0(Obj *);
void func_8010A794(Obj *);

/* Dispatch movement, clear the temporary flags and probe for contact. */
void func_80101470(Obj *o) {
    switch (o->unk5) {
    case 0:
        func_800F937C(o);
        break;
    case 3:
        o->unk2E &= 1;
        func_80108C70(o);
        break;
    case 4:
        o->unk2E &= 1;
        func_8010A794(o);
        break;
    case 5:
        o->unk2E &= 1;
        func_8010A3A0(o);
        o->unk8C = 0;
        break;
    case 6:
        func_800F7490(o);
        break;
    case 7:
        o->unk8C = 0;
        func_8010A3A0(o);
        if (o->unk69) {
            o->unk4 = 1;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
    o->padA8[0] = 0;
    o->unkA6 = 0;
    if (!o->unk9E)
        func_80042C20(o);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101574);

/* Probably: stage-dependent hook (stage 1 / stage 10). */
void func_80101D58(Obj *obj) {
    switch (D_8009BCA0.unk28) {
    case 1:
        func_8012228C(obj);
        break;
    case 10:
        func_8011BFF8(obj);
        break;
    }
}

/* Probably: set animation 0xD, spawn effect 2 at the object; current object (if type 2) to sub-state 2. */
void func_80101DAC(Obj *o) {
    o->unk20 = 0;
    func_800EDEBC(o, 0xD);
    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
    if (D_8009C650->unk2 == 2) {
        D_8009C650->unk6 = 2;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101E10);

/* Probably: put the current object D_8009C650 on top of this one (copy facing and x, y + 0xBA). */
void func_80102204(Obj *o) {
    Obj *p;
    o->unk20 = 0;
    func_800EDEBC(o, 0x23);
    o->unkAC = 3;
    o->unk9C = 0;
    p = D_8009C650;
    o->unk7C = 0;
    o->unk7E = 0;
    p->unk2E = o->unk2E & 1;
    o->unk40->h.i = p->unk40->h.i;
    p->y.h.i = o->y.h.i + o->unkBA;
    func_800ED840(o, 0);
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102290);

/* Probably: attach this actor to D_8009C650 (spawns effect 2 at its position, copies y offset). */
void func_8010254C(Obj *o) {
    Obj *p;
    o->unk20 = 0;
    func_800EDEBC(o, 0xD);
    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->unkAC = 3;
    o->unk9C = 0;
    p = D_8009C650;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk40->h.i = p->unk40->h.i;
    o->y.h.i = p->y.h.i - (p->unk72 - p->unk70);
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801025E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102978);

/* Probably: stop/reset motion, set 0x8C from the index table and copy it to the current object. */
void func_80102AC4(Obj *o) {
    o->unk69 = 0;
    o->unkAC = 3;
    o->unk9C = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk80 = 0;
    o->unk82 = 0;
    o->unkB2 = 0;
    func_800ED840(o, 0);
    D_8009C650->unk8C = (u8)o->unk8C;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102B28);

/* Probably: attach to the current object D_8009C650: copy its x, sit 0x70 above it, copy 0x8C. */
void func_8010300C(Obj *o) {
    Obj *p;
    o->unk20 = 0;
    func_800EDEBC(o, 0xD);
    o->unkAC = 3;
    o->unk9C = 0;
    p = D_8009C650;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk40->h.i = p->unk40->h.i;
    o->y.h.i = p->y.h.i - p->unk70;
    o->unk8C = (u8)p->unk8C;
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103090);

/* Probably: like func_80102204 with effect 2 spawned; carried object sits 0x70 above. */
void func_80103390(Obj *o) {
    Obj *p;
    o->unk20 = 0;
    func_800EDEBC(o, 0xD);
    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->unkAC = 3;
    o->unk9C = 0;
    p = D_8009C650;
    o->unk7C = 0;
    o->unk7E = 0;
    p->unk40->h.i = o->unk40->h.i;
    p->y.h.i = o->y.h.i + p->unk70;
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103420);

/* Probably: play sound 9, set animation 0xD, spawn effect 2 at the object, advance sub-state. */
void func_80103744(Obj *o) {
    o->unk20 = 0;
    func_8001FFE8(9);
    func_800EDEBC(o, 0xD);
    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->unk6++;
}

/* Move toward the other actor and advance on arrival or after eleven ticks. */
void func_801037A4(Obj *o) {
    s16 reached;

    if (o->unk6 == 1) {
        o->unk20++;
        func_8010DE48(o);
        o->unk40->w += o->unk7C * 256;
        o->unk7E += 8;
        if (o->unk7E > 1664)
            o->unk7E = 1664;
        if (o->unk7E < -1664)
            o->unk7E = -1664;
        func_80022924(o);
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + D_8009C650->unk70 >= D_8009C650->y.h.i) {
            o->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
            reached++;
        }
        if (o->unk7C < 0) {
            o->unk40->h.i -= 8;
            if (o->unk40->h.i <= D_8009C650->unk40->h.i) {
                o->unk40->h.i = D_8009C650->unk40->h.i;
                if (reached) {
                    o->unk20 = 0;
                    func_8001FFE8(9);
                    func_800EDEBC(o, 13);
                    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->unk6++;
                }
            }
        } else {
            o->y.h.i += 8;
            if (o->y.h.i + D_8009C650->unk70 >= D_8009C650->y.h.i) {
                o->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
                reached++;
            }
            o->unk40->h.i += 8;
            if (o->unk40->h.i >= D_8009C650->unk40->h.i) {
                o->unk40->h.i = D_8009C650->unk40->h.i;
                if (reached) {
                    o->unk20 = 0;
                    func_8001FFE8(9);
                    func_800EDEBC(o, 13);
                    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->unk6++;
                }
            }
        }
        if (o->unk20 > 10) {
            o->unk20 = 0;
            func_8001FFE8(9);
            func_800EDEBC(o, 13);
            func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
            o->unk6++;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801039E8);

/* Probably: reset actor state fields; 0x8C from the D_80114638 index table. */
void func_80103D10(Obj *o) {
    D_8009B698[8] = 0;
    o->unk9C = 0;
    o->unkA7 = 0;
    o->unkB2 = 0;
    o->unk7E = 0;
    o->unkAC = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unk5 = 0;
    o->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103D54);


/* Probably: hold the current object (D_8009C650) on a circle around this one: angle from the animation (mirrored when facing), radius 0x70+16. */
void func_80104028(Obj *o) {
    s32 a = *(u16 *)((u8 *)o->unk24 + 4);
    o->unk88 = a;
    if (o->unk2E & 1) {
        if (a < 0x41) {
            o->unk88 = 0x80 - a;
        } else if (a < 0xC0) {
            o->unk88 = 0x80 - a;
        } else {
            o->unk88 = 0x180 - a;
        }
    }
    D_8009C650->unk2E = o->unk2E & 1;
    D_8009C650->unk40->h.i = o->unk40->h.i + func_8002296C((u8)o->unk88, D_8009C650->unk70 + 0x10);
    D_8009C650->y.h.i = o->y.h.i + func_8002293C((u8)o->unk88, D_8009C650->unk70 + 0x10);
    D_8009C650->unk8C = (o->unk88 - 0xC0) & 0xFF;
}

s32 func_80042F20(Obj *);

/* Probably: carry the current object (D_8009C650) along with this one, move, and stop vertical motion when it lands or hits ground. */
void func_80104118(Obj *o) {
    Obj *c = D_8009C650;
    c->unk40->h.i = o->unk40->h.i;
    c->y.h.i = o->y.h.i + c->unk70;
    func_800EE7F0(o);
    func_8010E444(o);
    func_80022924(o);
    func_80022A50(o);
    if (o->unk7E > 0) {
        o->unk9C = 2;
        o->unk84 = 0;
        o->unk7E = 0;
        o->unk7 = 1;
    }
    func_800436CC((u8 *)o, o->unk40->h.i, (s16)(o->y.h.i + 0x10));
    if (func_80042F20(o)) {
        o->unk9C = 2;
        o->unk84 = 0;
        o->unk7E = 0;
        o->unk7 = 1;
    }
}

/* Probably: on button press, choose HUD animation 0xF (pad 0x40 held) or 0xE and enter sub-state 7 = 2. */
void func_801041F0(Obj *o) {
    if ((D_1F8001FC & D_1F8003C8) || (D_1F8001FC & D_1F8003C6)) {
        if (D_8009C9D8[0] & 0x40) {
            *(s16 *)(D_8009B698 + 0x2C) = 0xF;
        } else {
            *(s16 *)(D_8009B698 + 0x2C) = 0xE;
        }
        o->unk9C = 0;
        o->unk7E = 0;
        o->unk7 = 2;
    }
}

/* Probably: if a button (mask D_1F8001FC) is pressed/held, set HUD 0x2C = 15 and sub-state 7 = 2. */
void func_8010427C(Obj *o) {
    if ((D_1F8001FC & D_1F8003C8) || (D_1F8001FC & D_1F8003C6)) {
        *(s16 *)(D_8009B698 + 0x2C) = 0xF;
        o->unk7E = 0;
        o->unk7 = 2;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801042D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801049E4);


/* Probably: reset; if the current object is type 0x1C pick state 0x2A/0x2B by D_8009C619 and set 0xAB bit 7. */
void func_80104D84(Obj *o) {
    o->unk8C = D_80114638[o->unkB0];
    D_8009B698[8] = 0;
    o->unk9C = 0;
    o->unkA7 = 0;
    o->unkAC = 0;
    o->unk84 = 0;
    o->unkB2 = 0;
    o->unk7E = 0;
    if (D_8009C650->unk2 == 0x1C) {
        switch (D_8009C619) {
        case 1:
            o->unkAC = 0;
            o->unk5 = 0x2A;
            o->unk6 = 0;
            o->unkAB |= 0x80;
            break;
        case 2:
            o->unkAC = 0;
            o->unk5 = 0x2B;
            o->unk6 = 0;
            o->unkAB |= 0x80;
            break;
        default:
            o->unkAC = 0;
            o->unk5 = 0;
            o->unk6 = 0;
            break;
        }
    } else {
        o->unk5 = 0;
        o->unk6 = 0;
    }
}

/* Probably: begin an attack/grab: clear flags, HUD timer 14, mark 0xAB bit 7 for object 0x1C (D_8009C619 1-2), latch button 0xA7, sub-state 2/3. */
void func_80104E34(Obj *o) {
    Obj *c;
    u8 *h;
    D_8009B698[8] = 0;
    o->unkAD = 0;
    h = D_8009B698;
    c = D_8009C650;
    o->unkB2 = 0;
    *(s16 *)(h + 0x20) = 0xE;
    if (c->unk2 == 0x1C) {
        switch (D_8009C619) {
        case 1:
        case 2:
            o->unkAB |= 0x80;
            break;
        }
    }
    if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
        o->unkA7 = 1;
    }
    func_800ED788(o);
    o->unk5 = 2;
    o->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104F1C);

/* Update the linked actor, apply drift and change state when falling or touching ground. */
void func_80105820(Obj *o) {
    /* Prepare the actor argument before the separate X and Y movement updates. */
    register Obj *actor asm("a0");

    switch (o->unk7) {
    case 0:
        o->unk7C = 0;
        if (D_8009C650->unk2 == 41) {
            D_8009C650->unk5 = 3;
        } else {
            D_8009C650->unk5 = 1;
            o->unkAC = 0;
        }
        func_80020058(34, 35);
        o->unk7++;
        /* fall through */
    case 1:
        actor = o;
        do {
            o->unk40->w += D_8009BCAC << 8;
        } while (0);
        o->y.w += D_8009BCAE << 8;
        func_800ED9E0(actor);
        func_80022A50(o);
        /* Both paths finish the motion resets before checking input. */
        if (o->unk7E > 0) {
            *(volatile s32 *)&o->unk84 = 0;
            o->unk9C = 2;
            *(volatile s16 *)&o->unk7E = 0;
            o->unkAC = 1;
            if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4))
                o->unkA7 = 1;
            func_800ED788(o);
            o->unk5 = 2;
            o->unk6 = 3;
            o->unk7 = 0;
        }
        func_800436CC((u8 *)o, o->unk40->h.i, (s16)(o->y.h.i + 16));
        if (func_80042F20(o)) {
            *(volatile s32 *)&o->unk84 = 0;
            o->unk9C = 2;
            o->unkAC = 1;
            *(volatile s16 *)&o->unk7E = 0;
            if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4))
                o->unkA7 = 1;
            func_800ED788(o);
            o->unk5 = 2;
            o->unk6 = 3;
            o->unk7 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80105A14);

void func_8011BA78(Obj *);
void func_8011C914(Obj *);
void func_8011A7C0(Obj *);

/* Reset movement, then dispatch by the linked object's type. */
void func_80105D68(Obj *o) {
    if (o->unk6 == 0) {
        *(s16 *)(D_8009B698 + 0x20) = 0;
        o->unkC7 = 1;
        o->unk9D = 0;
        o->unkC6 = 0;
        o->unkE3 = 0;
        o->unk20 = 0;
        o->unkB2 = 0;
        o->unkB6 = 0;
        o->unkB0 = 0;
        o->unk8C = 0;
        o->unk2E &= 1;
        D_8009B698[0] = 0;
        func_800EDEBC(o, 13);
        o->unk7 = 0;
        o->unk6++;
    } else {
        switch (D_8009C650->unk2) {
        case 14:
            func_8011BA78(o);
            break;
        case 39:
            func_8011C914(o);
            break;
        case 61:
            func_8011A7C0(o);
            break;
        default:
            func_800EE1F0(o);
            o->unk9C = 0;
            o->unk69 = 0;
            o->unkAC = 0;
            o->unkB2 = 0;
            o->unk5 = 62;
            o->unk6 = 0;
            break;
        }
    }
}

void func_801104BC(Obj *);

/* Run a timed movement animation for forty or sixty ticks, then restore the angle. */
void func_80105EA0(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unkB2 = 0;
        func_800EDEBC(o, 40);
        func_8001FFE8(32);
        if (o->unkAB & 128) {
            o->unk0 = 3;
            o->unk20 = 60;
            o->unk6++;
        } else {
            o->unk20 = 40;
            o->unk6 = 2;
        }
        break;
    case 1:
        func_800EDD9C(o);
        if (o->unk7E > 1024) {
            o->unkAC = 1;
            D_8009B698[30] = 0;
            D_8009B698[31] = 0;
            func_800ED788(o);
            o->unk5 = 2;
            o->unk6 = 3;
        }
        func_800EDBEC(o);
        func_801104BC(o);
        func_800EDD2C(o);
        func_80022A50(o);
        if (--o->unk20 <= 0) {
            o->unk0 = 1;
            o->unkB2 = 0;
            o->unkAC = 0;
            o->unkAB = 0;
            o->unk8C = D_80114638[o->unkB0];
            o->unk4 = 1;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    case 2:
        o->unkAB = 1;
        o->unk2E = (o->unk2E & 1) | 2;
        o->unk6++;
        /* fall through */
    case 3:
        func_800EDD9C(o);
        if (o->unk7E > 1024) {
            o->unkAC = 1;
            D_8009B698[30] = 0;
            D_8009B698[31] = 0;
            func_800ED788(o);
            o->unk5 = 2;
            o->unk6 = 3;
        }
        func_800EDBEC(o);
        func_801104BC(o);
        func_800EDD2C(o);
        func_80022A50(o);
        if (--o->unk20 <= 0) {
            o->unk8C = D_80114638[o->unkB0];
            o->unkAB = 0;
            o->unk4 = 1;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

/* Run a timed animation with optional horizontal movement and restore the normal state. */
void func_80106100(Obj *o) {
    /* Separate the facing mask from the signed launch speed. */
    register u16 flags asm("v0");
    register s32 speed asm("a0");

    switch (o->unk6) {
    case 0:
        o->unkB2 = 0;
        func_800EDEBC(o, 41);
        func_80020058(37, 40);
        if (o->unkAB & 128) {
            o->unk0 = 3;
            o->unk20 = 60;
            o->unk6++;
        } else {
            o->unk20 = 30;
            o->unk6 = 2;
            func_800EDEBC(o, 54);
        }
        break;
    case 1:
        func_800EDD9C(o);
        func_800EDBEC(o);
        func_800EDD2C(o);
        func_80022A50(o);
        if (--o->unk20 <= 0) {
            o->unk0 = 1;
            o->unk8C = D_80114638[o->unkB0];
            o->unkB2 = 0;
            o->unkAC = 0;
            o->unkAB = 0;
            o->unk4 = 1;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    case 2:
        o->unkAB = 2;
        o->unkAC = 2;
        flags = o->unk2E & 1;
        o->unk2E = flags;
        speed = flags ? -640 : 640;
        o->unkB2 = speed;
        o->unk6++;
        /* fall through */
    case 3:
        func_800EDD9C(o);
        func_800EDBEC(o);
        func_800EDD2C(o);
        func_80022A50(o);
        if (--o->unk20 <= 0) {
            o->unk8C = D_80114638[o->unkB0];
            o->unkB2 = 0;
            o->unkAC = 0;
            o->unkAB = 0;
            o->unk4 = 1;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

void func_8011D4F4(void);
void func_8011CE24(void);

/* Probably: stage-dependent hook (stage 3 / stage 4). */
void func_801062E8(void) {
    switch (D_8009BCA0.unk28) {
    case 3:
        func_8011D4F4();
        break;
    case 4:
        func_8011CE24();
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010633C);


/* Probably: (re)initialise the player-like object: clear flags, clamp 0xB2 to +-0x144 by facing, sub-state 1. */
void func_8010664C(Obj *o) {
    o->unkC7 = 1;
    o->unk9D = 0;
    o->unkC6 = 0;
    o->unkE3 = 0;
    D_8009B698[0] = 0;
    o->unk28 = D_8007722C;
    o->unkAC = 0;
    o->unk6B = 0;
    o->unkA4 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
    D_8009B698[8] = o->unkBE & 1;
    if (D_8009B698[8] == 0) {
        if (o->unkB2 < -0x144) {
            o->unkB2 = -0x144;
        }
    } else {
        if (o->unkB2 > 0x144) {
            o->unkB2 = 0x144;
        }
    }
    o->unk6 = 1;
    o->unk2E = o->unkBE & 1;
}

/* Increase the turn at high speed and play a stage-specific sound every 32 ticks. */
void func_80106710(Obj *o) {
    u8 amount;
    s32 angle;

    if ((u16)(o->unkB2 + 324) > 648) {
        *(u16 *)(D_8009B698 + 0x2C) = 17;
        if (*(u16 *)(D_8009B698 + 0x2E) != 17) {
            o->unk84 = 0;
            func_800EEF64(o);
            func_800229FC(o);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        o->unkA4 = 1;
        amount = o->unk6B;
        if (amount < 255)
            amount += 2;
        o->unk6B = amount;
        if (o->unk2E & 1)
            angle = (256 - (o->unk6B >> 2)) & 255;
        else
            angle = o->unk6B >> 2;
        o->unk8C = angle;
        if (!(*(u16 *)&D_1F8001F8 & 31)) {
            switch (D_8009BCC8) {
            case 0:
                func_80020058(55, 2);
                break;
            case 1:
                switch (D_8009BCCA) {
                case 0:
                case 1:
                    func_80020058(63, 2);
                    break;
                case 3:
                    func_80020058(89, 2);
                    break;
                case 5:
                    func_80020058(144, 2);
                    break;
                }
                break;
            }
        }
    } else {
        func_800EEDE0((u8 *)o);
        func_800EE844(o);
        D_8009B698[8] = 0;
        o->unk9C = 0;
        o->unk88 = 0;
        o->unkA4 = 0;
        o->unk5 = 1;
        o->unk6 = 0;
    }
    func_80022A50(o);
    func_800EDD9C(o);
    o->y.w += 18 << 16;
}

/* Probably: enter state 0x10/2; when flags 0xA6 bits 1-2 set, also stop all motion. */
void func_801068E0(Obj *o) {
    o->unk9C = 1;
    o->unk88 = -0x100;
    o->unkA4 = 0;
    if (o->unkA6 & 6) {
        o->unkB2 = 0;
        o->unk80 = 0;
        o->unk82 = 0;
        o->unk7C = 0;
        o->unk7E = 0;
    }
    o->unk5 = 0x10;
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106928);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106F50);

/* NONMATCHING: 5/103 words differ. GCC sets the animation argument before storing the activity flags. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010731C);

/* NONMATCHING: 5/116 words differ. The animation argument moves ahead of the two activity flag stores. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801074B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107688);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107A58);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107E20);

/* Step sideways during animation 44 and return to normal movement. */
void func_8010810C(Obj *o) {
    switch (o->unk6) {
    case 0:
        D_8009B698[8] = o->unk0;
        D_8009B698[9] = 0;
        o->unk7C = 90;
        o->unk0 = 3;
        o->unkA3 = 2;
        o->unk8C = 0;
        o->unk7E = 0;
        o->unk9C = 0;
        o->unk9D = 0;
        o->unk9E = 0;
        o->pad9F[0] = 0;
        o->unkAD = 0;
        o->unk69 = 0;
        o->unk6++;
        o->unk2E &= 1;
        func_800EDEBC(o, 44);
        /* fall through */
    case 1:
        func_80022A50(o);
        if (D_1F8001C8 & 1)
            o->unk44->h.i += 2;
        else
            o->unk44->h.i -= 2;
        o->unk7C -= 2;
        if (o->unk7C == 0)
            o->unk6 = 9;
        break;
    case 9:
        D_8009BCA2 = 1;
        o->unkF = -8;
        o->unkA5 = 0;
        o->unk9C = 0;
        o->unkAC = 0;
        o->unkB2 = 0;
        o->unk7C = 0;
        o->unk7E = 0;
        *(u16 *)(D_8009B698 + 0x20) = 0;
        o->unk0 = 1;
        o->unk8C = D_80114638[o->unkB0];
        o->unk4 = 1;
        o->unk5 = 0;
        o->unk6 = 0;
        break;
    }
}

extern u8 D_80010F94[];

/* Probably: play sound 0x1C, start animation D_80010F94, set z from 0xF6, sub-state 3. */
void func_801082B0(Obj *o) {
    func_800200EC(0x1C, 0x7F);
    o->unkA3 = 1;
    o->unk24 = D_80010F94;
    func_80022A24(o, 2);
    o->unk44->h.i = o->unkF6;
    o->unk8C = D_80114638[o->unkB0];
    o->unkAC = 0;
    o->unk6 = 3;
}

/* Probably: reset object for a new state (0xF = -8, 0x8C from index table, state 1/0/0). */
void func_80108330(Obj *o) {
    o->unkF = -8;
    o->unkA5 = 0;
    o->unkA3 = 0;
    o->unk9C = 0;
    o->unkAC = 0;
    o->unkB2 = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk8C = D_80114638[o->unkB0];
    *(s16 *)(D_8009B698 + 0x20) = 0;
    o->unk4 = 1;
    o->unk5 = 0;
    o->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108388);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801087E4);

void func_8010E750(Obj *);

/* Update horizontal motion while a direction is held and reset on release. */
void func_80108B3C(Obj *o) {
    volatile u16 *pad = D_8009C9D8;
    if (*pad & 0xA0) {
        if ((*(u16 *)&D_1F8001F8 & 15) == 0) {
            func_80020058(36, 36);
        }
        switch (o->unk6) {
        case 0:
            o->unkB2 = (o->unk2E & 1) ? -512 : 512;
            o->unk80 = 0;
            o->unk82 = 0;
            o->unk7C = 0;
            o->unk7E = 0;
            func_800EDEBC(o, 32);
            o->padC3 = 1;
            o->unk6++;
            /* fall through */
        case 1:
            func_80022A50(o);
            func_800EDD9C(o);
            func_8010E750(o);
            func_800EDD2C(o);
            func_800EDBEC(o);
            if (!o->unkA6) {
                o->padC3 = 0;
                o->unk5 = 1;
                o->unk6 = 0;
            }
            break;
        }
    } else {
        u8 rotation = D_80114638[o->unkB0];
        o->padC3 = 0;
        o->unkB2 = 0;
        o->unk5 = 0;
        o->unk6 = 0;
        o->unk8C = rotation;
    }
}

/* Probably: state handler; on entry resets motion fields and sets anim 0x1E, then animates. */
void func_80108C70(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk8C = 0;
        o->unkB0 = 0;
        D_8009B698[8] = 0;
        o->unk69 = 0;
        o->unk7E = 0;
        o->unk82 = 0;
        o->unkAC = 0;
        o->unk2E &= 1;
        func_800EDEBC(o, 0x1E);
        o->unk6++;
    case 1:
        func_80022A50(o);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108D08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801091A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801094B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80109868);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80109D44);

/* Move vertically through two timed phases and signal the current task on completion. */
void func_80109FE0(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unkA4 = 0;
        o->unkA5 = 0;
        o->unk9C = 1;
        o->unk1 = 1;
        o->unkA7 = 0;
        o->unk0 = 4;
        o->unkB2 = 0;
        o->unk7C = 0;
        o->unk7E = 0;
        *(u16 *)(D_8009B698 + 32) = 0;
        o->unk8C = 0;
        o->unk20 = 30;
        o->unk22 = 0;
        func_800EE1F0(o);
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_8009C618 = 3;
        o->unk8C = 0;
        o->unk6++;
        break;
    case 1:
        if (o->unk7 && !(*(u16 *)&D_1F8001F8 & 3))
            func_8001FFE8(22);
        func_80022A50(o);
        func_800EDFA0(o);
        o->y.w += o->unk7E << 8;
        o->unk7E -= 48;
        func_800EDEBC(o, 4);
        if (--o->unk20 <= 0) {
            o->unk20 = 60;
            D_8009BCA0.unk3D = 3;
            D_8009BCA4 = 0;
            o->unk6++;
        }
        break;
    case 2:
        func_80022A50(o);
        func_800EDFA0(o);
        o->y.w += o->unk7E << 8;
        o->unk7E -= 48;
        func_800EDEBC(o, 4);
        if (o->unk20 && --o->unk20 <= 0) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
}

/* Reset movement and accelerate upward until the height threshold is crossed. */
void func_8010A1E4(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk9C = 1;
        o->unk1 = 1;
        o->unkA4 = 0;
        o->unkA5 = 0;
        o->unkA7 = 0;
        o->unk0 = 4;
        o->unkB2 = 0;
        o->unk7C = 0;
        o->unk7E = 0;
        *(u16 *)(D_8009B698 + 0x20) = 0;
        o->unk8C = 0;
        o->unk20 = 30;
        o->unk22 = 0;
        func_800EE1F0(o);
        o->unk8C = 0;
        o->unk6++;
        break;
    case 1:
        func_80022A50(o);
        func_800EDFA0(o);
        o->y.w += o->unk7E * 256;
        o->unk7E -= 0x30;
        if (o->unk7E < -0x570)
            o->unk7E = -0x570;
        func_800EDEBC(o, 4);
        if (o->y.h.i < -524) {
            func_8001E31C(0xA4, 0);
            o->unk4 = 5;
            o->unkF6 = 0;
            o->unk5 = 2;
            o->unk6 = 0;
        }
        break;
    }
}


/* Probably: reset HUD/object state, start animation D_800108A8, next sub-state. */
void func_8010A314(Obj *o) {
    D_8009B698[8] = 0;
    o->unkA5 = 0;
    o->unk9C = 0;
    o->unkAC = 0;
    o->unkB2 = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    *(s16 *)(D_8009B698 + 0x20) = 0;
    *(s16 *)(D_8009B698 + 0x2C) = 0;
    *(s16 *)(D_8009B698 + 0x2E) = 0;
    o->unk24 = D_800108A8;
    func_800229FC(o);
    o->unk8C = D_80114638[o->unkB0];
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A3A0);

/* Probably: like func_8010A314 but invalidates the HUD animation id (0x2E = 0xFFFF), sub-state 4. */
void func_8010A708(Obj *o) {
    D_8009B698[8] = 0;
    o->unkA5 = 0;
    o->unk9C = 0;
    o->unkAC = 0;
    o->unkB2 = 0;
    o->unk7C = 0;
    o->unk7E = 0;
    *(s16 *)(D_8009B698 + 0x20) = 0;
    *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
    *(s16 *)(D_8009B698 + 0x2C) = 0;
    o->unk24 = D_800108A8;
    func_800229FC(o);
    o->unk8C = D_80114638[o->unkB0];
    o->unk6 = 4;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A794);

/* Set the held object's activity by type and activate the last child in a chain. */
void func_8010AAD4(void) {
    Obj *child;

    switch (D_8009E454->unk2) {
    case 11:
        if (!D_8009E454->unk94) {
            D_8009E454->unk0 = 1;
        } else {
            D_8009E454->unk0 = 3;
        }
        /* fall through */
    case 21:
        if (D_8009E454->unk94) {
            D_8009E454->unk0 = 3;
            child = D_8009E454->unk94;
            if (!child->unk94) {
                child->unk0 = 1;
            } else {
                do {
                    /* Keep the activity value in the same register as the child test. */
                    register s32 active asm("v0") = 3;
                    child->unk0 = active;
                    child = child->unk94;
                } while (child->unk94);
                child->unk0 = 1;
            }
        } else {
            D_8009E454->unk0 = 1;
        }
        break;
    case 29:
    case 49:
        D_8009E454->unk0 = 1;
        break;
    case 20:
    default:
        D_8009E454->unk0 = 3;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010ABD0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B058);

void func_8010B058(void);

/* Probably: on button press start an action (state 2/0); returns 1 if started. */
s16 func_8010B208(Obj *o) {
    s32 r = 0;
    if (D_1F8001FC & D_1F8003C6) {
        D_8009C618 = 0;
        func_8010B058();
        if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
            o->unkA7 = 1;
        }
        r++;
        o->unk9C = 1;
        o->unk5 = 2;
        o->unk6 = 0;
    }
    return r;
}

extern u8 D_80010F0C[];

/* Probably: start animation D_80010F0C, flag HUD, play sound 0x1E, set HUD x speed from D_8009E454 0x6E by facing. */
void func_8010B2C0(Obj *o) {
    s32 v;
    u8 *h;
    o->unk24 = D_80010F0C;
    func_80022A24(o, 0);
    D_8009B698[4] = 1;
    D_8009E454->unk69 = 4;
    func_80020058(0x1E, 8);
    v = (D_8009E454->unk6E << 8) / 24;
    h = D_8009B698;
    *(s16 *)(h + 0x10) = (o->unk2E & 1) ? -v : v;
    o->unk88 = 0;
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B384);

/* Keep the saved offset from the contact object or move away when contact ends. */
void func_8010BB00(Obj *o) {
    /* Keep the candidate in a1 so the offset store follows the argument loads. */
    register Obj *other asm("a1");
    register s32 x asm("v1") = o->unk40->h.i;

    register s32 offset asm("v0") = (o->unk2E & 1) ? x - 6 : x + 6;
    *(s16 *)&o->padE4[4] = offset;
    other = D_8009E454;
    offset = (u16)o->y.h.i - 8;
    *(s16 *)&o->padE4[6] = offset;
    other = func_80059A40(o, other);
    if (!other) {
        register Fix32 *position asm("a1");
        o->unkF = -8;
        position = o->unk40;
        x = position->h.i;
        offset = (o->unk2E & 1) ? x + 8 : x - 8;
        position->h.i = offset;
        o->unk7C = 0;
        o->unk7E = 0;
        o->unkB2 = 0;
        o->unk80 = 0;
        o->unk82 = 0;
        o->unk9E = 0;
        o->unkAA = 0;
        o->unkAC = 1;
        func_800ED788(o);
        o->unk5 = 2;
        o->unk6 = 3;
    } else {
        o->unk40->h.i = other->unk40->h.i + o->unkB8;
        o->y.h.i = other->y.h.i + o->unkBA + 8;
        D_8009E454 = other;
        if (o->unk9E == 11) {
            o->unkF = -8;
            o->unk5 = 11;
            o->unk6 = 0;
        }
    }
}

/* Stop movement, step sideways and start the next action. */
void func_8010BC24(Obj *o) {
    o->unkF = -8;
    o->padA8[1] = 0;
    D_8009E454->unk0 = 1;
    /* Finish the timer and velocity stores before the stage check. */
    do {
        o->unk20 = 6;
    } while (0);
    o->unk9C = 1;
    o->unk80 = 0;
    o->unk82 = 0;
    o->unk7C = 0;
    do {
        o->unk7E = 0;
    } while (0);
    if (*(s32 *)&D_8009BCC8 == 0x30000) {
        Fix32 *p = o->unk40;
        s32 x = p->h.i;
        p->h.i = (o->unk2E & 1) ? x + 16 : x - 16;
    } else {
        volatile u16 *pad = D_8009C9D8;
        if (*pad & 0x80) {
            Fix32 *p = o->unk40;
            s32 x = p->h.i;
            p->h.i = x - 16;
        } else if (*pad & 0x20) {
            Fix32 *p = o->unk40;
            s32 x = p->h.i;
            p->h.i = x + 16;
        } else {
            Fix32 *p = o->unk40;
            s32 x = p->h.i;
            p->h.i = (o->unk2E & 1) ? x + 16 : x - 16;
        }
    }
    if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
        o->unkA7 = 1;
    }
    o->unk5 = 2;
    o->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010BD68);

/* Select a direction and angle from held buttons, then return to idle after ten ticks. */
void func_8010C0F8(Obj *o) {
    volatile u16 *pad;

    if (D_8009C1A5 != 255) {
        pad = D_8009C9D8;
        if (*pad & 0x20) {
            o->unk76 = 0;
            o->unkB6 = 0;
        }
        if (*pad & 0x80) {
            o->unk76 = 4;
            o->unkB6 = 128;
        }
    } else {
        pad = D_8009C9D8;
        if (!(*pad & 0xE0)) {
            if (o->unk20 && --o->unk20 <= 0) {
                if (o->unkB6 >= 64 && o->unkB6 < 192)
                    o->unk76 = 4;
                else
                    o->unk76 = 0;
                o->unk76 |= 8;
            }
        } else {
            o->unk20 = 10;
            if (*pad & 0x20) {
                if (*pad & 0x40) {
                    if (o->unkB6 >= 80 && o->unkB6 <= 112)
                        o->unkB6 = 224;
                    o->unk76 = 7;
                } else {
                    if (o->unk76 == 4 && (s16)o->unkB6 == 128)
                        o->unkB6 = 0;
                    o->unk76 = 0;
                }
            } else if (*pad & 0x80) {
                if (*pad & 0x40) {
                    if (o->unkB6 >= 16 && o->unkB6 <= 48)
                        o->unkB6 = 160;
                    o->unk76 = 5;
                } else {
                    if (o->unk76 == 0 && (s16)o->unkB6 == 0)
                        o->unkB6 = 128;
                    o->unk76 = 4;
                }
            } else if (*pad & 0x40) {
                if (o->unkB6 >= 48 && o->unkB6 <= 80)
                    o->unkB6 = 192;
                o->unk76 = 6;
            }
        }
    }
}

/* Set the two angles from the low four bits of the frame index. */
void func_8010C300(Obj *o) {
    switch (o->unk76 & 7) {
    case 0:
        o->unk7A = 0;
        break;
    case 1:
        o->unk7A = 32;
        break;
    case 2:
        o->unk7A = 64;
        break;
    case 3:
        o->unk7A = 96;
        break;
    case 4:
        o->unk7A = 128;
        break;
    case 5:
        o->unk7A = 160;
        break;
    case 6:
        o->unk7A = 192;
        break;
    case 7:
        o->unk7A = 224;
        break;
    }
    if (o->unk76 & 8)
        o->unk74 = 0;
    else
        o->unk74 = 0x200;
}

/* Choose one of eight directions and switch to the idle frame after ten ticks. */
void func_8010C398(Obj *o) {
    volatile u16 *pad = D_8009C9D8;

    if (!(*pad & 0xF0)) {
        if (o->unk20 && --o->unk20 <= 0) {
            if (o->unkB6 >= 64 && o->unkB6 < 192)
                o->unk76 = 4;
            else
                o->unk76 = 0;
            o->unk76 |= 8;
        }
    } else {
        o->unk20 = 10;
        if (*pad & 0x20) {
            if (*pad & 0x10) {
                if (o->unkB6 >= 144 && o->unkB6 <= 176)
                    o->unkB6 = 32;
                o->unk76 = 1;
            } else if (*pad & 0x40) {
                if (o->unkB6 >= 80 && o->unkB6 <= 112)
                    o->unkB6 = 224;
                o->unk76 = 7;
            } else {
                if ((s16)o->unkB6 == 128)
                    o->unkB6 = 0;
                o->unk76 = 0;
            }
        } else if (*pad & 0x80) {
            if (*pad & 0x10) {
                if (o->unkB6 >= 208 && o->unkB6 <= 240)
                    o->unkB6 = 96;
                o->unk76 = 3;
            } else if (*pad & 0x40) {
                if (o->unkB6 >= 16 && o->unkB6 <= 48)
                    o->unkB6 = 160;
                o->unk76 = 5;
            } else {
                if ((s16)o->unkB6 == 0)
                    o->unkB6 = 128;
                o->unk76 = 4;
            }
        } else if (*pad & 0x10) {
            if (o->unkB6 >= 176 && o->unkB6 <= 208)
                o->unkB6 = 64;
            o->unk76 = 2;
        } else if (*pad & 0x40) {
            if (o->unkB6 >= 48 && o->unkB6 <= 80)
                o->unkB6 = 192;
            o->unk76 = 6;
        }
    }
}


/* Probably: fly along angle 0xB6 at speed 0xB2 (clamped 0..0x400) with wind, then collide with the map. */
void func_8010C5D0(Obj *o) {
    if (o->unkB2 > 0x400) {
        o->unkB2 = 0x400;
    }
    if (o->unkB2 < 0) {
        o->unkB2 = 0;
    }
    o->unk40->w += D_8009BCA0.unkC << 8;
    o->y.w += D_8009BCA0.unkE << 8;
    o->unk80 = func_800229CC(o->unkB6, o->unkB2);
    o->unk82 = func_8002299C(o->unkB6, o->unkB2);
    o->unk40->w += o->unk80 << 8;
    o->y.w += o->unk82 << 8;
    func_80042F20(o);
    func_800436CC((u8 *)o, o->unk40->h.i, (s16)(o->y.h.i + 0x10));
    func_80043AB0((u8 *)o, o->unk40->h.i, o->y.h.i, (s16)o->unk2E);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C6E0);

/* Set the two angles from the low four bits of the frame index. */
void func_8010CB40(Obj *o) {
    switch (o->unk76 & 7) {
    case 0:
        o->unk7A = 0;
        break;
    case 1:
        o->unk7A = 32;
        break;
    case 2:
        o->unk7A = 64;
        break;
    case 3:
        o->unk7A = 96;
        break;
    case 4:
        o->unk7A = 128;
        break;
    case 5:
        o->unk7A = 160;
        break;
    case 6:
        o->unk7A = 192;
        break;
    case 7:
        o->unk7A = 224;
        break;
    }
    if (o->unk76 & 8)
        o->unk74 = 0;
    else
        o->unk74 = 0x200;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010CBD8);

void func_800EEFEC(Obj *, s32);

/* Launch upward, switch to a facing-dependent pose on descent and handle contact. */
void func_8010CE5C(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk9E = 0;
        o->unk69 = 0;
        o->unk9C = 1;
        o->padC8[2] = 0;
        o->unkAC = 0;
        o->unk7E = -1920;
        o->unk8C = 0;
        o->unkB0 = 0;
        o->unk7C = 0;
        *(s16 *)(D_8009B698 + 0x20) = 14;
        func_80020058(2, 4);
        func_800200EC(14, 127);
        o->unk6++;
        break;
    case 1:
        o->unk40->w += D_8009BCA0.unkC * 256;
        o->y.w += D_8009BCA0.unkE * 256;
        func_80022A50(o);
        if (o->unkA7)
            func_800EE3BC(0, o->x.h.i, o->y.h.i, o->z.h.i);
        func_800ED9E0(o);
        if (o->unk7E > -900)
            func_800EDFA0(o);
        func_80042F20(o);
        if (o->unk7E > 0) {
            *(s16 *)(D_8009B698 + 0x2C) = 4;
            func_800EDDDC(o, 4, 1);
            o->unkAC = 1;
            D_8009B698[8] = 1;
            o->unk7E = 0;
            o->unk82 = 0;
            o->unk9C = 2;
            o->unk20 = 10;
            o->unk84 = 0;
            o->unk88 = (o->unk2E & 1) ? 240 : 16;
            o->unk8C = (o->unk2E & 1) ? 64 : 192;
            o->unk5 = 2;
            o->unk6 = 3;
        }
        break;
    }
    /* The held-object slot stores the hit result here. */
    D_8009E454 = (Obj *)func_80059B58(o, 0);
    if (o->unk9E) {
        D_8009B698[8] = 0;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        o->unkAC = 0;
        o->unk9C = 0;
        o->unk7C = 0;
        o->unk7E = 0;
        o->unkB2 = 0;
        func_800EEFEC(o, (s32)D_8009E454 == 1);
    }
    func_800EE26C();
}

/* Probably: call func_800EDDDC(o, 0x44, 0) and switch to state 0x3E. */
void func_8010D094(Obj *o) {
    func_800EDDDC(o, 0x44, 0);
    o->unk69 = 0;
    o->unk9C = 0;
    o->unkAC = 0;
    o->unk5 = 0x3E;
    o->unk6 = 0;
}

/* Rotate through a slowing jump, then switch to a linked object or the next animation. */
void func_8010D0DC(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk7E = 768;
        o->unk9C = 2;
        o->unkAC = 1;
        o->unk69 = 0;
        o->unkB2 = 512;
        o->padC8[2] = 0;
        func_800EDEBC(o, 29);
        o->unk20 = 120;
        o->unk6++;
        /* fall through */
    case 1:
        {
            s32 angle = o->unk8C;
            o->unk8C = (o->unk2E & 1) ? angle + 16 : angle - 16;
        }
        o->unk80 = func_800229CC((s16)o->unkB6, o->unkB2);
        o->unk40->w += o->unk80 << 8;
        o->y.w += o->unk7E << 8;
        o->unkB2 -= 16;
        if (o->unkB2 < 0)
            o->unkB2 = 0;
        {
            /* Keep the timer and velocity in separate registers and reload speed for the contact test. */
            register s32 timer asm("v1") = (u16)o->unk20;
            register s32 velocity asm("v0") = (u16)o->unk7E;
            o->unk20 = timer - 1;
            *(volatile s16 *)&o->unk7E = velocity - 16;
        }
        if (o->unkAC == 2) {
            D_8009C650 = *(Obj **)o->padE4;
            D_8009B698[8] = 0;
            o->unkA7 = 0;
            o->unkA5 = 0;
            o->unk5 = 72;
            o->unk6 = 0;
            o->unk7 = 0;
            o->unkAB &= 127;
        } else if (o->unk7E < 0) {
            goto finish;
        } else if (o->unk69) {
            o->unk7E -= 16;
            o->unk69 = 0;
        } else if (func_800431CC(o, 0, 0)) {
            o->unk7E -= 16;
            o->unk69 = 0;
        } else if (o->unk20 <= 0) {
        finish:
            func_800EDDDC(o, 68, 0);
            o->unk69 = 0;
            o->unk9C = 0;
            o->unkAC = 0;
            o->unk5 = 62;
            o->unk6 = 0;
        }
        break;
    }
}

extern Frame8 D_80010F40[], D_80010F8C[];

/* Probably: alternate footstep sounds during movement and switch animations on side contact. */
void func_8010D2D4(Obj *o) {
    o->unkAC = 0;
    if (o->unk2E < 2) {
        switch (o->unk6) {
        case 0:
            o->unk8C = 0;
            D_8009B698[8] = 0;
            o->unk6++;
            /* fall through */
        case 1:
            func_80022A50(o);
            func_800EDD9C(o);
            func_800EEDE0((u8 *)o);
            func_800EDD2C(o);
            func_800EDBEC(o);
            if (!(*(u16 *)&D_1F8001F8 & 7)) {
                if (!(*(u16 *)&D_1F8001F8 & 15)) {
                    func_8001FFE8(0);
                } else {
                    func_8001FFE8(1);
                }
            }
            break;
        }
    } else {
        if ((*(u32 *)&o->unk2C & 0xA0000) == 0xA0000 && (o->pad9F[1] & 2)) {
            *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
            o->unk24 = D_80010F40;
            o->unkA2 = 1;
        } else if ((*(u32 *)&o->unk2C & 0xC0000) == 0xC0000 && (o->pad9F[1] & 1)) {
            *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
            o->unk24 = D_80010F8C;
            o->unkA3 = 1;
        } else {
            func_800EEDE0((u8 *)o);
        }
        o->unk5 = 0;
        o->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D464);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D678);

/* Probably: accelerate 0x7E downward (clamped at -0x800); sub-state 2 when 0xCC == 3. */
void func_8010D934(Obj *o) {
    o->unk7E -= 0x10;
    if (o->unk7E < -0x800) {
        o->unk7E = -0x800;
    }
    if (o->unkCC == 3) {
        o->unk6 = 2;
    }
}

/* Probably: init 10-frame state (heading by facing), state 2 / sub-state 3. */
void func_8010D978(Obj *o) {
    s32 a = 0x10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk88 = a;
    o->unkAC = 1;
    o->unk9C = 2;
    o->unk20 = 10;
    o->unk5 = 2;
    o->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D9BC);


/* Select a four-entry group and override the index when either flag is set. */
s32 func_8010DC68(Obj *o) {
    /* A narrow base keeps GCC from reusing the scaled index in the flag branch. */
    register s32 group asm("a1") = o->unkC1;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = D_8009C61B + base;

    if (D_8009BCF8 & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (D_8009C26E)
        index = 8;
    if (D_8009C36E)
        index = 8;
    return index;
}

/* Reduce horizontal speed in four bands and stop within eight units of zero. */
void func_8010DCCC(Obj *o) {
    /* Keep the last store separate so GCC does not merge the exits for different speed bands. */
    register Obj *actor asm("a3") = o;

    if (o->unkC1 & 1) {
        if ((u16)(o->unkB2 + 8) <= 16) {
            o->unkB2 = 0;
            return;
        } else if (o->unkB2 > 512) {
            o->unkB2 -= 32;
            return;
        } else if (o->unkB2 > 324) {
            o->unkB2 -= 16;
            return;
        } else if (o->unkB2 > 132) {
            o->unkB2 -= 12;
            return;
        } else if (o->unkB2 > 0) {
            o->unkB2 -= 8;
            return;
        } else if (o->unkB2 < -512) {
            o->unkB2 += 32;
            return;
        } else if (o->unkB2 < -324) {
            o->unkB2 += 16;
            return;
        } else if (o->unkB2 < -132) {
            o->unkB2 += 12;
            return;
        } else if (o->unkB2 < 0) {
            o->unkB2 += 8;
            return;
        }
    } else {
        if ((u16)(o->unkB2 + 8) <= 16) {
            o->unkB2 = 0;
            return;
        } else if (o->unkB2 > 512) {
            o->unkB2 -= 8;
            return;
        } else if (o->unkB2 > 324) {
            o->unkB2 -= 4;
            return;
        } else if (o->unkB2 > 132) {
            o->unkB2 -= 6;
            return;
        } else if (o->unkB2 > 0) {
            o->unkB2 -= 7;
            return;
        } else if (o->unkB2 < -512) {
            o->unkB2 += 8;
            return;
        } else if (o->unkB2 < -324) {
            o->unkB2 += 4;
            return;
        } else if (o->unkB2 < -132) {
            o->unkB2 += 6;
            return;
        } else if (o->unkB2 < 0) {
            actor->unkB2 += 7;
            return;
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010DE48);

/* NONMATCHING: 1/88 words differ. The narrow movement index adds a mask before the hold-time test. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E444);

typedef struct OvlJumpParm {
    s16 unk0;
    s16 unk2;   /* initial y velocity when HUD timer is 13 */
    s16 unk4;   /* initial y velocity when HUD timer is 0..12 */
    s16 pad6[7];
} OvlJumpParm;
extern OvlJumpParm D_801147B8[];

extern s16 D_801147B6[];

/* Apply gravity based on jump hold time and clamp vertical speed. */
void func_8010E5A4(Obj *o) {
    /* Keep the original frame and separate the speed and limit temporaries. */
    s32 unused[4];
    register Obj *actor asm("a1") = o;
    register u8 *h asm("v1");
    register s32 value asm("v1");
    register s32 signedSpeed asm("v0");
    register s32 speed asm("a0");
    register s32 velocity asm("v0");
    register s32 index asm("a3");
    register s32 slot asm("a2");
    register u16 limit asm("a0");

    do {
        h = D_8009B698;
    } while (0);
    signedSpeed = actor->unkB2;
    speed = signedSpeed;
    value = *(u16 *)(h + 0x20);
    if (signedSpeed < 0)
        speed = -speed;
    index = 0;
    if (value >= 13)
        goto falling;
    if (value >= 0) {
        velocity = (u16)actor->unk7E;
        value = (u16)D_801147B8[index].unk0;
        velocity += value;
    } else {
    falling:
        value = (s16)speed >> 7;
        velocity = (u16)actor->unk7E - 8;
        speed = (u16)D_801147B8[index].unk0 - value;
        velocity += speed;
    }
    do {
        /* Force the signed speed reload before applying the limit. */
        *(volatile s16 *)&actor->unk7E = velocity;
    } while (0);
    slot = index * 2;
    limit = *(u16 *)((u8 *)D_801147B6 + slot);
    value = actor->unk7E;
    if ((s16)limit < value) {
        actor->unk7E = limit;
        limit = *(u16 *)((u8 *)D_801147B6 + slot);
        value = actor->unk7E;
    }
    value = value < -(s16)limit;
    if (value) {
        register s16 lower asm("v0") = -limit;
        actor->unk7E = lower;
    }
}

/* Choose the vertical jump velocity for the current hold time. */
void func_8010E678(Obj *o) {
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->unkC1;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = D_8009C61B + base;
    s32 time;

    if (D_8009BCF8 & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (D_8009C26E)
        index = 8;
    if (D_8009C36E)
        index = 8;
    time = *(u16 *)(D_8009B698 + 0x20);
    switch (time) {
    case 0 ... 12:
        actor->unk7E = D_801147B8[index].unk4;
        break;
    case 13:
        actor->unk7E = D_801147B8[index].unk2;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E750);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010F1C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010F604);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010FAB0);

extern s16 D_80114860[][58], D_80114862[][58], D_80114864[][58], D_80114866[][58];
extern u16 D_801148B6[][58], D_801148B8[][58], D_801148BA[][58], D_801148BC[][58];

/* Slow the actor at one of four rates, then clamp speed to the movement group limit. */
void func_8010FFFC(Obj *o) {
    s32 unused[4]; /* Preserve the original 16-byte stack frame. */
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a3") = o;
    register s32 group asm("a1") = actor->unkC1;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = D_8009C61B + base;
    register s32 raw asm("a2");
    register s32 saved asm("t3");
    register s32 offset asm("a1");
    register s32 limit asm("a0");
    register s32 high asm("t2");
    register s32 middle asm("t0");
    register s32 low asm("t1");
    register s32 value asm("v0");
    register s32 speed asm("a0");

    if (D_8009BCF8 & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (D_8009C26E)
        index = 8;
    if (D_8009C36E)
        index = 8;
    saved = index;
    raw = (u16)actor->unkB2;
    if ((u16)(raw + 80) <= 160) {
        actor->unkB2 = 0;
        goto clamp;
    }
    /* Form the row offset in words before reusing the temporary for each speed adjustment. */
    value = index * (sizeof(D_80114860[0]) / sizeof(s32));
    offset = value << 2;
    value = (u32)raw << 16;
    high = *(s16 *)((u8 *)D_80114864 + offset);
    speed = value >> 16;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)D_801148B6 + offset);
    } else if (speed > (middle = *(s16 *)((u8 *)D_80114862 + offset))) {
        value = raw - *(u16 *)((u8 *)D_801148B8 + offset);
    } else if (speed > (low = *(s16 *)((u8 *)D_80114860 + offset))) {
        value = raw - *(u16 *)((u8 *)D_801148BA + offset);
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)D_801148BC + offset);
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)D_801148B6 + offset);
    } else if (speed < (value = -middle)) {
        value = raw + *(u16 *)((u8 *)D_801148B8 + offset);
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)D_801148BA + offset);
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)D_801148BC + offset);
    } else {
        goto clamp;
    }
    actor->unkB2 = value;

clamp:
    /* Rebuild the row offset after the speed write and keep each bound in a separate register. */
    index = saved;
    value = index * (sizeof(D_80114866[0]) / sizeof(s32));
    offset = value << 2;
    limit = index = *(s16 *)((u8 *)D_80114866 + offset);
    index = -index;
    if (actor->unkB2 < index)
        actor->unkB2 = (value = -limit);
    limit = value = *(s16 *)((u8 *)D_80114866 + offset);
    index = actor->unkB2;
    value = value < index;
    if (value)
        actor->unkB2 = limit;
}

/* Probably: accelerate the 0xB2 speed towards the facing direction (0xBE bit0),
   with stronger steps when reversing and clamped to +-0x500. */
void func_8011023C(Obj *o) {

    switch (o->unkBE & 1) {
    case 0:
        if (o->unkB2 < -0x144) {
            o->unkB2 += 0x20;
        } else if (o->unkB2 < -0x84) {
            o->unkB2 += 0x22;
        } else if (o->unkB2 < 0) {
            o->unkB2 += 0x26;
        } else if (o->unkB2 == 0) {
            o->unkB2 = 0x88;
        } else if (o->unkB2 < 0x144) {
            o->unkB2 += 0x10;
        } else if (o->unkB2 < 0x500) {
            o->unkB2 += 0x20;
        } else {
            o->unkB2 = 0x500;
        }
        break;
    case 1:
        if (o->unkB2 > 0x144) {
            o->unkB2 -= 0x20;
        } else if (o->unkB2 > 0x84) {
            o->unkB2 -= 0x22;
        } else if (o->unkB2 > 0) {
            o->unkB2 -= 0x26;
        } else if (o->unkB2 == 0) {
            o->unkB2 = -0x88;
        } else if (o->unkB2 > -0x144) {
            o->unkB2 -= 0x10;
        } else if (o->unkB2 > -0x500) {
            o->unkB2 -= 0x20;
        } else {
            o->unkB2 = -0x500;
        }
        break;
    }
}

extern s16 D_801148C6[][58], D_801148C8[][58], D_801148CA[][58];

/* Slow horizontal motion with the selected group's thresholds and stop near zero. */
void func_8011032C(Obj *o) {
    /* Preserve the actor while reusing the group and index registers for speed and table offsets. */
    register s32 group asm("a1") = o->unkC1;
    register s16 base asm("v0") = group << 2;
    register s32 index asm("v1") = D_8009C61B + base;
    register Obj *actor asm("t1") = o;
    register u16 raw asm("a2");
    s32 speed;
    register s32 high asm("t0");
    register s32 value asm("v0");
    register s32 low asm("a3");

    if (D_8009BCF8 & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (D_8009C26E)
        index = 8;
    if (D_8009C36E)
        index = 8;
    raw = o->unkB2;
    if ((u16)(raw + 80) <= 160) {
        o->unkB2 = 0;
        return;
    }
    index *= sizeof(D_80114860[0]);
    value = (s16)raw;
    high = *(s16 *)((u8 *)D_80114862 + index);
    speed = value;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)D_801148C6 + index);
        o->unkB2 = value;
    } else if (speed > (low = *(s16 *)((u8 *)D_80114860 + index))) {
        value = raw - *(u16 *)((u8 *)D_801148C8 + index);
        o->unkB2 = value;
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)D_801148CA + index);
        o->unkB2 = value;
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)D_801148C6 + index);
        o->unkB2 = value;
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)D_801148C8 + index);
        o->unkB2 = value;
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)D_801148CA + index);
        actor->unkB2 = value;
    }
}

extern u16 D_801148CC[][58], D_801148CE[][58], D_801148D0[][58], D_801148D2[][58];

/* Apply one of four deceleration rates according to speed and movement group. */
void func_801104BC(Obj *o) {
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->unkC1;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = D_8009C61B + base;
    register s32 raw asm("a1");
    s32 offset;
    register s32 high asm("t1");
    register s32 middle asm("a3");
    register s32 low asm("t0");
    register s32 value asm("v0");
    s32 speed;

    if (D_8009BCF8 & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (D_8009C26E)
        index = 8;
    if (D_8009C36E)
        index = 8;
    raw = (u16)actor->unkB2;
    if ((u16)(raw + 80) <= 160) {
        actor->unkB2 = 0;
        return;
    }
    /* Form the row offset in words before reusing the temporary for each speed adjustment. */
    value = index * (sizeof(D_80114860[0]) / sizeof(s32));
    offset = value << 2;
    value = (s16)raw;
    high = *(s16 *)((u8 *)D_80114864 + offset);
    speed = value;
    if (speed > high) {
        value = raw - *(u16 *)((u8 *)D_801148CC + offset);
    } else if (speed > (middle = *(s16 *)((u8 *)D_80114862 + offset))) {
        value = raw - *(u16 *)((u8 *)D_801148CE + offset);
    } else if (speed > (low = *(s16 *)((u8 *)D_80114860 + offset))) {
        value = raw - *(u16 *)((u8 *)D_801148D0 + offset);
    } else if (speed > 0) {
        value = raw - *(u16 *)((u8 *)D_801148D2 + offset);
    } else if (speed < (value = -high)) {
        value = raw + *(u16 *)((u8 *)D_801148CC + offset);
    } else if (speed < (value = -middle)) {
        value = raw + *(u16 *)((u8 *)D_801148CE + offset);
    } else if (speed < (value = -low)) {
        value = raw + *(u16 *)((u8 *)D_801148D0 + offset);
    } else if (speed < 0) {
        value = raw + *(u16 *)((u8 *)D_801148D2 + offset);
    } else {
        return;
    }
    actor->unkB2 = value;
}

extern u8 D_8009C980;

/* Set horizontal speed from the direction buttons and the current speed level. */
void func_8011068C(Obj *o) {
    /* Keep distinct actor copies for the moving and idle stores and widen the speed only for the shift. */
    register Obj *actor asm("a1") = o;
    register s16 speed asm("a0") = 0x200;
    register Obj *idle asm("a2") = actor;
    volatile u16 *pad;

    if (D_8009C978 == 7) {
        register s32 base asm("a0") = 0x200;
        speed = base >> (3 - D_8009C980);
    }
    pad = D_8009C9D8;
    if (*pad & 0x80) {
        register s16 left asm("v0") = -speed;
        actor->unk7C = left;
    } else if (*pad & 0x20)
        actor->unk7C = speed;
    else
        idle->unk7C = 0;
}

extern u8 D_8009C981;

/* Adjust vertical speed with the down button and clamp it to the movement range. */
void func_8011070C(Obj *o) {
    /* The narrow acceleration and wide shift operand reuse the same argument register. */
    register Obj *actor asm("a1") = o;
    register s16 accel asm("a0") = 0x20;

    if (D_8009C978 == 7) {
        register s32 base asm("a0") = 0x20;
        accel = base >> (3 - D_8009C981);
    }
    if (D_8009C9D8[0] & 0x40)
        actor->unk7E += accel;
    else
        actor->unk7E -= accel;
    if (actor->unk7E > 0x300)
        actor->unk7E = 0x300;
    if (actor->unk7E < 0xC0)
        actor->unk7E = 0xC0;
}

extern u16 D_80114C74[][6];
extern s16 D_80114C78[][6];
extern void **D_80114C7C[][3];

/* Initialize collision bounds, model, animation and variant state. */
void func_801107AC(Obj *o) {
    /* Keep the flags and variant in separate registers across the ordered stores. */
    register u32 flags asm("v0");
    register s32 variant asm("v1");

    o->unk6C = 32;
    o->unk6E = 64;
    o->unk70 = 30;
    o->unk72 = 60;
    o->unk1E = D_80114C74[o->unk3][0];
    o->unk3C = D_1F8002C8[D_80114C78[o->unk3][0]];
    o->unk24 = D_80114C7C[o->unk3][0][o->unkC];
    func_800229FC(o);
    o->unkA = 13;
    do {
        o->unkD = 128;
    } while (0);
    flags = o->unk1C;
    do {
        o->unkF = -7;
    } while (0);
    variant = o->unk3;
    o->unk8C = 0;
    do {
        o->unk6B = 0;
    } while (0);
    o->unk1C = flags | 0x80;
    if (variant == 2) {
        o->unkA5 = 0;
        o->unk0 = 2;
    } else {
        o->unkA5 = 1;
        o->unk98 = 2;
    }
    o->unk4++;
}

/* Fade an offset effect in and out while following the player's position. */
void func_801108E0(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk24 = D_80114C7C[o->unk3][0][o->unkC];
        func_800229FC(o);
        o->unk20 = 180;
        o->unkA5 = 1;
        o->unk6++;
        /* fall through */
    case 1:
        func_80022A50(o);
        o->unk20--;
        o->unk1 = D_800A5399;
        if (o->unk20 > 60) {
            o->unk6B = o->unk6B < 127 ? o->unk6B + 8 : o->unk6B;
        } else if (o->unk20 < 0) {
            o->unk6B = 0;
            o->unk4 = 3;
        } else {
            o->unk6B = o->unk6B ? o->unk6B - 2 : 0;
        }
        {
            /* Keep the flags separate from the loaded player coordinate. */
            register s32 flags asm("v0") = D_800A53C6;
            s32 x = D_800A53D8[1];
            o->unk40->h.i = (flags & 1) ? x + 2 : x - 2;
        }
        /* Keep position and draw priority stores in order. */
        *(volatile s16 *)&o->y.h.i = D_800A53AE - 8;
        *(volatile s16 *)&o->unk44->h.i = D_800A53DC[1];
        *(volatile u8 *)&o->unkF = D_800A53A7 + 1;
        break;
    }
}

/* Fade a player effect in and out while following the player's position. */
void func_80110A64(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk24 = D_80114C7C[o->unk3][0][o->unkC];
        func_800229FC(o);
        o->unkA5 = 1;
        o->unk88 = 0;
        o->unk20 = 180;
        o->unk6++;
        /* fall through */
    case 1:
        func_80022A50(o);
        o->unk20--;
        o->unk1 = 0;
        if (o->unk20 > 60) {
            o->unk6B = o->unk6B < 127 ? o->unk6B + 8 : o->unk6B;
        } else if (o->unk20 < 0) {
            o->unk6B = 0;
            o->unk4 = 3;
        } else {
            o->unk6B = o->unk6B ? o->unk6B - 2 : 0;
        }
        /* Keep position and draw priority stores in order. */
        *(volatile s16 *)&o->unk40->h.i = D_800A53D8[1];
        *(volatile s16 *)&o->y.h.i = D_800A53AE - 8;
        *(volatile s16 *)&o->unk44->h.i = D_800A53DC[1];
        *(volatile u8 *)&o->unkF = D_800A53A7 - 1;
        break;
    }
}

/* Probably: per-subtype update, then count down lifetime 0x22 (deactivate-ish flag at 0) and refresh it on hit (0x6A). */
void func_80110BD0(Obj *o) {
    switch (o->unk3) {
    case 0:
        func_801108E0(o);
        break;
    case 1:
        func_80110A64(o);
        break;
    }
    if (o->unk22 != 0) {
        if (--o->unk22 <= 0) {
            o->unk0 = 1;
        }
    }
    if (o->unk6A) {
        o->unk6A = 0;
        o->unk22 = 3;
    }
}

void func_800186E0(PoolObj *);

/* Initialize, update or release the actor, pausing during player states four and five. */
void func_80110C6C(Obj *o) {
    switch (o->unk4) {
    case 0:
        func_801107AC(o);
        break;
    case 1:
        if ((u32)(D_800A5398.unk0 - 4) < 2) {
            break;
        }
        func_80022E44(o);
        switch (o->unk3) {
        case 0:
            func_801108E0(o);
            break;
        case 1:
            func_80110A64(o);
            break;
        }
        if (o->unk22 && --o->unk22 <= 0) {
            o->unk0 = 1;
        }
        if (o->unk6A) {
            o->unk6A = 0;
            o->unk22 = 3;
        }
        break;
    case 2:
        o->unk4 = 3;
        break;
    case 3:
        func_800186E0((PoolObj *)o);
        break;
    }
}

/* Spawn a type-0xA object at the player position (D_800A53A8..B0). */
void func_80110DA0(s32 a0, s32 a1, s32 a2) {
    Obj *p;
    if ((p = func_80018248()) != NULL) {
        p->unk0 = 1;
        p->unk2 = 0xA;
        p->unk3 = a0;
        p->unkC = a1;
        p->x.w = D_800A5398.x.w;
        p->y.w = D_800A5398.y.w;
        p->z.w = D_800A5398.z.w;
        p->unk5 = a2;
    }
}

void func_8012E0A4(void);
void func_80122E44(void);
void func_80120ECC(void);

/* Probably: stage-dependent hook (stages 0 / 4 / 10). */
void func_80110E30(void) {
    if (D_8009BCA0.unk28 == 0) {
        func_8012E0A4();
    } else if (D_8009BCA0.unk28 == 4) {
        func_80122E44();
    } else if (D_8009BCA0.unk28 == 10) {
        func_80120ECC();
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110E90);

extern s16 D_8013BCBC[];

/* Apply slope movement on contact, fall otherwise and turn toward the slope. */
void func_80111118(Obj *o) {
    /* Keep the original frame and separate the velocity sum from its signed negation. */
    s32 unused[2];
    register s32 value asm("v0");
    register s32 delta asm("v1");
    register s32 speed asm("a0");
    u32 turn;

    if (o->unk69) {
        o->unk69 = 0;
        o->unk78 = ((o->unk38 + 2048) & 4095) >> 4;
        if (o->unk78 > 128)
            o->unk78 = 128;
        o->unk7E = 256;
        value = D_8013BCBC[((u32)(o->unk78 - 64) >> 3) & 15];
        delta = value;
        if (!value)
            delta = o->unk7C < 0 ? 4 : -4;
        delta = (u16)o->unk7C + delta;
        do {
            o->unk7C = delta;
        } while (0);
        speed = -delta;
        speed = (s16)speed;
        o->unk82 = (speed * D_8007D788[o->unk78]) >> 12;
        o->unk80 = (speed * D_8007DB88[o->unk78]) >> 12;
        o->unk40->w += o->unk80 << 8;
        o->y.w += o->unk82 << 8;
    } else {
        o->unk7E += 32;
        if (o->unk7E > 896)
            o->unk7E = 896;
        o->y.w += o->unk7E << 8;
    }
    speed = o->unk8C;
    delta = (u16)o->unk78;
    value = speed - 128;
    turn = (value - delta) & 255;
    if (turn) {
        value = turn < 128 ? speed - 1 : speed + 1;
        /* Store the turn before reloading the low byte. */
        *(volatile s32 *)&o->unk8C = value;
        o->unk8C = (u8)o->unk8C;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801112A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111554);

/* Probably: falling debris: accelerate down (max 0x400) until func_800436CC hits ground, then flag and advance. */
void func_80111870(Obj *o) {
    func_80022E44(o);
    switch (o->unk5) {
    case 0:
        o->unk82 += 0x20;
        if (o->unk82 > 0x400) {
            o->unk82 = 0x400;
        }
        o->y.w += o->unk82 << 8;
        if (func_800436CC((u8 *)o, o->unk40->h.i, (s16)(o->y.h.i + 0x10))) {
            o->unk0 = 1;
            o->unk5++;
        }
        break;
    case 1:
        o->unk82 = 0x100;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111938);

/* Clear state, y velocity and 0x84-0x8C. */
void func_80111BB4(Obj *o) {
    o->unkA = 0;
    o->unk82 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
}

/* Set state 2, clear y velocity and 0x84-0x8C. */
void func_80111BCC(Obj *o) {
    o->unkA = 2;
    o->unk82 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
}


/* Probably: init a child object from its parent (0x90): state 2, copy parent x/y into 0xB4/0xB6. */
void func_80111BE8(Obj *o) {
    Obj *p = o->unk90;
    o->unkA = 2;
    o->unk28 = D_800771FC;
    o->unk38 = 0xD20;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8C = 0;
    o->unk7C = 0;
    o->unk7E = 0x200;
    o->unkB4 = p->unk40->h.i;
    o->unkB6 = p->y.h.i;
}

/* Clear the actor state byte. */
void func_80111C40(Obj *o) {
    o->unkA = 0;
}


/* Thin wrapper around func_80022E44. */
void func_80111C48(Obj *o) {
    func_80022E44(o);
}


/* Probably: rise 4 px per frame until func_800436CC reports ground; then take angle from D_1F80027E. */
void func_80111C68(Obj *o) {
    switch (o->unk5) {
    case 0: {
        u16 y = o->y.h.i;
        o->y.h.i = y + 4;
        if (func_800436CC((u8 *)o, o->unk40->h.i, (s16)(y + 0x14))) {
            o->unk8C = (u8)(-*(s16 *)((u8 *)&D_1F800000 + 0x27E) * 4);
            o->unk5++;
        }
        o->unk30 = o->unk40->h.i;
        o->unk34 = o->y.h.i;
    }
    case 1:
        func_80022E44(o);
        break;
    }
}

/* NONMATCHING (36/132 words differ). The stage checks share an address across table loads. */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111D20);

void func_80116814(void);

/* Probably: call func_80116814 unless in area 0x21 with BCA2 == 1. */
void func_80111F30(void) {
    if (D_8009BCA0.unk2C != 0x21 || D_8009BCA0.unk2 != 1) {
        func_80116814();
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111F74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112384);

/* Probably: one-time init: pick the animation set from a per-stage table (special case for stage 9 area 3), then play sound 0x18. */
void func_80112708(Obj *o) {
    func_80022E44(o);
    if (o->unk5 == 0) {
        o->unk5++;
        *(s16 *)&o->unkAC = 1;
        if (*(s32 *)&D_8009BCC8 == 0x30009) {
            o->unk24 = D_80114D58[o->unkC & 0x7F][1];
        } else {
            o->unk24 = D_80114C98[D_8009BCC8 * 4 + (o->unkC & 0x7F)][1];
        }
        func_800229FC(o);
        func_80020058(0x18, 8);
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801127D4);

extern void **D_80115140[];

/* Probably: select animation 0x74 from the per-type table and start it with 0x76. */
void func_80112AA4(Obj *o) {
    o->unk24 = D_80115140[o->unk3 * 4][o->unk74];
    func_80022A24(o, o->unk76);
}

/* Thin wrapper around func_80022A50 (animation step). */
void func_80112AEC(Obj *o) {
    func_80022A50(o);
}

/* Probably: stop, then sink 4 px/frame snapping to ground for 0x20 frames, then reset state. */
void func_80112B0C(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk7C = 0;
        o->unk7E = 0;
        o->unk80 = 0;
        o->unk82 = 0;
        o->unk6++;
    case 1:
        func_80022A50(o);
        o->y.w += 0x40000;
        func_800436CC((u8 *)o, o->unk40->h.i, (s16)(o->y.h.i + o->unk72 - o->unk70));
        if (--o->unk20 == 0) {
            o->unk6A = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

/* Move for a fixed time, restricting horizontal travel in stage two. */
void func_80112BD8(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk6++;
        /* fall through */
    case 1:
        func_80022A50(o);
        o->unk40->w += o->unk7C * 256;
        /* Complete the Y update before loading the stage number. */
        do {
            o->y.w += 4 << 16;
        } while (0);
        if (D_8009BCC8 == 2) {
            if (o->unk40->h.i < 43)
                o->unk40->h.i = 43;
            if (o->unk40->h.i > 304)
                o->unk40->h.i = 304;
        }
        func_800436CC((u8 *)o, o->unk40->h.i, o->y.h.i + o->unk72 - o->unk70);
        if (--o->unk20 == 0) {
            o->unk6A = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

/* Position triple viewed as halfword pairs (2-byte aligned -> lwl/lwr copies). */
typedef struct OvlPos16 {
    u16 xf;
    s16 x;
    u16 yf;
    s16 y;
    u16 zf;
    s16 z;
} OvlPos16;

/* Probably: sub-state 0 spawns effect 0xD 64px above the object (child in 0x90); sub-state 1 counts timer 0x20 down then deactivates. */
void func_80112D04(Obj *o) {
    OvlPos16 pos;
    switch (o->unk6) {
    case 0:
        pos = *(OvlPos16 *)&o->x;
        pos.y -= 0x40;
        o->unk90 = func_800307D4(0xD, 2, &pos, o->unk20);
        o->unk6++;
        break;
    case 1:
        func_80022A50(o);
        if (--o->unk20 == 0) {
            o->unk6A = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}


/* Probably: wait for child object 0x90 to reach state 2, then advance it and restart the player (clearing area/lock flags). */
void func_80112DDC(Obj *o) {
    Obj *c;
    s32 unused[4];
    switch (o->unk6) {
    case 0:
        o->unk68 = 0;
        o->unk6++;
    case 1:
        func_80022A50(o);
        c = o->unk90;
        if (c->unk4 == 2) {
            c->unk4 = 3;
            D_800A5398.unk4 = 1;
            D_1F8001C6 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            if (D_800A5398.unk5C == 1) {
                D_8009BCA0.unk7 = 0;
                D_800A5398.unk5C = 0;
            }
            o->unk68 = 0;
            o->unk6A = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
}

/* Follow a jump arc and reset on contact or landing. */
void func_80112EBC(Obj *o) {
    switch (o->unk6) {
    case 0:
        o->unk69 = 0;
        o->unk6++;
        /* fall through */
    case 1:
        func_80022A50(o);
        o->unk40->w += o->unk7C * 256;
        o->y.w += o->unk7E * 256;
        o->unk7E += 32;
        if (o->unk7E > 0) {
            o->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(o);
        o->unk40->w += o->unk7C * 256;
        o->y.w += o->unk7E * 256;
        o->unk7E += 32;
        if (o->unk69 || func_800436CC((u8 *)o, o->unk40->h.i, o->y.h.i + (o->unk72 - o->unk70))) {
            o->unk6A = 0;
            o->unk5 = 0;
            o->unk6 = 0;
            o->unk69 = 0;
        }
        break;
    }
}

/* Return immediately. */
void func_80113010(void) {
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113018);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113288);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113610);

/* Call func_80113610 unless byte 5 is set. */
void func_801139AC(Obj *o) {
    if (o->unk5 == 0) {
        func_80113610(o);
    }
}

extern s16 D_80115134[][8], D_80115136[][8], D_80115138[][8];
extern s16 D_8011513A[][8], D_8011513C[][8], D_8011513E[][8];
void func_80113288(Obj *);

/* Load the subtype bounds and animation, then dispatch updates by state. */
void func_801139DC(Obj *o) {
    s32 unused[4]; /* Preserve the original 40-byte stack frame. */

    switch (o->unk4) {
    case 0:
        o->unk6C = D_80115134[o->unk3][0];
        o->unk6E = D_80115136[o->unk3][0];
        o->unk70 = D_80115138[o->unk3][0];
        o->unk72 = D_8011513A[o->unk3][0];
        o->unk1E = D_8011513C[o->unk3][0];
        o->unk3C = D_1F8002C8[D_8011513E[o->unk3][0]];
        o->unk24 = D_80115140[o->unk3 * 4][o->unk74];
        func_80022A24(o, o->unk76);
        o->unkA = 2;
        o->unk8C = 0;
        o->unkD = 0;
        switch (o->unk3) {
        case 9:
            o->unkD = 1;
            o->unk8 = 0x7FC8;
            o->unkA = 0;
            break;
        case 10:
            o->unkD = 1;
            o->unk8 = 0x7809;
            break;
        }
        o->unk1C |= 128;
        o->unk4++;
        break;
    case 1:
        func_80022E44(o);
        func_80113288(o);
        break;
    case 2:
        func_80022E44(o);
        if (!o->unk5)
            func_80113610(o);
        break;
    case 3:
        func_8001872C(o);
        break;
    }
}

void func_801376D4(void);
void func_80123038(void);

/* Probably: area-dependent dispatch (D_8009BCA0.unk28 == 1). */
void func_80113BE0(void) {
    if (D_8009BCA0.unk28 == 1) {
        func_801376D4();
    } else {
        func_80123038();
    }
}

/* Spawn a type-0x1F object at (x, y, z) with parent a0. */
void func_80113C20(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    Obj *p = func_80018354();
    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 0x1F;
        p->unk3 = id;
        p->unk40->w = x << 16;
        p->y.w = y << 16;
        p->unk44->w = z << 16;
        p->unk90 = (Obj *)a0;
    }
}

/* Spawn a type-0x1F object at (x, y, z) and count it in D_8009BCC1. */
void func_80113CB8(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    Obj *p = func_80018354();
    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 0x1F;
        p->unk3 = id;
        p->unk40->w = x << 16;
        p->y.w = y << 16;
        p->unk44->w = z << 16;
        D_8009BCA0.unk21++;
    }
}

void func_8012F400(void);
void func_8012C75C(void);

/* Probably: area-dependent dispatch (D_8009BCA0.unk28 == 3). */
void func_80113D58(void) {
    if (D_8009BCA0.unk28 == 3) {
        func_8012F400();
    } else {
        func_8012C75C();
    }
}
