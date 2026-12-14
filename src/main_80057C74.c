#include "common.h"
extern u8 ***D_8007F0C8[];
extern s16 D_8007B294[];
extern s32 func_80023608(s32);
void func_8005AA98(u8 *, s32);
extern u8 **D_8007F6A4[];
extern s32 D_1F800198;
extern u8 D_800A55C8[];
extern void (*D_8007F6F4[])(u8 *);

void func_8005B1F8(void);
extern void func_80125C84(void);
extern void func_8011F188(void);
extern void func_8005A184(u8 *);
extern void (*D_8007F988[])(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80057C74);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_800580BC);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058464);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058960);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80058E14);

extern s16 D_8007EDA4[][2];

/* Register a hit against the box shifted by the variant's X and Y offsets. */
void func_800593EC(Obj *a, Obj *b) {
    s16 dx, x, y, distance;
    s16 offsetX, offsetY;
    s16 unused[4]; /* Retain the original eight-byte frame. */

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        return;
    }
    dx = *(s16 *)&a->padE4[4] - a->unk40->h.i;
    offsetX = D_8007EDA4[b->unkC][0];
    offsetY = D_8007EDA4[b->unkC][1];
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = *(s16 *)&a->padE4[4] - (b->unk40->h.i + offsetX);
    if (a->unk2E & 1) {
        x += b->unk6C + distance;
    } else {
        x += b->unk6C;
    }
    if ((u16)x > b->unk6E + distance) {
        return;
    }
    y = *(s16 *)&a->padE4[6] - (b->y.h.i + offsetY);
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->unk70 + y;
    if ((u16)distance > b->unk72) {
        return;
    }
    a->unk9E = 3;
    a->unk7E = 0;
    a->unkB8 = offsetX;
    a->unkBA = 0;
    b->unk69 = 2;
    D_1F80019E = 0;
    D_1F8003C0 = b;
}

/* Check the contact point against the box and save the horizontal push-out on a hit. */
inline s32 func_80059514(u8 *point, u8 *box) {
    Obj *a = (Obj *)point;
    Obj *b = (Obj *)box;
    s16 dx, x, y, distance;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        goto miss;
    }
    dx = *(s16 *)&a->padE4[4] - a->unk40->h.i;
    distance = dx;
    if (dx < 0) {
        distance = -dx;
    }
    x = *(s16 *)&a->padE4[4] - b->unk40->h.i;
    if (a->unk2E & 1) {
        x += b->unk6C + distance;
    } else {
        x += b->unk6C;
    }
    if ((u16)x > b->unk6E + distance) {
        goto miss;
    }
    y = *(s16 *)&a->padE4[6] - b->y.h.i;
    /* Reuse the displacement temporary for the vertical test to preserve register allocation. */
    distance = b->unk70 + y;
    if ((u16)distance > b->unk72) {
    miss:
        return 0;
    }
    if (!(a->unk2E & 1)) {
        D_1F8003BC = -b->unk6C;
    } else {
        D_1F8003BC = b->unk6E - b->unk6C;
    }
    return 1;
}

/* Second entry point for the same point-versus-box test. */
s32 func_80059638(u8 *point, u8 *box) {
    return func_80059514(point, box);
}

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005975C);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059A40);

/* Dispatch on D_8009BCC8 (probably current stage): 0 -> func_80125C84, else func_8011F188. */
void func_80059B1C(void) {
    if (D_8009BCC8 == 0) {
        func_80125C84();
    } else {
        func_8011F188();
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_80059B58);

/* Spawns the objects listed for the current stage/area: D_8007F6A4[stage][area] is a list of 4-byte {type, id, ?, init-now} entries ended by 0xFF; if init-now is set the type's handler is run once immediately. */
void func_80059F7C(void) {
    u8 *p = D_8007F6A4[D_8009BCC8][D_8009BCCA];
    u8 *o;
    while (p[0] != 0xFF) {
        o = func_80018694();
        if (o != NULL) {
            o[0] = 1;
            o[2] = p[0];
            o[3] = p[1];
            if (p[3]) {
                D_8007F6F4[o[2]](o);
            }
        }
        p += 4;
    }
}

/* Runs the update handler D_8007F6F4[type] for each active entry of D_800A55C8 (10 entries of 0x3C bytes), index kept in scratchpad D_1F800198. */
void func_8005A074(void) {
    u8 *p = D_800A55C8;
    void (**tbl)(u8 *) = D_8007F6F4;
    for (D_1F800198 = 0; D_1F800198 < 0xA; D_1F800198++, p += 0x3C) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

/* Allocate an entry via func_80018694, init it (active = 1, type = a0) and run func_8005A184 on it. */
void func_8005A108(u8 a0) {
    u8 *e = func_80018694();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
        func_8005A184(e);
    }
}

/* Allocate an entry via func_80018694 and init it (active = 1, type byte [2] = a0). */
void func_8005A148(u8 a0) {
    u8 *e = func_80018694();
    if (e != NULL) {
        e[0] = 1;
        e[2] = a0;
    }
}

extern u8 D_8009C11D;
extern u32 D_1F800358[], D_1F80035C, D_1F800370, D_1F800374, D_1F800378;
void func_8005A508(u8 *unused);
void func_8005A660(Obj *obj);
void func_8005A3B0(u8 *obj);
void func_8005A7E0(u8 *obj);
void func_8001891C(s32 *obj);

/* Initialize area objects and refresh the object pools when the area changes. */
void func_8005A184(u8 *obj) {
    u8 state = obj[4];
    u8 active = 1;

    switch (state) {
    case 0: {
        volatile u16 *stage = &D_8009BCC8; /* Preserve both stage reads. */
        u8 next;
        u16 area;

        *(u16 *)(obj + 0xC) = *stage;
        next = obj[4] + 1;
        area = D_8009BCCA;
        obj[5] = 0;
        obj[4] = next;
        obj[0xE] = area;
        if (*stage == 1 && !(D_8009C62B & 1) && D_8009C11D == 0 && D_8009BCCA < 2) {
            u32 *table = D_1F800358;
            u32 first = D_1F800370;
            u32 second = D_1F800374;
            u16 key = D_8007B294[1];
            u32 last;

            table[0] = first;
            last = D_1F800378;
            D_1F80035C = second;
            table[key] = last;
        }
        func_8005A508(obj);
        func_8005A660((Obj *)obj);
        break;
    }
    case 1:
        switch (obj[5]) {
        case 0: {
            u16 *area = &D_8009BCCA;
            s8 change = obj[0xE] - *(u8 *)area;

            obj[0xF] = change;
            if (change != 0) {
                u16 current;
                u8 next;
                if (change < 0) {
                    obj[0xF] = 0;
                }
                current = *area;
                next = obj[5];
                *(u16 *)(obj + 8) = 2;
                obj[0xE] = current;
                obj[5] = next + 1;
                func_8005A3B0(obj);
            }
            break;
        }
        case 1:
            if (--*(s16 *)(obj + 8) == 0) {
                s32 direction = (s8)obj[0xF];

                obj[5]--;
                if (direction == 0) {
                    func_8005A508(obj);
                } else {
                    func_8005A7E0(obj);
                }
            }
            break;
        }
        break;
    case 2:
        obj[4] = state - active;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern u8 D_800B0B88[45][0xD4];

/* Mark active objects in the three pools for removal when the depth check passes. */
void func_8005A3B0(u8 *source) {
    s32 i;
    u8 *p;

    /* Indexed traversal below preserves GCC's addressing for the last two pools. */
    p = (u8 *)D_800A5970;
    for (i = 0; i < 200; i++, p += 0xD4) {
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }

    for (i = 0; i < 45; i++) {
        p = (u8 *)D_800B0B88 + i * 0xD4;
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }

    for (i = 0; i < 10; i++) {
        p = (u8 *)D_800A3D08 + i * 0x6C;
        if (p[0] && !(p[0x1C] & 0x80) && ((s8)source[0xE] + (s8)source[0xF] + (s8)p[0x1D]) != 0) {
            p[0] = 2;
            p[4] = 3;
        }
    }
}

/* Probably (re)spawns the stage's placed objects: first the area list D_8007F0C8[stage][area & 7] unconditionally, then the shared list (index D_8007B294[stage], max 15) for entries whose area byte matches (or is ~area) and whose flag (+0xF >> 2) is not yet set. */
void func_8005A508(u8 *unused) {
    u8 ***t = D_8007F0C8[D_8009BCC8];
    u8 *p;
    s16 k;
    s32 f;
    for (p = *t[D_8009BCCA & 7]; p[2] < 0xFF; p += 0x10) {
        func_8005AA98(p, -1);
    }
    k = D_8007B294[D_8009BCC8];
    if (D_8007B294[D_8009BCC8] >= 0x10) {
        k = 0xF;
    }
    for (p = *t[k]; p[2] < 0xFF; p += 0x10) {
        f = p[0xF] >> 2;
        if (!func_80023608(f)) {
            if ((s8)p[0] == D_8009BCCA || (s8)p[0] == ~D_8009BCCA) {
                func_8005AA98(p, f);
            }
        }
    }
}

extern u8 D_8009BCE9;

/* Spawn flagged objects from the previous area and the stage's shared list. */
void func_8005A660(Obj *obj) {
    if (D_8009BCE9 == 1 && (s8)obj->unkE > 0) {
        u8 ***entries = D_8007F0C8[D_8009BCC8];
        u8 *entry;
        s16 shared;
        s32 flag;

        for (entry = *entries[(D_8009BCCA - 1) & 7]; entry[2] < 0xFF; entry += 0x10) {
            if ((s8)entry[0] < 0) {
                func_8005AA98(entry, -1);
            }
        }
        shared = D_8007B294[D_8009BCC8];
        if (D_8007B294[D_8009BCC8] >= 0x10) {
            shared = 0xF;
        }
        for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
            flag = entry[0xF] >> 2;
            if (!func_80023608(flag) && (s8)entry[0] == -D_8009BCCA) {
                func_8005AA98(entry, flag);
            }
        }
    }
}

/* Spawn current-area objects and, when requested, flagged objects from the previous area. */
void func_8005A7E0(u8 *obj) {
    u16 stage = D_8009BCC8;
    u16 area = D_8009BCCA;
    u8 ***entries = D_8007F0C8[stage];
    u8 *entry;
    s16 shared;
    s16 flag;

    for (entry = *entries[area % 8]; entry[2] < 0xFF; entry += 0x10) {
        if ((s8)entry[0] >= 0) {
            func_8005AA98(entry, -1);
        }
    }
    shared = D_8007B294[D_8009BCC8];
    if (D_8007B294[D_8009BCC8] >= 0x10) {
        shared = 0xF;
    }
    for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
        flag = entry[0xF] >> 2;
        if (!func_80023608(flag) && (s8)entry[0] == D_8009BCCA) {
            func_8005AA98(entry, flag);
        }
    }
    if ((s8)obj[0xE] > 0) {
        stage = D_8009BCC8;
        area = D_8009BCCA;
        entries = D_8007F0C8[stage];
        for (entry = *entries[(area - 1) & 7]; entry[2] < 0xFF; entry += 0x10) {
            if ((s8)entry[0] < 0) {
                func_8005AA98(entry, -1);
            }
        }
        shared = D_8007B294[D_8009BCC8];
        if (D_8007B294[D_8009BCC8] >= 0x10) {
            shared = 0xF;
        }
        for (entry = *entries[shared]; entry[2] < 0xFF; entry += 0x10) {
            flag = entry[0xF] >> 2;
            if (!func_80023608(flag) && (s8)entry[0] == -D_8009BCCA) {
                func_8005AA98(entry, flag);
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005AA98);

INCLUDE_ASM("asm/nonmatchings/main_80057C74", func_8005AF70);

/* Cache the current stage and area, then initialize the objects once. */
void func_8005B1A4(u8 *obj) {
    if (obj[4] == 0) {
        u8 state;
        u16 area;

        *(u16 *)(obj + 0xC) = D_8009BCC8;
        state = *(u8 *)(obj + 4);
        area = D_8009BCCA;
        obj[4] = state + 1;
        obj[0xE] = area;
        func_8005B1F8();
    }
}

/* Identical copy of func_8005A508. */
void func_8005B1F8(void) {
    u8 ***t = D_8007F0C8[D_8009BCC8];
    u8 *p;
    s16 k;
    s32 f;
    for (p = *t[D_8009BCCA & 7]; p[2] < 0xFF; p += 0x10) {
        func_8005AA98(p, -1);
    }
    k = D_8007B294[D_8009BCC8];
    if (D_8007B294[D_8009BCC8] >= 0x10) {
        k = 0xF;
    }
    for (p = *t[k]; p[2] < 0xFF; p += 0x10) {
        f = p[0xF] >> 2;
        if (!func_80023608(f)) {
            if ((s8)p[0] == D_8009BCCA || (s8)p[0] == ~D_8009BCCA) {
                func_8005AA98(p, f);
            }
        }
    }
}

/* Call the handler in D_8007F988 selected by state byte [3]. */
void func_8005B350(u8 *obj) {
    D_8007F988[obj[3]](obj);
}
