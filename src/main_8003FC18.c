#include "common.h"
#include "agentC_obj.h"

extern void func_8002367C(s32);
extern void func_80029788(s32, s32, s32);
extern void func_8001E220(s32, s32, s32);
extern void func_8001E31C(s32, s32);
extern void func_80031124(s32, s32);
extern void func_80029A84(void);
extern void func_800E92D4(s32, s32, s32, s32);
extern u8 D_8009BCE8;
extern u8 D_8009C1BD;
extern u8 D_8009C216;
extern s32 D_8007E868[];
extern u8 D_8009C375;
extern u8 D_8009C3FE;
extern u8 D_8009C424;
extern u8 D_8009C428;
extern u8 D_8009C429;
extern u8 D_8009BCD8;
extern u8 D_8009BCD9; /* max of D_800A5430 */

/* Common tail of the collect handlers: release the linked object and advance state. */
#define ITEM_FINISH(o) \
    if (!((o)->unkC & 0x80)) { func_8002367C((o)->unk6B); } \
    (o)->unk4++;

/* Spawn descriptor read by func_8003FC18. */
typedef struct SpawnDesc {
    u8 kind;    /* 0x0: selects spawner (0..8) */
    u8 unk1;
    u8 unk2;
    u8 id;      /* 0x3: unique id (already-spawned check) */
    u8 pad4;
    u8 quiet;   /* 0x5: nonzero = no spawn sound */
} SpawnDesc;

extern s32 func_800236F4(u8);
extern void func_80023794(u8);
extern void func_80041754(u8, u8, s32);
extern void func_80041790(u8, u8, s32);
extern void func_800417CC(u8, u8, s32, s16, s16);
extern void func_80041820(u8, u8, s32, s16, s16);
extern void func_80041874(u8, u8, s32, s16, s16);
extern void func_800418C8(u8, u8, s32);
extern void func_80041904(u8, u8, s32);
extern void func_80123188(s32, u8, s16, s16);

/* Spawn an object described by d unless id d->id already exists; optionally
   register the id (mark) and play spawn sound 0x15. */
void func_8003FC18(SpawnDesc *d, s32 a1, s32 a2, s32 a3, s32 mark) {
    if (func_800236F4(d->id) == 0) {
        switch (d->kind) {
        case 0: func_80041754(d->unk1, d->unk2, a1); break;
        case 1: func_80041790(d->unk1, d->unk2, a1); break;
        case 2: func_800417CC(d->unk1, d->unk2, a1, a2, a3); break;
        case 3: func_80041820(d->unk1, d->unk2, a1, a2, a3); break;
        case 4: func_80041874(d->unk1, d->unk2, a1, a2, a3); break;
        case 5: func_800418C8(d->unk1, d->unk2, a1); break;
        case 6: func_80123188(a1, d->id, a2, a3); break;
        case 8: func_80041904(d->unk1, d->unk2, a1); break;
        }
        if (mark) {
            func_80023794(d->id);
        }
        if (d->quiet == 0) {
            func_8001FFE8(0x15);
        }
    }
}

extern u8 D_8009C1C3;
extern u8 D_8007E61C[];
extern s16 D_8007E86C[];
extern s16 D_8007E86E[];
extern u16 GetClut(s32, s32);

/* Item object init: set up graphics from the item descriptor (CLUT, texture,
   size; item 2 with variant >= 4 is drawn double size). Item 0x64 skips
   straight to state 2 while D_8009C1C3 is clear. */
void func_8003FDD4(Obj *o) {
    ItemDesc *d;
    s32 row;

    if (o->unk3 == 0x64 && D_8009C1C3 == 0) {
        o->unk4 = 2;
        return;
    }
    o->unk68 = 0;
    o->unk69 = 0;
    d = (ItemDesc *)D_8007E6E4[D_8007E61C[o->unk3]];
    o->unkA = d->unk0;
    o->unk1E = d->unk2;
    o->unkF = -9;
    o->unkD = d->unk5;
    o->unk6C = d->unkC[0];
    o->unk6E = d->unkC[1];
    o->unk70 = d->unkC[2];
    o->unk72 = d->unkC[3];
    o->unk3C = D_1F8002C8[d->unk4];
    o->unk2E = 1;
    if (o->unk3 == 2) {
        if ((o->unkC & 0x7F) >= 4) {
            o->unk64 = 0x2000;
            o->unk6C = d->unkC[0] * 2;
            o->unk6E = d->unkC[1] * 2;
            o->unk70 = d->unkC[2] * 2;
            o->unk72 = d->unkC[3] * 2;
        } else {
            o->unk64 = 0x1000;
        }
    }
    switch (d->clutMode) {
    case 0:
        o->unk8 = GetClut(d->clutX, d->clutY);
        break;
    case 1:
        o->unk8 = GetClut(d->clutX, d->clutY + (o->unkC & 0x7F));
        break;
    case 2:
        o->unk8 = GetClut(D_8007E86C[(o->unkC & 0x7F) * 4], D_8007E86E[(o->unkC & 0x7F) * 4]);
        break;
    case 3:
        if (D_8009C429 == 0) {
            row = 0;
        } else if (D_8009C424 == 0) {
            row = 1;
        } else {
            row = 2;
        }
        o->unk8 = GetClut(d->clutX, d->clutY + row);
        break;
    }
    switch (d->texMode) {
    case 0:
        o->unk24 = *d->tex;
        break;
    case 1:
        o->unk24 = d->tex[o->unkC & 0x7F];
        break;
    }
    func_800229FC(o);
}

/* Item handler: no side effect, just finish. */
void func_8004008C(Obj *o) {
    ITEM_FINISH(o);
}

extern u8 D_8009C269;
extern u8 D_8009C34C;
extern void func_80029548(s32);

/* Item handler for special items: own event id, release, then a per-item
   effect/sound (0x91 also calls func_80029548(100000), probably a score
   bonus). */
void func_800400E0(Obj *o) {
    func_80029788(o->unk3, 1, 1);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    switch (o->unk3) {
    case 0x3C:
        func_8001E31C(0x69, 4);
        break;
    case 0x40:
        D_8009C269 = 1;
        break;
    case 0x5F:
        D_8009C34C = 1;
        break;
    case 0xC:
        func_8001E31C(0x41, 1);
        break;
    case 0x7E:
        func_8001E31C(0x99, 0);
        break;
    case 0x90:
        func_8001E220(0xBF, 1, 1);
        break;
    case 0x91:
        func_8001E31C(0x51, 1);
        func_80029548(100000);
        break;
    case 0x94:
        func_8001E220(0x70, 0, 0);
        break;
    }
    o->unk4++;
}

/* Apply the health pickup and mirror the capped health to the HUD. */
void func_80040268(Obj *obj) {
    if (D_8009BCA0.unk0 == 0) {
        s16 *hp;
        u16 current;
        u8 limit;
        u32 mirrored;

        func_800E92D4(100, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        func_8001FFE8(9);
        if (!(obj->unkC & 0x80)) {
            func_8002367C(obj->unk6B);
        }
        /* Reuse the byte temporary for the pickup subtype and health cap. */
        limit = obj->unkC & 0x7F;
        if (limit == 0) {
            hp = &D_800A5430;
            current = *hp + 1;
        } else {
            hp = &D_800A5430;
            current = *hp + 2;
        }
        *hp = current;
        limit = D_8009BCD9;
        if ((s16)current > limit) {
            *hp = limit;
        }
        mirrored = (u16)D_800A5430;
        D_800A5432 = mirrored;
        D_8009BCD8 = mirrored;
        obj->unk4++;
    }
}

/* Item handler: spawn effect at the object position using model table D_8007E868. */
void func_8004035C(Obj *o) {
    func_800E92D4(D_8007E868[(o->unkC & 0x7F) * 2], o->x.h.i, o->y.h.i, o->z.h.i);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    func_8001FFE8(9);
    o->unk4++;
}

/* Item handler: event 0xF, increments D_8009C1BD only when it equals 3 (odd; probably a stage-progress flag). */
void func_800403E4(Obj *o) {
    u8 *p;
    func_80029788(0xF, 1, 1);
    p = &D_8009C1BD;
    if (*p == 3) {
        *p = *p + 1;
    }
    ITEM_FINISH(o);
}

/* Item handler: sets D_8009C216 = 5, event 0x13, sound/effect 0xB6. */
void func_80040468(Obj *o) {
    D_8009C216 = 5;
    func_80029788(0x13, 1, 1);
    func_8001E220(0xB6, 0, 0);
    ITEM_FINISH(o);
}

/* Item handler: only when D_8009BCA0 == 0, probably awards something (0x15). */
void func_800404E8(Obj *o) {
    if (D_8009BCA0.unk0 == 0) {
        func_80029A84();
        func_80031124(0x15, 3);
        func_8001FFE8(0xA);
        ITEM_FINISH(o);
    }
}

/* Item handler: set event flag 0x15, then finish. */
void func_80040564(Obj *o) {
    func_80029788(0x15, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x16, then finish. */
void func_800405C8(Obj *o) {
    func_80029788(0x16, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x17, then finish. */
void func_8004062C(Obj *o) {
    func_80029788(0x17, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: increments counter D_8009BCE8 up to 99 (probably lives/coins). */
void func_80040690(Obj *o) {
    u8 *p = &D_8009BCE8;
    if (*p < 99) {
        *p = *p + 1;
        func_80031124(0x14, 3);
        func_8001FFE8(0xA);
    }
    ITEM_FINISH(o);
}

extern u8 D_8009C3E8; /* max-hp increment */
extern u8 D_8009C3E7;
extern u8 D_800121C8[];

/* Item handler (only when D_8009BCA0 == 0): raise max hp D_8009BCD9 by
   D_8009C3E8 (capped at 16) and refill hp, then set D_8009C3E7 = 1 and
   point D_800B078C at D_800121C8 (probably a message/HUD script). */
void func_80040718(Obj *o) {
    if (D_8009BCA0.unk0 == 0) {
        u8 *p = &D_8009BCD9;
        u32 hp;
        if (*p < 16) {
            *p += D_8009C3E8;
            if (*p > 16) {
                *p = 16;
            }
            func_8001FFE8(0xA);
            hp = *p;
            D_800A5430 = hp;
            D_800A5432 = hp;
            D_8009BCD8 = hp;
        }
        D_8009C3E7 = 1;
        D_800B078C = D_800121C8;
        func_8001FFE8(0xA);
        ITEM_FINISH(o);
    }
}

extern u8 D_8009C3E3;
extern u8 D_8009BCA7;
extern u8 D_8009BCAA;
extern u8 D_800A539C; /* player bytes 4..7 (state) */
extern u8 D_800A539D;
extern u8 D_800A539E;
extern u8 D_800A539F;

/* Item handler with a timed cutscene: on collect set event 8, play 0xA9,
   lock the game (BCA7/BCAA = 1) and put the player in state 5 for 300
   frames, then unlock and return the player to state 1. */
void func_8004080C(Obj *o) {
    switch (o->unk5) {
    case 0:
        func_80029788(8, 1, 1);
        func_8001E220(0xA9, 0, 0);
        if (D_8009BCC8 == 0) {
            D_8009C3E3 = 2;
        }
        if (!(o->unkC & 0x80)) {
            func_8002367C(o->unk6B);
        }
        *(s16 *)((u8 *)o + 0x22) = 300; /* cast keeps it before the global stores */
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        D_800A539F = 0;
        o->unk5++;
        break;
    case 1:
        if (--o->unk22 == 0) {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_800A539F = 0;
            o->unk4++;
        }
        break;
    }
}

/* Item handler: event 0x21, effect 0xB9. */
void func_8004095C(Obj *o) {
    func_80029788(0x21, 1, 1);
    func_8001E31C(0xB9, 0);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x22, then finish. */
void func_800409CC(Obj *o) {
    func_80029788(0x22, 1, 1);
    ITEM_FINISH(o);
}

extern u8 D_8009C11F;

/* Item handler with a three-step progress counter D_8009C11F: 0 -> sound
   0x13 and reward 0x16; 1 -> reward 0x17 and advance; 2 -> event 0x8E and
   effect 0x13. */
void func_80040A30(Obj *o) {
    u8 *p = &D_8009C11F;
    switch (*p) {
    case 0:
        func_8001E220(0x13, 0, 0);
        func_80031124(0x16, 3);
        break;
    case 1:
        func_80031124(0x17, 3);
        *p = *p + 1;
        break;
    case 2:
        func_80029788(0x8E, 1, 1);
        func_8001E31C(0x13, 0);
        break;
    }
    ITEM_FINISH(o);
}

/* Item handler: effect 0xBB, then the object's own event id. */
void func_80040B28(Obj *o) {
    func_8001E31C(0xBB, 0);
    func_80029788(o->unk3, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: sound 0xF, release, then the object's own event id. */
void func_80040B98(Obj *o) {
    func_8001E220(0xF, 0, 0);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    func_80029788(o->unk3, 1, 1);
    o->unk4++;
}

/* Item handler for ids 0x25..0x2B: collect (event + jingle), then after a
   360-frame timer play a per-item follow-up sound and finish. */
void func_80040C0C(Obj *o) {
    s32 snd;
    switch (o->unk5) {
    case 0:
        func_80029788(o->unk3, 1, 1);
        if (!(o->unkC & 0x80)) {
            func_8002367C(o->unk6B);
        }
        switch (o->unk3) {
        case 0x25: snd = 0x1D; goto play1;
        case 0x26: snd = 0x35; goto play1;
        case 0x27: snd = 0x7B; goto play1;
        case 0x28: snd = 0xAC; goto play1;
        case 0x29: snd = 0xA8; goto play1;
        case 0x2A: snd = 0xB7; goto play1;
        case 0x2B: snd = 0xAE;
        play1:
            func_8001E31C(snd, 2);
        }
        o->unk22 = 360;
        o->unk5++;
        break;
    case 1:
        if (--o->unk22 == 0) {
            switch (o->unk3) {
            case 0x25: snd = 0x1E; goto play2;
            case 0x26: snd = 0x6F; goto play2;
            case 0x27: snd = 0x7C; goto play2;
            case 0x28: snd = 0x22; goto play2;
            case 0x29: snd = 0x50; goto play2;
            case 0x2A: snd = 0x55; goto play2;
            case 0x2B: snd = 0x36;
            play2:
                func_8001E220(snd, 0, 3);
            }
            o->unk4++;
        }
        break;
    }
}

/* Item handler: own event id only on stage 10 or when unkC == 1. */
void func_80040DA0(Obj *o) {
    if (D_8009BCC8 == 10 || o->unkC == 1) {
        func_80029788(o->unk3, 1, 1);
    }
    ITEM_FINISH(o);
}

extern u8 D_8009C100;
extern u8 D_8009C101;
extern u8 D_8009C102;

/* Item handler for gates 0x62..0x64 that need 9 of a collectable
   (counters D_8009C100/D_8009C102/D_8009C101): with 9, play the open sound,
   set the own event and finish; otherwise play a refusal sound, show
   message 0x26 (every 120 frames) and step the state back. */
void func_80040E24(Obj *o) {
    switch (o->unk3) {
    case 0x62:
        if (D_8009C100 == 9) {
            func_8001E31C(0x3A, 1);
            func_80029788(o->unk3, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        break;
    case 0x63:
        if (D_8009C102 == 9) {
            func_8001E31C(0x5A, 0);
            func_80029788(o->unk3, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        func_8001E220(0x5A, 0, 0);
        break;
    case 0x64:
        if (D_8009C101 == 9) {
            func_8001E31C(0x81, 1);
            func_80029788(o->unk3, 1, 1);
            ITEM_FINISH(o);
            return;
        }
        func_8001E220(0x81, 0, 1);
        break;
    default:
        return;
    }
    if (o->unk22 == 0) {
        func_80031124(0x26, 2);
        o->unk22 = 120;
    }
    o->unk4--;
}

/* Item handler: effect 0x73, then the object's own event id. */
void func_80040FD8(Obj *o) {
    func_8001E31C(0x73, 0);
    func_80029788(o->unk3, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: reward 0xC, set progress bit 0x40, set two flags. */
void func_80041048(Obj *o) {
    u32 *flags;
    func_80031124(0xC, 3);
    flags = &D_8009BCEC;
    *flags |= 0x40;
    func_8001FFE8(0xA);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    D_8009C375 = 1;
    D_8009C3FE = 1;
    o->unk4++;
}

/* Item handler: picks event 0x1D/0x18/0x1C depending on three flags. */
void func_800410D8(Obj *o) {
    s32 id;
    if (D_8009C429 == 0) {
        id = 0x1D;
    } else if (D_8009C424 == 0) {
        id = 0x18;
    } else if (D_8009C428 == 0) {
        id = 0x1C;
    } else {
        goto skip;
    }
    func_80029788(id, 1, 1);
skip:
    func_8001FFE8(0xA);
    ITEM_FINISH(o);
}
