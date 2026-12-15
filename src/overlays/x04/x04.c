#include "common.h"
#include "agentS_obj.h"


INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80115AB4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80115C84);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80115E30);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80115F5C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011608C);

void func_8011608C(Obj *obj);

/* Forward the object to the state dispatcher. */
void func_80117A50(Obj *obj) {
    func_8011608C(obj);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80117A70);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80117C40);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80117F4C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80118464);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011877C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80118998);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80118D54);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80119404);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80119798);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80119B90);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80119D8C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80119EF0);

extern void *D_801340D4;

/* Wait for progress or shrink the sprite until its timer expires. */
void func_8011A074(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        if (obj->unk3 == 0) {
            obj->unk1E = 1;
            obj->unkF = 2;
        } else {
            obj->unk1E = 17;
            obj->unkA = 1;
            obj->unk64 = 0x1400;
            obj->unkF = -12;
        }
        obj->unk20 = 2;
        obj->unkD = 0x80;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801340D4;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 0) {
            if (D_8009C263 >= 23) {
                obj->unk4++;
            }
        } else {
            obj->unk64 -= 24;
            if (--obj->unk22 == -1) {
                obj->unk4 = 3;
            }
        }
        if (func_80022E44(obj)) {
            func_80022B34(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013406C[];

/* Set the animation and refresh the timer for nonzero subtypes. */
void func_8011A1EC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 model;
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unkD = 0;
        model = D_1F8002C8[3];
        subtype = obj->unk3;
        obj->unk3C = model;
        if (subtype == 0) {
            obj->unk24 = D_8013406C[0];
        } else {
            obj->unk24 = D_8013406C[subtype];
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        if (obj->unk3 != 0) {
            s32 substate = obj->unk5;

            if (substate != state && substate < 2 && substate == 0) {
                obj->unk20 = 26;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011A2F8);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011A488);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011A568);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011A788);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011AB14);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011B260);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011B508);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011B890);

/* Set the initial rotation and gate drawing by subtype, area and camera position. */
void func_8011BA58(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        switch (obj->unk3) {
        case 0:
            break;
        case 1:
            obj->unk84 = 0;
            obj->unk88 = 0xC00;
            obj->unk8C = 0;
            break;
        case 2:
            obj->unk84 = 0;
            obj->unk88 = 0x800;
            obj->unk8C = 0;
            break;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            if (!D_8009C10A && D_8009BCCA == 1) {
                break;
            }
            if (D_1F800172 == 810 && D_1F80016A < 146) {
                D_800A53D8[1] = 146;
            }
            goto draw;
        case 1:
            if (D_8009BCCA == 2 && D_1F800176 < 1110) {
                break;
            }
            /* fall through */
        case 2:
        draw:
            obj->unk1 = 1;
            func_80018C8C(obj);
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

extern void *D_8013408C;

/* Initialize the object, run its update, advance its state, or release it. */
void func_8011BBE0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile Obj *init = obj;
        s16 inset = 8;
        void *animation;
        s32 model;

        init->unk4 = state + 1;
        init->unkD = 0;
        animation = D_8013408C;
        init->unk1E = inset;
        init->unk2E = 1;
        init->unk24 = animation;
        model = D_1F8002C8[3];
        init->unk6C = 4;
        init->unk70 = 0xA0;
        init->unk6E = inset;
        init->unk72 = 0xC4;
        obj->unk3C = model;
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022C08(obj, 0x60);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011BCBC);

extern u8 D_8009BCA6, D_8009C279;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011BDD0(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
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
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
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
            D_8009C279 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011BF60);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011C210);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011C608);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011C894);

typedef struct {
    s16 x, y, width, height;
} X04ImageRect;

extern u8 D_801301AC[], D_801301B4[], D_8012FFCC[];

/* Advance the timed image sequence and upload its next frame. */
void func_8011CB48(Obj *obj) {
    X04ImageRect rect;
    u8 frame;

    if (--obj->unk22 != -1) {
        return;
    }
    if (++obj->unk6B >= 7) {
        obj->unk6B = 0;
    }
    frame = obj->unk6B;
    obj->unk22 = D_801301AC[frame];
    rect.x = 208;
    rect.y = 480;
    rect.width = 16;
    rect.height = 5;
    LoadImage(&rect, D_8012FFCC + D_801301B4[frame] * 160);
}

extern Obj *D_8009E454;
extern u8 D_8009C13E;
void func_8012A638(Obj *parent);

/* Set the starting state and spawn an effect when progress permits. */
void func_8011CC08(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *progress;
    s32 ready;
    u8 current;

    D_8009E454 = NULL;
    if (area == 2 && D_8009BCEA == area) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    progress = &D_8009C13E;
    current = *progress;
    ready = 1;
    if (current == ready) {
        func_8012A638(obj);
    }
    if (*progress == 0xFF && D_8009C13D == ready && D_8009C268 != 0 && D_8009C26C != 0) {
        func_8012A638(obj);
    }
}

/* Run the two timed animation phases and restore the initial rotation. */
static inline void runTimedAnimation(Obj *obj, s32 mode) {
    switch (obj->unk6) {
    case 0:
        if (mode == 2) {
            D_8009BCA7 = 1;
        }
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        if (mode == 2) {
            func_800EDEBC(obj, 0x41);
            func_80020058(0x25, 40);
            obj->unkAB = 2;
        } else {
            func_800EDEBC(obj, 0x42);
            func_8001FFE8(0x20);
            obj->unkAB = 1;
        }
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            if (mode == 2) {
                D_8009BCA0.unk7 = 0;
                obj->unk8C = D_80114638[obj->unkB0];
            }
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            if (mode == 1) {
                obj->unk8C = D_80114638[obj->unkB0];
            }
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Hold the event flag during animation 0x41. */
void func_8011CCE8(Obj *obj) {
    runTimedAnimation(obj, 2);
}

/* Run animation 0x42 without changing the event flag. */
void func_8011CE24(Obj *obj) {
    runTimedAnimation(obj, 1);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011CF50);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011D1A4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011D33C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011D498);

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void func_8011D79C(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 4;
        child->unk2 = 7;
        child->unk3 = variant;
        child->unkC = 0;
        child->unkF = -10;
        child->unk2E = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->unk94 = parent;
        child->unkB4 = parent->unkB6;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011D844);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011DA28);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011DCE0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011DF28);

/* Select a contact reaction for an overlapping subtype. */
void func_8011E170(Obj *obj, Obj *other) {
    s32 delta;
    s32 reaction;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 65) {
        return;
    }
    delta = (u16)obj->y.h.i - (u16)other->y.h.i;
    if ((u16)((u16)obj->unk70 + (delta + 32)) > obj->unk72 + 64) {
        return;
    }
    switch (other->unk3) {
    case 0:
        reaction = 1;
        break;
    case 4:
        reaction = 5;
        break;
    case 8:
        reaction = 6;
        break;
    case 10:
        reaction = 2;
        break;
    default:
        return;
    }
    obj->padA8[0] = reaction;
}

/* Set the contact reaction according to the object mode and hit result. */
void func_8011E254(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)obj->padE4 = other;
            obj->unkAC = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->unk0 & 2)) {
                s32 x, otherX;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x, otherX;

            x = obj->unk40->h.i;
            otherX = other->unk40->h.i;
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011E3E4);

/* Keep the first object's leading edge from passing the second object's near edge. */
void func_8011E67C(Obj *obj, Obj *other) {
    s16 extent = obj->unk6C;
    Fix32 *x = obj->unk40;
    Fix32 *otherX = other->unk40;
    s16 otherExtent = other->unk6C;
    s16 position = otherX->h.i;

    if (x->h.i + extent > position - otherExtent) {
        x->h.i = position - otherExtent - extent;
    }
}

s32 func_800509F4(Obj *, Obj *);

/* Select the sound and effect for a successful contact. */
void func_8011E6CC(Obj *obj, Obj *other) {
    if ((s16)func_80052558((u8 *)obj, (u8 *)other) >= 0) {
        s32 hit = func_800509F4(obj, other);

        if (hit != 0) {
            if (hit == 7 && obj->unk3 == 0) {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                func_8001FFE8(7);
                func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            } else {
                func_8001FFE8(5);
                func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
        D_1F80019E = 0;
    }
}

extern s16 func_80051284(void *, void *);

/* Apply the second object's velocity when the contact check succeeds. */
void func_8011E78C(Obj *obj, Obj *other) {
    if (obj->unk9E == 0) {
        other->unk69 = 0;
        if (func_80051284(obj, other) == 1) {
            Fix32 *x = obj->unk40;
            s32 dx = other->unk80 * 0x100;

            D_1F80019E = 0;
            x->w += dx;
            obj->y.w += other->unk82 * 0x100;
        }
    }
}

s32 func_80052558(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);

/* Run the hit reaction and clear the scratch counter when the object-pair check succeeds. */
void func_8011E818(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Run the object-pair handler after clearing the second object flag. */
void func_8011E868(Obj *obj, Obj *other) {
    other->unk69 = 0;
    func_80051284(obj, other);
}


/* Record a contact with the target's facing-side boundary. */
void func_8011E888(Obj *obj, Obj *other) {
    u16 extent = other->unk70;
    u16 distance;
    s32 delta;

    if ((u16)(extent + (*(u16 *)((u8 *)obj + 0xEA) - (u16)other->y.h.i)) > (s16)extent) {
        return;
    }
    delta = *(u16 *)((u8 *)obj + 0xE8) - (u16)other->unk40->h.i;
    distance = delta;
    if ((s16)delta > 0) {
        if (!(obj->unk2E & 1)) {
            return;
        }
    } else {
        if (obj->unk2E & 1) {
            return;
        }
        distance = -delta;
    }
    if ((u16)(other->unk6C - distance) < 17) {
        obj->unk9E = 9;
        if (obj->unk2E & 1) {
            obj->unkB8 = other->unk6C;
        } else {
            obj->unkB8 = -other->unk6C;
        }
        obj->unkBA = 10;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011E978);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011EAF4);

/* Run the hit reaction on overlap when the second object has variant zero. */
void func_8011EC28(u8 *a, u8 *b) {
    if (b[0xC] == 0 && (s16)func_80052558(a, b) != -1) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Start the marked reaction on a successful object-pair check. */
void func_8011EC90(Obj *obj, Obj *other) {
    if (other->unkC == 0) {
        s32 hit = (s16)func_80051090(obj, other);

        if (hit != 0) {
            s32 state = obj->unkAC;

            if (state == 1 && hit == state) {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 1;
                other->unk6 = 0;
                other->unk69 = 0;
                *(Obj **)((u8 *)obj + 0xE4) = other;
                obj->unkAC = 2;
            }
            D_1F80019E = 0;
        }
    }
}

s32 func_80056284(Obj *, Obj *);

/* Move the first object by the second object's velocity on a successful collision check. */
void func_8011ED24(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        Fix32 *x = obj->unk40;
        s32 delta = other->unk80 * 256;
        D_1F80019E = 0;
        x->w += delta;
        obj->y.w += other->unk82 * 256;
    }
}

extern s32 func_800566E4(u8 *obj, u8 *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_8011ED98(u8 *obj, u8 *other) {
    if ((s16)func_800566E4(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011EDCC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011EF38);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011F084);

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 func_8011F1A0(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * D_8007D788[(u8)work->angle]) >> 12;
        dx = (work->offset * D_8007DB88[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + dx, obj->y.h.i + dy, (s16)obj->unk2E) != 0;
}

extern u8 *D_80130384[];

/* Pick a random entry based on distance from the camera. */
s32 func_8011F28C(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->unk44->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->unk40->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = D_80130384[row];
    return choices[func_80022570() & 15];
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011F38C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011FA3C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8011FD2C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012041C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80120964);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80120FF4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801215BC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012172C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80121D04);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80122480);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801225C0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80122808);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80122A00);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80122E44);

void func_80123394(Obj *);
void func_801234D8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80123320(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80123394(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_801234D8(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80123394);

/* Copy the parent’s low rotation byte into the object. */
void func_801234D8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80123560(Obj *);
void func_80123A88(Obj *);
void func_80123C04(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void func_801234EC(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_80123560(obj);
        part = obj->unk94;
        func_80123A88(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_80123C04(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80123560);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80123A88);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80123C04);

void func_80123DFC(Obj *);
void func_801240B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80123D88(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80123DFC(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_801240B0(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80123DFC);

/* Copy the parent’s low rotation byte into the object. */
void func_801240B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80124138(Obj *);

/* Run the same update on the object and both child parts. */
void func_801240C4(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_80124138(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80124138(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80124138);

extern void *D_8013A44C;

typedef struct X04Position {
    Fix32 x, y, z;
} X04Position;

/* Animate the object, spawn a child at its position, and release it. */
void func_801244F8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        u8 next;

        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 24;
        /* Keep the bounds initialization ahead of the model and state loads. */
        *(volatile s16 *)&obj->unk72 = 48;
        model = *(u32 *)0x1F8002D4;
        next = obj->unk4;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk3C = model;
        obj->unk4 = next + 1;
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        func_80022E44(obj);
        if (!obj->unk1) {
            break;
        }
        switch (obj->unk5) {
        case 0:
            obj->unk24 = D_8013A44C;
            func_800229FC(obj);
            obj->unk5++;
            break;
        case 1:
            break;
        case 2: {
            Obj *child = func_80018248();

            if (child != NULL) {
                child->unk0 = 1;
                child->unk2 = 2;
                child->unk2E = (obj->unk2E & 1) | 2;
                *(X04Position *)&child->x = *(X04Position *)&obj->x;
                child->unk3 = obj->unk3;
                child->unkC = obj->unkC;
                child->unk6B = obj->unk6B;
                child->unk1D = obj->unk1D;
            }
            obj->unk4 = 3;
            break;
        }
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_801338E8, *D_801338C0, *D_801338EC;
extern u16 D_801303D0[];

/* Select a random action when the timer expires, overriding it near the player. */
static inline void choose_action(Obj *obj) {
    s32 dx;
    s32 dy;

    if (--obj->unk20 == 0) {
        u16 action = D_801303D0[func_80022570() & 15];
        obj->unk7 = 0;
        obj->unk6 = action;
        if (obj->unk44->h.i == D_800A53DC[1]) {
            dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
            dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
            if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                obj->unk6 = 4;
                obj->unk7 = 0;
            }
        }
    }
}

/* Start animation 10 and select the next action after 112 updates. */
void func_801246D0(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        /* Keep the timer and animation stores ahead of the table load. */
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_801338E8;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        choose_action(obj);
        break;
    }
}

/* Restart the animation every 46 updates until the action timer expires. */
void func_80124804(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 138;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 0;
            obj->unk24 = D_801338C0;
            func_800229FC(obj);
            obj->unk22 = 46;
        }
        choose_action(obj);
        break;
    }
}

/* Restart animation 11 every 46 updates, playing its cue when enabled. */
void func_80124958(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 116;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 11;
            obj->unk24 = D_801338EC;
            func_800229FC(obj);
            if (*(u16 *)((u8 *)obj + 0xCA)) {
                func_8001FFE8(19);
            }
            obj->unk22 = 46;
        }
        choose_action(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80124AC8);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80125714);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80125938);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80125F00);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80125FB4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80126104);

extern u8 D_8009C264[];

/* Read the selected progress flag bit (flag IDs are nonnegative). */
s32 func_8012672C(s32 flag) {
    s32 index = flag / 8;
    s32 shift = flag % 8;
    return D_8009C264[index] & (1U << shift);
}

/* Set the selected progress bit in the flag table. */
void func_80126760(s32 flag) {
    s32 index = flag / 8 + 0x58;
    s32 shift = flag % 8;
    D_8009C20C[index] = D_8009C20C[index] | (1U << shift);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801267AC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80126DC4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80127004);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80127174);

extern SAnimSet D_80130424[];

/* Select the animation and starting frame for the object subtype. */
void func_80127370(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130424[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801273C4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801275B4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012791C);

extern u8 D_8009C18A;

/* Select an event substate from progress and contact. */
inline void func_80128444(Obj *obj) {
    u8 progress;
    u8 contact;

    if (D_8009C18A == 0) {
        return;
    }
    if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
    if (D_800A53AE >= -168 && D_8009BCF8 != 1) {
        progress = D_8009C1A5;
        if (progress != 0 && progress != 0xFF) {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
    }
    contact = obj->unk68;
    if (contact != 0) {
        obj->unk2E = contact & 1;
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

void func_801273C4(Obj *obj);
void func_801275B4(Obj *obj);
void func_8012791C(Obj *obj);

/* Dispatch the selected event substate and advance the animation. */
void func_80128500(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80128444(obj);
        break;
    case 1:
        func_801273C4(obj);
        break;
    case 2:
        func_801275B4(obj);
        break;
    case 3:
        func_8012791C(obj);
        break;
    }
    func_80022A50(obj);
}

extern u8 D_800A53A7[];
extern SBoxAttr D_8013041C[];

/* Initialize the object when the progress flag is set, then advance its state. */
void func_80128650(Obj *obj) {
    if (D_8009C18A) {
        obj->unk6C = D_8013041C[obj->unk3].box[0];
        obj->unk6E = D_8013041C[obj->unk3].box[1];
        obj->unk70 = D_8013041C[obj->unk3].box[2];
        obj->unk72 = D_8013041C[obj->unk3].box[3];
        obj->unk1E = D_8013041C[obj->unk3].unk1E;
        obj->unk3C = D_1F8002C8[D_8013041C[obj->unk3].idx];
        obj->unk24 = D_8013041C[obj->unk3].anims[0];
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unk8 = 0x7809;
        obj->unk8C = 0;
        obj->unkA = 2;
        obj->unk68 = 0;
        obj->unk1C |= 0x80;
        obj->unkF = D_800A53A7[0] + 5;
    }
    obj->unk4++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_801287D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128650(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128500(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130430[];

/* Change animation and reset its frame when the index changes. */
void func_8012887C(Obj *obj, s16 anim, s16 frame) {
    if (anim != obj->unkD2) {
        obj->unk24 = D_80130430[obj->unk3].anims[anim];
        func_80022A24(obj, frame);
        obj->unkD2 = anim;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80128900);

void func_80128900(Obj *obj);

/* Run the object update in substates 0 and 1. */
inline void func_80128B8C(Obj *obj) {
    u8 state = obj->unk5;

    if (state == 0) {
        goto update;
    }
    if (state == 1) {
    update:
        func_80128900(obj);
    }
}

extern SBoxAttr D_80130428[];

/* Set up the object’s model, animation and palette. */
void func_80128BC4(Obj *obj) {
    obj->unk6C = D_80130428[obj->unk3].box[0];
    obj->unk6E = D_80130428[obj->unk3].box[1];
    obj->unk70 = D_80130428[obj->unk3].box[2];
    obj->unk72 = D_80130428[obj->unk3].box[3];
    obj->unk1E = D_80130428[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130428[obj->unk3].idx];
    obj->unk24 = D_80130428[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 1;
    obj->unk8 = GetClut(0x120, 0x1E0);
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (D_8009C1A9 != 1) {
        obj->unk4 = 3;
    }
}

/* Initialize the actor, update active substates, advance or release it. */
void func_80128D4C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128BC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128B8C(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130460[];

/* Select the animation and starting frame from the second table. */
void func_80128E14(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130460[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Advance substate 5 when triggered. */
void func_80128E68(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80128E90);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801290C4);

void func_80128E90(Obj *obj);
void func_801290C4(Obj *obj);

/* Dispatch the subtype update, waiting for the trigger in subtype zero. */
inline void func_801291C0(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                obj->unk5++;
            }
            break;
        case 1:
            func_80128E90(obj);
            break;
        case 3:
            func_80022A50(obj);
            break;
        }
        break;
    case 1:
        func_801290C4(obj);
        break;
    }
}

extern SBoxAttr D_80130458[];

/* Initialize the object from its subtype and brightness-selected animation. */
void func_80129278(Obj *obj) {
    obj->unk6C = D_80130458[obj->unk3].box[0];
    obj->unk6E = D_80130458[obj->unk3].box[1];
    obj->unk70 = D_80130458[obj->unk3].box[2];
    obj->unk72 = D_80130458[obj->unk3].box[3];
    obj->unk1E = D_80130458[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130458[obj->unk3].idx];
    obj->unk24 = D_80130458[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the object, update its animation and subtype, then release it. */
void func_801293D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80129278(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801291C0(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130478[];

/* Select the animation and starting frame from the third table. */
void func_8012951C(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130478[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C295;
extern s16 D_1F800246;

/* Advance the substate or clear the trigger when the scratch count is too high. */
inline void func_80129570(Obj *obj) {
    if (D_8009C295 == 0 && obj->unk68 != 0) {
        if (D_1F800246 < 2) {
            obj->unk5++;
            obj->unk6 = 0;
        } else {
            obj->unk68 = 0;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_801295CC);

void func_801295CC(Obj *obj);

/* Advance animation and handle the trigger or active substate. */
inline void func_80129920(Obj *obj) {
    func_80022A50(obj);
    switch (obj->unk5) {
    case 0:
        func_80129570(obj);
        break;
    case 1:
        func_801295CC(obj);
        break;
    case 3:
        func_80022A50(obj);
        break;
    }
}

extern SBoxAttr D_80130470[];

/* Initialize the object when the progress flag is clear. */
void func_801299F0(Obj *obj) {
    u8 flags, state, layer;

    if (D_8009C295 != 0) {
        return;
    }
    obj->unk6C = D_80130470[obj->unk3].box[0];
    obj->unk6E = D_80130470[obj->unk3].box[1];
    obj->unk70 = D_80130470[obj->unk3].box[2];
    obj->unk72 = D_80130470[obj->unk3].box[3];
    obj->unk1E = D_80130470[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130470[obj->unk3].idx];
    obj->unk24 = D_80130470[obj->unk3].anims[obj->unk6B];
    func_800229FC(obj);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7[0];
    obj->unk4 = state + 1;
    obj->unkF = layer + 10;
}

/* Run the trigger object's initialization, active update and release. */
void func_80129B68(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801299F0(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80129920(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_80129CC0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012A4C0);

extern void *D_80133FEC;

/* Spawn the sprite at the player's position with the player's facing. */
void func_8012A638(Obj *parent) {
    Obj *obj = func_80018354();

    if (obj != NULL) {
        u16 direction;
        void *animation;
        s32 model;

        obj->unk0 = 1;
        obj->unk2 = 0x33;
        obj->x.w = D_800A5398.x.w;
        obj->y.w = D_800A5398.y.w;
        obj->z.w = D_800A5398.z.w;
        direction = D_800A5398.unk2E;
        obj->unk1E = 6;
        obj->unk3 = 0;
        obj->unkC = 0;
        obj->unkA = 2;
        animation = D_80133FEC;
        obj->unk8C = 0;
        obj->unk2E = direction & 1;
        model = D_1F8002C8[3];
        obj->unk24 = animation;
        obj->unk3C = model;
        func_800229FC(obj);
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012A6E8);

extern volatile u32 D_1F8002D0;

/* Initialize the sprite, update its animation, or release it. */
void func_8012B208(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        /* Keep the two setup stores before the scratchpad texture load. */
        ((volatile Obj *)obj)->unk1E = 1;
        ((volatile Obj *)obj)->unkD = 0;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012B2B4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012B458);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012B680);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012B824);

extern void *D_80134A54, *D_80134A5C, *D_80134A88, *D_80134A90;

static inline void update_contact(Obj *obj, s32 event, void **active, void **idle) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0:
        obj->unk2E = 1;
        obj->unk68 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        /* Store the helper before reloading contact and setting facing. */
        *(Obj *volatile *)&obj->unk90 = func_800307AC(5, event, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 2;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = *active;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            obj->unk90->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->unk24 = *idle;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run event 6 on contact and restore the player when the helper finishes. */
void func_8012B9C8(Obj *obj) {
    update_contact(obj, 6, &D_80134A5C, &D_80134A54);
}

/* Run event 13 on contact and restore the player when the helper finishes. */
void func_8012BB34(Obj *obj) {
    update_contact(obj, 13, &D_80134A90, &D_80134A88);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012BCA0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012C448);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012C75C);

static inline void set_spawn_position(Obj *child, SpawnRecord *entry) {
    child->unk2E = entry->facing;
    child->unk3 = entry->subtype;
    child->unkC = entry->unk1A;
    child->x.h.i = entry->x;
    child->y.h.i = entry->y;
    child->z.h.i = entry->z;
}

/* Copy the extended record fields. */
static inline void set_spawn_parameters(Obj *child, SpawnRecord *entry) {
    child->unkB4 = entry->variant;
    child->unkB8 = entry->unk10;
    child->unkBA = entry->unk0E;
    child->unk74 = entry->unk06;
    child->unk76 = entry->unk08;
    child->unk78 = entry->unk0A;
    child->unk7A = entry->unk0C;
}

extern SpawnRecord *D_80130668;

/* Spawn the list and close selected children based on progress flags. */
void func_8012CA38(Obj *parent) {
    SpawnRecord *list = D_80130668;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &D_8009C1A9;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk2 = 0x1A;
                obj->unk0 = one;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk90 = parent;
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->unkBA == one) {
                if (flags[0] != obj->unkBA) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19C)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_8012CC64(void) {
}

/* Set the object state to 3. */
void func_8012CC6C(Obj *obj) {
    obj->unk4 = 3;
}


/* Initialize, advance, or release the object according to its state. */
void func_8012CC78(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CA38(obj);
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

extern SpawnRecord *D_801306A4;

/* Create one object from the pool selected by bit 7. */
static inline void spawn_entry(Obj *obj, SpawnRecord *entry) {
    Obj *child;

    if (entry->flags & 0x80) {
        child = func_80018474();
        if (!child) {
            return;
        }
        child->unk0 = 1;
        child->unk2 = 0x1A;
        child->unkA = 0x10;
        set_spawn_position(child, entry);
    } else {
        child = func_80018354();
        if (!child) {
            return;
        }
        child->unk0 = 3;
        child->unk2 = 0x32;
        child->unkA = 0;
        set_spawn_position(child, entry);
        set_spawn_parameters(child, entry);
        child->unk90 = obj;
    }
}

/* Spawn the list only when the progress byte equals one. */
void func_8012CD10(Obj *obj) {
    SpawnRecord *list;
    s16 i;
    SpawnRecord *entry;

    if (D_8009C18C != 1) {
        obj->unk4 = 2;
        return;
    }
    list = D_801306A4;
    i = 0;
    entry = &list[i];
    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        spawn_entry(obj, entry);
    }
}

/* Return immediately. */
void func_8012CEF8(void) {
}

/* Set the object state to 3. */
void func_8012CF00(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_8012CF0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CD10(obj);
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

extern u8 D_8009C333;
extern SpawnRecord *D_801306E0;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void func_8012CFA4(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!D_8009C113) {
        parent->unk4 = 3;
        return;
    }
    if (D_8009C333) {
        parent->unk4 = 3;
        return;
    }
    list = D_801306E0;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x1A;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk68 = 0;
                obj->unk90 = parent;
            }
        }
    }
}

/* Return immediately. */
void func_8012D1B0(void) {
}

/* Set the object state to 3. */
void func_8012D1B8(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_8012D1C4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012CFA4(obj);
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

extern u8 D_8009C291;

/* Clear the progress flag. */
void func_8012D25C(void) {
    D_8009C291 = 0;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012D26C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012D4B4);

extern u8 D_8009C143, D_8009C441, D_8009C13F;

/* Select an event substate from the player position and progress flags. */
void func_8012D6FC(Obj *obj) {
    if (D_800A543A != 1) {
        return;
    }
    if ((u32)((u16)D_800A53D8[1] - 880) < 40 && D_800A53AE == -470) {
        if (D_8009C143 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        } else if (D_8009C441 != 0) {
            obj->unk5 = 1;
            obj->unk6 = 2;
        }
    }
    if ((u32)((u16)D_800A53D8[1] - 968) < 40 && D_800A53AE == -740) {
        if (D_8009C13F == 0) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        } else if (D_8009C442 != 0) {
            obj->unk5 = 2;
            obj->unk6 = 2;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012D804);

/* Set the object state to 3. */
void func_8012D974(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012D804(Obj *);

/* Update the task, enter its terminal state, or release it. */
void func_8012D980(Obj *obj) {
    switch (obj->unk4) {
    case 1:
        func_8012D804(obj);
        break;
    case 2:
    case 0:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_801306E4, D_801306E6, D_801306E8, D_801306EA, D_801306EC, D_801306EE;

/* Spawn a type-0x32 object when the progress flag is set and advance the spawner. */
void func_8012DA00(Obj *o) {
    if (D_8009C18A) {
        u8 *child = func_80018354();

        if (child != NULL) {
            child[0] = 3;
            child[2] = 0x32;
            *(u16 *)(child + 0x2E) = D_801306E4;
            child[3] = D_801306E6;
            child[0xC] = D_801306E8;
            *(u16 *)(child + 0x12) = D_801306EA;
            *(u16 *)(child + 0x16) = D_801306EC;
            *(u16 *)(child + 0x1A) = D_801306EE;
        }
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012DAC4(void) {
}

/* Set the object state to 3. */
void func_8012DACC(Obj *obj) {
    obj->unk4 = 3;
}

/* Spawn a child in the starting state when the progress flag is set. */
void func_8012DAD8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C18A) {
            u8 *child = func_80018354();

            if (child != NULL) {
                child[0] = 3;
                child[2] = 0x32;
                *(u16 *)(child + 0x2E) = D_801306E4;
                child[3] = D_801306E6;
                child[0xC] = D_801306E8;
                *(u16 *)(child + 0x12) = D_801306EA;
                *(u16 *)(child + 0x16) = D_801306EC;
                *(u16 *)(child + 0x1A) = D_801306EE;
            }
        }
        {
            u8 state = obj->unk4;

            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk4 = state + 1;
        }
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

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_801306F4, D_801306F6, D_801306F8, D_801306FA, D_801306FC, D_801306FE;

/* Spawn a type-0x32 object when the progress flag is clear and advance the spawner. */
void func_8012DC00(Obj *o) {
    if (D_8009C295 == 0) {
        u8 *child = func_80018354();

        if (child != NULL) {
            child[0] = 3;
            child[2] = 0x32;
            *(u16 *)(child + 0x2E) = D_801306F4;
            child[3] = D_801306F6;
            child[0xC] = D_801306F8;
            *(u16 *)(child + 0x12) = D_801306FA;
            *(u16 *)(child + 0x16) = D_801306FC;
            {
                u16 z = D_801306FE;

                child[0x6B] = 0;
                *(u16 *)(child + 0x1A) = z;
            }
            D_8009C291 = 0;
        }
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012DCCC(void) {
}

/* Set the object state to 3. */
void func_8012DCD4(Obj *obj) {
    obj->unk4 = 3;
}


/* Spawn the configured child unless progress suppresses it. */
void func_8012DCE0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C62B & 8) {
            goto release;
        }
        if (D_8009C295 == 0) {
            u8 *child = func_80018354();

            if (child != NULL) {
                child[0] = 3;
                child[2] = 0x32;
                *(u16 *)(child + 0x2E) = D_801306F4;
                child[3] = D_801306F6;
                child[0xC] = D_801306F8;
                *(u16 *)(child + 0x12) = D_801306FA;
                *(u16 *)(child + 0x16) = D_801306FC;
                {
                    u16 z = D_801306FE;

                    child[0x6B] = 0;
                    *(u16 *)(child + 0x1A) = z;
                }
                D_8009C291 = 0;
            }
        }
        {
            u8 state = obj->unk4;

            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk4 = state + 1;
        }
        break;
    case 1:
        break;
    case 2:
    release:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

typedef struct {
    u16 flags;
    s16 subtype, variant;
    s16 x, y, z;
    s16 priority;
} SpawnData;

extern SpawnData D_80130704[];

/* Spawn at the configured position or start at the player with a target position. */
inline void func_8012DE28(s16 index, s16 fixed) {
    SpawnData *data = &D_80130704[index];
    Obj *obj = func_80018354();

    if (obj != NULL) {
        obj->unk0 = 4;
        obj->unk2 = 0x32;
        obj->unk2E = data->flags;
        obj->unk3 = data->subtype;
        obj->unkC = data->variant;
        obj->unk6B = data->priority;
        if (fixed) {
            obj->unk40->h.i = data->x;
            obj->y.h.i = data->y;
            obj->z.h.i = data->z;
            obj->unk82 = 0;
            obj->unk80 = 0;
        } else {
            obj->unk7C = data->x;
            obj->unk7E = data->y;
            obj->unk40->h.i = D_800A5398.unk40->h.i;
            obj->y.h.i = D_800A5398.y.h.i;
            obj->z.h.i = data->z;
            obj->unk82 = 3;
            obj->unk80 = 3;
        }
    }
}

extern SpawnData D_8013074C;
extern u8 D_8009C144, D_8009C28C[];

/* Spawn the base object and one fixed object per enabled progress flag. */
void func_8012DF50(Obj *parent) {
    Obj *obj = func_80018354();
    s16 i;

    if (obj != NULL) {
        obj->unk0 = 3;
        obj->unk2 = 0x32;
        obj->unk2E = D_8013074C.flags;
        obj->unk3 = D_8013074C.subtype;
        obj->unkC = D_8013074C.variant;
        obj->x.h.i = D_8013074C.x;
        obj->y.h.i = D_8013074C.y;
        obj->z.h.i = D_8013074C.z;
    }
    for (i = 0; i < 5; i++) {
        if (D_8009C28C[i]) {
            func_8012DE28(i, 1);
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012E0C4);

/* Enter substate 2 when all five progress flags are set. */
inline void func_8012E344(Obj *obj) {
    s16 i;

    if (obj->unk6 != 0) {
        return;
    }
    obj->unk5 = 0;
    obj->unk6 = 0;
    if (D_8009C144 == 0xFF) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (!D_8009C28C[i]) {
            return;
        }
    }
    obj->unk5 = 2;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012E3BC);

void func_8012E0C4(Obj *obj);
void func_8012E3BC(Obj *obj);

/* Dispatch the current substate and check progress in substate 1. */
inline void func_8012E524(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8012E0C4(obj);
        break;
    case 1:
        func_8012E344(obj);
        break;
    case 2:
        func_8012E3BC(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_8012E600(Obj *obj) {
    obj->unk4 = 3;
}

/* Skip disabled events or initialize and dispatch their progress checks. */
void func_8012E60C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if ((D_8009C62B & 8) || D_8009C144 == 0xFF) {
            obj->unk4 = 3;
            break;
        }
        func_8012DF50(obj);
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk4++;
        break;
    case 1:
        func_8012E524(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Advance the state and clear both substates. */
void func_8012E7A0(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012E7B8);

void func_8012E7B8(Obj *obj);

/* Run the object update while substate 5 is zero. */
inline void func_8012E910(Obj *obj) {
    if (obj->unk5 == 0) {
        func_8012E7B8(obj);
    }
}

/* Set the object state to 3. */
void func_8012E940(Obj *obj) {
    obj->unk4 = 3;
}

/* Skip to release when flag 8 is set, otherwise start and update the task. */
void func_8012E94C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C62B & 8) {
            obj->unk4 = 3;
        } else {
            obj->unk4++;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012E910(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012EA0C);

void func_8012EA0C(Obj *obj);

/* Run the object update. */
void func_8012EC84(Obj *obj) {
    func_8012EA0C(obj);
}

extern SBoxAttr D_8013075C[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012ECA4(Obj *obj) {
    obj->unk6C = D_8013075C[obj->unk3].box[0];
    obj->unk6E = D_8013075C[obj->unk3].box[1];
    obj->unk70 = D_8013075C[obj->unk3].box[2];
    obj->unk72 = D_8013075C[obj->unk3].box[3];
    obj->unk1E = D_8013075C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8013075C[obj->unk3].idx];
    obj->unk24 = D_8013075C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkF = -6;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_8012EDFC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012ECA4(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012EA0C(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04", func_8012EEA4);

void func_8012EEA4(Obj *obj);

/* Wait for the progress flags before running the active update. */
void func_8012F3EC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && !D_8009C333) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012EEA4(obj);
        break;
    }
}

extern SBoxAttr D_80130768[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012F460(Obj *obj) {
    obj->unk6C = D_80130768[obj->unk3].box[0];
    obj->unk6E = D_80130768[obj->unk3].box[1];
    obj->unk70 = D_80130768[obj->unk3].box[2];
    obj->unk72 = D_80130768[obj->unk3].box[3];
    obj->unk1E = D_80130768[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130768[obj->unk3].idx];
    obj->unk24 = D_80130768[obj->unk3].anims[obj->unkB4];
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

/* Start the active substate once the progress flags permit it. */
void func_8012F5D0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012F460(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (D_8009C113 == 1 && !D_8009C333) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_8012EEA4(obj);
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
