#include "common.h"
#include "agentS_obj.h"

extern s16 D_8013B56E[][9];
extern s16 *D_8013B6E8[];

/* Animate the six digits and the trailing display element, then release the slot. */
void func_801172E8(ScoreDisplay *o) {
    s32 i;
    ScoreDigit *digit;
    s16 *motion;

    switch (o->obj.unk4) {
    case 0:
        if (--o->obj.unk20 == 0) {
            o->obj.unk4++;
        }
        break;
    case 1:
        if (!func_80022E44(o)) {
            o->obj.unk4++;
        }
        for (i = 0; i < 6; i++) {
            s32 offset = o->display.slot * sizeof(Unk3348);
            ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
            digit = (ScoreDigit *)(offset + (u32)column);
            switch (digit->active) {
            case 0:
            case 6:
                break;
            case 2:
            case 3:
                if (digit->speedY <= 0) {
                    digit->accelY = 0;
                }
                if (digit->endSpeedY <= 0) {
                    digit->endAccelY = 0;
                }
                /* fall through */
            case 1:
            case 4:
            case 5:
                digit->y -= digit->speedY;
                digit->endY -= digit->endSpeedY;
                digit->speedY += digit->accelY;
                digit->endSpeedY += digit->endAccelY;
                if (--digit->delay <= 0) {
                    motion = D_8013B56E[digit->active];
                    digit->delay = *motion++;
                    digit->speedY = *motion++;
                    digit->accelY = *motion++;
                    digit->endSpeedY = *motion++;
                    digit->endAccelY = *motion;
                    digit->active++;
                }
                break;
            }
        }
        digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
        switch (digit->active) {
        case 0:
            break;
        case 1:
            if (--digit->delay <= 0) {
                o->display.motion = D_8013B6E8[o->obj.unk3];
                digit->delay = 18;
                digit->active++;
            }
            break;
        case 2:
            motion = o->display.motion;
            digit->x += motion[0];
            digit->y += motion[1];
            digit->endX -= motion[0];
            digit->endY -= motion[1];
            o->display.motion = motion + 2;
            if (--digit->delay <= 0) {
                digit->delay = 30;
                digit->active++;
            }
            break;
        case 3:
            if (--digit->delay <= 0) {
                o->obj.unk4 = 2;
            }
            break;
        }
        break;
    case 2:
        D_800A3348[o->display.slot].unk0 = -1;
        o->obj.unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void func_8011767C(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    func_80029548(value);
    for (i = 7; i >= 0; i--) {
        if (D_800A3348[i].unk0 == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = func_800183E4();
    if (!o) {
        return;
    }
    o->obj.unk2 = 0;
    o->obj.unk0 = 1;
    o->obj.unkA = 4;
    o->obj.unk3C = D_1F8002D8;
    o->obj.unk1E = 21;
    o->obj.unkF = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.unk2C = 0;
    *(volatile u16 *)&o->obj.unk20 = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.unk3 = 0;
    } else if (value < 10000) {
        o->obj.unk3 = 1;
    } else if (value < 20000) {
        o->obj.unk3 = 2;
    } else if (value < 50000) {
        o->obj.unk3 = 3;
    } else {
        o->obj.unk3 = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.unk3);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(Unk3348);
        ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
    D_800A37D0[0] = D_80012260;
    D_800AFF10 = D_800123F8;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}

extern void *D_8013D944[];
void func_80117BBC(Obj *obj);

/* Start the delayed sprite, set up subtype 2 vertices and update by subtype. */
void func_80117A74(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (obj->unk22) {
            obj->unk22--;
            break;
        }
        obj->unk4++;
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D944[obj->unk3];
        if (obj->unk3 == 2) {
            GteSVec *vertices = (GteSVec *)&obj->unkB4;

            vertices[0].z = -2;
            vertices[0].y = 0;
            vertices[0].x = 0;
            vertices[1].z = 2;
            vertices[1].y = 0;
            vertices[1].x = 0;
            vertices[2].z = -2;
            vertices[2].y = 32;
            vertices[2].x = 0;
            vertices[3].z = 2;
            vertices[3].y = 32;
            vertices[3].x = 0;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 1:
            func_80117BBC(obj);
            break;
        case 2:
            func_80022E44(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Advance along the selected heading and blink during the last 30 ticks. */
void func_80117BBC(Obj *obj) {
    s32 speed = D_8007DB88[obj->unk88];

    obj->unk88++;
    speed = (speed * 2) >> 4; /* Preserve the signed table load before scaling. */

    obj->unk40->w += D_8007DB88[obj->unk84] * speed >> 4;
    obj->y.w += D_8007D988[obj->unk84] * speed >> 4;
    if (obj->unk20 < 30) {
        if ((D_1F8001F8 + D_1F800198) & 1) {
            func_80022E44(obj);
        }
    } else if (!func_80022E44(obj)) {
        obj->unk4 = 3;
    }
    if (--obj->unk20 == -1) {
        obj->unk4 = 3;
    }
}

/* Spawn up to 32 objects in pairs around the supplied point. */
void func_80117CE8(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 32; i++) {
        Obj *obj = func_800183E4();

        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 14;
            obj->unk40->w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->unk44->w = (u32)z << 16;
            obj->unk20 = 64;
            obj->unk3 = 1;
            obj->unkC = 0;
            obj->unk22 = (i & 1) * 8;
            if ((i >> 1) & 1) {
                obj->unk22 += 8;
            }
            obj->unk84 = (i >> 1) * 16;
            obj->unk2E = 1;
            obj->unk88 = 0;
            obj->unk40->w += D_8007DB88[obj->unk84] * 32;
            obj->y.w += D_8007D988[obj->unk84] * 32;
        }
    }
}

extern void *D_8013DA0C[];

/* Set the sprite scale and rotation from the packed parameter byte. */
void func_80117E10(Obj *obj) {
    u32 scale, rotation;

    switch (obj->unk4) {
    case 0:
        if (obj->unk3 < 2) {
            obj->unk1E = 8;
        } else {
            obj->unk1E = 10;
        }
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013DA0C[obj->unk3];
        obj->unk4++;
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern s16 D_8013B73C[], D_8013B760[];
extern void **D_8013B6FC[];

/* Select the sprite and optional palette, then decode its scale and rotation. */
void func_80117F6C(Obj *obj) {
    u32 scale, rotation;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 9;
        obj->unkD = 0;
        if (D_8013B760[obj->unk3]) {
            obj->unkD = 1;
            obj->unk8 = GetClut(D_8013B73C[obj->unk3], D_8013B760[obj->unk3] + obj->unkC);
        }
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = *D_8013B6FC[obj->unk3];
        obj->unk4++;
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
        func_80022C08(obj, 240);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013D928[];

/* Emit a series of falling sprites, then blink each near expiry. */
void func_801180F8(Obj *obj) {
    Obj *child;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if (!((D_1F8001F8 + D_1F800198) & 1)) {
                if (--obj->unk20 != -1) {
                    child = func_800183E4();
                    if (child) {
                        child->unk0 = 1;
                        child->unk2 = 0x1F;
                        child->unk3 = 1;
                        child->unk40->w = obj->unk40->w;
                        child->unk40->h.i += obj->unk20 - 16;
                        child->y.w = obj->y.w;
                        child->unk44->w = obj->unk44->w;
                        child->unkC = func_80022570() & 3;
                        *(s16 *)&child->unkAC = obj->unk20 / 4;
                        child->unk20 = (func_80022570() & 31) + 48;
                        child->unk2E = func_80022570() & 1;
                    }
                } else {
                    obj->unk3 = 1;
                    obj->unkC = 0;
                    *(s16 *)&obj->unkAC = 0;
                    obj->unk20 = 90;
                    obj->unk2E = 0;
                }
            }
            break;
        case 1:
            obj->unk1E = 8;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unkF = -10;
            obj->unk24 = D_8013D928[*(s16 *)&obj->unkAC];
            obj->unk3C = D_1F8002D4[0];
            obj->unk4++;
            obj->unk5 = 0;
            switch (obj->unkC) {
            case 0:
                obj->unk80 = 0x200;
                obj->unk7C = -4;
                break;
            case 1:
                obj->unk80 = 0x180;
                obj->unk7C = -2;
                break;
            case 2:
                obj->unk80 = 0x100;
                obj->unk7C = -2;
                break;
            case 3:
                obj->unk80 = 0x80;
                obj->unk7C = -1;
                break;
            }
            obj->unk82 = 0;
            obj->unk7E = 96;
            break;
        }
        break;
    case 1:
        obj->y.w += obj->unk82 * 256;
        switch (*(s16 *)&obj->unkAC) {
        case 0:
            if (obj->unk82 < 0x200) {
                obj->unk82 += obj->unk7E;
            }
            break;
        case 1:
            if (obj->unk82 < 0x180) {
                obj->unk82 += obj->unk7E;
            }
            break;
        case 2:
            if (obj->unk82 < 0x100) {
                obj->unk82 += obj->unk7E;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk40->w += obj->unk80 * 256;
        } else {
            obj->unk40->w -= obj->unk80 * 256;
        }
        obj->unk80 += obj->unk7C;
        switch (obj->unk5) {
        case 0:
            if (func_80022E44(obj)) {
                obj->unk5++;
            }
            break;
        case 1:
            if (obj->unk20 < 30) {
                if ((D_1F8001F8 + D_1F800198) & 1) {
                    func_80022E44(obj);
                }
            } else if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            if (--obj->unk20 == -1) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 0x1F object and start its lifetime timer. */
void func_80118534(s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk0 = 1;
        obj->unk2 = 0x1F;
        obj->unk3 = 0;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
        obj->unk20 = 0xC;
    }
}

extern void *D_8013D9FC[];

/* Initialize the scaled sprite and advance when its animation finishes. */
void func_801185B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unkF = -20;
        obj->unkD = 0x80;
        subtype = obj->unk3;
        model = D_1F8002D4[0];
        obj->unk3C = model;
        obj->unk24 = D_8013D9FC[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 0x2D object with the supplied subtype and position. */
void func_801186AC(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk3 = subtype;
        obj->unk0 = 1;
        obj->unk2 = 0x2D;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
    }
}

void func_80118A30(Obj *obj);

/* Spawn alternating sprites, then move and rotate each along its arc. */
void func_80118734(Obj *obj) {
    Obj *child;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if ((D_1F8001F8 + D_1F800198) & 7) {
                if (--obj->unk20 == -1) {
                    obj->unk4 = 3;
                    break;
                }
                child = func_800183E4();
                if (child) {
                    u16 timer;
                    u8 frame;

                    timer = obj->unk20;
                    child->unk3 = 1;
                    frame = *(u8 *)&D_1F8001F8 + D_1F800198;
                    child->unk20 = 60;
                    *(s16 *)&child->unkAC = timer & 1;
                    child->unkC = frame & 3;
                    child->unk40->w = obj->unk40->w + 0x100000;
                    child->y.w = obj->y.w - 0x180000;
                    child->unk44->w = obj->unk44->w;
                    func_80118A30(child);
                }
            }
            break;
        case 1:
            obj->unk4 = 1;
            func_80118A30(obj);
            obj->unk2E = (D_1F8001F8 + D_1F800198) & 1;
            obj->x.h.i += (func_80022570() & 3) * 8;
            obj->y.h.i += (func_80022570() & 3) * 12;
            switch (obj->unkC) {
            case 0:
                obj->unk80 = 0x180;
                obj->unk7C = -2;
                break;
            case 1:
                obj->unk80 = 0x100;
                obj->unk7C = -2;
                break;
            case 2:
                obj->unk80 = 0x80;
                obj->unk7C = -1;
                break;
            }
            obj->unk82 = -0x180;
            obj->unk7E = 16;
            break;
        }
        break;
    case 1:
        if (!func_80022E44(obj)) {
            obj->unk4 = 3;
            break;
        }
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += obj->unk7E;
        if (obj->unk2E & 1) {
            obj->unk40->w += obj->unk80 * 256;
        } else {
            obj->unk40->w -= obj->unk80 * 256;
        }
        obj->unk80 += obj->unk7C;
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 4) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 4) & 255;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013DACC[];

/* Initialize the type 0x3D object and start its selected animation. */
void func_80118A30(Obj *obj) {
    s32 index;

    obj->unk0 = 1;
    obj->unk2 = 0x3D;
    obj->unkA = 2;
    obj->unkF = -0x1E;
    obj->unk1E = 0xB;
    index = *(s16 *)&obj->unkAC;
    obj->unkB = 0;
    obj->unkD = 0;
    obj->unk3C = D_1F8002D4[0];
    obj->unk24 = D_8013DACC[index];
    func_800229FC(obj);
}
