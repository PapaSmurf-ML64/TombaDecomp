#include "common.h"
#include "agentS_obj.h"

extern void *D_8013104C[];
extern void *D_80131140[];

/* Raise and lower the parent, stretching its lower corners and testing for a bounce. */
void func_80121418(Obj *obj) {
    s32 bounce;
    GteSVec *tl = (GteSVec *)((u8 *)obj + 0xB4);
    GteSVec *tr = (GteSVec *)((u8 *)obj + 0xBC);
    GteSVec *bl = (GteSVec *)((u8 *)obj + 0xC4);
    GteSVec *br = (GteSVec *)((u8 *)obj + 0xCC);
    Obj *part;

    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk69 = 0;
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk82 = -2048;
        obj->unk7E = 128;
        tl->x = -4;
        tl->y = 0;
        tl->z = 0;
        tr->x = 4;
        tr->y = 0;
        tr->z = 0;
        bl->x = -4;
        bl->y = 32;
        bl->z = 0;
        br->x = 4;
        br->y = 32;
        br->z = 0;
        obj->unkA = 4;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(174);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        bl->y -= obj->unk82 >> 9;
        br->y -= obj->unk82 >> 9;
        if (obj->unk82 >= 0) {
            obj->unk6 = 2;
            obj->unk20 = 0;
            obj->unk22 = 0;
            obj->unk82 = 0;
            obj->unk7E = 48;
            obj->unk24 = D_8013104C[3];
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 6) & 255;
            if (++obj->unk22 >= 4) {
                obj->unk2E = 3;
            }
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 6) & 255;
            if (--obj->unk22 <= -4) {
                obj->unk2E = 1;
            }
            break;
        }
        break;
    case 2:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(174);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        bl->y -= obj->unk82 >> 10;
        br->y -= obj->unk82 >> 10;
        if (obj->unk82 >= 512) {
            obj->unk24 = D_8013104C[obj->unk3];
        }
        if (obj->unk34 - obj->y.h.i <= 24) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            func_8001FFE8(174);
            break;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unk82 += obj->unk7E;
        {
            s16 dy;
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                bounce = 0;
            } else {
                dy = D_1F80016E - obj->y.h.i;
                if (dy >= -31 || (u16)(dy + 172) > 172) {
                    bounce = 0;
                } else {
                    bounce = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
                }
            }
        }
        if (bounce) {
            obj->unk82 = -1792;
            obj->unk7E = 128;
            obj->unk6 = 1;
            tl->x = -4;
            tl->y = 0;
            tl->z = 0;
            tr->x = 4;
            tr->y = 0;
            tr->z = 0;
            bl->x = -4;
            bl->y = 32;
            bl->z = 0;
            br->x = 4;
            br->y = 32;
            br->z = 0;
        }
        if (obj->y.h.i >= obj->unk34) {
            obj->unk6++;
            part = obj->unk94;
            part->unk6A = 0;
            part = part->unk94;
            part->unk6A = 0;
        }
        break;
    case 4:
        obj->y.w = obj->unk34 << 16;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkA = 2;
        break;
    }
}

/* Rotate the first child and adjust its vertical bounds. */
void func_8012184C(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        break;
    case 1:
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) {
            obj->unk8C = (obj->unk8C + 6) & 0xFF;
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 0xFF;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 0xFF;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) {
                obj->unk8C = 0;
            } else {
                obj->unk8C = (obj->unk8C - 6) & 0xFF;
            }
        }
        break;
    case 3:
        if (obj->unk90->unk6 == 4) {
            obj->unk6A = 0;
        }
        break;
    case 4:
        obj->unk8C = 0;
        obj->unk70 = 32;
        obj->unk72 = 32;
        break;
    }
}

/* Rotate the second child and play sound 174 when it returns to zero. */
void func_801219C8(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        break;
    case 1:
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) {
            obj->unk8C = (obj->unk8C - 6) & 0xFF;
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 0xFF;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 0xFF;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) {
                obj->unk8C = 0;
            } else {
                obj->unk8C = (obj->unk8C + 6) & 0xFF;
            }
            if (!obj->unk8C) {
                func_8001FFE8(174);
            }
        }
        break;
    case 3:
        break;
    case 4:
        obj->unk8C = 0;
        break;
    }
}

void func_80121B98(Obj *);
void func_80121E4C(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80121B24(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80121B98(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121E4C(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Swing back and forth with progressively smaller speed and acceleration. */
void func_80121B98(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk20 = 1;
        obj->unk6B = obj->unk68 & 1;
        if (obj->unk6B) {
            obj->unk80 = 160;
            obj->unk7C = -32;
            obj->unk6 = 1;
        } else {
            obj->unk80 = -160;
            obj->unk7C = 32;
            obj->unk6 = 2;
        }
        obj->unk68 = 0;
        break;
    case 1:
        if (obj->unk68) {
            obj->unk6 = 0;
        }
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 0xFF;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 < 0) {
                if (obj->unk6B) {
                    obj->unk20++;
                }
                obj->unk80 = -160 / obj->unk20;
                obj->unk7C = 32 / obj->unk20;
                obj->unk8C = 0;
                obj->unk6 = 2;
            }
        }
        if (obj->unk20 >= 5) {
            obj->unk6 = 3;
        }
        break;
    case 2:
        if (obj->unk68) {
            obj->unk6 = 0;
        }
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 0xFF;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 > 0) {
                if (!obj->unk6B) {
                    obj->unk20++;
                }
                obj->unk80 = 160 / obj->unk20;
                obj->unk7C = -32 / obj->unk20;
                obj->unk8C = 0;
                obj->unk6 = 1;
            }
        }
        if (obj->unk20 >= 5) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void func_80121E4C(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121ED4(Obj *);

/* Run the same update on the object and both child parts. */
void func_80121E60(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_80121ED4(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121ED4(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Swing the player with the three parts and lower them back to their starting height. */
void func_80121ED4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk88 = 0;
            break;
        case 1:
            obj->unk88 = 16;
            D_800A5398.x.h.i = obj->unk40->h.i;
            D_800A5398.y.h.i = obj->y.h.i - 10;
            break;
        case 2:
            obj->unk88 = -16;
            break;
        }
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk6B = D_800A5398.unk2E & 1;
        obj->unk80 = 1024;
        obj->unk7C = 64;
        obj->unk6++;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk22 = 0;
        obj->unk7E = 0;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) {
            obj->unk7E -= obj->unk80;
        } else {
            obj->unk7E += obj->unk80;
        }
        obj->unk8C = ((obj->unk7E >> 8) + obj->unk88) & 0xFF;
        D_800A5398.unk8C = obj->unk8C;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
            if (obj->unk20) {
                obj->unk22++;
            }
        }
        if (obj->unk22 >= 3) {
            obj->unk6 = 3;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) {
            obj->unk7E += obj->unk80;
        } else {
            obj->unk7E -= obj->unk80;
        }
        obj->unk8C = ((obj->unk7E >> 8) + obj->unk88) & 0xFF;
        D_800A5398.unk8C = obj->unk8C;
        if (obj->unk80 >= 1024) {
            obj->unk80 = 1024;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
            if (!obj->unk20) {
                obj->unk22++;
            }
        }
        if (obj->unk22 >= 3) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        if (!D_8009BCD8) {
            obj->unk6 = 6;
            D_800A5398.unk6++;
        } else {
            if (obj->unk3 == 1) {
                D_800A5398.unk6++;
                D_800A5398.unk2E = 1 - obj->unk6B;
            }
            obj->unk6++;
        }
        break;
    case 4:
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_8013104C[0];
            obj->unk8C = 0;
            obj->unkA = 2;
            break;
        case 1:
            obj->unk8C = 0;
            obj->unk6A = 0;
            obj->unk70 = 32;
            obj->unk72 = 32;
            break;
        case 2:
            obj->unk8C = 0;
            break;
        }
        obj->unk6++;
        break;
    case 5:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->unk34) {
            obj->y.w = obj->unk34 << 16;
            obj->unk5 = 0;
            obj->unk6 = 0;
            if (obj->unk3 != 2) {
                obj->unk0 = 1;
            }
        }
        break;
    }
}

/* Initialize the three subtypes and save each child's offset from the parent. */
void func_80122268(Obj *obj) {
    Obj *parent;

    obj->unk6C = 10;
    obj->unk6E = 20;
    obj->unk70 = 10;
    obj->unk72 = 20;
    obj->unkD = 1;
    obj->unk8 = 0x7F10;
    obj->unkA = 0;
    obj->unkF = -10;
    obj->unk2E = func_80022570() & 1;
    obj->unk1E = 14;
    obj->unk84 = 0;
    {
        s32 model = D_1F8002D4[0];
        void *anim = D_80131140[0];
        obj->unk3C = model;
        obj->unk24 = anim;
    }
    func_800229FC(obj);
    switch (obj->unk3) {
    case 0:
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkF = -4;
        break;
    case 1:
        obj->unk1C |= 0x80;
        {
            u8 *count = &D_8009C217;
            (*count)++;
        }
        parent = obj->unk90;
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
        obj->unk30 = obj->unk40->w - parent->unk40->w;
        obj->unk34 = obj->y.w - parent->y.w;
        break;
    case 2:
        parent = obj->unk90;
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 4;
        obj->unk6 = 0;
        obj->unk1C |= 0x80;
        obj->unk30 = obj->unk40->w - parent->unk40->w;
        obj->unk34 = obj->y.w - parent->y.w;
        break;
    }
}

/* Move along a wave, pause at the end of each run and reverse direction. */
void func_801223F0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk20 = 4;
        if (obj->unk2E) {
            obj->unk80 = -256;
        } else {
            obj->unk80 = 256;
        }
        obj->unk7E = 0;
        obj->unk7C = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w += (D_8007D988[obj->unk84] * obj->unk80 >> 4);
        obj->y.w -= 0x8000;
        obj->unk84 = (obj->unk84 + 2) & 255;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16, (s16)obj->unk2E);
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8);
        if (!obj->unk84 && --obj->unk20 == -1) {
            obj->unk20 = 8;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk80 = -obj->unk80;
            obj->unk2E = 1 - obj->unk2E;
            obj->unk6 = 0;
        }
        break;
    }
    if (!obj->unk1) {
        s32 visible;

        if ((u16)(obj->y.h.i - D_1F80016E + 176) > 352) {
            visible = 0;
        } else {
            visible = (u16)(obj->unk40->h.i - D_1F80016A + 300) <= 600;
        }
        if (!visible) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            D_8009BCA0.unk21--;
        }
    }
}

#ifndef VERSION_JP
/* Start player event 13 and release the event flags after 250 ticks. */
void func_80122650(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkF = -7;
        obj->unk24 = D_80131140[1];
        func_800229FC(obj);
        obj->unk8C = 0;
        obj->unk6++;
        obj->unk1C |= 0x80;
        break;
    case 1:
        if (D_8009C217 == 1 && !D_8009C41C && !D_8009C1BE) {
            u16 *facing = &D_800A5398.unk2E;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk2E = *facing & 1;
            func_800EDDDC(&D_800A5398, 13, 0);
            D_800A5398.unk8C = 0;
            D_800A5398.unk40->h.i = obj->unk40->h.i;
            obj->y.h.i = D_800A5398.y.h.i + 8;
            func_8001E220(178, 0, 0);
            obj->unk20 = 250;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            obj->unk6 = 1;
        }
        break;
    }
}
#endif

/* Move upward between the parent's sides, then save the new relative position. */
void func_801227E8(Obj *obj) {
    Obj *parent = obj->unk90;
    s16 edge;

    switch (obj->unk6) {
    case 0:
        obj->unk2E = D_800A5398.unk2E & 1;
        edge = parent->unk40->h.i - parent->unk6C;
        if (obj->unk40->h.i < edge) {
            obj->unk40->h.i = edge;
            obj->unk2E = 0;
        }
        edge = parent->unk40->h.i + parent->unk6C;
        if (obj->unk40->h.i > edge) {
            obj->unk40->h.i = edge;
            obj->unk2E = 1;
        }
        obj->unk80 = func_80022570() & 15;
        if (obj->unk2E & 1) {
            obj->unk80 = -obj->unk80;
        }
        obj->unk7C = 0;
        obj->unk7E = 0;
        func_80029944(16, 1);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        edge = obj->unk40->h.i - (parent->unk40->h.i - parent->unk6C);
        if ((u16)edge > parent->unk6E) {
            obj->unk80 = -obj->unk80;
        }
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7C += obj->unk80;
        obj->unk7E -= 16;
        obj->unk84 = (obj->unk84 + 2) & 255;
        edge = parent->y.h.i - parent->unk70;
        if (obj->y.h.i < edge) {
            /* The event flag is cleared twice, on either side of the unk7 write. */
            u8 *lock = &D_8009BCA0.unkA;
            D_8009BCA0.unk978 = 0;
            *lock = 0;
            D_8009BCA0.unk7 = 0;
            *lock = 0;
            obj->y.h.i = edge;
            obj->unk30 = obj->unk40->w - parent->unk40->w;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk5 = 4;
            obj->unk6 = 0;
        }
        break;
    }
}

extern s16 D_8012E6B8[][2];

/* Select a motion pattern and constrain it to the parent bounds. */
void func_80122A28(Obj *obj) {
    u8 pad[8]; /* Preserve the 0xD0-byte stack frame. */
    /* Keep the substate and table offset separate while advancing both. */
    register u8 step __asm__("v1");
    register s32 offset __asm__("v0");
    s16 *field;
    /* The timer paths reuse v0 and v1 for position reads after advancing the state. */
    register s32 delta __asm__("v0");
    register Fix32 *coord __asm__("v1");
    register s32 currentY __asm__("v1");
    register u8 substate __asm__("v0");
    Obj *parent = obj->unk90;
    s32 x = parent->unk40->w;
    s32 y = parent->y.w;
    register s16 (*motion)[2] __asm__("a0");

    switch (obj->unk6) {
    case 0:
        switch (func_80022570() & 3) {
        case 0: obj->unk6 = 1; break;
        case 1: obj->unk6 = 1; break;
        case 2: obj->unk6 = 5; break;
        case 3: obj->unk6 = 7; break;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        break;
    case 1:
        obj->unk2E = func_80022570() & 1;
        obj->unk74 = func_80022570() & 3;
        obj->unk7C = D_8012E6B8[obj->unk74][0];
        motion = D_8012E6B8;
        if (obj->unk2E & 1) {
            obj->unk7C = -obj->unk7C;
        }
        do {
            step = obj->unk6;
            offset = obj->unk74;
            step++;
            offset *= 4;
        } while (0);
        /* Advance to the second halfword before adding the row offset. */
        field = (s16 *)motion;
        field++;
        obj->unk7E = *(s16 *)((u32)field + offset);
        obj->unk20 = 200;
        obj->unk84 = 0;
        obj->unk8C = 0;
        obj->unk6 = step;
        /* fall through */
    case 2:
        func_80022A50(obj);
        if ((u16)(obj->unk40->h.i - (parent->unk40->h.i - parent->unk6C)) > parent->unk6E) {
            obj->unk2E ^= 1;
            obj->unk7C = -obj->unk7C;
        }
        obj->unk30 += obj->unk7C << 8;
        obj->unk40->w = obj->unk30 + x;
        obj->unk84 = (obj->unk84 + 2) & 255;
        obj->y.w = obj->unk34 + y + (func_8002293C(obj->unk84, obj->unk7E) << 8);
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 3:
        /* In cases 3, 5 and 7, isolate the substate read from the timer store
         * to keep the following position loads in order. */
        do {
            obj->unk2E = func_80022570() & 1;
        } while (0);
        do { substate = obj->unk6; } while (0);
        do { obj->unk20 = 60; } while (0);
        do {
            coord = obj->unk40;
            obj->unk6 = substate + 1;
        } while (0);
        do {
            delta = obj->unk30;
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
        } while (0);
        coord->w = delta + x;
        obj->y.w = obj->unk34 + y;
        break;
    case 4:
        func_80022A50(obj);
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 5:
        do {
            obj->unk2E = func_80022570() & 1;
            obj->unk7E = 768;
        } while (0);
        do { substate = obj->unk6; } while (0);
        do { obj->unk20 = 40; } while (0);
        do {
            coord = obj->unk40;
            obj->unk6 = substate + 1;
        } while (0);
        do {
            delta = obj->unk30;
            obj->unk7C = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
        } while (0);
        coord->w = delta + x;
        obj->y.w = obj->unk34 + y;
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk6 = 0;
        }
        break;
    case 6:
        func_80022A50(obj);
        obj->unk34 += obj->unk7E << 8;
        obj->unk7E -= 32;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
        if (obj->y.h.i > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    case 7:
        do {
            obj->unk2E = func_80022570() & 1;
            obj->unk7E = -768;
        } while (0);
        do { substate = obj->unk6; } while (0);
        do { obj->unk20 = 40; } while (0);
        do {
            currentY = obj->y.h.i;
            obj->unk7C = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
        } while (0);
        obj->unk6 = substate + 1;
        if (currentY > parent->y.h.i + parent->unk70) {
            obj->y.h.i = parent->y.h.i + parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
            obj->unk6 = 0;
        }
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        break;
    case 8:
        func_80022A50(obj);
        obj->unk34 += obj->unk7E << 8;
        obj->unk7E += 32;
        obj->unk40->w = obj->unk30 + x;
        obj->y.w = obj->unk34 + y;
        if (obj->unk7E > 0) {
            obj->unk7E = 0;
        }
        if (obj->y.h.i < parent->y.h.i - parent->unk70) {
            obj->y.h.i = parent->y.h.i - parent->unk70;
            obj->unk34 = obj->y.w - parent->y.w;
        }
        if (--obj->unk20 <= 0) {
            obj->unk6 = 0;
        }
        break;
    }
}

void func_80122A28(Obj *);

/* Dispatch the wave movement, player event and parent-relative motion states. */
void func_80123038(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80122268(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk5 == 0) {
            func_801223F0(obj);
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
#ifdef VERSION_JP
            if (obj->unk6 == 0) {
                obj->unkF = -7;
                obj->unk24 = D_80131140[1];
                func_800229FC(obj);
                obj->unk8C = 0;
                obj->unk6++;
                obj->unk1C |= 0x80;
            }
#else
            func_80122650(obj);
#endif
            break;
        case 1:
        case 2:
            if (obj->unk6 == 0) {
                obj->unk24 = D_80131140[1];
                func_800229FC(obj);
#ifdef VERSION_JP
                if (D_8009C217 == 1 && !D_8009C41C) {
                    func_8001E220(178, 0, 0);
                }
#endif
                D_8009BCC1--;
                func_80029788(16, 1, 1);
                if (D_8009BCC8 == 1) {
                    D_8009C272++;
                } else {
                    D_8009C330++;
                }
                obj->unk4 = 3;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        case 3:
            func_801227E8(obj);
            break;
        case 4:
            func_80122A28(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
