#include "common.h"
#include "info.h"
extern SAnimSet D_800FDBD8[];
extern SAnimSet D_800FDD84[];
extern SAnimSet D_800FDEC0[];
extern SAnimSet D_800FDEFC[];
extern SAnimSet D_800FDF6C[];
extern u8 D_8009C310;
extern SAnimSet D_800FDFFC[];
typedef struct { u16 unk0; u16 pad[5]; } SU16x12;
typedef struct { s16 unk0; s16 pad[5]; } SS16x12;
extern SU16x12 D_800FDBD4[];
extern SS16x12 D_800FDBD6[];
typedef struct SAnimSet32 {
    void *anims;
    u8 pad4[0x1C];
} SAnimSet32;
typedef struct STypeAttr {
    u16 unk1E;
    s16 pad2;
    s16 idx;
    s16 pad6;
    void **anims;
} STypeAttr;
extern void (*D_8007C5D4[])(Obj *obj);
extern void *D_80010814;
extern void *D_80010818, *D_8001081C, *D_80010820, *D_80010824, *D_80010828,
    *D_8001082C, *D_80010830, *D_80010834, *D_80010838, *D_8001083C,
    *D_80010840, *D_80010844, *D_80010848, *D_8001084C;
s32 rand(void);
extern void *D_80010850[];
extern void *D_8001086C[];
extern void *D_80010860[];
void func_800E91CC(Obj *obj);
extern u8 D_8009BCDD;
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void Pad_AnalogToButtons(void);
void func_800EA1F0(Obj *obj);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];
extern u16 D_800FDCB8[][6];
extern u8 *D_800FDCB0; 
extern u16 *D_1F800390;
extern u8 *D_1F800394;
extern u16 LoadClut(void *clut, s32 x, s32 y);

/* Second source file of the info2 overlay: its rodata is the single jump
 * table at 0x800E7818, alone in its object. The text boundary is provisional:
 * the file starts after func_800EA898, at or before func_800EBE5C. */

#define COPY4(d, s) *d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++
#define COPY16(d, s) COPY4(d, s); COPY4(d, s); COPY4(d, s); COPY4(d, s)
#define COPY32(d, s) COPY16(d, s); COPY16(d, s)

/* g_MapView.w4 and .img read as plain globals (the struct view changes
   the register allocation). */
extern u16 D_800A39DC;
extern u32 *D_800A39E4;

/* Copy one map texture layer into buf, starting at the map cell
   D_800B0680[n] (n = 0, 8, 0x60, 0x64, 0x68 for layers 0 to 4): layer 0 is
   256 rows of 64 words, layer 1 is 256 rows of 32 words, layers 2 to 4 are
   64 rows of 32 words. Cells are 8 words wide and 32 rows high in an image
   that is w4 cells wide. */
void func_800EBE5C(u8 layer, u32 *buf) {
    s32 full;
    s32 rows;
    u32 cell;
    s32 stride;
    u32 *src;
    s32 i;

    switch (layer) {
    case 0:
        full = 1;
        rows = 0x100;
        cell = 0;
        break;
    case 1:
        full = 0;
        rows = 0x100;
        cell = 8;
        break;
    case 2:
#ifdef VERSION_EU
        full = 2;
        rows = 0x20;
#else
        full = 0;
        rows = 0x40;
#endif
        cell = 0x60;
        break;
    case 3:
#ifdef VERSION_EU
        full = 3;
        rows = 0x20;
#else
        full = 0;
        rows = 0x40;
#endif
        cell = 0x64;
        break;
    case 4:
#ifdef VERSION_EU
        full = 4;
        rows = 0x20;
#else
        full = 0;
        rows = 0x40;
#endif
        cell = 0x68;
        break;
    }
#ifdef VERSION_EU
    {
        u32 tile = ((u16 *)D_800B0680)[cell];
        u32 w4 = D_800A39DC;
        u32 q = tile / w4;
        u32 r = tile % w4;

        stride = w4 * 8;
        src = D_800A39E4;
        i = ((q << 5) - 24) * stride + r * 8;
        i <<= 2;
        src = (u32 *)((u8 *)src + i);
    }
    switch (full) {
    case 0:
    case 2:
    case 3:
    case 4:
        stride = D_800A39DC * 8 - 0x20;
        for (i = 0; i < rows; i++) {
            COPY32(buf, src);
            src += stride;
        }
        break;
    case 1:
        stride -= 0x40;
        for (i = 0; i < rows; i++) {
            COPY32(buf, src);
            COPY32(buf, src);
            src += stride;
        }
        break;
    }
#else
    cell = ((u16 *)D_800B0680)[cell];
    src = D_800A39E4;
    stride = D_800A39DC * 8;
    i = ((cell / D_800A39DC) << 5) * stride + (cell % D_800A39DC) * 8;
    i <<= 2;
    src = (u32 *)((u8 *)src + i);
    if (full) {
        stride -= 0x40;
        for (i = 0; i < rows; i++) {
            COPY32(buf, src);
            COPY32(buf, src);
            src += stride;
        }
    } else {
        stride -= 0x20;
        for (i = 0; i < rows; i++) {
            COPY32(buf, src);
            src += stride;
        }
    }
#endif
}

#ifdef VERSION_EU
/* Copy one map layer into buf and upload it to its stage-dependent VRAM slot. */
void func_800ECE54(u8 layer, u8 *buf) {
    s32 x, y, w, h;
    u16 *stage;

    switch (layer) {
    case 0:
        x = 0;
        y = 0;
        w = 0x80;
        h = 0x100;
        break;
    case 1:
        x = 0x80;
        y = 0;
        w = 0x40;
        h = 0x100;
        break;
    case 2:
        x = 0x40;
        y = 0;
        w = 0x40;
        h = 0x20;
        break;
    case 3:
        x = 0x40;
        y = 0x20;
        w = 0x40;
        h = 0x20;
        break;
    case 4:
        x = 0x40;
        y = 0x40;
        w = 0x40;
        h = 0x20;
        break;
    }
    func_800EBE5C(layer, (u32 *)buf);
    if (layer < 2) {
        ((void (*)(void *, s32, s32, s32, s32))Gfx_LoadImageXYWH)(buf, x + 0x300, y, w, h);
    } else {
        stage = &g_Stage;
        if (*stage == 5) {
            ((void (*)(void *, s32, s32, s32, s32))Gfx_LoadImageXYWH)(buf, 0x40, y + 0x180, w, h);
        } else if (*(u32 *)stage == 0x20013) {
            ((void (*)(void *, s32, s32, s32, s32))Gfx_LoadImageXYWH)(buf, 0x40, y, w, h);
        } else {
            ((void (*)(void *, s32, s32, s32, s32))Gfx_LoadImageXYWH)(buf, 0, y + 0x100, w, h);
        }
    }
}
#endif

extern Obj **D_1F80021C;
extern s16 D_1F800246;

/* The shift keeps the stack base first in the address calculation.
   The swap uses normal indexing to get the opposite order. */
#define ORDER_ENTRY(n) (*(Obj **)((u32)list + ((n) << 2)))

/* Sort eligible actors by descending Y and place each child one layer above its parent. */
void func_800EC588(void) {
    /* The final pass relies on a null slot after the actors. */
    Obj *list[64];
    Obj **slot, **first;
    Obj *obj;
    Obj *temp;
    s16 count, left;
    s16 i, j, best;
    s16 y, candidate;

    for (i = 0; i < 64; i++) {
        ORDER_ENTRY(i) = NULL;
    }
    i = 0;
    count = D_1F800246;
    left = count;
    first = D_1F80021C;
    while (left) {
        Obj *item = *first++;

        left--;
        if (item->type != 0x30 && item->type != 0x2D && item->type != 0x2E) {
            count--;
        } else if (item->unkE) {
            switch (item->unkE) {
            case 1:
                item->depth = -12;
                break;
            case 2:
                item->depth = 12;
                break;
            }
            count--;
        } else {
            ORDER_ENTRY(i++) = item;
        }
    }
    left = D_1F80024A;
    slot = (Obj **)D_1F800220;
    count += left;
    while (left) {
        obj = *slot++;
        left--;
        if (obj->type != 0x1D) {
            count--;
        } else if (obj->unkE) {
            switch (obj->unkE) {
            /* The original switch keeps the zero case despite the guard. */
            case 0:
                break;
            case 1:
                obj->depth = -12;
                break;
            case 2:
                obj->depth = 12;
                break;
            }
            count--;
        } else {
            ORDER_ENTRY(i++) = obj;
        }
    }
    if (D_8009C618 != 3) {
        count++;
        ORDER_ENTRY(i) = &g_Player;
    }
    for (j = 0; j < count; j++) {
        best = j;
        y = ORDER_ENTRY(j)->y.h.i;
        for (i = j; i < count; i++) {
            Obj *item = ORDER_ENTRY(i);

            candidate = item->y.h.i;
            /* Candidate first keeps the height load before the comparison setup. */
            if (candidate > y) {
                best = i;
                y = candidate;
            }
        }
        temp = list[j];
        list[j] = list[best];
        list[best] = temp;
    }
    for (i = 0; ORDER_ENTRY(i); i++) {
        Obj *item = ORDER_ENTRY(i);

        item->depth = i - 10;
        if (item->child) {
            item->child->depth = i - 9;
        }
    }
    if (D_8009C618 == 3) {
        g_Player.depth = -12;
    }
}

#undef ORDER_ENTRY

/* Build ten rows of twelve map indices from the current scroll position. */
void func_800EC8A4(Obj *obj) {
    /* Read Y first, then reuse the signed coordinate for both axes. */
    u32 rawY = *(volatile u32 *)&obj->unk34 >> 5;
    s32 coord = (s16)(*(volatile u32 *)&obj->unk30 >> 5);
    s16 y;
    s16 start;
    s16 out;
    s16 row, cell;

    if (coord > 0) {
        coord--;
    }
    start = coord;
    coord = (s16)rawY;
    if (coord > 0) {
        coord--;
    }
    y = coord;
    out = 0;
    for (row = 0; row < 10; row++) {
        s16 *tiles;
#ifdef VERSION_EU
        cell = start + (y + row) * *(u16 *)((u8 *)&g_MapView + 0x10);
#else
        cell = start + (y + row) * g_MapView.w4;
#endif
        tiles = (s16 *)D_800B0680;
        tiles[out++] = cell;
        tiles[out++] = cell + 1;
        tiles[out++] = cell + 2;
        tiles[out++] = cell + 3;
        tiles[out++] = cell + 4;
        tiles[out++] = cell + 5;
        tiles[out++] = cell + 6;
        tiles[out++] = cell + 7;
        tiles[out++] = cell + 8;
        tiles[out++] = cell + 9;
        tiles[out++] = cell + 10;
        tiles[out++] = cell + 11;
    }
}

extern u8 *D_800FDCB4;

/* Scroll the map, refresh both texture pages and select the brightness. */
void func_800ECA4C(Obj *obj) {
    s16 *x = &D_1F800176;
#ifndef VERSION_EU
    /* Keep the buffer live across each redraw and upload. */
    register u8 *buf __asm__("s0");
#endif

    /* Commit the scroll values before reloading the offsets. Use the scratchpad
       address for the first Y read so GCC keeps the two reads separate. */
    *(volatile s32 *)&obj->unk30 = *x + 161;
    *(volatile s32 *)&obj->unk34 = *(s16 *)((u8 *)SCR + 0x17A) - 239;
    obj->xRef->h.i = 31 - ((*(volatile u16 *)x + 160) & 31);
    obj->y.h.i = 31 - ((D_1F80017A[0] - 240) & 31);
    func_800EC8A4(obj);

#ifdef VERSION_EU
    func_800ECE54(0, D_800FDCB4);
    DrawSync(0);
    func_800ECE54(1, D_800FDCB4);
    func_800ECE54(2, D_800FDCB4);
    func_800ECE54(3, D_800FDCB4);
    func_800ECE54(4, D_800FDCB4);
#else
    buf = D_800FDCB4;
    func_800EBE5C(0, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 768, 0, 128, 256);
    DrawSync(0);
    buf = D_800FDCB4;
    func_800EBE5C(1, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 896, 0, 64, 256);
#endif
    if (D_800A5403 == 0) {
        obj->brightness = 128;
    } else {
        obj->brightness = 0;
    }
}

/* Map screen task: 0 = load the map (func_800EBD48) and init the view,
   1 = scroll/update and draw, 2 = advance, 3 = free. */
void func_800ECB64(Obj *obj) {
    u8 state = obj->state;
    s16 v;

    switch (state) {
    case 0:
        func_800EBD48();
        obj->unkA = 3;
#ifdef VERSION_EU
        v = 0x8C;
#else
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x20C;
        } else {
            v = 0x8C;
        }
#endif
        obj->unk1E = v;
        obj->unk8 = 0x7F88;
        obj->unk30 = 0x20;
        obj->unk34 = 0x20;
        obj->depth = 0;
        obj->xRef->h.i = 0;
        ((s16 *)&obj->y)[1] = 0;
        func_800EC8A4(obj);
        obj->brightness = 0x80;
        obj->state++;
        break;
    case 1:
#ifdef VERSION_EU
        *(volatile s32 *)&obj->unk30 = *(s16 *)((u8 *)SCR + 0x176) + 161;
        *(volatile s32 *)&obj->unk34 = *(s16 *)((u8 *)SCR + 0x17A) - 239;
        obj->xRef->h.i = 31 - (((u16)D_1F800176 + 160) & 31);
        obj->y.h.i = 31 - ((D_1F80017A[0] - 240) & 31);
        func_800EC8A4(obj);
        func_800ECE54(0, D_800FDCB4);
        DrawSync(0);
        func_800ECE54(1, D_800FDCB4);
        func_800ECE54(2, D_800FDCB4);
        func_800ECE54(3, D_800FDCB4);
        func_800ECE54(4, D_800FDCB4);
        if (D_800A5403 == 0) {
            obj->brightness = 128;
        } else {
            obj->brightness = 0;
        }
#else
        func_800ECA4C(obj);
#endif
        obj->inView = 1;
        ObjList6_Push(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

/* Separate overlapping objects and stop the search on a facing contact. */
void func_800ECC88(Obj *player, Obj *obj) {
    u16 offset;
    s16 dx, dy, x, y, width, height;

    dx = player->x.h.i - obj->x.h.i;
    x = obj->unk6C + player->unk6C;
    if ((u16)(dx + x) > obj->unk6E + player->unk6E) {
        return;
    }
    if (obj->unk9C == 1) {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->unk70 + player->unk70 + 8;
        offset = dy + y;
        if (offset > player->unk72 + obj->unk72 + 16) {
            return;
        }
    } else {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->unk70 + player->unk70;
        offset = dy + y;
        if (offset > player->unk72 + obj->unk72) {
            return;
        }
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (obj->unk6E - obj->unk6C) + (player->unk6E - player->unk6C);
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = height = (obj->unk72 - obj->unk70) + (player->unk72 - player->unk70);
    }
    if (obj->unk9C == 1 || width - dx < height - dy) {
        player->x.h.i = obj->x.h.i + x;
        if (x < 0) {
            player->unk69 = 1;
            obj->unk69 = 3;
        } else {
            player->unk69 = 3;
            obj->unk69 = 1;
        }
    } else if (y <= 0) {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->unk69 = 4;
        obj->unk69 = 2;
    } else {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->unk69 = 2;
        obj->unk69 = 4;
    }
    if (!(obj->active & 2) && player->unkAC == 1 &&
        player->unk69 == ((player->dirFlags & 7) >> 1) + 1) {
        player->unkAC = 2;
        obj->onFlaggedCell = 1;
        player->parent = obj;
        D_1F80019E = 0;
    }
}

extern u8 D_1F8001A5, D_800A5401;
extern s16 *D_800A53BC;
extern s16 D_800FDBDC[][4];

/* Refresh area bounds and test the player against qualifying active objects. */
void func_800ECEEC(void) {
#ifndef VERSION_JP
    if (D_1F8001A5 == 0)
#endif
    {
        s16 *bounds = D_800FDBDC[D_800A53BC[1]];
        Obj *player = &g_Player;

        D_800A5404 = *bounds++;
        D_800A5406 = *bounds++;
        D_800A5408 = *bounds++;
        D_800A540A = *bounds;
        if (D_8009BCAA == 0) {
            s32 state = player->active;
            Obj **slot;

            if (state >= 4 || state == 0 || D_8009BCA2 == 0) {
                return;
            }
            slot = D_1F80021C;

            D_800A5401 = 0;
            D_1F80019E = D_1F800246;
            while (D_1F80019E != 0) {
                Obj *obj = *slot;

                D_1F80019E--;
                slot++;
                if (obj->active & 1) {
                    switch (obj->type) {
                    case 0x2D:
                    case 0x2E:
                    case 0x30:
                        func_800ECC88(player, obj);
                        break;
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void func_800ED05C(Obj *obj, s16 x, s16 y, s16 flags) {
    s16 nextX = x;
    s16 nextY = y;
    s16 dx = x & 7;
    s16 dy = y & 7;
    s16 quadrant = dx >= 4;

    if (dy >= 4) {
        quadrant |= 2;
    }
    /* Narrow the adjusted coordinates before subtracting the cell offsets. */
    switch (quadrant) {
    case 0:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 1:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    case 2:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 3:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    }
    D_1F800070 = nextX;
    D_1F800074 = nextY;
}
