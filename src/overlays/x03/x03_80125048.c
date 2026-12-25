#include "common.h"
#include "agentS_obj.h"

extern u8 D_800771FC[];
extern u8 D_80135000[];
extern s16 D_8013507C[];
extern u8 D_8013509C[], D_801350A4[];
extern u8 D_801350AB[], D_801350B3[];
extern void *D_801388B4[];
extern void *D_801388C4;
extern void *D_8013892C;

/* Animation numbers span the two bytes at unkAC and unkAD. */
#define ANIM(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

/* Preserve the animation store before setBounds reloads the index. */
#define STORE_ANIM(obj, n) (*(volatile s16 *)((u8 *)(obj) + 0xAC) = (n))

s32 func_80124A44(Obj *obj, s16 facing);

/* Alternate walking and waiting, turning at obstacles or toward the player. */
void func_80125048(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);
    u16 timer;

    switch (obj->unk7) {
    case 0:
        if ((s16)func_800224B0(obj) != obj->unk2E) {
            obj->unk7 = 3;
            if (state[0]) {
                obj->unk28 = D_80077244;
                ANIM(obj) = 15;
            } else {
                ANIM(obj) = 30;
                obj->unk28 = D_80077208;
            }
            goto startAnimation;
        }
        obj->unk7++;
        break;
    case 1:
        obj->unk7++;
        if (state[0]) {
            timer = D_801350A4[func_80022570() & 7];
            obj->unk28 = D_80077244;
            ANIM(obj) = 8;
        } else {
            timer = D_8013509C[func_80022570() & 7];
            ANIM(obj) = 1;
            obj->unk28 = D_80077208;
        }
setTimer:
        obj->unk20 = timer;
        goto startAnimation;
    case 2:
        if (--obj->unk20 == -1) {
            {
                s32 inRange;
                {
                    u16 distance;
                    s32 horizontal, height;
                    s32 limit;

                    distance = D_1F800172 - obj->unk44->h.i + 45;
                    if (distance > 90) {
                        inRange = 0;
                        goto rangeChecked;
                    }
                    distance = (u16)(D_1F80016A - obj->unk40->h.i + 96);
                    horizontal = distance;
                    /* Materialize the doubled width before the signed comparison. */
                    do {
                        limit = 96 * 2;
                    } while (0);
                    if (horizontal > limit) {
                        inRange = 0;
                        goto rangeChecked;
                    }
                    height = (u16)(D_1F80016E - obj->y.h.i + 64);
                    inRange = height <= 64 + 64;
                }
            rangeChecked:
                if (inRange && (func_80022570() & 1)) {
                    obj->unk7 = 0;
                    obj->unk6++;
                    break;
                }
            }
            obj->unk7 = 5;
            if (state[0]) {
                timer = D_8013509C[func_80022570() & 7];
                ANIM(obj) = 7;
                obj->unk28 = D_80077244;
            } else {
                timer = D_8013507C[func_80022570() & 7];
                ANIM(obj) = 0;
                obj->unk28 = D_80077208;
            }
            goto setTimer;
        }
        func_80022644(obj);
        func_80022A50(obj);
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        if (func_80124A44(obj, (s16)obj->unk2E)) {
            obj->unk7++;
            if (state[0]) {
                ANIM(obj) = 15;
            } else {
                ANIM(obj) = 30;
            }
            goto startAnimation;
        }
        if (!obj->unk1) {
            goto checkView;
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk22 = 30;
            obj->unk2E = 1 - obj->unk2E;
            obj->unk7++;
            if (state[0]) {
                ANIM(obj) = 8;
            } else {
                ANIM(obj) = 0;
            }
            goto startAnimation;
        }
        break;
    case 4:
        if (--obj->unk22 == -1) {
            if (state[0]) {
                ANIM(obj) = 8;
                obj->unk20 = D_801350A4[func_80022570() & 7];
            } else {
                ANIM(obj) = 1;
                obj->unk20 = D_8013509C[func_80022570() & 7];
            }
            obj->unk7 = 2;
        }
        break;
    case 5:
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        if (obj->unk1) {
            if (--obj->unk20 == -1) {
                if ((func_80022570() & 1) != obj->unk2E) {
                    obj->unk7 = 3;
                    if (state[0]) {
                        ANIM(obj) = 15;
                    } else {
                        ANIM(obj) = 30;
                    }
startAnimation:
                    obj->unk24 = D_801388B4[ANIM(obj)];
                    {
                        u8 *bounds = D_80135000 + ANIM(obj) * 4;
                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        func_800229FC(obj);
                    }
                } else {
                    obj->unk7 = 1;
                }
            }
        } else {
checkView:
            if (!state[0] || (u16)(obj->unk40->h.i - D_1F800176 + 112) >= 544 ||
                (u16)(D_1F800186 - obj->y.h.i + 112) >= 448) {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        break;
    }
}

/* Alternate timed movement and turns, advancing when the player is in range. */
void func_8012567C(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->unk7) {
    case 0:
        obj->unk7++;
        obj->unk20 = D_801350A4[func_80022570() & 7];
        if (state[0]) {
            ANIM(obj) = 7;
        } else {
            ANIM(obj) = 30;
        }
        obj->unk24 = D_801388B4[ANIM(obj)];
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 1:
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk7++;
        }
        break;
    case 2:
        if (state[0]) {
            state[1] = 1;
            obj->unk7 = 7;
            ANIM(obj) = 13;
            obj->unk8C = 0;
        } else {
            ANIM(obj) = 27;
            obj->unk7++;
        }
        obj->unk24 = D_801388B4[ANIM(obj)];
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk28 = D_80077214;
            obj->unk20 = D_8013509C[func_80022570() & 7];
            if ((s16)func_800224B0(obj) != obj->unk2E) {
                obj->unk22 = 30;
                obj->unk7 = 5;
                ANIM(obj) = 29;
            } else {
                ANIM(obj) = 3;
                obj->unk7++;
            }
            obj->unk24 = D_801388B4[ANIM(obj)];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        }
        break;
    case 4:
        if (--obj->unk20 != -1) {
            func_80022644(obj);
            func_80022A50(obj);
            {
                u8 turn;

                if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->unk8C = 0;
                    } else {
                        turn = (u16)D_1F80027E * 4 + obj->unk8C;
                        if (turn) {
                            if (turn < 128) {
                                obj->unk8C--;
                            } else {
                                obj->unk8C++;
                            }
                            obj->unk8C = *(u8 *)&obj->unk8C;
                        }
                    }
                }
            }
            if (func_80124A44(obj, (s16)obj->unk2E)) {
                obj->unk22 = 60;
                STORE_ANIM(obj, 29);
                obj->unk7++;
                obj->unk24 = D_801388B4[29];
                {
                    u8 *bounds = D_80135000 + ANIM(obj) * 4;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    func_800229FC(obj);
                }
            } else if (!((D_1F8001F8 + D_1F800198) & 63) &&
                       (s16)func_800224B0(obj) != obj->unk2E) {
                obj->unk22 = 30;
                STORE_ANIM(obj, 29);
                obj->unk7++;
                obj->unk24 = D_801388B4[29];
                {
                    u8 *bounds = D_80135000 + ANIM(obj) * 4;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    func_800229FC(obj);
                }
            }
        } else {
            obj->unk6 = 1;
            obj->unk7 = 2;
        }
        break;
    case 5:
        if (func_80022A50(obj)) {
            STORE_ANIM(obj, 3);
            obj->unk7++;
            obj->unk2E = 1 - obj->unk2E;
            obj->unk24 = D_801388B4[3];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        }
        break;
    case 6:
        func_80022A50(obj);
        if (--obj->unk22 == -1) {
            obj->unk7 = 4;
        }
        break;
    case 7:
        if (func_80022A50(obj)) {
            obj->unk20 = D_8013507C[func_80022570() & 7];
            state[1] = 1;
            obj->unk28 = D_800771FC;
            STORE_ANIM(obj, 12);
            obj->unk24 = D_801388B4[12];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
            if ((s16)func_800224B0(obj) != obj->unk2E) {
                obj->unk7 = 9;
                obj->unk22 = 20;
            } else {
                obj->unk7++;
            }
        }
        break;
    case 8:
        {
            s32 inRange;
            {
                u16 distance;
                s32 horizontal, height;
                s32 limit;

                distance = D_1F800172 - obj->unk44->h.i + 45;
                if (distance > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                distance = (u16)(D_1F80016A - obj->unk40->h.i + 32);
                horizontal = distance;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 32 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(D_1F80016E - obj->y.h.i + 160);
                inRange = height <= 160 + 64;
            }
        rangeChecked:
            if (inRange) {
                obj->unk7 = 0;
                obj->unk6++;
                break;
            }
        }
        if (!--obj->unk20) {
            obj->unk7 = 10;
            state[1] = 0;
            STORE_ANIM(obj, 14);
            obj->unk24 = D_801388B4[14];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        } else {
            func_80022644(obj);
            func_80022A50(obj);
            {
                u8 turn;

                if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->unk8C = 0;
                    } else {
                        turn = (u16)D_1F80027E * 4 + obj->unk8C;
                        if (turn) {
                            if (turn < 128) {
                                obj->unk8C--;
                            } else {
                                obj->unk8C++;
                            }
                            obj->unk8C = *(u8 *)&obj->unk8C;
                        }
                    }
                }
            }
            if (func_80124A44(obj, (s16)obj->unk2E)) {
                obj->unk22 = 60;
                obj->unk7++;
            } else if (!((D_1F8001F8 + D_1F800198) & 63) &&
                       (s16)func_800224B0(obj) != obj->unk2E) {
                obj->unk22 = 30;
                obj->unk7++;
            }
        }
        break;
    case 9:
        func_80022A50(obj);
        if (--obj->unk22 == -1) {
            obj->unk7--;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    case 10:
        if (func_80022A50(obj)) {
            obj->unk6 = 1;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Hold a variant-specific animation for a random interval, then play its exit. */
void func_80125EB8(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk8C = 0;
        func_80022474(obj);
        obj->unk20 = D_8013507C[func_80022570() & 7];
        obj->unk7++;
        ANIM(obj) = D_801350AB[(s16)obj->unkB6];
        obj->unk24 = D_801388B4[ANIM(obj)];
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022474(obj);
        func_80022A50(obj);
        if (--obj->unk20 == -1 || (s16)obj->unkB6 == 5) {
            obj->unk7++;
            ANIM(obj) = D_801350B3[(s16)obj->unkB6];
            obj->unkB6 = 0;
            obj->unk24 = D_801388B4[ANIM(obj)];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        }
        break;
    case 2:
        if (func_80022A50(obj)) {
            obj->unk6 = 1;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Rise until the upper probe hits and align to the ceiling. */
void func_80126068(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        STORE_ANIM(obj, 30);
        obj->unk24 = D_8013892C;
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 1:
        obj->y.h.i -= 4;
        if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
            obj->unk6++;
        }
        break;
    case 2:
        break;
    }
}

/* Move down until the lower probe touches ground, then adopt the ground angle. */
void func_80126174(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_800771FC;
        STORE_ANIM(obj, 30);
        obj->unk6++;
        obj->unk24 = D_8013892C;
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        /* fall through */
    case 1:
        func_800226B0(obj);
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
            obj->unk8C = (-D_1F80027E * 4) & 255;
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    }
}

/* Advance to a wall or the player, then descend and turn to the ground slope. */
void func_80126288(Obj *obj) {
    s32 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 1;
        obj->unk28 = D_8007725C;
        STORE_ANIM(obj, 4);
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6++;
        obj->unk24 = D_801388C4;
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        /* fall through */
    case 1:
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 31)) {
            func_8001FFE8(118);
        }
        func_80022A50(obj);
        func_80022684(obj);
        offset = (obj->unk2E & 1) ? -24 : 24;
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, (s16)obj->unk2E) ||
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14) ||
            (u16)(offset = (u16)D_1F80016A - (u16)obj->unk40->h.i + 64) < 128) {
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 31)) {
            func_8001FFE8(118);
        }
        func_80022A50(obj);
        obj->y.h.i++;
        offset = (obj->unk2E & 1) ? -24 : 24;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, (s16)obj->unk2E);
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
            obj->unk8C = (-D_1F80027E * 4) & 255;
            obj->unk6 = 1;
            obj->unk9C = 0;
            obj->unk5++;
        }
        break;
    }
#ifdef VERSION_EU
    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 160) {
#else
    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 152) {
#endif
        obj->unk4 = 3;
    }
}

/* Move to the right wall, then descend until the object leaves the screen. */
void func_8012659C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 1;
        obj->unk28 = D_8007725C;
        STORE_ANIM(obj, 4);
        obj->unk2E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6++;
        obj->unk24 = D_801388C4;
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 31)) {
            func_8001FFE8(118);
        }
        func_80022684(obj);
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + 24, obj->y.h.i, 0)) {
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 31)) {
            func_8001FFE8(118);
        }
        func_80022A50(obj);
        obj->y.h.i++;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 24, obj->y.h.i, 0);
#ifdef VERSION_EU
        if (obj->y.h.i > D_800A38EA + 160) {
#else
        if (obj->y.h.i > D_800A38EA + 152) {
#endif
            obj->unk4 = 3;
        }
        break;
    }
    if ((s16)func_800224B0(obj) == 1 && !obj->unk1) {
        obj->unk4 = 3;
    }
}

extern void *D_801388D4;

/* Jump, slide to a stop on landing or spin downward before resuming movement. */
void func_801267DC(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->unk6) {
    case 0:
        if (!state[0] && !obj->unk98) {
            obj->unk6 = 4;
            break;
        }
        if (state[1]) {
            if ((state[1] += obj->unk68) > 5) {
                state[1] = 5;
            }
            obj->unk68 = 1;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk9A = 0;
            obj->unk6 = 4;
            obj->unk7 = 0;
        } else {
            obj->unk82 = -1024;
            obj->unk28 = D_80077214;
            obj->unk8C = 0;
            obj->unk9C = 1;
            /* Keep this increment even when the caller immediately resets the phase. */
            *(volatile u8 *)&obj->unk6 = obj->unk6 + 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk7A);
        {
            s32 offset = (obj->unk7A & 1) ? -24 : 24;
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk7A);
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
        }
        if (obj->unk82 > 0) {
            obj->unk69 = 0;
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if ((obj->unk82 += 64) > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        func_80022618(obj, obj->unk7A);
        {
            s32 offset = (obj->unk7A & 1) ? -24 : 24;
            func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk7A);
        }
        {
            s32 aligned;
            {
                u8 turn;

                if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                    aligned = 1;
                    goto slopeChecked;
                }
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->unk8C = 0;
                    } else {
                        turn = (u16)D_1F80027E * 4 + obj->unk8C;
                        if (turn) {
                            if (turn < 128) {
                                obj->unk8C--;
                            } else {
                                obj->unk8C++;
                            }
                            obj->unk8C = *(u8 *)&obj->unk8C;
                        }
                    }
                    aligned = 1;
                    goto slopeChecked;
                }
                aligned = 0;
            }
        slopeChecked:
            if (aligned) {
                obj->unk9C = 0;
                obj->unk80 = 384;
                obj->unk6++;
            }
        }
        break;
    case 3:
        {
            s16 wall;
            s32 offset = (obj->unk7A & 1) ? -24 : 24;
            wall = func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk7A);
            if (wall) {
                obj->unk80 = 0;
            }
        }
        func_800226B0(obj);
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        if (obj->unk7A & 1) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if ((obj->unk80 -= 32) < 0) {
            obj->unk80 = 0;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 0;
        }
        break;
    case 4:
        if (obj->unk3 == 2 && obj->unk9C) {
            {
                Obj *child;

                state[0] = 1;
                STORE_ANIM(obj, 8);
                obj->unk24 = D_801388D4;
                {
                    u8 *bounds = D_80135000 + ANIM(obj) * 4;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    func_800229FC(obj);
                }
                child = func_800183E4();
                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 47;
                    child->unk2E = 1 - obj->unk7A;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->unk8C = obj->unk8C;
                }
            }
            obj->unk82 = -1024;
            obj->unk28 = D_80077214;
            obj->unk8C = 0;
            obj->unk9C = 1;
            /* Keep this increment even when the caller immediately resets the phase. */
            *(volatile u8 *)&obj->unk6 = obj->unk6 + 1;
            obj->unk6 = 1;
            func_8001FFE8(119);
        } else if ((u8)(obj->unk8C - 112) <= 32) {
            obj->unk0 = 5;
            obj->unk6++;
        } else {
            func_8001FFE8(119);
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 0;
            {
                Obj *child;

                state[0] = 1;
                STORE_ANIM(obj, 8);
                obj->unk24 = D_801388D4;
                {
                    u8 *bounds = D_80135000 + ANIM(obj) * 4;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    func_800229FC(obj);
                }
                child = func_800183E4();
                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 47;
                    child->unk2E = 1 - obj->unk7A;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->unk8C = obj->unk8C;
                }
            }
        }
        break;
    case 5:
        obj->unk82 = 0;
        obj->unk69 = 0;
        obj->unk9C = 2;
        if (obj->unk8C >= 128) {
            obj->unk6 = 6;
        } else {
            obj->unk6 = 7;
        }
        break;
    case 6:
    case 7:
        if (obj->unk6 == 6) {
            obj->unk8C += 8;
        } else {
            obj->unk8C -= 8;
        }
        obj->unk8C = *(u8 *)&obj->unk8C;
        if ((obj->unk82 += 32) > 1536) {
            obj->unk82 = 1536;
        }
        obj->y.w += obj->unk82 * 256;
        {
            s32 aligned;
            {
                u8 turn;

                if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                    aligned = 1;
                    goto slopeCheckedAgain;
                }
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->unk8C = 0;
                    } else {
                        turn = (u16)D_1F80027E * 4 + obj->unk8C;
                        if (turn) {
                            if (turn < 128) {
                                obj->unk8C--;
                            } else {
                                obj->unk8C++;
                            }
                            obj->unk8C = *(u8 *)&obj->unk8C;
                        }
                    }
                    aligned = 1;
                    goto slopeCheckedAgain;
                }
                aligned = 0;
            }
        slopeCheckedAgain:
            if (aligned) {
                obj->unk8C = (-D_1F80027E * 4) & 255;
                obj->unk0 = 1;
                obj->unk4 = 1;
                obj->unk5 = 1;
                obj->unk6 = 2;
                obj->unk7 = 0;
                {
                    Obj *child;

                    state[0] = 1;
                    STORE_ANIM(obj, 8);
                    obj->unk24 = D_801388D4;
                    {
                        u8 *bounds = D_80135000 + ANIM(obj) * 4;
                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        func_800229FC(obj);
                    }
                    child = func_800183E4();
                    if (child) {
                        child->unk0 = 2;
                        child->unk2 = 47;
                        child->unk2E = 1 - obj->unk7A;
                        child->x.h.i = obj->x.h.i;
                        child->y.h.i = obj->y.h.i;
                        child->z.h.i = obj->z.h.i;
                        child->unk8C = obj->unk8C;
                    }
                }
            }
        }
        break;
    }
}

extern void *D_801388D8, *D_801388DC;

/* Advance the timed animation sequence and update the player's action. */
void func_80127098(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        func_80029734(2, 6);
        if (!state[1] || state[1] == 5) {
            obj->unk6 = 2;
            obj->unk20 = 2;
            STORE_ANIM(obj, 9);
            obj->unk24 = D_801388D8;
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        } else {
#ifdef VERSION_JP
            obj->unk20 = 2;
#else
            obj->unk20 = 7;
#endif
            obj->unk6++;
            state[1]++;
            ANIM(obj) = D_801350AB[state[1]];
            obj->unk24 = D_801388B4[ANIM(obj)];
            {
                u8 *bounds = D_80135000 + ANIM(obj) * 4;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                func_800229FC(obj);
            }
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6 = 0;
        }
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->unk69 == 1) {
                obj->unk69 = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->unk8C = 0;
                } else {
                    turn = (u16)D_1F80027E * 4 + obj->unk8C;
                    if (turn) {
                        if (turn < 128) {
                            obj->unk8C--;
                        } else {
                            obj->unk8C++;
                        }
                        obj->unk8C = *(u8 *)&obj->unk8C;
                    }
                }
            }
        }
        break;
    case 3:
        D_800A539E = 2;
        D_800A5444 = 3;
        obj->unk6++;
        STORE_ANIM(obj, 10);
        obj->unk24 = D_801388DC;
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 4:
        break;
    }
}

/* Launch a spinning sprite, then accelerate it downward. */
void func_801273B0(Obj *obj) {
    /* Read the spin phase before writing movement and rotation fields. */
    volatile Obj *init = obj;
    u8 state;

    switch (obj->unk6) {
    case 0:
#ifdef VERSION_JP
        {
            /* Keep phase, facing and animation index in a0/v0/v1 to match JP store scheduling. */
            register u8 st __asm__("a0");
            register u16 facing __asm__("v0");
            register s32 anim __asm__("v1");
            st = init->unk6;
            init->unkB = 1;
            init->unkF = 4;
            init->unk82 = -1024;
            init->unk28 = D_8007722C;
            STORE_ANIM(obj, 10);
            facing = *(volatile u16 *)&obj->unk2E;
            anim = 2;
            init->unk0 = anim;
            init->unkA = anim;
            anim = ANIM(obj);
            obj->unk8C = 0;
            obj->unk88 = 0;
            obj->unk84 = 0;
            st++;
            facing &= 1;
            anim <<= 2;
            obj->unk2E = facing;
            obj->unk6 = st;
            obj->unk24 = D_801388DC;
            {
                anim += (s32)D_80135000;
                obj->unk6C = *(u8 *)anim;
                anim++;
                obj->unk6E = *(u8 *)anim;
                anim++;
                obj->unk70 = *(u8 *)anim;
                obj->unk72 = ((u8 *)anim)[1];
                func_800229FC(obj);
            }
        }
        break;
#else
        state = 2;
        init->unk0 = state;
        init->unkA = state;
        state = init->unk6;
        init->unkB = 1;
        init->unkF = 4;
        init->unk82 = -1024;
        init->unk28 = D_8007722C;
        init->unk8C = 0;
        init->unk88 = 0;
        init->unk84 = 0;
        init->unk6 = state + 1;
        obj->unk2E &= 1;
        if (obj->unk3 == 3) {
            ANIM(obj) = 4;
        } else {
            ANIM(obj) = 10;
        }
        obj->unk24 = D_801388B4[ANIM(obj)];
#endif
        {
            u8 *bounds = D_80135000 + ANIM(obj) * 4;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        if ((obj->unk82 += 64) > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 255;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 255;
    }
}

extern u16 D_8013508C[];
extern void (*D_801350BC[])(Obj *);
void func_80124B84(Obj *obj);
void func_80124CFC(Obj *obj);

/* Dispatch patrol and impact states, then remove the object or delay its respawn. */
void func_8012754C(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->unk4) {
    case 0:
        if (!obj->unk5) {
            state[2] = obj->unk40->h.i;
            state[3] = obj->y.h.i;
            state[4] = obj->unk44->h.i;
            obj->unk1E = 11;
            obj->unk5++;
            obj->unk3C = D_1F8002DC[0];
        } else {
            state[0] = 0;
            state[1] = 0;
            obj->unkF = -9;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk69 = 0;
            obj->unk98 = 3;
            obj->unk9A = 0;
            obj->unk68 = 0;
            obj->unk9E = 0;
            obj->unk5 = 0;
            obj->unk24 = 0;
            obj->unk4++;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        if (!(obj->unk68 | obj->unk9E)) {
            switch (obj->unk5) {
            case 0:
                D_801350BC[obj->unk3](obj);
                break;
            case 1:
                switch (obj->unk6) {
                case 0:
                    func_80124B84(obj);
                    break;
                case 1:
                    func_80124CFC(obj);
                    break;
                case 2:
                    func_80125048(obj);
                    break;
                case 3:
                    func_8012567C(obj);
                    break;
                case 4:
                    func_80125EB8(obj);
                    break;
                }
                break;
            }
        } else if (obj->unk9E) {
            if (!obj->pad9F[0]) {
                obj->unkD2 = obj->unk40->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = func_80022570() & 3;
                s32 base = obj->unkD2 - 2;

                obj->unk40->h.i = base + jitter;
                if (--obj->pad9F[0] == 0) {
                    obj->unk9E = 0;
                    obj->unk40->h.i = obj->unkD2;
                }
            }
        } else if (!obj->unk9A) {
            obj->unk30 = obj->unk40->h.i;
            obj->unk9A = 20;
        } else {
            s32 jitter = func_80022570() & 3;
            s32 base = obj->unk30 - 2;

            obj->unk40->h.i = base + jitter;
            if (ANIM(obj) != 30 && !state[1]) {
                if (obj->unk7A) {
                    obj->unk30--;
                } else {
                    obj->unk30++;
                }
                if (func_80124A44(obj, obj->unk7A)) {
                    if (obj->unk7A) {
                        obj->unk30++;
                    } else {
                        obj->unk30--;
                    }
                }
                obj->y.h.i += 2;
                {
                    u8 turn;

                    if (obj->unk69 == 1) {
                        obj->unk69 = 0;
                    } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 14)) {
                        if (ANIM(obj) >= 12) {
                            obj->unk8C = 0;
                        } else {
                            turn = (u16)D_1F80027E * 4 + obj->unk8C;
                            if (turn) {
                                if (turn < 128) {
                                    obj->unk8C--;
                                } else {
                                    obj->unk8C++;
                                }
                                obj->unk8C = *(u8 *)&obj->unk8C;
                            }
                        }
                    }
                }
            }
            if (--obj->unk9A == 0) {
                obj->unk68 = 0;
                if (ANIM(obj) == 30 || state[1]) {
                    obj->unk40->h.i = obj->unk30;
                }
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_801267DC(obj);
            if (!obj->unk1) {
                func_80023020(obj);
            }
            break;
        case 1:
            func_80127098(obj);
            break;
        case 2:
            func_801273B0(obj);
            if (!obj->unk1) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        if (obj->unk3 >= 2) {
            (*(s16 *)obj->unk90)--;
            func_8001872C(obj);
        } else {
            obj->unkF = -9;
            obj->unk20 = D_8013508C[func_80022570() & 7] + 300;
            obj->unkB = 0;
            obj->unk40->h.i = state[2];
            obj->y.h.i = state[3];
            obj->unk44->h.i = state[4];
            obj->unk4++;
        }
        break;
    case 4:
        if (obj->unk20) {
            obj->unk20--;
        } else if (!((D_1F8001F8 + D_1F800198) & 63) && !func_80022F6C(obj)) {
            obj->unk0 = 1;
            obj->unk4 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Start the spinning object and accelerate downward as it moves. */
void func_80127B48(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 11;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk3C = D_1F8002DC[0];
        ANIM(obj) = 5;
        obj->unk24 = D_801388B4[5];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                obj->unkB = 1;
                obj->unkF = 4;
                obj->unk82 = -1024;
                obj->unk28 = D_8007722C;
                ANIM(obj) = 5;
                obj->unk5++;
                obj->unk24 = D_801388B4[5];
                func_800229FC(obj);
                break;
            case 1:
                func_80022618(obj, 1 - obj->unk2E);
                obj->unk82 += 64;
                if (obj->unk82 > 1024) {
                    obj->unk82 = 1024;
                }
                obj->y.w += obj->unk82 << 8;
                break;
            }
            if (obj->unk2E & 1) {
                obj->unk8C = (obj->unk8C + 20) & 255;
            } else {
                obj->unk8C = (obj->unk8C - 20) & 255;
            }
        } else {
            obj->unk4 = 3;
        }
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

#undef STORE_ANIM
#undef ANIM

extern SAnimSet D_801350D4[];

/* Select the animation and starting frame for the object subtype. */
void func_80127D18(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_801350D4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C257;

/* Move the sprite into position and advance the paired-object event on contact. */
void func_80127D6C(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 500) {
            position->h.i = 500;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 500) {
            progress = &D_8009C257;
            obj->unk2E = 0;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Animate and move the second sprite into position for the paired-object event. */
void func_80127F58(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        func_80022A50(obj);
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 536) {
            position->h.i = 536;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 536) {
            progress = &D_8009C257;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Animate the object as it descends and rebounds on contact. */
void func_80128148(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x80;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

/* Animate the rebound variant with a faster horizontal drift. */
void func_801282F0(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x100;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

void func_80127D6C(Obj *);
void func_80128148(Obj *);

/* Select the update for the current substate. */
void func_80128498(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127D6C(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_80128148(obj);
        break;
    }
}

void func_80127F58(Obj *);
void func_801282F0(Obj *);

/* Select the update for the current substate. */
void func_80128514(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127F58(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_801282F0(obj);
        break;
    }
}
