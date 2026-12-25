#include "common.h"

extern u8 D_80130410[];
extern void *D_80134018[];
s32 func_8011DF28(Obj *obj);

/* Hide collected objects and cycle the last palette until the first 22 are collected. */
void func_801267AC(Obj *obj) {
    s32 flag, index, shift, x;
    s32 locked;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->unk1E = 8;
        obj->model = D_1F8002D4[0];
        if (obj->subtype == 22) {
            obj->unkD = 1;
            obj->unk8 = 0x7812;
        } else {
            obj->unkD = 0;
        }
        switch (obj->variant) {
        case 0:
            {
                s32 flag, index, shift, collected;

                flag = obj->subtype;
                index = flag / 8;
                shift = flag % 8;
                collected = D_8009C264[index] & (1U << shift);
                if (collected) {
                    obj->state = 3;
                    break;
                }
            }
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 24;
            obj->scriptControl = 0;
            obj->unk72 = 48;
            obj->anim = D_80134018[0];
            obj->unk30 = obj->xRef->h.i;
            obj->unk34 = obj->y.h.i;
            obj->unkA7 = obj->depth;
            break;
        case 1:
        case 2:
            if (obj->subtype & 1) {
                s32 flag, index, shift, collected;
                s32 id = obj->subtype >> 1;

                flag = id;
                index = id / 8;
                shift = flag % 8;
                collected = D_8009C264[index] & (1U << shift);
                if (collected) {
                    obj->state = 3;
                    break;
                }
            }
            obj->active = 2;
            obj->anim = D_80134018[obj->variant];
            obj->depth = obj->variant == 1 ? 1 : -10;
            break;
        }
        break;
    case 1:
        if (D_8009BCCA < 4) {
            func_8011DF28(obj);
        } else {
            func_80022E44(obj);
        }
        if (obj->subtype == 22) {
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer = 8;
                obj->unk22 = 0;
                obj->scriptControl = 1;
                /* Fall through. */
            case 1:
                if (--obj->timer == -1) {
                    if (++obj->unk22 >= 12) {
                        obj->unk22 = 0;
                    }
                    obj->unk8 = ((D_80130410[obj->unk22] + 480) << 6) | 18;
                    obj->timer = 16;
                }
                if (D_8009C263 == 22) {
                    obj->unkD = 0;
                    obj->scriptControl = 0;
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
        }
        break;
    case 2:
        if (D_8009BCCA < 4) {
            func_8011DF28(obj);
        } else {
            func_80022E44(obj);
        }
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            if (obj->subtype == 22) {
                locked = D_8009C263 != 22;
            } else {
                locked = 0;
            }
            if (locked) {
                switch (obj->substate2) {
                case 0:
                    obj->substate2++;
                    obj->timer = 8;
                    obj->unk22 = 0;
                    obj->scriptControl = 1;
                    /* Fall through. */
                case 1:
                    if (--obj->timer == -1) {
                        if (++obj->unk22 >= 12) {
                            obj->unk22 = 0;
                        }
                        obj->unk8 = ((D_80130410[obj->unk22] + 480) << 6) | 18;
                        obj->timer = 16;
                    }
                    if (D_8009C263 == 22) {
                        obj->unkD = 0;
                        obj->scriptControl = 0;
                        obj->substate2++;
                    }
                    break;
                case 2:
                    break;
                }
            }
            break;
        case 2:
            if (obj->subtype == 22) {
                locked = D_8009C263 != 22;
            } else {
                locked = 0;
            }
            if (locked) {
                obj->active = 1;
                obj->state = 1;
                obj->substate = 0;
                obj->depth = obj->unkA7;
                break;
            }
            func_8001FFE8(0xF7);
            func_800E98A4((u8 *)obj, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            /* D_8009C263 is the count just before the flag bytes. */
            D_8009C20C[0x57]++;
            flag = obj->subtype;
            index = flag / 8 + 0x58;
            shift = flag % 8;
            D_8009C20C[index] = D_8009C20C[index] | (1U << shift);
            obj->state = 3;
            break;
        case 3:
            obj->unk7A = 10;
            obj->depth = obj->unkA7;
            obj->substate++;
            break;
        case 4:
            if (--obj->unk7A == -1) {
                obj->substate++;
            }
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer = 8;
                obj->unk22 = 0;
                obj->scriptControl = 1;
                /* Fall through. */
            case 1:
                if (--obj->timer == -1) {
                    if (++obj->unk22 >= 12) {
                        obj->unk22 = 0;
                    }
                    obj->unk8 = ((D_80130410[obj->unk22] + 480) << 6) | 18;
                    obj->timer = 16;
                }
                if (D_8009C263 == 22) {
                    obj->unkD = 0;
                    obj->scriptControl = 0;
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            }
            obj->y.h.i = obj->unk34 + (D_1F8001F8 & 1);
            x = func_80022570() & 3;
            obj->xRef->h.i = (s16)(obj->unk30 - 2) + x;
            break;
        case 5:
            obj->active = 1;
            obj->state = 1;
            obj->substate = 0;
            obj->y.h.i = obj->unk34;
            obj->xRef->h.i = obj->unk30;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_80134094;

/* Approach the camera coordinates, track them on arrival and exit above y = -130. */
void func_80126DC4(Obj *obj) {
    SVec2 from, to;
    s32 close;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = D_1F80016A;
        to.y = D_1F80016E;
        obj->unk88 = func_8002331C(from, to);
        if ((u32)(obj->unk88 - 4) < 188) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        obj->timer = 32;
        obj->velX = 128;
        /* Fall through. */
    case 1:
        func_80022A50(obj);
        obj->xRef->w += D_8007DB88[(u8)obj->unk88] * obj->velX >> 4;
        obj->y.w += D_8007D988[(u8)obj->unk88] * obj->velX >> 4;
        if ((u16)(obj->y.h.i - D_1F80016E + 32) > 64) {
            close = 0;
        } else {
            close = (u16)(obj->xRef->h.i - D_1F80016A + 16) <= 32;
        }
        if (close) {
            obj->substate2++;
            obj->anim = D_80134094;
            func_800229FC(obj);
        } else if (--obj->timer == -1) {
            obj->substate2 = 0;
        }
        break;
    case 2:
        /* Scalar stores preserve both coordinate reads. Read the high half
           of the fixed-point value before testing camera y again. */
        *(s16 *)((u8 *)obj->xRef + 2) = D_1F80016A;
        *(s16 *)((u8 *)obj + 0x16) = ((Fix32 *)&D_1F80016C)->h.i;
        if (D_1F80016E < -130) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *D_80134090;

/* Move down while slowing horizontally, then restore the saved position. */
void func_80127004(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->anim = D_80134090;
        obj->velY = 0x600;
        obj->velX = -0x200;
        obj->velX2 = 16;
        func_800229FC(obj);
        break;
    case 1:
        obj->y.w += obj->velY * 256;
        obj->xRef->w += obj->velX * 256;
        obj->velX += obj->velX2;
        if (!obj->velX) {
            obj->dirFlags = 1;
            obj->substate2++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->y.h.i < -60) {
            obj->y.w += obj->velY * 256;
        } else {
            obj->unk88 = 0;
            obj->substate2++;
        }
        break;
    case 3:
        obj->xRef->h.i = obj->unk30;
        obj->y.h.i = obj->unk34;
        obj->xRef2->h.i = obj->unk38;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Save the starting position, bob vertically and dispatch the approach and return. */
void func_80127174(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->unkD = 0;
        obj->dirFlags = 1;
        obj->unk1E = 9;
        obj->anim = D_80134090;
        obj->model = D_1F8002D4[0];
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = obj->xRef2->h.i;
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->substate) {
            case 0:
                switch (obj->substate2) {
                case 0:
                    obj->substate2++;
                    obj->anim = D_80134090;
                    obj->velY = -32;
                    obj->velY2 = 1;
                    func_800229FC(obj);
                    /* Fall through. */
                case 1:
                    func_80022A50(obj);
                    obj->y.w += obj->velY * 256;
                    obj->velY += obj->velY2;
                    if ((u16)(obj->velY + 31) >= 63) {
                        obj->velY2 *= -1;
                    }
                    if (D_1F80016A > 130) {
                        obj->substate = 1;
                        obj->substate2 = 0;
                    }
                    break;
                }
                break;
            case 1:
                func_80126DC4(obj);
                break;
            case 2:
                func_80127004(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130424[];

/* Select the animation and starting frame for the object subtype. */
void func_80127370(Obj *obj, s16 anim, s16 frame) {
    obj->anim = D_80130424[obj->subtype].anims[anim];
    func_80022A24(obj, frame);
}

/* Select contact event 0, 3 or 9 by progress and restore control when it ends. */
void func_801273C4(Obj *obj) {
    SPos pos;
    u8 step = obj->substate2;

    switch (step) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        D_8009BCA0.unk6 = 1;
#endif
        pos = *(SPos *)&obj->x;
        if (D_8009C1A5 == 0xFF) {
            obj->parent = func_800307AC(4, 9, &pos);
        } else if (D_8009C1A5) {
            obj->parent = func_800307AC(4, 3, &pos);
        } else {
            obj->parent = func_800307AC(4, 0, &pos);
        }
        obj->anim = D_80130424[obj->subtype].anims[2];
        func_80022A24(obj, 0);
        obj->substate2++;
        break;
    case 2:
        if (obj->parent->state == step) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 3:
        D_800A5398.state = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 D_8009C4A0;

/* Consume item 0x94 and run three events with two 300-tick delays. */
void func_801275B4(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        D_8009BCA8 = 0;
        func_80029944(0x94, D_8009C4A0);
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
#ifdef VERSION_JP
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->substate2++;
        break;
#endif
    case 2:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(4, 1, &pos);
        obj->anim = D_80130424[obj->subtype].anims[2];
        func_80022A24(obj, 0);
        obj->substate2++;
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            func_8001E31C(0x70, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 2, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            func_8001E220(0x99, 0, 0);
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(4, 3, &pos);
        obj->anim = D_80130424[obj->subtype].anims[2];
        func_80022A24(obj, 0);
        obj->substate2++;
        break;
#ifndef VERSION_JP
    case 1:
        obj->substate2++;
        break;
#endif
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2 = 15;
        }
        break;
    case 15:
        D_800A5398.state = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 D_8009C183;

/* Run events 4 through 9, moving and rotating the player between each exchange. */
void func_8012791C(Obj *obj) {
    SPos pos;

    func_80022A50(&D_800A5398);
    switch (obj->substate2) {
    case 0:
        if (D_8009C183) {
            obj->substate2 = 50;
            break;
        }
        /* Only the integer x coordinate is initialized for this call. */
        pos.x = 0;
        func_80041754(0x7E, 0, (s32)&pos);
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        D_8009BCA0.unk6 = 0;
        D_800A5398.active = 4;
        D_800A5398.state = 5;
        D_800A5398.substate = 0x65;
        D_800A5398.rot = 256;
        D_800A5398.dirFlags = 0;
        D_800A5398.substate2 = 0;
        D_800A5398.timer = 100;
        func_800EDDDC(&D_800A5398, 0x47, 0);
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 4, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 5, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            func_800EDDDC(&D_800A5398, 0x44, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 4:
        D_800A5398.rot = (D_800A5398.rot - 1) & 255;
        if (obj->timer) {
            obj->timer--;
            D_800A5398.y.h.i++;
        }
        if (D_800A5398.rot < 192) {
            D_800A5398.rot = 192;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 6, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 6:
        if (++D_800A5398.y.h.i > -44) {
            D_800A5398.y.h.i = -44;
            obj->substate2++;
        }
        break;
    case 7:
        if (++D_800A5398.rot >= 256) {
            D_800A5398.rot = 256;
            obj->timer = 20;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 7, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 9:
        D_800A5398.xRef->h.i += 1;
        if (--obj->timer <= 0) {
            func_800EDDDC(&D_800A5398, 0x45, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 10:
        D_800A5398.xRef->h.i += 2;
        if (--obj->timer <= 0) {
            func_800EDDDC(&D_800A5398, 0x44, 0);
            obj->substate2++;
        }
        break;
    case 11:
        D_800A5398.xRef->h.i++;
        if (D_800A5398.xRef->h.i > 240) {
            D_800A5398.active = 1;
            obj->timer = 200;
            obj->substate2++;
        }
        break;
    case 12:
        if (--obj->timer <= 0) {
            D_800A5398.dirFlags = 1;
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 13:
        D_800A5398.xRef->h.i -= 1;
        if (--obj->timer <= 0) {
            func_800EDDDC(&D_800A5398, 0x45, 0);
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 14:
        D_800A5398.xRef->h.i -= 2;
        if (--obj->timer <= 0) {
            func_800EDDDC(&D_800A5398, 0x44, 0);
            obj->substate2++;
        }
        break;
    case 15:
        D_800A5398.xRef->h.i--;
        if (D_800A5398.xRef->h.i < 96) {
            D_800A5398.rot = 256;
            D_800A5398.xRef->h.i = 96;
            obj->substate2++;
        }
        break;
    case 16:
        if (--D_800A5398.rot < 192) {
            obj->substate2++;
        }
        break;
    case 17:
        if (--D_800A5398.y.h.i < -152) {
            D_800A5398.dirFlags = 0;
            D_800A5398.rot = 64;
            obj->substate2++;
        }
        break;
    case 18:
        if (--D_800A5398.rot < 0) {
            D_800A5398.rot = 0;
            obj->timer = 60;
            func_800EDDDC(&D_800A5398, 0x47, 0);
            obj->substate2++;
        }
        break;
    case 19:
        if (--obj->timer <= 0) {
            D_800A5398.dirFlags = 0;
            D_8009B698[8] = 0;
            D_8009B698[9] = 5;
            D_800A5398.unk9C = 1;
            D_800A5398.velX2 = 448;
            D_800A5398.state = 6;
            D_800A5398.unk69 = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.velX = 0;
            D_800A5398.velY = 0;
            D_800A5398.velY2 = 0;
            D_800A5398.substate = 4;
            D_800A5398.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 20:
        if (D_800A5398.unk69) {
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 8, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 21:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 22:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(4, 9, &pos);
            obj->anim = D_80130424[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 23:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80130424[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            func_8001E220(0x77, 0, 0);
            obj->timer = 200;
            obj->substate2++;
        }
        break;
    case 24:
        D_800A5398.active = 1;
        D_800A5398.state = 1;
        D_800A5398.padC8[2] = 0;
        D_800A5398.pad9F[2] = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Select an event substate from progress and contact. */
void func_80128444(Obj *obj) {
    u8 progress;
    u8 contact;

    if (D_8009C18A == 0) {
        return;
    }
    if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
        obj->substate = 2;
        obj->substate2 = 0;
    }
#ifdef VERSION_JP
    if (D_800A53AE >= -168) {
#else
    if (D_800A53AE >= -168 && D_8009BCF8 != 1) {
#endif
        progress = D_8009C1A5;
        if (progress != 0 && progress != 0xFF) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
    }
    contact = obj->onFlaggedCell;
    if (contact != 0) {
        obj->dirFlags = contact & 1;
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Dispatch the selected event substate and advance the animation. */
void func_80128500(Obj *obj) {
    switch (obj->substate) {
    case 0:
        {
            u8 progress;
            u8 contact;

            if (D_8009C18A == 0) {
                break;
            }
            if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
#ifdef VERSION_JP
            if (D_800A53AE >= -168) {
#else
            if (D_800A53AE >= -168 && D_8009BCF8 != 1) {
#endif
                progress = D_8009C1A5;
                if (progress != 0 && progress != 0xFF) {
                    obj->substate = 3;
                    obj->substate2 = 0;
                }
            }
            contact = obj->onFlaggedCell;
            if (contact != 0) {
                obj->dirFlags = contact & 1;
                obj->substate = 1;
                obj->substate2 = 0;
            }
        }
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

extern SBoxAttr D_8013041C[];

/* Initialize the object when the progress flag is set, then advance its state. */
void func_80128650(Obj *obj) {
    if (D_8009C18A) {
        obj->unk6C = D_8013041C[obj->subtype].box[0];
        obj->unk6E = D_8013041C[obj->subtype].box[1];
        obj->unk70 = D_8013041C[obj->subtype].box[2];
        obj->unk72 = D_8013041C[obj->subtype].box[3];
        obj->unk1E = D_8013041C[obj->subtype].unk1E;
        obj->model = D_1F8002C8[D_8013041C[obj->subtype].idx];
        obj->anim = D_8013041C[obj->subtype].anims[0];
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unk8 = 0x7809;
        obj->rot = 0;
        obj->unkA = 2;
        obj->onFlaggedCell = 0;
        obj->dispatchList |= 0x80;
        obj->depth = D_800A5398.depth + 5;
    }
    obj->state++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_801287D4(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80128650(obj);
        break;
    case 1:
        func_80022E44(obj);
#ifdef VERSION_JP
        switch (obj->substate) {
        case 0:
            {
                u8 progress;
                u8 contact;

                if (D_8009C18A == 0) {
                    break;
                }
                if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
                if (D_800A53AE >= -168) {
                    progress = D_8009C1A5;
                    if (progress != 0 && progress != 0xFF) {
                        obj->substate = 3;
                        obj->substate2 = 0;
                    }
                }
                contact = obj->onFlaggedCell;
                if (contact != 0) {
                    obj->dirFlags = contact & 1;
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            }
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
#else
        func_80128500(obj);
#endif
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130430[];

/* Change animation and reset its frame when the index changes. */
void func_8012887C(Obj *obj, s16 anim, s16 frame) {
    if (anim != obj->lastAnimIndex) {
        obj->anim = D_80130430[obj->subtype].anims[anim];
        func_80022A24(obj, frame);
        obj->lastAnimIndex = anim;
    }
}

extern u8 D_8009C345;

/* Count the first contact, run event 1 and restore the previous facing. */
void func_80128900(Obj *obj) {
    s16 anim;
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.eventLock = 1;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            anim = 2;
            if (anim != obj->lastAnimIndex) {
                obj->anim = D_80130430[obj->subtype].anims[anim];
                func_80022A24(obj, 0);
                obj->lastAnimIndex = anim;
            }
            *(u16 *)obj->padBC = obj->dirFlags;
            if (!D_8009C345) {
                D_8009C345 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 50, 2);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->parent = func_800307AC(5, 1, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (0 != obj->lastAnimIndex) {
                obj->anim = D_80130430[obj->subtype].anims[0];
                func_80022A24(obj, 0);
                obj->lastAnimIndex = 0;
            }
            D_800A5398.unkB2 = 0;
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run the object update in substates 0 and 1. */
void func_80128B8C(Obj *obj) {
    u8 state = obj->substate;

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
    obj->unk6C = D_80130428[obj->subtype].box[0];
    obj->unk6E = D_80130428[obj->subtype].box[1];
    obj->unk70 = D_80130428[obj->subtype].box[2];
    obj->unk72 = D_80130428[obj->subtype].box[3];
    obj->unk1E = D_80130428[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_80130428[obj->subtype].idx];
    obj->anim = D_80130428[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    obj->rot = 0;
    obj->unkD = 1;
    obj->unk8 = GetClut(0x120, 0x1E0);
    obj->unkA = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (D_8009C1A9 != 1) {
        obj->state = 3;
    }
}

/* Initialize the actor, update active substates, advance or release it. */
void func_80128D4C(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80128BC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        {
            u8 state = obj->substate;

            if (state == 0) {
                goto update;
            }
            if (state == 1) {
            update:
                func_80128900(obj);
            }
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130460[];

/* Select the animation and starting frame from the second table. */
void func_80128E14(Obj *obj, s16 anim, s16 frame) {
    obj->anim = D_80130460[obj->subtype].anims[anim];
    func_80022A24(obj, frame);
}

/* Advance substate 5 when triggered. */
void func_80128E68(Obj *obj) {
    if (obj->onFlaggedCell) {
        obj->substate++;
    }
}
