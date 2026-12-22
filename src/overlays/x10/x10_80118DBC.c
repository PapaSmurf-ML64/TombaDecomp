#include "common.h"
#include "agentS_obj.h"

void func_80118998(Obj *obj);
void func_80118C48(Obj *obj);

/* Initialize the rotation range and turn on contact or under continuous drive. */
void func_80118DBC(Obj *obj) {
    s32 *limits = (s32 *)((u8 *)obj + 0xB4);

    switch (obj->unk4) {
    case 0:
        /* Finish initialization before reading the drive flag. */
        do {
            obj->unk6C = 118;
            obj->unk6E = 236;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 17;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk7A = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk7C = 0;
            obj->unk2E = 2;
            obj->unk69 = 0;
            obj->unk4++;
        } while (0);
        if (D_8009C62B & 0x40) {
            obj->unkC = 1;
        } else {
            obj->unkC = 0;
        }
        switch (obj->unk3) {
        case 3:
        case 4:
        case 6:
        case 11:
            /* Subtype zero clears its target angle before its subtype. */
            limits[0] = 0x40000;
            limits[1] = -0x40000;
            obj->unk38 = 0;
            obj->unk34 = 0;
            obj->unk3 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1000 - obj->unk30) & 0xFFF;
            break;
        case 0:
        case 13:
        case 15:
            limits[0] = 0x80000;
            limits[1] = -0x40000;
            obj->unk38 = 0x80000;
            obj->unk3 = 1;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1800 - obj->unk30) & 0xFFF;
            break;
        case 1:
        case 7:
            limits[0] = 0xC0000;
            limits[1] = -0x40000;
            obj->unk38 = 0xC0000;
            obj->unk3 = 2;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1800 - obj->unk30) & 0xFFF;
            break;
        case 2:
            limits[0] = 0x80000;
            limits[1] = 0x40000;
            obj->unk38 = 0x40000;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 12:
            limits[0] = 0x40000;
            limits[1] = 0;
            obj->unk38 = 0;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 5:
            limits[0] = 0;
            limits[1] = -0x40000;
            obj->unk38 = 0;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 9:
            limits[0] = 0xC0000;
            limits[1] = 0x80000;
            obj->unk38 = 0x80000;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 8:
            limits[0] = 0x40000;
            limits[1] = 0;
            obj->unk38 = 0x40000;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 14:
            limits[0] = 0;
            limits[1] = -0x40000;
            obj->unk38 = -0x40000;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        case 10:
            limits[0] = 0xC0000;
            limits[1] = 0x80000;
            obj->unk38 = 0xC0000;
            obj->unk3 = 3;
            obj->unk34 = 0;
            obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
            obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
            break;
        }
        break;
    case 1:
        func_80022C08(obj, 136);
        if (D_8009C62B & 0x40) {
            func_80118C48(obj);
            break;
        }
        switch (obj->unk5) {
        case 0:
            if (obj->unk69) {
                if (obj->unk9D) {
                    obj->unk80 = 0x1200;
                    obj->unk34 = obj->unk38 + 0x40000;
                    if (obj->unk34 > limits[0]) {
                        obj->unk34 = limits[0];
                    }
                } else {
                    obj->unk80 = -0x1200;
                    obj->unk34 = obj->unk38 - 0x40000;
                    if (obj->unk34 < limits[1]) {
                        obj->unk34 = limits[1];
                    }
                }
                obj->unk5++;
            }
            break;
        case 1:
            if (!obj->unk80) {
                obj->unk5 = 0;
                obj->unk69 = 0;
            }
            break;
        }
        if (obj->unk80) {
            func_80118998(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Set subtype bounds and toggle the facing flag on a three-tick timer. */
void func_80119124(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        obj->unk5 = state + 1;
        obj->unk6C = 4;
        obj->unk6E = 8;
        switch (obj->unk2E) {
        case 0:
            obj->unk70 = 78;
            obj->unk72 = 110;
            break;
        case 1:
            obj->unk70 = 76;
            obj->unk72 = 120;
            break;
        case 2:
            obj->unk70 = 96;
            obj->unk72 = 138;
            break;
        case 3:
            obj->unk70 = 78;
            obj->unk72 = 110;
            break;
        case 4:
            obj->unk70 = 56;
            obj->unk72 = 88;
            break;
        case 5:
            obj->unk70 = 52;
            obj->unk72 = 84;
            break;
        case 6:
            obj->unk70 = 64;
            obj->unk72 = 96;
            break;
        }
        obj->unk2E = 0;
        obj->unk20 = 2;
        break;
    case 1:
        if (obj->unk69 && --obj->unk20 == -1) {
            obj->unk20 = 2;
            obj->unk5++;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk20 = 2;
            obj->unk5--;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    }
}

/* Initialize four vertices for the selected strip. */
void func_801192A8(Obj *obj) {
    GteSVec *a = (GteSVec *)((u8 *)obj + 0xB4);
    GteSVec *b = (GteSVec *)((u8 *)obj + 0xBC);
    GteSVec *c = (GteSVec *)((u8 *)obj + 0xC4);
    GteSVec *d = (GteSVec *)((u8 *)obj + 0xCC);

    if (obj->unk5 == 0) {
        obj->unk5++;
        obj->unk0 = 2;
        switch (obj->unkF) {
        case 0:
            a->x = 1892;
            a->y = -326;
            b->x = 1892 + 12;
            b->y = -326;
            c->x = 2136;
            c->y = -80;
            d->x = 2136 + 12;
            d->y = -80;
            break;
        case 1:
            a->x = 2064;
            a->y = -306;
            b->x = 2064 + 12;
            b->y = -306;
            c->x = 2354;
            c->y = -80;
            d->x = 2354 + 12;
            d->y = -80;
            break;
        case 2:
            a->x = 2258;
            a->y = -300;
            b->x = 2258 + 12;
            b->y = -300;
            c->x = 2480;
            c->y = -80;
            d->x = 2480 + 12;
            d->y = -80;
            break;
        case 3:
            a->x = 2366;
            a->y = -316;
            b->x = 2366 + 12;
            b->y = -316;
            c->x = 2510;
            c->y = -198;
            d->x = 2510 + 12;
            d->y = -198;
            break;
        case 4:
            a->x = 2510;
            a->y = -198;
            b->x = 2510 + 12;
            b->y = -198;
            c->x = 2839;
            c->y = -80;
            d->x = 2839 + 12;
            d->y = -80;
            break;
        }
        a->z = 0;
        b->z = 0;
        c->z = 0;
        d->z = 0;
        obj->unkF = 0;
    }
}

extern void *D_80131010[];
extern void (*D_8012E5B8[])(Obj *);

/* Initialize the sprite and run its subtype handler on each update. */
void func_80119410(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk1E = 12;
        obj->unkD = 0;
        obj->unk24 = D_80131010[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 3) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        } else {
            func_80022E44(obj);
        }
        D_8012E5B8[obj->unk3](obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Return immediately. */
void func_80119528(void) {
}

/* Position the object relative to its parent. */
void func_80119530(Obj *obj) {
    obj->unk0 = 2;
    obj->unk1 = obj->unk90->unk1;
    obj->x.w = obj->unk90->x.w + obj->unk30;
    obj->y.w = obj->unk90->y.w + obj->unk34;
}

/* Check player overlap while the event is active and the player can interact. */
s32 func_80119574(Obj *obj) {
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

extern u8 D_8009C274, D_8009C432;

/* Focus the camera and scale up the object before activating its children. */
void func_80119688(Obj *obj) {
    Obj *child;

    switch (obj->unk6) {
    case 0:
        /* Read the position pointer after setting the camera mode. */
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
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
            obj->unk6 = 0;
            obj->unk5++;
            D_800A38BB = 6;
            D_8009C274 = 1;
        }
        break;
    }
}

/* Start a timed area transition on contact and enlarge the sprite. */
void func_80119818(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_80119574(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 2;
            /* Read the position pointer after setting the camera mode. */
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            D_1F80018C = (*(Fix32 *volatile *)&obj->unk40)->w;
            D_1F800190 = obj->y.w;
            obj->unk20 = 10;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_8009BCA6 = 0;
            D_800A5399 = 0;
            D_800A539D = 64;
            obj->unk20 = 20;
            obj->unk6++;
            D_8009C0FC = 14;
            D_8009C0FE = 1;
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

extern u16 D_8012E5C8[];
extern s16 D_8012E608[];

/* Initialize the transition object and draw its two scaled child sprites. */
void func_80119AC8(Obj *obj) {
    s16 rect[4];
    u8 state = obj->unk4;
    Obj *parent;

    switch (state) {
    case 0:
        if (!D_8009C432 || (D_8009C62B & 0x10)) {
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
            LoadImage(rect, D_8012E5C8);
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
            s32 angle = D_8012E608[obj->unkC];

            /* Keep the angle stores ahead of the progress check. */
            *(volatile s32 *)&obj->unk8C = 0;
            *(volatile s32 *)&obj->unk88 = angle;
        }
        if (!D_8009C274) {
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
                if (!D_8009BCA2 || (u16)(obj->unk40->h.i - D_1F800176) > 300) {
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
                func_80119688(obj);
                break;
            case 2:
                func_80119818(obj);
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
