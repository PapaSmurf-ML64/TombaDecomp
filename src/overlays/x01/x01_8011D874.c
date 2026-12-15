#include "common.h"

void func_8011D874(Obj *obj, s16 offset);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011D874);

/* NONMATCHING notes: loop base pointers hoist and change register allocation, 88/186 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011E210);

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

/* Preserve the signed frame offset and wrap the angle to a byte. */
static inline u8 x01_Back(u32 a, s8 o) {
    s16 t = a + 0x80 - o;

    return t;
}

/* Byte angle o past the player's angle a. */
static inline u8 x01_Fwd(s8 o, u32 a) {
    s16 t = o + a;

    return t;
}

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
            case 0xE:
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
        if (obj->unk2E & 1) {
            angle = x01_Back(D_800A5398.unk8C, entry[2]);
        } else {
            angle = x01_Fwd(entry[2], D_800A5398.unk8C);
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
        if (obj->unk2E & 1) {
            angle = x01_Back(D_800A5398.unk8C, entry[2]);
        } else {
            angle = x01_Fwd(entry[2], D_800A5398.unk8C);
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

/* NONMATCHING notes: initial animation read and velocity division scheduling, 49/249 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_8011EA14);

void func_8011EA14(Obj *);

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
        func_80022D3C((Obj *)obj, 0x90);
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
            D_1F8003D1 = 1;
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

/* Test the active camera window in horizontal then vertical order. */
static inline s32 inView(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((u16)(obj->unk40->h.i - D_1F800176) > 300) {
        return 0;
    }
    return (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
}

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
                if (inView(obj)) {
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

/* NONMATCHING notes: vertical scroll and visibility stores use different registers, 10/74 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8011D874", func_80120174);

extern void *D_8013D90C[];
void func_80120174(Obj *obj);

/* Set up the scrolling object and pause its update past the threshold. */
void func_8012029C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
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
