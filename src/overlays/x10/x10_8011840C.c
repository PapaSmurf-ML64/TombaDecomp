#include "common.h"
#include "agentS_obj.h"

/* Wait for event 0x5C, set the player state and accelerate toward the area transition. */
void func_8011840C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk6C = 24;
        obj->unk6E = 48;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk69 = 0;
        obj->unk0 = 1;
        obj->unk80 = 0;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 0x5C) {
                obj->unk5++;
                obj->unk20 = 60;
                func_80022E44(obj);
                D_8009BCA7 = 1;
            }
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk5++;
                D_800A539C = 1;
                D_800A539D = 18;
                D_800A539E = 0;
            }
            func_80022E44(obj);
            break;
        case 2:
            if (obj->unk69) {
                obj->unk5++;
                func_8001E31C(150, 0);
            }
            func_80022E44(obj);
            break;
        case 3:
            obj->unk80 += 8;
            if (obj->unk80 > 512) {
                obj->unk80 = 512;
            }
            obj->unk40->w += obj->unk80 * 256;
            if (obj->unk40->h.i > 900) {
                obj->unk5++;
                D_8009C0FC = 4;
                D_8009C108 = 11;
                D_8009C0FE = 0;
                D_8009BCA0.unk4 = 0;
                D_8009BCA0.unk3D = 3;
            }
            func_80022E44(obj);
            break;
        case 4:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001D4->unk4C = 7;
                D_1F8001D4->unk4E = 0;
            }
            obj->unk40->h.i += 2;
            func_80022E44(obj);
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

/* Adjust angular speed by the signed offset or slow it toward zero. */
void func_801186C4(Obj *obj) {
    obj->unk2E = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->unk7C + 8) < 16) {
            obj->unk2E = 2;
        } else {
            obj->unk2E = 0;
#ifdef VERSION_JP
            if (obj->unk7C >= 0) {
#else
            if (obj->unk7C <= 0) {
#endif
                obj->unk2E = 1;
            }
        }
    }
    switch (obj->unk2E) {
    case 0:
        obj->unk80 += obj->unk7C >> 1;
#ifdef VERSION_JP
        if (obj->unk80 > 0x600) {
            obj->unk80 = 0x600;
        }
#else
        if (obj->unk80 > 0xC00) {
            obj->unk80 = 0xC00;
        }
#endif
        break;
    case 1:
        obj->unk80 += obj->unk7C >> 1;
#ifdef VERSION_JP
        if (obj->unk80 < -0x600) {
            obj->unk80 = -0x600;
        }
#else
        if (obj->unk80 < -0xC00) {
            obj->unk80 = -0xC00;
        }
#endif
        break;
    case 2:
        if (obj->unk80) {
            if (obj->unk80 > 0) {
                obj->unk80 -= 16;
                if (obj->unk80 < 0) {
                    obj->unk80 = 0;
                }
            } else {
                obj->unk80 += 16;
                if (obj->unk80 > 0) {
                    obj->unk80 = 0;
                }
            }
        }
        break;
    }
    obj->unk38 += obj->unk80;
    obj->unk8C = (obj->unk38 >> 8) & 0xFFF;
}

extern s16 D_8012E5A4[][2];

/* Initialize the bounds and select driven or constant rotation. */
void func_80118830(Obj *obj) {
    u8 state = obj->unk4;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        bounds = D_8012E5A4[obj->unk3];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk80 = 0;
        obj->unk38 = 0;
        obj->unk7C = 0;
        obj->unk6C = *bounds;
        obj->unk70 = *bounds++;
        obj->unk6E = *bounds;
        obj->unk72 = *bounds;
        if (D_8009BCA0.unk2A == 7) {
            D_8009C62B |= 0x40;
        }
        break;
    case 1:
        func_80022C08(obj, 0x88);
        if (D_8009C62B & 0x40) {
            func_801186C4(obj);
        } else if (obj->unk3 < 2) {
            obj->unk8C = (obj->unk8C - 2) & 0xFFF;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Rotate the object about the base angle for its subtype. */
void func_80118998(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > *(s32 *)&obj->unkB4) {
                obj->unk38 = *(s32 *)&obj->unkB4;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 > obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < *(s32 *)&obj->unkB8) {
                obj->unk38 = *(s32 *)&obj->unkB8;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 < obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        }
        obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
        obj->unk8C = (0x1000 - obj->unk30) & 0xFFF;
        break;
    case 1:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > *(s32 *)&obj->unkB4) {
                obj->unk38 = *(s32 *)&obj->unkB4;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 > obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < *(s32 *)&obj->unkB8) {
                obj->unk38 = *(s32 *)&obj->unkB8;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 < obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        }
        obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
        obj->unk8C = (0x1800 - obj->unk30) & 0xFFF;
        break;
    case 2:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > *(s32 *)&obj->unkB4) {
                obj->unk38 = *(s32 *)&obj->unkB4;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 > obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < *(s32 *)&obj->unkB8) {
                obj->unk38 = *(s32 *)&obj->unkB8;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 < obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        }
        obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
        obj->unk8C = (0x1800 - obj->unk30) & 0xFFF;
        break;
    case 3:
        if (obj->unk80 > 0) {
            obj->unk38 += obj->unk80;
            if (obj->unk38 > *(s32 *)&obj->unkB4) {
                obj->unk38 = *(s32 *)&obj->unkB4;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 > obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        } else {
            obj->unk38 += obj->unk80;
            if (obj->unk38 < *(s32 *)&obj->unkB8) {
                obj->unk38 = *(s32 *)&obj->unkB8;
                obj->unk80 = 0;
            } else if (!obj->unkC && obj->unk38 < obj->unk34) {
                obj->unk38 = obj->unk34;
                obj->unk80 = 0;
            }
        }
        obj->unk30 = (obj->unk38 >> 8) & 0xFFF;
        obj->unk8C = (0x1400 - obj->unk30) & 0xFFF;
        break;
    }
}

/* Drive or damp angular speed and rotate while the speed is nonzero. */
void func_80118C48(Obj *obj) {
    obj->unk2E = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->unk7C + 8) < 16) {
            obj->unk2E = 2;
        } else {
            obj->unk2E = 0;
            if (obj->unk7C < 0) {
                obj->unk2E = 1;
            }
        }
    }
    switch (obj->unk2E) {
    case 0:
        obj->unk80 -= 10 + (obj->unk7C >> 1);
        if (obj->unk80 < -0x600) {
            obj->unk80 = -0x600;
        }
        break;
    case 1:
        obj->unk80 += 10 - (obj->unk7C >> 1);
        if (obj->unk80 > 0x600) {
            obj->unk80 = 0x600;
        }
        break;
    case 2:
        if (obj->unk80) {
            if (obj->unk80 > 0) {
                obj->unk80 -= 16;
                if (obj->unk80 < 0) {
                    obj->unk80 = 0;
                }
            } else {
                obj->unk80 += 16;
                if (obj->unk80 > 0) {
                    obj->unk80 = 0;
                }
            }
        }
        break;
    }
    if (obj->unk80) {
        func_80118998(obj);
    }
}
