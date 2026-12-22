#include "common.h"
#include "agentS_obj.h"
#include "agentW3_info.h"

/* Second source file of the info3 overlay: its jump tables start a new
 * rodata object at 0x800E7758. The text boundary is provisional: the
 * file starts somewhere after func_800E9ED0, at or before func_800EB858. */

extern SAnimSet D_800EE0B0[];
extern u8 *D_800EE044;
extern u8 D_8009C189, D_8009C19C;
void func_800EB728(Obj *obj, s16 x, s16 y, s16 flags);
void func_800227A4(Obj *obj, s32 angle, s32 speed);
void func_800E9990(Obj *obj);
extern Obj **D_1F80021C;

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 func_800EB858(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->unk0 & 4;
    if (flag) {
        return flag;
    }
    row = (py + 0x540) >> 3;
    width = &D_800A39D0.w;
    {
        /* Keep the column in v0 until the sum goes into v1, before loading the map. */
        register s32 column __asm__("v0") = (s16)x >> 3;
        register u16 index __asm__("v1") = column + row * *width;
        initial = D_800EE044[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register u16 index __asm__("v1");
        register s32 sample __asm__("v0");

        func_800EB728(obj, x, y, angle);
        py = D_1F800074;
        sample = D_1F800070;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample >>= 3;
        index = sample + ((py + 0x540) >> 3) * *width;
        sample = D_800EE044[index] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}

/* Sets unk68 if the map cell at (x, y + 0x540) has flag 0x80. */
void func_800EBAF8(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y + 0x540) >> 3) * D_800A39D0.w;
        u8 cell = D_800EE044[(s16)((x >> 3) + row)];
        obj->unk68 = 0;
        if (cell & 0x80) {
            obj->unk68 = 1;
        }
    }
}

extern void *D_800F0780[][8];
extern u8 D_800EE048[][2];

/* Set the animation and activate the event when its required flag is set. */
void func_800EBB6C(Obj *obj) {
    u8 phase = obj->unk6;

    switch (phase) {
    case 0: {
        s32 variant = obj->unkC;

        obj->unk6 = phase + 1;
        obj->unk68 = 0;
        obj->unk24 = D_800F0780[variant][0];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (obj->unk68) {
            s32 ready;

            switch (obj->unkC) {
            case 0:
                ready = D_8009C412;
                break;
            case 1:
                ready = D_8009C430;
                break;
            case 2:
                ready = D_8009C438;
                break;
            case 3:
                ready = D_8009C439;
                break;
            default:
                func_80031124(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                s32 subtype = obj->unk3;

                if (subtype == 7) {
                    func_80031124(0x4E, 0);
                    func_80029548(300000);
                    func_8001E31C(0xA1, 1);
                } else {
                    func_80029788(D_800EE048[subtype][0], D_800EE048[subtype][1], 1);
                }
                func_8002367C(obj->unk6B);
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            D_800A5444 = 0;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        obj->unk68 = 0;
        break;
    }
}


/* Set up the event sprite and update its animation and visibility. */
void func_800EBD20(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        s32 variant;

        obj->unk4 = state + 1;
        ((volatile Obj *)obj)->unk1E = 15;
        model = D_1F8002F8[0];
        variant = ((volatile Obj *)obj)->unkC;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unk72 = 29;
        obj->unkD = 0;
        obj->unkF = -10;
        obj->unk3C = model;
        obj->unk24 = D_800F0780[variant][0];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_800EBB6C(obj);
            break;
        case 2: {
            u8 phase = obj->unk6;

            if (phase == 0) {
                s32 variant = obj->unkC;

                obj->unk6 = phase + 1;
                obj->unk24 = D_800F0780[variant][4];
                func_800229FC(obj);
            }
            break;
        }
        }
        if (D_800A5403 != 0) {
            obj->unk1 = 0;
        } else {
            obj->unk1 = 1;
        }
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F0780[obj->unkC][0];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800EBED4(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800EE0B0[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800EBF48(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unkD2 = i;
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the Y range. */
void func_800EBFE8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        {
            s16 i = obj->unk2E + 8;

            obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
            func_80022A24(obj, 0);
            obj->unkD2 = i;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7E = -obj->unk7E;
            {
                s16 i = obj->unk2E + 8;

                obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
                func_80022A24(obj, 0);
                obj->unkD2 = i;
            }
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the X range. */
void func_800EC1E0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E &= 0xE;
        obj->unk7C = (obj->unk2E & 2) ? -128 : 128;
        {
            s16 i = obj->unk2E + 8;

            obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
            func_80022A24(obj, 0);
            obj->unkD2 = i;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            {
                s16 i = obj->unk2E + 8;

                obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
                func_80022A24(obj, 0);
                obj->unkD2 = i;
            }
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the Y range. */
void func_800EC3D4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = (obj->unk2E & 2) ? 128 : -128;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        {
            s16 i = obj->unk2E + 8;

            obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
            func_80022A24(obj, 0);
            obj->unkD2 = i;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            {
                s16 i = obj->unk2E + 8;

                obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
                func_80022A24(obj, 0);
                obj->unkD2 = i;
            }
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the X range. */
void func_800EC608(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = (obj->unk2E & 2) ? -128 : 128;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        {
            s16 i = obj->unk2E + 8;

            obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
            func_80022A24(obj, 0);
            obj->unkD2 = i;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            {
                s16 i = obj->unk2E + 8;

                obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
                func_80022A24(obj, 0);
                obj->unkD2 = i;
            }
        }
        break;
    }
}

extern u8 D_8009C1AD, D_8009C19D, D_8009C19E, D_8009C3DC;

extern u8 D_8009C354;

/* Spawn the dialogue object for event unkBA at the object's position,
   choosing the text from progress flags. Some texts also set substate 2
   and a cue in unkAC, or substate 4/5. Returns 1 when unkBA is known. */
s16 func_800EC838(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->unkBA) {
    case 0:
        obj->unk90 = func_800307AC(6, 0, &pos);
        count++;
        break;
    case 1:
        obj->unk90 = func_800307AC(6, 1, &pos);
        count++;
        break;
    case 2:
        obj->unk90 = func_800307AC(6, 2, &pos);
        count++;
        break;
    case 3:
        if (D_8009C189 == 0) {
            obj->unk90 = func_800307AC(6, 3, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x7D;
        } else if (D_8009C189 == 0xFF) {
            obj->unk90 = func_800307AC(6, 5, &pos);
        } else {
            obj->unk90 = func_800307AC(6, 4, &pos);
        }
        count++;
        break;
    case 4:
        if (D_8009C19D == 0) {
            obj->unk90 = func_800307AC(6, 6, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x91;
        } else {
            obj->unk90 = func_800307AC(6, 7, &pos);
        }
        count++;
        break;
    case 5:
        obj->unk90 = func_800307AC(6, 8, &pos);
        count++;
        break;
    case 6:
        obj->unk90 = func_800307AC(6, 3, &pos);
        count++;
        break;
    case 7: {
        u8 *seen = &D_8009C3DC;

        if (*seen == 0) {
            obj->unk90 = func_800307AC(6, 9, &pos);
            *seen = 1;
        } else {
            obj->unk90 = func_800307AC(6, 10, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x80;
        }
        count++;
        break;
    }
    case 8:
        if (D_8009C1AD == 0) {
            obj->unk90 = func_800307AC(6, 15, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0xA1;
        } else {
            obj->unk90 = func_800307AC(6, 17, &pos);
        }
        count++;
        break;
    case 9:
        if (D_8009C19E == 0) {
            obj->unk90 = func_800307AC(6, 12, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x92;
        } else {
            obj->unk90 = func_800307AC(6, 12, &pos);
        }
        count++;
        break;
    case 10:
        if (D_8009C19E != 0xFF) {
            obj->unk90 = func_800307AC(5, 0, &pos);
            obj->unk6 = 4;
        } else if ((u32)D_8009BCD4 > 500000) {
#ifdef VERSION_JP
            if (D_8009C354 == 0) {
                obj->unk90 = func_800307AC(5, 2, &pos);
            } else {
                obj->unk90 = func_800307AC(5, 3, &pos);
            }
#else
            obj->unk90 = func_800307AC(5, 2, &pos);
#endif
            obj->unk6 = 5;
        } else {
            obj->unk90 = func_800307AC(5, 1, &pos);
        }
        count++;
        break;
    }
    return count;
}

/* Talk sequence: take player control and start the facing animation,
   spawn the dialogue (func_800EC838), wait for it to close, play the
   follow-up cue or event, then restore player control and facing. */
void func_800ECAF4(Obj *obj) {
#ifndef VERSION_JP
    SPos pos;

    pos = *(SPos *)&obj->x;
#endif
    switch (obj->unk6) {
    case 0: {
        u16 *playerFlags = &D_800A53C6;
        s16 anim;

        D_800A539C = 1;
        D_800A539D = 2;
        D_800A539E = 0;
        D_800A5444 = 3;
        *playerFlags |= 8;
        obj->unkB0 = obj->unk2E;
        anim = obj->unk69 + 3;
        obj->unk2E = obj->unk69 - 1;
        obj->unk24 = D_800EE0B0[obj->unk3].anims[anim];
        func_80022A24(obj, 0);
        obj->unkD2 = anim;
        obj->unk68 = 2;
        obj->unk6++;
        if (func_800EC838(obj) == 0) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto finish;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (D_8009C10C[*(s16 *)((u8 *)obj + 0xAC)] == 0) {
                func_8001E220(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
                obj->unk20 = 200;
            } else {
                obj->unk20 = 2;
            }
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 <= 0) {
        finish:
            D_8009BCAA = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            /* The pointer read stays after the player flag stores. */
            obj->unk2E = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    case 4:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (D_8009C19E != 0xFF) {
                func_8001E31C(0x92, 0);
                obj->unk20 = 200;
            } else {
                obj->unk20 = 2;
            }
            obj->unk6 = 3;
        }
        break;
    case 5:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            u8 *once = &D_8009C354;

            obj->unk90->unk4 = 3;
            obj->unk20 = 4;
            if (*once == 0) {
                *once = 1;
                func_80029A84();
                func_80031124(0x15, 3);
                obj->unk20 = 0x3C;
            }
#ifdef VERSION_JP
            obj->unk6 = 3;
#else
            obj->unk6++;
#endif
        }
        break;
#ifndef VERSION_JP
    case 6:
        if (--obj->unk20 <= 0) {
            obj->unk90 = func_800307AC(5, 3, &pos);
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk20 = 4;
            obj->unk6 = 3;
        }
        break;
#endif
    }
}

/* Moving platform task: mode 0 = animate (unkB8 0) or move along the path
   unkB8 selects, until the map cell contact sets mode 1 (func_800ECAF4);
   mode 2 = animate. Bright (0x80) only for the selected character. */
void func_800ECE6C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->unk6) {
            case 0: {
                s16 anim = obj->unk2E;

                obj->unk24 = D_800EE0B0[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
                obj->unk6++;
            }
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            func_800EBFE8(obj);
            break;
        case 2:
            func_800EC1E0(obj);
            break;
        case 3:
            func_800EC3D4(obj);
            break;
        case 4:
            func_800EC608(obj);
            break;
        }
        if (obj->unk68 != 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_800ECAF4(obj);
        break;
    case 2:
        func_80022A50(obj);
        break;
    }
    if (D_800A5403 != 0) {
        if (D_800A5403 == *(u8 *)&obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
}

extern SBoxAttr D_800EE0A8[];

/* Load subtype attributes and start the selected animation. */
void func_800ED030(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_800EE0A8[obj->unk3].box[0];
    obj->unk6E = D_800EE0A8[obj->unk3].box[1];
    obj->unk70 = D_800EE0A8[obj->unk3].box[2];
    obj->unk72 = D_800EE0A8[obj->unk3].box[3];
    obj->unk1E = D_800EE0A8[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EE0A8[obj->unk3].idx];
    obj->unk24 = D_800EE0A8[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    obj->unk6B = 0x7F;
#ifndef VERSION_JP
    obj->unkF = -4;
#endif
    flags = obj->unk1C | 0x80;
    *(s32 *)((u8 *)obj + 0x8C) = 0;
    obj->unkD = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
#ifdef VERSION_JP
    if (obj->unk3 == 0) {
        obj->unkF = -4;
    }
    if (D_8009C19D) {
#else
    if (D_8009C19C) {
#endif
        s32 id = obj->unkBA;

        if (id < 6) {
            if (id >= 4) {
                obj->unk4 = 3;
            }
        }
    }
}

/* Object task: 0 = init (func_800ED030), 1 = layer -4, animate, update
   (func_800ECE6C), 2 = advance, 3 = free. */
void func_800ED1C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800ED030(obj);
        break;
    case 1:
#ifndef VERSION_JP
        *(s8 *)&obj->unkF = -4;
#endif
        func_80022E44(obj);
        func_800ECE6C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_800EE0CC[][4], D_800EE0CE[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED274(Obj *obj) {
    s16 unused[4];  /* Retain the eight bytes of local stack space. */
    s32 state = obj->unk6;

    obj->unk1 = D_800A5403 == 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->unk68) {
            s32 mode = D_800A5401;

            if (mode == 2 && (D_800A53C6 & 7) == mode) {
                /* Store the dialogue pointer before locking control. */
                *(Obj *volatile *)&obj->unk90 = func_80030734(D_800EE0CC[obj->unk3][0],
                                                             D_800EE0CE[obj->unk3][0], 160, 140);
                D_8009C618 = 2;
                D_8009BCAA = 1;
                D_8009BCA7 = 1;
                D_800A5398.unk4 = 4;
                D_1F8001C6 = 0;
                D_800A5398.padBF[1] = 0;
                D_800A539D = 6;
                D_800A539E = 0;
                obj->unk6++;
                started = 1;
            }
            if (started == 0) {
                obj->unk6 = 2;
            }
        }
        obj->unk69 = 0;
        obj->unk68 = 0;
        break;
    }
    case 1: {
        Obj *text = obj->unk90;
        u8 textState = text->unk4;

        if (textState >= 2) {
            text->unk4 = textState + 1;
            obj->unk6++;
        }
        break;
    }
    case 2:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        obj->unk68 = 0;
        obj->unk69 = 0;
        D_800A5398.unk4 = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_1F8001C6 = 0;
        D_800A5398.padBF[1] = 0;
        obj->unk6 = 0;
        break;
    }
    if (D_800A5403) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
}

extern s16 D_800EE0D0[][4];
extern void *D_800122FC[];

/* Object task (same as info2 func_800EDAC8, update func_800ED274). */
void func_800ED48C(Obj *obj) {
    u8 state = obj->unk4;
    u32 t;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = 0x15;
        t = D_1F8002D8;
        obj->unk6C = 4;
        obj->unk6E = 8;
        obj->unk70 = 8;
        obj->unk72 = 0x20;
        obj->unkD = 0;
        obj->unkF = -0xB;
        obj->unk3C = t;
        obj->unk24 = D_800122FC[D_800EE0D0[obj->unk3][0]];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_800ED274(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info3Spawn;

extern Info3Spawn *D_800EE27C;

/* Populate the object slots from the spawn list, retaining each entry's index. */
void func_800ED5AC(Obj *parent) {
    /* Keep the list across allocation calls and read the next ID before advancing i. */
    register Info3Spawn *list __asm__("s3") = D_800EE27C;
    Info3Spawn *p;
    Obj *obj;
    s32 i, next;
    register s32 id __asm__("v0");
    s32 end;
    void **slots;

    i = 0;
    p = list;
    if (p->id == 255) {
        return;
    }
    end = 255;
    slots = D_8009E640;
    do {
        /* Separate tests keep GCC from combining the signed bounds. */
        if (p->field10 < 6) {
            if (p->field10 >= 4 && D_8009C19C) {
                next = i + 1;
                goto advance;
            }
        }
        obj = func_80018354();
        next = i + 1;
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x45;
            obj->unkA = 13;
            obj->unk2E = p->base;
            obj->unk3 = p->subtype;
            obj->unkC = p->variant;
            obj->unkE = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->unkB4 = p->animation;
            obj->unkB6 = p->character;
            obj->unkB8 = p->field12;
            obj->unkBA = p->field10;
            obj->unk74 = p->param[0];
            obj->unk76 = p->param[1];
            obj->unk78 = p->param[2];
            obj->unk7A = p->param[3];
            slots[(s16)i] = obj;
            obj->unk90 = parent;
        }
advance:
        p = &list[(s16)next];
        id = p->id;
        i = next;
    } while (id != end);
}

/* Handle interaction 0x95 and wait 200 frames before restoring control. */
void func_800ED760(Obj *obj) {
    SPos pos;
    u8 *pending;
    s16 active;
    /* Keep the request pointer in a2 while setting the preceding control flag. */
    register u8 *request __asm__("$6");
    Obj *text;

    switch (obj->unk6) {
    case 0:
        pending = (u8 *)&D_8009BCA0 + 8;
        active = 0;
        if (*pending) {
            active = D_8009BCA9 == 0x95;
        }
        if (active) {
            pos.x = 144;
            pos.y = 64;
            D_800A539D = 2;
            D_800A539E = 0;
            request = pending;
            pending--;
            *pending = 1;
            D_8009BCAA = 1;
            *request = 0;
            D_800A5398.unk90 = func_800307AC(6, 0, &pos);
            obj->unk6++;
        } else {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 1:
        text = D_800A5398.unk90;
        if (text->unk4 == 2) {
            text->unk4 = 3;
            func_8001E31C(0x7D, 0);
            obj->unk8 = 200;
            obj->unk6 = 9;
        }
        break;
    case 9:
        if (--obj->unk8 <= 0) {
            D_8009BCAA = 0;
            D_8009BCA7 = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Event sub-state: once game-state byte 2 is set, lock the game for 200
   frames (probably a cutscene) with func_8001E31C(0x4F, 0); then unlock and
   restore the player. */
void func_800ED8F0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            D_800A5398.unk5 = 2;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk6 = 0;
            obj->unk8 = 200;
            func_8001E31C(0x4F, 0);
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern s16 D_800A5414;
extern s16 D_800A5486;
extern s16 D_800A548A;

/* Move the player to the target point and restore control after both axes clamp. */
void func_800ED9E8(Obj *obj) {
    s16 reached;

    switch (obj->unk6) {
    case 0:
        D_800A539D = 2;
        D_800A5398.unk0 = 4;
        D_800A539E = 0;
        D_800A5398.unk1 = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
        reached = 0;
        /* Commit each X step before reloading the player coordinate for clamping. */
        if (D_800A5414) {
            *(volatile s16 *)&D_800A5398.unk40->h.i = D_800A5398.unk40->h.i - 1;
            if (D_800A53D8[1] < D_800A5486) {
                D_800A53D8[1] = D_800A5486;
                reached = 1;
            }
        } else {
            *(volatile s16 *)&D_800A5398.unk40->h.i = D_800A5398.unk40->h.i + 1;
            if (D_800A53D8[1] > D_800A5486) {
                D_800A53D8[1] = D_800A5486;
                reached = 1;
            }
        }
        if (D_800A5416) {
            if (--D_800A53AE < D_800A548A) {
                D_800A53AE = D_800A548A;
                if (reached) {
                    obj->unk6 = 9;
                }
            }
        } else if (++D_800A53AE > D_800A548A) {
            D_800A53AE = D_800A548A;
            if (reached) {
                obj->unk6 = 9;
            }
        }
        break;
    case 9:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_800A5398.unk0 = 1;
        D_800A5414 = 0;
        D_800A5416 = 0;
        D_800A5486 = 0;
        D_800A548A = 0;
        D_800A5398.unk1 = 1;
        D_800A5444 = 0;
        D_800A5398.unk4 = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Trigger area: {x0, y0, x1, y1, a, b}. */
typedef struct SArea {
    s16 x0, y0, x1, y1;
    s16 a, b;
} SArea;
extern SArea D_800EE0FC[];

/* Select the player's trigger area and set the target coordinates and directions. */
s32 func_800EDC18(void) {
    s16 px, py, targetY;
    s32 coord, index;
    SArea *area;
    /* Keep the comparison result in the return register and separate the
     * target X and player coordinates so the two direction stores stay ordered. */
    register s32 inside asm("v0");
    register s32 targetX asm("a0");
    register s16 *x asm("a1");
    register s32 y asm("a2");

    if (D_8009C618 == 3) {
        return 0;
    }
    py = D_800A53AE;
    px = D_800A53D8[1];
    if ((u16)(py + 1200) > 300) {
        return 0;
    }
    coord = px;
    if (coord < 450) {
        index = 0;
    } else if (coord < 640) {
        index = 1;
    } else if (coord < 920) {
        index = 2;
    } else {
        index = 3;
    }
    area = &D_800EE0FC[index];
    coord = px;
    inside = area->x0 < coord;
    if (!inside) {
        return inside;
    }
    inside = coord < area->x1;
    if (!inside) {
        return inside;
    }
    coord = py;
    inside = area->y0 < coord;
    if (!inside) {
        return inside;
    }
    inside = coord < area->y1;
    if (inside) {
        inside = 1;
        targetX = (u16)area->a;
        y = D_800A53AE;
        D_800A5486 = targetX;
        targetX = (s16)targetX;
        targetY = *(u16 *)&area->b;
        x = D_800A53D8;
        D_800A548A = targetY;
        D_800A5416 = targetY < y;
        D_800A5414 = targetX < x[1];
        return inside;
    }
    return inside;
}

/* Picks the next sub-state from func_800EDC18 and two progress flags. */
void func_800EDD58(Obj *obj) {
    u8 next;

    if ((s16)func_800EDC18() != 0) {
        next = 3;
    } else if (D_8009C15B != 0xFF) {
        next = 2;
    } else if (D_8009C189 == 1) {
        next = 1;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

/* Select the menu update, including the timed event that locks player control. */
void func_800EDDBC(Obj *obj) {
    s32 enabled = 1;

    switch (obj->unk5) {
    case 0: {
        u8 next;

        if ((s16)func_800EDC18() != 0) {
            next = 3;
        } else if (D_8009C15B != 0xFF) {
            next = 2;
        } else if (D_8009C189 == enabled) {
            next = enabled;
        } else {
            break;
        }
        obj->unk5 = next;
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_800ED760(obj);
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            if (D_8009BCA0.unk2 != 0) {
                D_800A5398.unk5 = 2;
                D_8009BCA0.unk7 = 1;
                D_8009BCA0.unkA = 1;
                D_800A5398.unk6 = 0;
                obj->unk8 = 200;
                func_8001E31C(0x4F, 0);
                obj->unk6++;
            }
            break;
        case 1:
            if (--obj->unk8 <= 0) {
                D_8009BCA0.unkA = 0;
                D_8009BCA0.unk7 = 0;
                D_800A5398.unkAC = 0;
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 3:
        func_800ED9E8(obj);
        break;
    }
}

/* Menu task: 0 = init (func_800ED5AC), 1 = update (func_800EDDBC),
   2 = close, 3 = free. */
void func_800EDF64(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800ED5AC(obj);
        obj->unk4++;
        break;
    case 1:
        func_800EDDBC(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
