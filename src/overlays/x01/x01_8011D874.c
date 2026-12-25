#include "common.h"

extern s16 D_8007DB08[];

#ifdef VERSION_JP
typedef struct {
    s16 pad0[11];
    s16 topLeft;
    s16 pad18[3];
    s16 topRight;
    s16 pad20;
    s16 flag;
    s16 pad24;
    s16 bottomLeft;
    s16 pad28[3];
    s16 bottomRight;
    s16 pad30[2];
} StripQuad;
#else
typedef struct {
    s16 pad0[5];
    s16 topLeft;
    s16 padC[3];
    s16 topRight;
    s16 pad14[3];
    s16 bottomLeft;
    s16 pad1C[3];
    s16 bottomRight;
    s16 pad24[2];
} StripQuad;
#endif

void func_8011E210(Obj *obj);

/* Bend the strip at the contact point and damp the oscillation after impact. */
void func_8011D874(Obj *obj, s16 offset) {
    /* Reuse a3 for the header and first quad to keep one advancing pointer. */
    register s32 *header asm("a3") = *(s32 **)((u8 *)obj + 0xA0);
    register StripQuad *base asm("a3");
    StripQuad *quad;
    s16 count, velocity;
    u8 *flags;
    s16 *playerY;
    s16 height, bottom;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (offset < 3 || offset >= count) {
        return;
    }
    if (D_1F8000EE > 1200 && obj->unk6A) {
#ifdef VERSION_JP
        StripQuad *p = base;

        obj->unk6A = 0;
        obj->unk5 = 0;
        do {
            p->topLeft = 0;
            p->topRight = 0;
            p->bottomLeft = 5;
            p->bottomRight = 5;
            p->flag = 0;
            p++;
            base++;
        } while (--count);
#else
        flags = &obj->unkA5;
        obj->unk6A = 0;
        obj->unk5 = 0;
        /* Only the flag pointer advances. The loop resets the first quad each time. */
        do {
            base->topLeft = 0;
            base->topRight = 0;
            base->bottomLeft = 5;
            base->bottomRight = 5;
            *flags++ = 0;
        } while (--count);
#endif
    }
    quad = base + offset;
    obj->unk68 = 0;
    playerY = &D_800A53AE;
    bottom = *playerY + D_800A5408;
    height = obj->y.h.i + quad->topLeft;
    if ((u16)(bottom - height) < 25 && D_800A5434 != 1) {
        *playerY = height - D_800A5408;
        *(s16 *)&D_800A53AC = 0;
        D_800A5416 = 0;
        D_800A5401 = 1;
        obj->unk68 = 1;
        obj->unk6B = offset;
    }
    switch (obj->unk5) {
    case 0:
        if (!obj->unk68) {
            break;
        }
        velocity = (s16)D_800A544A >> 8;
        if (!velocity) {
            break;
        }
        if (velocity > 0) {
            if (velocity < 2) {
                obj->unk82 = 256;
            } else if (velocity < 3) {
                obj->unk82 = 512;
            } else {
                obj->unk82 = 640;
            }
        } else if (velocity >= -1) {
            obj->unk82 = 256;
        } else if (velocity >= -2) {
            obj->unk82 = 384;
        } else if (velocity >= -3) {
            obj->unk82 = 512;
        } else {
            obj->unk82 = 640;
        }
        if (offset < (count >> 1)) {
            obj->unk34 = offset * (obj->unk82 >> 8);
        } else {
            obj->unk34 = (count - offset) * (obj->unk82 >> 8);
        }
        obj->unk6A = 1;
        obj->unk5++;
        /* fall through */
    case 1:
        quad = base + obj->unk6B;
#ifdef VERSION_JP
        switch (quad->flag) {
        case 0:
            quad->topLeft += obj->unk82 >> 8;
            quad->topRight += obj->unk82 >> 8;
            quad->bottomLeft += obj->unk82 >> 8;
            quad->bottomRight += obj->unk82 >> 8;
            break;
        case 1:
            quad->flag = 0;
            quad->topLeft = quad->topRight;
            quad->bottomLeft = quad->bottomRight;
            break;
        case 2:
            quad->flag = 0;
            quad->topRight = quad->topLeft;
            quad->bottomRight = quad->bottomLeft;
            break;
        }
#else
        flags = &obj->unkA5;
        flags += obj->unk6B;
        switch (*flags) {
        case 0:
            quad->topLeft += obj->unk82 >> 8;
            quad->topRight += obj->unk82 >> 8;
            quad->bottomLeft += obj->unk82 >> 8;
            quad->bottomRight += obj->unk82 >> 8;
            break;
        case 1:
            quad->topLeft = quad->topRight;
            quad->bottomLeft = quad->bottomRight;
            *flags = 0;
            break;
        case 2:
            quad->topRight = quad->topLeft;
            quad->bottomRight = quad->bottomLeft;
            *flags = 0;
            break;
        }
#endif
        if (quad->topLeft >= obj->unk34) {
            obj->unk5++;
        }
        if (!D_800A5434) {
            D_800A53AE = obj->y.h.i + quad->topLeft - D_800A5408;
        }
        break;
    case 2:
        /* Finish the four height updates before reading the player state. */
        do {
            quad = base + obj->unk6B;
            quad->topLeft -= obj->unk82 >> 8;
            quad->topRight -= obj->unk82 >> 8;
            quad->bottomLeft -= obj->unk82 >> 8;
            quad->bottomRight -= obj->unk82 >> 8;
        } while (0);
        if (!D_800A5434) {
            D_800A53AE -= obj->unk82 >> 8;
        }
        if (quad->topLeft <= 0) {
            obj->unk5++;
        }
        break;
    case 3:
        if (obj->unk68) {
            if (D_800A544A >> 8) {
                obj->unk5 = 0;
            } else {
                obj->unk5++;
            }
        }
        if (D_800A5434) {
            obj->unk5 = 8;
        }
        break;
    case 4:
        offset = obj->unk6B;
        obj->unk82 -= 64;
        if (!(obj->unk82 >> 8)) {
            obj->unk5 = 7;
        } else {
            if (offset < (count >> 1)) {
                obj->unk34 = offset * (obj->unk82 >> 8);
            } else {
                obj->unk34 = (count - offset) * (obj->unk82 >> 8);
            }
            obj->unk5++;
        }
        /* fall through */
    case 5:
        quad = base + obj->unk6B;
        quad->topLeft += obj->unk82 >> 8;
        quad->topRight += obj->unk82 >> 8;
        quad->bottomLeft += obj->unk82 >> 8;
        quad->bottomRight += obj->unk82 >> 8;
        if (quad->topLeft >= obj->unk34) {
            obj->unk5++;
        }
        if (D_800A5434) {
            obj->unk5 += 4;
        } else {
            D_800A53AE += obj->unk82 >> 8;
        }
        if (D_800A544A >> 8) {
            obj->unk5 = 0;
        }
        break;
    case 6:
        quad = base + obj->unk6B;
        quad->topLeft -= obj->unk82 >> 8;
        quad->topRight -= obj->unk82 >> 8;
        quad->bottomLeft -= obj->unk82 >> 8;
        quad->bottomRight -= obj->unk82 >> 8;
        if (quad->topLeft <= 0) {
            obj->unk5 -= 2;
        }
        if (D_800A5434) {
            obj->unk5 += 4;
        } else {
            D_800A53AE -= obj->unk82 >> 8;
        }
        if (D_800A544A >> 8) {
            obj->unk5 = 0;
        }
        break;
    case 7:
        if (D_800A544A >> 8) {
            obj->unk5 = 0;
        }
        if (D_800A5434) {
            obj->unk5 = 11;
        }
        break;
    case 8:
        offset = obj->unk6B;
        obj->unk82 -= 64;
        if (!(obj->unk82 >> 8)) {
            obj->unk5 = 11;
        } else {
            if (offset < (count >> 1)) {
                obj->unk34 = offset * (obj->unk82 >> 8);
            } else {
                obj->unk34 = (count - offset) * (obj->unk82 >> 8);
            }
            obj->unk5++;
        }
        /* fall through */
    case 9:
        quad = base + obj->unk6B;
        quad->topLeft += obj->unk82 >> 8;
        quad->topRight += obj->unk82 >> 8;
        quad->bottomLeft += obj->unk82 >> 8;
        quad->bottomRight += obj->unk82 >> 8;
        if (quad->topLeft >= obj->unk34) {
            obj->unk5++;
        }
        if (!D_800A5434) {
            obj->unk5 -= 4;
            D_800A53AE += obj->unk82 >> 8;
        }
        break;
    case 10:
        quad = base + obj->unk6B;
        quad->topLeft -= obj->unk82 >> 8;
        quad->topRight -= obj->unk82 >> 8;
        quad->bottomLeft -= obj->unk82 >> 8;
        quad->bottomRight -= obj->unk82 >> 8;
        if (quad->topLeft <= 0) {
            obj->unk5 -= 2;
        }
        if (!D_800A5434) {
            obj->unk5 -= 4;
            D_800A53AE -= obj->unk82 >> 8;
        }
        break;
    case 11:
        if (obj->unk68) {
            obj->unk82 = 256;
            if (offset < (count >> 1)) {
                obj->unk34 = offset;
            } else {
                obj->unk34 = count - offset;
            }
            obj->unk5 = 1;
        }
        break;
    }
    func_8011E210(obj);
}

/* Spread the selected height across the strip and join the adjacent edges. */
void func_8011E210(Obj *input) {
#ifdef VERSION_JP
    register s32 *header asm("t1") = *(s32 **)((u8 *)input + 0xA0);
    s16 index = input->unk6B;
    s16 count;
    StripQuad *center;
    register StripQuad *quad asm("v0");
    register StripQuad *base asm("t1");
    s32 i;
    register s32 denominator asm("a0"), left asm("a1");
    s32 height, next, end;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (!index || index == count - 1) {
        return;
    }
    center = base;
    center->bottomLeft = 5;
    center->topLeft = 0;
    center += index;
    for (i = 1; i < index; i++) {
        denominator = index;
        height = (center->topLeft + center->topLeft * D_8007DB08[(i * 64) / denominator]) >> 12;
        quad = base + index - i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; i <= index; i++) {
        center = base + index - i;
        center->flag = 1;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
    }
    center = base + index;
    for (i = 1; i < count - index; i++) {
        left = index;
        height = (center->topLeft + center->topLeft * D_8007DB08[(i * 64) / (count - left)]) >> 12;
        quad = base + index + i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; end = count, next = index + 1, i < end - next; i++) {
        center = base + index + i;
        center->flag = 2;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
    }
    center = base + (count - 1);
    center->bottomRight = 5;
    center->topRight = 0;
    center->flag = 2;
#else
    /* Keep the flags relative to t4 inside the loops. Reuse t1 for the
       first quad once the header has been consumed. */
    register Obj *obj asm("t4") = input;
    register s32 *header asm("t1") = *(s32 **)((u8 *)obj + 0xA0);
    s16 index = obj->unk6B;
    s16 count;
    StripQuad *center;
    /* Form each destination in v0 so the interpolation stays in v1. */
    register StripQuad *quad asm("v0");
    register StripQuad *base asm("t1");
    s32 i;
    /* Keep the denominator and left index in a0 and a1 for the divisions. */
    register s32 denominator asm("a0"), left asm("a1");
    s32 height, next, end;
    u8 *flags;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (!index || index == count - 1) {
        return;
    }
    center = base;
    center->bottomLeft = 5;
    center->topLeft = 0;
    center += index;
    for (i = 1; i < index; i++) {
        denominator = index;
        height = (center->topLeft + center->topLeft * D_8007DB08[(i * 64) / denominator]) >> 12;
        quad = base + index - i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; i <= index; i++) {
        center = base + index - i;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
        flags = &obj->unkA5;
        flags += index - i;
        *flags = 1;
    }
    center = base + index;
    for (i = 1; i < count - index; i++) {
        left = index;
        height = (center->topLeft + center->topLeft * D_8007DB08[(i * 64) / (count - left)]) >> 12;
        quad = base + index + i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    /* Widen count first to keep GCC from precomputing count - 1. */
    for (i = 1; end = count, next = index + 1, i < end - next; i++) {
        center = base + index + i;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
        flags = &obj->unkA5;
        flags += index + i;
        *flags = 2;
    }
    center = base + (count - 1);
    center->bottomRight = 5;
    center->topRight = 0;
    {
        /* Keep t4 unchanged when computing the last flag address. */
        register u8 *last asm("v1") = (u8 *)obj + count;
        last[0xA4] = 2;
    }
#endif
}

extern void *D_8013D960[];

/* Set the subtype animation and collision bounds, then update or release the sprite. */
void func_8011E4F8(u8 *obj) {
    u8 state = obj[4];
    s32 index;
    s32 mode;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        index = ((volatile u8 *)obj)[3];
        mode = obj[3];
        *(s16 *)(obj + 0x1E) = 8;
        obj[0xD] = 0;
        *(void **)(obj + 0x24) = D_8013D960[index];
        *(u32 *)(obj + 0x3C) = *(u32 *)0x1F8002D4;
        switch (mode) {
        case 0:
        case 1:
            *(s16 *)(obj + 0x6E) = 16;
            *(s16 *)(obj + 0x70) = 2;
            *(s16 *)(obj + 0x6C) = 8;
            *(s16 *)(obj + 0x72) = 114;
            break;
        case 2:
            obj[0] = 2;
            break;
        }
        func_800229FC((Obj *)obj);
        break;
    case 1:
        func_80022C08((Obj *)obj, 96);
        break;
    case 2:
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

extern u8 D_80011F90[][4];
extern void *D_8013DA80, *D_8013DA84;

/* Attach to the player at the offset of its current animation frame; release on the listed events. */
void func_8011E600(Obj *obj) {
    u8 *entry;
    s16 angle; /* Also counts the matching events in substate 0. */
    s16 dx;

    obj->unk1 = D_800A5398.unk1;
    switch (obj->unk6) {
    case 0:
        angle = ((u8 *)&D_8009BCEC)[1] & 1;
        if (D_8009BCA8) {
            switch (D_8009BCA9) {
            case 5:
            case 7:
#ifndef VERSION_JP
            case 0xE:
#endif
            case 0x7C:
            case 0x97:
            case 0x98:
                angle++;
                break;
            }
        }
        if (angle) {
            func_80031124(15, 2);
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        entry = D_80011F90[D_80012014[*(u16 *)D_800A5398.unk24]];
        if (D_8009C215 == 0) {
            obj->unk4 = 3;
            break;
        }
        if (D_8009C215 == 1) {
            obj->unk24 = D_8013DA84;
        } else {
            obj->unk24 = D_8013DA80;
        }
        /* Load an unsigned byte, then sign-extend it in the facing-specific
           register before wrapping the result. */
        if (obj->unk2E & 1) {
            register s32 delta asm("v1") = *(volatile u8 *)&entry[2];
            register s32 base asm("v0") = D_800A5398.unk8C;

            delta = (s8)delta;
            base += 128;
            angle = (u8)(base - delta);
        } else {
            register s32 delta asm("v0") = *(volatile u8 *)&entry[2];

            delta = (s8)delta;
            angle = (u8)(delta + D_800A5398.unk8C);
        }
        dx = func_8002296C(angle, (s8)entry[3]);
        angle = func_8002293C(angle, (s8)entry[3]);
        obj->unk1 = D_800A5398.unk1;
        obj->unk2E = D_800A5398.unk2E & 1;
        obj->unk40->h.i = D_800A5398.unk40->h.i + dx;
        obj->y.h.i = D_800A5398.y.h.i + angle;
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + entry[1];
        obj->unk1C |= 0x80;
        func_800229FC(obj);
        break;
    case 1:
        entry = D_80011F90[D_80012014[*(u16 *)D_800A5398.unk24]];
        /* Load an unsigned byte, then sign-extend it in the facing-specific
           register before wrapping the result. */
        if (obj->unk2E & 1) {
            register s32 delta asm("v1") = *(volatile u8 *)&entry[2];
            register s32 base asm("v0") = D_800A5398.unk8C;

            delta = (s8)delta;
            base += 128;
            angle = (u8)(base - delta);
        } else {
            register s32 delta asm("v0") = *(volatile u8 *)&entry[2];

            delta = (s8)delta;
            angle = (u8)(delta + D_800A5398.unk8C);
        }
        obj->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(angle, (s8)entry[3]);
        obj->y.h.i = D_800A5398.y.h.i + func_8002293C(angle, (s8)entry[3]);
        obj->unk44->h.i = D_800A5398.unk44->h.i;
        obj->unk8C = D_800A5398.unk8C;
        obj->unkF = D_800A5398.unkF + entry[1];
        if (func_80022A50(obj)) {
            u8 *progress = &D_8009C215;
            u8 step;

            func_8001FFE8(9);
            step = *progress + 1;
            *progress = step;
            switch (step) {
            case 2:
                func_80031124(13, 3);
                break;
            case 3:
                func_80031124(14, 3);
                break;
            default:
                obj->unk4 = 3;
                func_80029944(10, 1);
                func_80029788(18, 1, 1);
                break;
            }
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_8013DA7C;
extern struct SpawnDesc D_8013BA60;

/* Move from the player to the target, spin, then spawn the next two objects. */
void func_8011EA14(Obj *obj) {
    Obj *other;
    /* Keep both quotients in v1 and a0. Reuse v0 for the scaled
       position and the divisor so a1 retains the position pointer. */
    register s32 value asm("v0");
    Fix32 position[3];
    register s32 dx asm("v1"), dy asm("a0");
    s32 angle;
    register Fix32 *pos asm("a1");

    switch (obj->unk6) {
    case 0:
        /* Scalar stores interleave the player reads with the object setup. */
        *((u8 *)obj + 1) = D_800A5399;
        *(u16 *)((u8 *)obj + 0x2E) = D_800A53C6 & 1;
        *(void **)((u8 *)obj + 0x24) = D_8013DA7C;
        *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1];
        *(s16 *)((u8 *)obj + 0x16) = D_800A53AE;
        *(s16 *)((u8 *)obj->unk44 + 2) = D_800A53DC[1];
        /* Force the initial division to read back the timer. */
        *(volatile s16 *)&obj->unk20 = 20;
        /* Target (1947, -108) in 8.8 fixed point. */
        dy = (-0x6C00 - obj->y.h.i * 256) / obj->unk20;
        pos = obj->unk40;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s32 *)((u8 *)obj + 0x30) = 32;
        *(s32 *)((u8 *)obj + 0x34) = -320;
        dx = 0x79B00;
        value = pos->h.i * 256;
        dx -= value;
        value = 20;
        dx /= value;
        obj->unk1C |= 128;
        *(s16 *)((u8 *)obj + 0x7E) = dy;
        *(s16 *)((u8 *)obj + 0x7C) = dx;
        obj->unkF = D_800A53A7 - 1;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 <= 0) {
            obj->unk20 = 15;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->y.w += obj->unk34 * 256;
        obj->unk34 += obj->unk30;
        if (--obj->unk20 <= 0) {
            obj->unk40->h.i = 1947;
            *(s16 *)((u8 *)obj + 0x16) = -108;
            obj->unk20 = 20;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 <= 0) {
            *(s32 *)((u8 *)obj + 0x8C) = 256;
            obj->unk20 = 64;
            obj->unk6++;
        }
        break;
    case 4:
        angle = obj->unk8C;
        if (obj->unk2E & 1) {
            angle += 2;
        } else {
            angle -= 2;
        }
        obj->unk8C = angle & 255;
        if (--obj->unk20 <= 0) {
            obj->unk24 = D_8013DA84;
            func_800229FC(obj);
            obj->unk20 = 80;
            other = func_80018354();
            if (other) {
                other->unk0 = 1;
                other->unk3 = 1;
                other->unk2 = 34;
                other->x.h.i = obj->x.h.i;
                other->y.h.i = obj->y.h.i + 32;
                *(s16 *)((u8 *)other + 0x1A) = obj->z.h.i;
                D_8009C1BD = 2;
            }
            obj->unk6++;
        }
        break;
    case 5:
        if (--obj->unk20 <= 0) {
            position[0].h.i = obj->x.h.i;
            position[1].h.i = obj->y.h.i + 48;
            position[2].h.i = obj->z.h.i;
            func_8003FC18(&D_8013BA60, (s32)position, 0, 0, 1);
            func_80031124(15, 2);
            func_80029944(18, 1);
            func_80029788(10, 1, 0);
            D_8009C215 = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            obj->unk4 = 3;
        }
        break;
    }
}

/* Dispatch substates 1 and 2 while the object flag is set. */
void func_8011EDF8(Obj *obj) {
    if (obj->unk1) {
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_8011E600(obj);
            break;
        case 2:
            func_8011EA14(obj);
            break;
        }
    }
}

extern u16 D_8013BA68[], D_8013BA6A[], D_8013BA6C[], D_8013BA6E[], D_8013BA70[];
extern s16 D_8013BA72[];
extern void **D_8013BA74[];

/* Initialize a subtype sprite and run its active and release states. */
void func_8011EE60(Obj *obj) {
    s32 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk6C = D_8013BA68[obj->unk3 * 8];
        obj->unk6E = D_8013BA6A[obj->unk3 * 8];
        obj->unk70 = D_8013BA6C[obj->unk3 * 8];
        obj->unk72 = D_8013BA6E[obj->unk3 * 8];
        obj->unk1E = D_8013BA70[obj->unk3 * 8];
        obj->unk3C = D_1F8002C8[D_8013BA72[obj->unk3 * 8]];
        obj->unk24 = *D_8013BA74[obj->unk3 * 4];
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk1C |= 0x80;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 1;
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk1) {
            switch (obj->unk5) {
            case 0:
                break;
            case 1:
                func_8011E600(obj);
                break;
            case 2:
                func_8011EA14(obj);
                break;
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5 = 1;
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            obj->unk5 = 5;
            obj->unk6 = 0;
            break;
        case 3:
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        D_8009C25F = 0;
        func_800187D4(obj);
        break;
    }
}

extern void *D_8013D944[];
extern struct SpawnDesc D_8013BA98;
void func_80117CE8(s16 x, s16 y, s16 z);

/* Spawn the burst at the object position, blink, then release both sprites. */
void func_8011F0CC(Obj *obj) {
    Fix32 position[3];
    u8 state = obj->unk4;
    u8 substate;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D944[obj->unk3];
        obj->unk6C = 16;
        obj->unk6E = 28;
        obj->unk70 = 14;
        obj->unk72 = 28;
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        substate = obj->unk5;
        switch (substate) {
        case 0:
            obj->unk5++;
            func_80022E44(obj);
            func_80117CE8(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i);
            func_800322A4(2, obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i);
            position[0].h.i = obj->unk40->h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->unk44->h.i;
            func_8003FC18(&D_8013BA98, (s32)position, 0, 0, 0);
            obj->unk20 = 32;
            D_8009C216 = 4;
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk5++;
            } else if ((D_1F8001F8 + D_1F800198) & 1) {
                func_80022E44(obj);
            }
            break;
        case 2:
            obj->unk4 = 3;
            obj->unk94->unk4 = 3;
            func_8002367C(obj->unk6B);
            func_8002367C(obj->unk94->unk6B);
            break;
        }
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Initialize the interaction and update it when progress permits. */
void func_8011F30C(u8 *obj) {
    u8 state = obj[4];
    u8 substate;
    u8 *progress;

    switch (state) {
    case 0:
        if (!(D_8009C62B & 1)) {
            obj[4] = 3;
            break;
        }
        obj[4] = state + 1;
        obj[0] = 2;
        if (D_8009C1B0 != 0) {
            obj[5] = 1;
        } else {
            obj[5] = 0;
        }
        break;
    case 1:
        substate = obj[5];
        if (substate == 0) {
            substate = obj[6];
            if (substate == 0) {
                goto wait;
            }
        }
        if (substate == 1) {
            goto update;
        }
        break;
    wait:
        progress = &D_8009C3E9;
        if (*progress >= 4) {
            *progress = 5;
            obj[6]++;
        }
        break;
    update:
#ifdef VERSION_JP
        func_80022D3C((Obj *)obj, 0x80);
#else
        func_80022D3C((Obj *)obj, 0x90);
#endif
        break;
    case 2:
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

extern volatile u8 D_8009C3EC;

/* Update the model on contact and move the other subtypes with the event. */
void func_8011F43C(Obj *obj) {
    u8 state = obj->unk4;
    u8 substate;
    Obj *effect;

    switch (state) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk4 = state + 1;
            /* Finish all four bounds stores before reading the event flag. */
            *(volatile s16 *)&obj->unk6C = 36;
            *(volatile s16 *)&obj->unk6E = 72;
            *(volatile s16 *)&obj->unk70 = 43;
            *(volatile s16 *)&obj->unk72 = 87;
            obj->unk0 = 1;
            obj->unk68 = 0;
            if (D_8009C3EC || D_8009C159 == 255) {
                /* Two views keep the model base loads separate. */
                *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)D_1F800334)[13] + (u8 *)D_1F8002F8[15];
            }
            break;
        case 1:
        case 2:
            obj->unk4 = state + 1;
            obj->unk0 = 2;
            obj->unkF = 8;
            if (D_8009C159 == 255) {
                obj->y.h.i += 16;
            } else {
                obj->y.h.i += 118;
            }
            break;
        case 3:
            obj->unk4 = state + 1;
            obj->unkA = 17;
            obj->unk88 = 64;
            obj->unk0 = 2;
            obj->unkF = 8;
            obj->y.h.i += 16;
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            substate = obj->unk5;
            if (!substate) {
                if (D_8009C3EC || D_8009C159 == 255) {
                    obj->unk5 = substate + 1;
                } else if (obj->unk68) {
                    func_8001E220(24, 0, 1);
                    /* Publish the event flag before fetching the model offset. */
                    D_8009C3EC = 1;
                    *(u8 **)((u8 *)obj + 0xA0) = ((volatile s32 *)D_1F800334)[13] + (u8 *)D_1F8002F8[15];
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk2 = 0x3D;
                        effect->unk0 = 1;
                        effect->unk3 = 0;
                        effect->unk20 = 24;
                        effect->unk40->w = obj->unk40->w;
                        effect->y.w = obj->y.w;
                        effect->unk44->w = obj->unk44->w;
                    }
                    obj->unk68 = 0;
                    obj->unk5++;
                }
            }
            break;
        case 1:
        case 2:
            substate = obj->unk5;
            switch (substate) {
            case 0:
                if (D_800A38BD == 4) {
                    obj->unkF = 0;
                    obj->unk5++;
                }
                break;
            case 1:
                if (D_800A38BD == 7) {
                    obj->unk5 = substate + 1;
                }
                break;
            case 2:
                obj->y.w += 0x18000;
                break;
            }
            break;
        case 3:
            substate = obj->unk5;
            switch (substate) {
            case 0:
                if (D_800A38BD == 4) {
                    obj->unk5 = substate + 1;
                }
                break;
            case 1:
                obj->unk44->h.i -= 2;
                if (obj->unk44->h.i < 4151) {
                    obj->unk5++;
                }
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Check player overlap while the event is active and the player can interact. */
s32 func_8011F82C(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

extern u8 D_8009C273;

/* Center the camera and scale up the object before enabling both children. */
void func_8011F940(Obj *obj) {
    Obj *child;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA0.unk6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Read the position pointer after setting the camera mode. */
        D_1F80018C = (*(Fix32 *volatile *)&obj->unk40)->w;
        D_1F800190 = obj->y.w;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 0x1000) {
            child = obj->unk94;
            obj->unk74 = 0x1000;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C273 = 1;
        }
        break;
    }
}

/* Start a timed area transition on contact and enlarge the sprite. */
void func_8011FAD0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_8011F82C(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 2;
            D_8009BCA7 = 1;
            D_8009BCA0.unk6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            /* Read the position pointer after setting the camera mode. */
            D_1F80018C = (*(Fix32 *volatile *)&obj->unk40)->w;
            D_1F800190 = obj->y.w;
            obj->unk20 = 10;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_8009BCA0.unk6 = 0;
            D_800A5399 = 0;
            D_800A539D = 64;
            obj->unk20 = 20;
            obj->unk6++;
            D_8009C0FC = 14;
            D_8009C0FE = 0;
            D_8009C108 = 0;
        }
        break;
    case 2:
        if (!obj->unk20) {
            D_8009BCA0.unk3D = 3;
            D_8009BCA0.unk4 = 1;
#ifndef VERSION_JP
            D_1F8003D1 = 1;
#endif
            obj->unk6++;
        } else {
            obj->unk20--;
        }
        obj->unk74 += 128;
        if (obj->unk74 > 0x4000) {
            obj->unk74 = 0x4000;
            obj->unk6++;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        obj->unk74 += 128;
        if (obj->unk74 > 0x4000) {
            obj->unk74 = 0x4000;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        if (D_8009BCA0.unk3D == 1) {
            /* Update the task before writing the color channels. */
            ((volatile STask *)D_1F8001D4)->unk4C = 7;
            ((volatile STask *)D_1F8001D4)->unk4E = 0;
            D_8009D6DD = 255;
            D_8009D6DE = 255;
            D_8009D6DF = 255;
            D_8009E3ED = 255;
            D_8009E3EE = 255;
            D_8009E3EF = 255;
        }
        break;
    }
}

extern u8 D_8009C431;
extern u16 D_8013BAA0[];
extern s16 D_8013BAE0[];

/* Initialize the transition object and draw its two scaled child sprites. */
void func_8011FD7C(Obj *obj) {
    s16 rect[4];
    u8 state = obj->unk4;
    Obj *parent;

    switch (state) {
    case 0:
        if (!D_8009C431 || (D_8009C62B & 2)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4 = state + 1;
        obj->unkA = 19;
        obj->unk6A = 0;
        obj->unk0 = 2;
        if (!obj->unkC) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, D_8013BAA0);
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 24;
            obj->unk72 = 50;
        } else {
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 14;
            obj->unk72 = 54;
        }
        obj->unk84 = 0;
        {
            s32 angle = D_8013BAE0[obj->unkC];

            /* Keep the angle stores ahead of the progress check. */
            *(volatile s32 *)&obj->unk8C = 0;
            *(volatile s32 *)&obj->unk88 = angle;
        }
        if (!D_8009C273) {
            obj->unk5 = 0;
            obj->unk78 = obj->unk76 = obj->unk74 = 0x800;
        } else {
            if (!obj->unkC) {
                obj->unk5 = 2;
                obj->unk0 = 1;
            } else {
                obj->unk5 = 1;
                obj->unk0 = 2;
            }
            obj->unk78 = obj->unk76 = obj->unk74 = 0x1000;
        }
        break;
    case 1:
        if (obj->unkC) {
            u8 substate;

            parent = obj->unk90;
            if (!parent->unk1) {
                break;
            }
            obj->unk74 = parent->unk74;
            obj->unk76 = parent->unk76;
            obj->unk78 = parent->unk78;
            {
                s32 dx = (obj->unk30 >> 16) * obj->unk74;
                s32 dy = (obj->unk34 >> 16) * obj->unk74;

                obj->unk40->w = parent->unk40->w + dx * 16;
                obj->y.w = parent->y.w + dy * 16;
            }
            obj->unk1 = 1;
            func_80018C8C(obj);
            substate = obj->unk5;
            switch (substate) {
            case 0:
                if (obj->unk6A) {
                    obj->unk5 = substate + 1;
                }
                break;
            case 1:
                if (obj->unkC == 2) {
                    obj->unk88 -= 32;
                    if (obj->unk88 < -1592) {
                        obj->unk88 = -1592;
                        obj->unk5++;
                    }
                } else {
                    obj->unk88 += 32;
                    if (obj->unk88 > 1592) {
                        obj->unk88 = 1592;
                        obj->unk5++;
                    }
                }
                break;
            case 2:
                obj->unk0 = 1;
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0: {
                s32 visible;

                if (!D_8009BCA2) {
                    visible = 0;
                } else if ((u16)(obj->unk40->h.i - D_1F800176) > 300) {
                    visible = 0;
                } else {
                    visible = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                }
                if (visible) {
                    obj->unk5++;
                }
                break;
            }
            case 1:
                func_8011F940(obj);
                break;
            case 2:
                func_8011FAD0(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Scroll the object horizontally and wrap the camera-relative height. */
void func_80120174(Obj *obj) {
    /* Keep the height in v0 and reuse a0 for scroll and the call argument. */
    register s32 height asm("v0");
    register u32 scroll asm("a0");
    register Obj *target asm("a0");

    switch (obj->unkC) {
    case 0:
        obj->unkD = 128;
        if (obj->unk30 < -0x3C0000) {
reset:
            obj->unk30 = 0x17C0000;
        }
        goto move;
    case 1:
        if (obj->unk30 < -0x280000) {
            obj->unk30 = 0x1680000;
        }
        goto move;
    case 2:
        obj->x.h.i = (u32)obj->unk30 >> 4;
        break;
    case 3:
        obj->x.h.i = (u32)obj->unk30 >> 3;
        break;
    case 4:
        obj->unkD = 128;
        obj->unkF = -1;
        if (obj->unk30 < -0x3C0000) {
            goto reset;
        } else if (obj->unk30 < 160) {
            obj->unk2E = 2048;
        }
move:
        obj->unk30 -= obj->unk2E << 4;
        obj->x.w = obj->unk30;
        break;
    }
    /* Keep the visibility store between the reads and the height adjustment.
       Prepare a0 separately so the height store still uses the original pointer. */
    do {
        height = obj->unk34;
    } while (0);
    do {
        scroll = D_1F800186;
        obj->unk1 = 1;
    } while (0);
    do {
        height = ((height - scroll) & 4095) >> 4;
    } while (0);
    do {
        target = obj;
    } while (0);
    obj->y.h.i = height;
    func_80018D40(target);
}

extern void *D_8013D90C[];

/* Set up the scrolling object and pause its update past the threshold. */
void func_8012029C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->unk24 = D_8013D90C[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        if (obj->unk3 == 0) {
            obj->unk5C = obj->unk30 = obj->x.w;
        } else {
            obj->unk30 = obj->x.h.i;
        }
        obj->unk34 = obj->y.h.i;
        obj->unk2E = obj->z.h.i;
        obj->z.h.i = 0;
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_1F800176 > 0x42C) {
                obj->unk5++;
            }
            func_80120174(obj);
            break;
        case 1:
            if (D_1F800176 < 0x42C) {
                if (!obj->unk3) {
                    obj->unk30 = obj->unk5C + (320 << 16);
                }
                obj->unk5--;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern void *D_8013DA28[];

/* Draw at the stored position or scroll relative to the camera with wrapping. */
void func_8012042C(Obj *obj) {
    s16 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 11;
        obj->unkD = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->unk24 = D_8013DA28[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = 0x840;
        obj->z.h.i = 0;
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            obj->unk1 = 1;
            func_80018D40(obj);
            break;
        case 1:
            offset = obj->unk30 - D_1F800176;
            if (offset < -256) {
                offset = (offset & 0xFFF) >> 3;
            } else {
                offset >>= 3;
            }
            if (offset < 352) {
                obj->x.h.i = offset;
                offset = obj->unk34 - D_1F80017A[6];
                if (offset < obj->unk38) {
                    offset = obj->unk38;
                }
                offset = (offset & 0xFFF) >> 4;
                obj->y.h.i = offset;
                obj->unk1 = 1;
                func_80018D40(obj);
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern Obj *D_8009E454;
extern u8 D_8009C11A, D_8009C426;
void func_801367F8(u8 subtype, s32 x, s32 y, s32 z);
void func_80135C0C(s32 x, s32 y, s32 z);

/* Spawn the area objects and update progress flags. */
void func_801205D8(Obj *obj) {
    D_8009E454 = NULL;
    if (D_8009C213 == 3) {
        func_801367F8(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
    if (D_8009C11A != 0xFF) {
        if (D_8009BCEC & 0x100) {
            if (D_8009BCCA == 3 || D_8009BCCA == 1) {
                func_80135C0C(obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else if (D_8009BCEC & 0x100) {
        D_8009BCEC &= ~0x100;
    }
    if (!(D_8009BCEC & 0x100)) {
        D_8009C25F = 0;
    }
    if (D_8009C120 == 0xFF && D_8009C426) {
        func_80029944(0x1A, 1);
    }
}
