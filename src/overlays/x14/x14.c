#include "common.h"

/* Update movement according to the player state and check for held buttons. */
void func_80115524(u8 *obj) {
    Obj *player = &D_800A5398;

    if (!D_8009BCA1) {
        switch (D_800A5436) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            func_8002A798(obj);
            func_8002A480(obj);
            obj[0x3C] = obj[0x3D] = 0;
            break;
        case 4:
            if (player->padA8[1]) {
                func_8002A798(obj);
                func_8002A480(obj);
                obj[0x3C] = obj[0x3D] = 0;
                break;
            }
            if ((player->unk2E & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->unk2E & 1;
                obj[0x3C] = obj[0x3D] = 0;
            }
            if (!obj[0x3C]) {
                func_8002A798(obj);
            }
            func_8002A480(obj);
            obj[0x3D] = 0;
            break;
        case 3:
            if ((player->unk2E & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->unk2E & 1;
                obj[0x3D] = 0;
            }
            func_8002A798(obj);
            if (!obj[0x3D]) {
                func_8002A480(obj);
            }
            break;
        case 1:
        case 2:
        case 5:
            if ((player->unk2E & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->unk2E & 1;
                obj[0x3C] = obj[0x3D] = 0;
            }
            if (!obj[0x3C]) {
                func_8002A798(obj);
            }
            if (!obj[0x3D]) {
                func_8002A480(obj);
            }
            break;
        }
        func_8002A31C(obj);
    }
    func_8002B704(obj);
    func_8002AFFC(obj);
#ifdef VERSION_JP
    if (!D_8009BCA7 && !player->unk9E && (D_8009C9D8[0] & 0xC)) {
#else
    if (!D_8009BCA7 && !player->unk9E && (D_8009C9D8[0] & 0xC00)) {
#endif
        func_8002B3E8(obj, 1);
    }
    func_8002A008(obj);
    if (D_1F8000F2 > *(s16 *)(obj + 0x32)) {
        D_1F8000F0 = *(s16 *)(obj + 0x32) << 16;
    }
    func_8002A240(obj);
}

extern u8 D_8009BCDD;
extern void (*D_801249D0[])(Obj *);
extern s16 D_801249EC[];

/* Dispatch area updates, run the transition sequence and shake the camera in area seven. */
void func_8011570C(Obj *obj) {
    Obj *player = &D_800A5398;
    Obj *child;
    s32 ready;
    s32 step;
    u8 *flag;
    /* Keep the random offsets in v0, leaving a0 for the X pointer. */
    register s32 noise __asm__("v0");
    u16 base;
    s16 y;

    switch (obj->unk5) {
    case 0:
        flag = &D_8009C10A;
        if (*flag) {
            ready = func_8002AF44((u8 *)obj) & func_8002B664((u8 *)obj);
            if (ready) *flag = 0;
        } else {
            obj->unk3 = 0;
            obj->unk5++;
            if (D_8009BCCA == 7) {
                ((u8 *)obj)[0x6D] = 1;
                ((u8 *)obj)[0x6E] = 2;
                ((u8 *)obj)[0x6F] = 10;
            }
        }
        break;
    case 1:
        if (D_8009BCA2) obj->unk5++;
        func_8002A798((u8 *)obj);
        func_8002A31C((u8 *)obj);
        func_8002AFFC((u8 *)obj);
        break;
    case 2:
        D_801249D0[obj->unk3](obj);
        D_8009BCEA = 0;
        break;
    case 4:
        D_8009BCA0.unk7 = 1;
        func_8001E31C(D_801249EC[D_8009BCCA], 0);
        *(s16 *)obj->pad48 = 340;
        obj->unk5++;
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            if (D_8009BCCA == 7) obj->unk5 = 12;
            else obj->unk5++;
        }
        break;
    case 6:
        D_8009BCDD = 3;
        D_8009BCA4 = 0;
        obj->unk5++;
        /* Fall through. */
    case 7:
        if (D_8009BCDD == 1) {
            D_1F8001C6 = 2;
            func_80020FAC();
            D_1F8001CC = 1;
            D_1F8001CD = D_801249C8[D_8009BCCA];
            func_80017154(1, D_8001F1C0);
            obj->unk5++;
        }
        break;
    case 8:
        if (!D_1F8001CC) obj->unk5++;
        break;
    case 9:
        D_1F8001C6 = 0;
        if (D_8009BCCA == 7) {
#ifndef VERSION_JP
            D_1F8003CE = 1;
#endif
            obj->unk3 = 1;
            obj->unk5 = 3;
            D_8009BCEA = 0;
        } else if (D_8009C62B == 0x7F) {
            obj->unk5++;
            D_8009BCDD = 4;
            D_8009BCA4 = 0;
        } else {
            obj->unk3 = 1;
            obj->unk5 = 3;
            D_8009BCEA = 1;
        }
        break;
    case 10:
        if (!D_8009BCDD) {
            *(s16 *)obj->pad48 = 60;
            obj->unk5++;
        }
        goto update;
    case 11:
        if (--*(s16 *)obj->pad48 == -1) {
            D_8009C0FC = 2;
            D_8009C0FE = 5;
            D_8009C108 = 1;
            player->unk0 = 4;
            player->unk4 = 5;
            player->unk5 = 5;
            player->unk6 = 0;
#ifndef VERSION_JP
            player->unk7 = 1;
#endif
        }
        /* Fall through. */
    case 3:
update:
        D_801249D0[obj->unk3](obj);
        break;
    case 12:
        /* Preserve the X save and the step and timer stores in that order. */
        ((volatile s16 *)obj->pad48)[5] = ((Fix32 *)obj->unk34)->h.i;
        step = *(volatile u8 *)&obj->unk5;
        y = ((Fix32 *)&D_1F8000F0)->h.i;
        *(volatile u8 *)&obj->unk5 = step + 1;
        *(volatile s16 *)obj->pad48 = 120;
        ((s16 *)obj->pad48)[6] = y;
#ifndef VERSION_JP
        func_8011781C();
#endif
        break;
    case 13:
        if (--*(s16 *)obj->pad48 == -1) {
            obj->unk5++;
            D_8009BCA8 = 1;
            D_8009BCA9 = 14;
            player->unk0 = 5;
            player->unk4 = 1;
            player->unk5 = 48;
            player->unk6 = 0;
            child = func_80018354();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 0x54;
                child->unk3 = 1;
            }
        }
        goto shake;
    case 14:
        if (D_8009BCDD == 1) obj->unk5 = 7;
shake:
        noise = func_80022570() & 7;
        base = ((s16 *)obj->pad48)[5] - 4;
        ((Fix32 *)obj->unk34)->h.i = base + noise;
        noise = func_80022570() & 3;
        base = ((s16 *)obj->pad48)[6] - 2;
        D_1F8000F2 = base + noise;
        break;
    }
}


/* Run the object update. */
void func_80115BF0(Obj *obj) {
    func_8011570C(obj);
}

extern s32 func_8002B06C(u8 *);
extern void func_8002A9FC(u8 *);
extern void func_8002ABC0(u8 *);

/* Run the four movement update routines for the object. */
void func_80115C10(u8 *obj) {
    func_8002AF44(obj);
    func_8002B06C(obj);
    func_8002A9FC(obj);
    func_8002ABC0(obj);
}

extern u16 D_801249FC[][16];
extern u16 D_80124A3C[][16];
extern u16 D_80124A7C[][16];
extern u16 D_80124ABC[][16];

/* Upload one 16-color palette to the selected VRAM row. */
void func_80115C50(s16 slot, s16 index) {
    TileRect rect;

    switch (slot) {
    case 0:
        rect.x = 304;
        rect.y = 480;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_801249FC[index]);
        break;
    case 1:
        rect.x = 304;
        rect.y = 481;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124A3C[index]);
        break;
    case 2:
        rect.x = 304;
        rect.y = 482;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124A7C[index]);
        break;
    case 3:
        rect.x = 304;
        rect.y = 486;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, D_80124ABC[index]);
        break;
    }
}

extern u16 D_80124AFC[][16];
extern u16 D_80124BDC[][16];
extern s16 D_80124CBC[];
extern u16 D_80124CC8[][16];
extern u16 D_80124D68[][16];
extern u16 D_80124E08[][16];
extern s16 D_80124EA8[];

typedef struct {
    u8 pad0[3];
    u8 count;        /* 0x03 */
#ifdef VERSION_JP
    u8 *parts[64];   /* 0x04 */
    u8 initialized;  /* 0x104 */
    u8 timer;        /* 0x105: palette index in area 3 */
    u8 phase;        /* 0x106 */
#else
    u8 *parts[88];   /* 0x04 */
    u8 initialized;  /* 0x164 */
    u8 timer;        /* 0x165: palette index in area 3 */
    u8 phase;        /* 0x166 */
#endif
} X14ModelList;

/* Cycle the area palettes and select the first model part. */
void func_80115D60(X14ModelList *out, u8 *file) {
    s32 *offsets = (s32 *)(file + 4);
    TileRect rect;
    s16 index;
    u8 phase;

    if (D_8009BCCA == 6) {
        if (!out->initialized) {
            func_80115C50(0, 0);
            func_80115C50(1, 0);
            func_80115C50(2, 0);
            func_80115C50(3, 0);
            out->initialized++;
            out->timer = 60;
        }
        if (out->timer-- == 0) {
            phase = out->phase;
            out->timer = D_80124CBC[phase];
            if (++out->phase >= 6) {
                out->phase = 0;
            }
            rect.x = 288;
            rect.y = 480;
            rect.w = 16;
            rect.h = 7;
            if (!(phase & 1)) {
                LoadImage(&rect, D_80124AFC);
            } else {
                LoadImage(&rect, D_80124BDC);
            }
        }
    } else if (D_8009BCCA == 3) {
        if (!(D_1F8001F8 & 7)) {
            index = D_80124EA8[out->timer];
            if (++out->timer >= 6) {
                out->timer = 0;
            }
            rect.x = 304;
            rect.y = 496;
            rect.w = 16;
            rect.h = 5;
            if (index == 0) {
                LoadImage(&rect, D_80124CC8);
            } else if (index == 1) {
                LoadImage(&rect, D_80124D68);
            } else {
                LoadImage(&rect, D_80124E08);
            }
        }
    }
    out->parts[0] = file + offsets[0];
    out->count = 1;
}

#ifndef VERSION_JP
/* Spawn a child carrying the parent state and position. */
void func_80115F60(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x15;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 1;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
        *(u16 *)&child->unkAC = *(u16 *)&parent->unkAC;
    }
}

/* Spawn a child at the parent position with its substate and a lower draw priority. */
void func_80115FEC(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x60;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 2;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

/* Follow the parent while its substate matches the sprite variant.
   Scalar stores keep the timer and event flag accesses in order. */
void func_8011606C(Obj *obj) {
    u8 state = obj->unk4;
    Obj *parent;
    s32 dx;
    s32 dy;

    switch (state) {
    case 0:
        obj->unk1E = 20;
        obj->unkD = 1;
        obj->unk8 = 0x7ED7;
        obj->unk2E = 0;
        *(void **)((u8 *)obj + 0x24) = D_800123CC;
        obj->unk3C = D_1F8002D8;
        obj->unk4++;
        *(s16 *)((u8 *)obj + 0x20) = 120;
        func_800229FC(obj);
        break;
    case 1:
        parent = obj->unk90;
        if (parent->unk4 == 2 && obj->unkC == parent->unk5) {
            if (obj->unkC == 2) {
                dy = -32;
                dx = parent->unk2E & 1 ? -8 : 8;
            } else {
                dy = -16;
                dx = parent->unk2E & 1 ? -12 : 12;
            }
            obj->x.h.i = parent->x.h.i + dx;
            obj->y.h.i = parent->y.h.i + dy;
            *(s16 *)((u8 *)obj + 0x1A) = parent->z.h.i;
            if (!D_8009BCAA) {
                func_80022A50(obj);
            }
            func_80022E44(obj);
        } else {
            obj->unk4 = 3;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u16 D_80124EB4[];
extern s8 *D_80124F44[];
extern u8 D_80129558[];

/* Initialize the sprite, then animate it at its parent's table-selected offset. */
void func_80116210(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *area = &D_8009BCCA;
        u16 palette;
        u8 currentState;
        u32 model;

        *(volatile s16 *)&obj->unk1E = 1;
        *(volatile u8 *)&obj->unkD = 0x81;
        palette = D_80124EB4[*area];
        *(volatile u16 *)&obj->unk2E = 0;
        obj->unk24 = D_80129558;
        *(volatile s16 *)&obj->unk8 = (palette << 6) | 11;
        /* Keep the offset table lookup ahead of the state and model loads. */
        *(Obj *volatile *)&obj->unk94 = (Obj *)D_80124F44[*area];
        currentState = obj->unk4;
        model = *(u32 *)0x1F8002DC;
        obj->unk4 = currentState + 1;
        obj->unk3C = model;
        func_800229FC(obj);
        obj->unk20 = 9;
        break;
    }
    case 1:
        switch (obj->unk5) {
        case 0:
            if (--obj->unk20 == -1) {
                obj->unk5++;
            }
            break;
        case 1: {
            Obj *parent = obj->unk90;
            s8 *offset = (s8 *)obj->unk94 + (parent->unkB8 & 0xE);

            obj->x.h.i = parent->x.h.i + offset[0];
            {
                s32 dy = *(volatile s8 *)(offset + 1);
                u16 parentY = parent->y.h.i;

                obj->y.h.i = dy + parentY;
            }
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
            func_80022E44(obj);
            break;
        }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
#endif

/* Spawn type 0x23 with the requested variant at the parent's position. */
s32 func_801163EC(Obj *obj, s32 variant) {
    Obj *child = func_800183E4();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 2;
        child->unk2 = 0x23;
        child->unk3 = variant;
        child->x.w = obj->x.w;
        child->y.w = obj->y.w;
        z = obj->z.w;
        child->z.w = z;
    }
    return z;
}

extern void *D_8012939C[];
extern s16 D_80124F64[];
extern s16 D_80124F6C[];

/* Play the first animation once or move the other variants for a random duration. */
void func_80116464(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkA = 2;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkF = 0;
        obj->unkD = 128;
        obj->unk3C = D_1F8002DC[0];
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8012939C[obj->unk3];
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            if (func_80022A50(obj)) {
                obj->unk4 = 3;
            }
            break;
        case 1:
        case 2:
        case 3:
            switch (obj->unk5) {
            case 0:
                obj->unk20 = D_80124F64[func_80022570() & 3];
                obj->unk5++;
                obj->unk82 = D_80124F6C[obj->unk3];
                break;
            case 1:
                obj->y.w -= obj->unk82 << 8;
                if (--obj->unk20 == -1) {
                    obj->unk4 = 3;
                }
                break;
            }
            func_80022A50(obj);
            break;
        }
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293B8;

/* Move the sprite horizontally until the timer expires, pausing during events. */
void func_8011662C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkF = 0;
        obj->unkA = 0;
        obj->unkD = 128;
        obj->unk3C = D_1F8002C8[5];
        obj->unk20 = 40;
#ifdef VERSION_JP
        if (obj->unk2E) {
            obj->unk80 = -256;
        } else {
            obj->unk80 = 256;
        }
#else
        obj->unk80 = 256;
        if (obj->unk2E) {
            obj->unk80 = -256;
        }
#endif
        {
            void *animation = D_801293B8;

            *(s16 *)&obj->unkAC = 0;
            obj->unk24 = animation;
        }
        func_800229FC(obj);
        break;
    case 1:
        if (!D_8009BCAA) {
            obj->x.w += obj->unk80 << 8;
            func_80022A50(obj);
            if (--obj->unk20 == -1) {
                obj->unk4++;
            }
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn type 0x4F at the parent's integer coordinates. */
s32 func_80116778(Obj *obj) {
    Obj *child = func_800183E4();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 2;
        child->unk2 = 0x4F;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern void *D_801293BC;

/* Animate the sprite for 120 updates before releasing it. */
void func_801167E0(Obj *obj) {
    void *animation;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkF = -12;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA = 0;
        obj->unkD = 128;
        obj->unk3C = D_1F8002DC[0];
        animation = D_801293BC;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unk20 = 120;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk4 = 3;
        } else {
            func_80022E44(obj);
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80129340;
void func_8004FB54(s32);

/* Initialize the sprite and update its animation and triggered substate. */
void func_801168F0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk1E = 16;
        obj->unkD = 0;
        model = D_1F8002D4[0];
        animation = D_80129340;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        {
            s32 subtype = obj->unk3;
            s32 substate;

            if (subtype != state) {
                break;
            }
            substate = obj->unk5;
            if (substate == subtype) {
                goto active;
            }
            if (substate >= 2 || substate != 0) {
                break;
            }
            if (D_8009BCDD == 0) {
#ifdef VERSION_JP
                D_8009BCA4 = 2;
#else
                D_8009BCA0.unk4 = 2;
#endif
                obj->unk2E = 0x60;
                func_8004FB54(0x60);
                obj->unk5++;
            }
            break;
        active:
            func_8004FB54((s16)obj->unk2E);
            if (D_8009BCDD == 3) {
#ifdef VERSION_JP
                obj->unk5++;
#else
                obj->unk5--;
#endif
            }
            break;
        }
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293C0;

/* Set up the scaled sprite, activate it, or release it. */
void func_80116A60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk64 = 0x6000;
        obj->unk1E = 13;
        obj->unkD = 0x80;
        model = D_1F8002D4[0];
        animation = D_801293C0;
        obj->unk3C = model;
        obj->unk24 = animation;
        break;
    }
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293D0[];

/* Set up the subtype animation, update it, or release the sprite. */
void func_80116B14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk1E = 12;
        obj->unk7C = 0x80;
        if (subtype == 0) {
            obj->unkA5 = 0;
            obj->unkA6 = 0x40;
        } else {
            *(s8 *)&obj->unkA5 = -80;
            obj->unkA6 = 0;
        }
        subtype = ((volatile Obj *)obj)->unk3;
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801293D0[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

#ifndef VERSION_JP
typedef struct {
    s16 height[6];
} X14EffectHeights;

extern X14EffectHeights D_80115264;

/* Spawn twelve triangles at an offset from the parent. */
void func_80116C1C(Obj *parent, s16 x, s16 y, s16 z) {
    X14EffectHeights heights = D_80115264;
    s32 i;
    Obj *child;
    GteSVec *vertices;

    for (i = 0; i < 12; i++) {
        child = func_800183E4();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x61;
            child->unk3 = 0;
            child->unkC = i >> 1;
            child->unkA = 20;
            child->unk40->h.i = parent->unk40->h.i + x;
            child->y.h.i = parent->y.h.i + y;
            child->unk44->h.i = parent->unk44->h.i + z;
            child->unk2E = i * 21;
            child->unk84 = (func_80022570() & 3) << 8;
            child->unk88 = 0x100;
            child->unk8C = 0;
            child->unk76 = heights.height[child->unkC];
            child->unk30 = 240;
            child->unk20 = (func_80022570() & 15) + 1;
            child->unk90 = parent;
            ((GteMatrix *)child->pad48)->t[0] = x;
            ((GteMatrix *)child->pad48)->t[1] = y;
            ((GteMatrix *)child->pad48)->t[2] = z;
            child->unkB = 1;
            child->unkF = 0;
            vertices = (GteSVec *)&child->unkB4;
            vertices[0].x = -8;
            vertices[0].y = 0;
            vertices[0].z = 0;
            vertices[1].x = 8;
            vertices[1].y = 0;
            vertices[1].z = 0;
            vertices[2].x = 0;
            vertices[2].y = 0;
            vertices[2].z = 0;
        }
    }
}
#endif
