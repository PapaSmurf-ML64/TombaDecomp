#include "common.h"
#include "info.h"

/* Second source file of the info overlay: its rodata is the single jump
 * table at 0x800E74F8, alone in its object. The text boundary is provisional:
 * the file starts after info_PlayerTask, at or before info_MapCopyLayer. */

void info_SpawnChild19(Obj *obj, u8 type);
void info_SpawnChild19Sub3(Obj *obj);
void info_UpdateDirAnim(Obj *obj);
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void info_PlayerRectTriggerCheck(Obj *obj);
extern u16 LoadClut(void *clut, s32 x, s32 y);

#define COPY4(d, s) *d++ = *s++; *d++ = *s++; *d++ = *s++; *d++ = *s++
#define COPY16(d, s) COPY4(d, s); COPY4(d, s); COPY4(d, s); COPY4(d, s)
#define COPY32(d, s) COPY16(d, s); COPY16(d, s)

/* g_MapView.w4 and .img read as plain globals (the struct view changes
   the register allocation). */
extern u16 g_MapViewCols;
extern u32 *g_InfoTextDataPtr;

/* Copy one map texture layer into buf, starting at the map cell
   g_ObjList3Buf[n] (n = 0, 8, 0x60, 0x64, 0x68 for layers 0 to 4): layer 0 is
   256 rows of 64 words, layer 1 is 256 rows of 32 words, layers 2 to 4 are
   64 rows of 32 words (32 rows on EU0). Cells are 8 words wide and 32 rows
   high in an image that is w4 cells wide. */
void info_MapCopyLayer(u8 layer, u32 *buf) {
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
        u32 tile = ((u16 *)g_ObjList3Buf)[cell];
        u32 w4 = g_MapViewCols;
        u32 q = tile / w4;
        u32 r = tile % w4;

        stride = w4 * 8;
        src = g_InfoTextDataPtr;
        i = ((q << 5) - 24) * stride + r * 8;
        i <<= 2;
        src = (u32 *)((u8 *)src + i);
    }
    switch (full) {
    case 0:
    case 2:
    case 3:
    case 4:
        stride = g_MapViewCols * 8 - 0x20;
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
    cell = ((u16 *)g_ObjList3Buf)[cell];
    src = g_InfoTextDataPtr;
    stride = g_MapViewCols * 8;
    i = ((cell / g_MapViewCols) << 5) * stride + (cell % g_MapViewCols) * 8;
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

extern Obj **sp_ObjList2;

/* The shift keeps the stack base first in the address calculation.
   The swap uses normal indexing to get the opposite order. */
#define ORDER_ENTRY(n) (*(Obj **)((u32)list + ((n) << 2)))

/* Sort eligible actors by descending Y and place each child one layer above its parent. */
void info_SortActorsByY(void) {
    /* The final pass relies on a null slot after the actors. */
    Obj *list[64];
    Obj **slot;
    Obj *obj;
    Obj *temp;
    s16 count, left;
    s16 i, j, best;
    s16 y, candidate;

    for (i = 0; i < 64; i++) {
        ORDER_ENTRY(i) = NULL;
    }
    i = 0;
    count = sp_ObjList2Count;
    left = count;
    slot = sp_ObjList2;
    /* Separate rejections keep count in the same register across both passes. */
    while (left) {
        obj = *slot++;
        left--;
        if (obj->type != 0x19 && obj->type != 0x25 && obj->type != 0x26) {
            count--;
        } else if (obj->depthLayer) {
            count--;
        } else {
            ORDER_ENTRY(i++) = obj;
        }
    }
    left = sp_ObjList3Count;
    slot = (Obj **)sp_ObjList3;
    count += left;
    while (left) {
        obj = *slot++;
        left--;
        if (obj->type != 0x2E && obj->type != 0x1D) {
            count--;
        } else if (obj->depthLayer) {
            count--;
        } else {
            ORDER_ENTRY(i++) = obj;
        }
    }
    if (g_PlayerControlMode != 3) {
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
    if (g_PlayerControlMode == 3) {
        g_Player.depth = -12;
    }
}

#undef ORDER_ENTRY

/* Build ten rows of twelve map indices from the current scroll position. */
void info_MapBuildGrid(Obj *obj) {
    /* Read Y first, then reuse the signed coordinate for both axes. */
    u32 rawY = *(volatile u32 *)&obj->originY >> 5;
    s32 coord = (s16)(*(volatile u32 *)&obj->originX >> 5);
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
        tiles = (s16 *)g_ObjList3Buf;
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

extern u8 *info_textBuf;

/* Scroll the map, refresh both texture pages and select the brightness. */
void info_MapScroll(Obj *obj) {
    s16 *x = &sp_ViewLeft;
    /* Keep the buffer live across each redraw and upload. */
    register u8 *buf __asm__("s0");

    /* Commit the scroll values before reloading the offsets. Use the scratchpad
       address for the first Y read so GCC keeps the two reads separate. */
    *(volatile s32 *)&obj->originX = *x + 161;
    *(volatile s32 *)&obj->originY = *(s16 *)((u8 *)SCR + 0x17A) - 239;
    obj->xRef->h.i = 31 - ((*(volatile u16 *)x + 160) & 31);
    obj->y.h.i = 31 - ((sp_ViewY[0] - 240) & 31);
    info_MapBuildGrid(obj);

    buf = info_textBuf;
    info_MapCopyLayer(0, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 768, 0, 128, 256);
    DrawSync(0);
    buf = info_textBuf;
    info_MapCopyLayer(1, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 896, 0, 64, 256);
#ifdef VERSION_EU
    buf = info_textBuf;
    info_MapCopyLayer(2, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 64, 0, 64, 32);
    buf = info_textBuf;
    info_MapCopyLayer(3, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 64, 32, 64, 32);
    buf = info_textBuf;
    info_MapCopyLayer(4, (u32 *)buf);
    Gfx_LoadImageXYWH(buf, 64, 64, 64, 32);
#endif
    switch (g_PlayerBrightness) {
    case 0:
        obj->brightness = 0;
        break;
    case 1:
        obj->brightness = 128;
        break;
    default:
        obj->brightness = 255;
        break;
    }
}

/* Map screen task (same as info2 func_800ECB64). */
void info_MapTask(Obj *obj) {
    u8 state = obj->state;
    s16 v;

    switch (state) {
    case 0:
        info_MapLoad();
        obj->drawMode = 3;
#ifdef VERSION_EU
        v = 0x8C;
#else
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x20C;
        } else {
            v = 0x8C;
        }
#endif
        obj->tpage = v;
        obj->clut = 0x7F88;
        obj->originX = 0x20;
        obj->originY = 0x20;
        obj->depth = 0;
        obj->xRef->h.i = 0;
        ((s16 *)&obj->y)[1] = 0;
        info_MapBuildGrid(obj);
        obj->brightness = 0x80;
        obj->state++;
        break;
    case 1:
        info_MapScroll(obj);
        obj->inView = 1;
        ObjList6_Push(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

/* Separate overlapping objects and stop the search on a facing contact. */
void info_SeparateOverlappingObjs(Obj *player, Obj *obj) {
    u16 offset;
    s16 dx, dy, x, y, width, height;

    dx = player->x.h.i - obj->x.h.i;
    x = obj->boxHalfW + player->boxHalfW;
    if ((u16)(dx + x) > obj->boxW + player->boxW) {
        return;
    }
    if (obj->groundState == 1) {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->boxHalfH + player->boxHalfH + 8;
        offset = dy + y;
        if (offset > player->boxH + obj->boxH + 16) {
            return;
        }
    } else {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->boxHalfH + player->boxHalfH;
        offset = dy + y;
        if (offset > player->boxH + obj->boxH) {
            return;
        }
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (obj->boxW - obj->boxHalfW) + (player->boxW - player->boxHalfW);
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = height = (obj->boxH - obj->boxHalfH) + (player->boxH - player->boxHalfH);
    }
    if (obj->groundState == 1 || width - dx < height - dy) {
        player->x.h.i = obj->x.h.i + x;
        if (x < 0) {
            player->hitFlag = 1;
            obj->hitFlag = 3;
        } else {
            player->hitFlag = 3;
            obj->hitFlag = 1;
        }
    } else if (y <= 0) {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->hitFlag = 4;
        obj->hitFlag = 2;
    } else {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->hitFlag = 2;
        obj->hitFlag = 4;
    }
    if (!(obj->active & 2) && player->actionId == 1 &&
        (obj->type != 0x25 || !g_InfoType25Disabled[obj->variant]) &&
        player->hitFlag == ((player->dirFlags & 7) >> 1) + 1) {
        player->actionId = 2;
        obj->onFlaggedCell = 1;
        player->parent = obj;
        sp_ScanCount = 0;
    }
}

extern u8 sp_ContactFlag, g_PlayerHitFlag;
extern s16 *g_PlayerAnim;
extern s16 info_areaBounds[][4];

/* Refresh area bounds and test the player against qualifying active objects. */
void info_CheckPlayerContacts(void) {
#ifndef VERSION_JP
    if (sp_ContactFlag == 0)
#endif
    {
        s16 *bounds = info_areaBounds[g_PlayerAnim[1]];
        Obj *player = &g_Player;

        g_PlayerBoxHalfW = *bounds++;
        g_PlayerBoxW = *bounds++;
        g_PlayerBoxHalfH = *bounds++;
        g_PlayerBoxH = *bounds;
        if (g_EventLocked == 0) {
            s32 state = player->active;
            Obj **slot;

            if (state >= 4 || state == 0 || g_GameplayActive == 0) {
                return;
            }
            slot = sp_ObjList2;

            g_PlayerHitFlag = 0;
            sp_ScanCount = sp_ObjList2Count;
            while (sp_ScanCount != 0) {
                Obj *obj = *slot;

                sp_ScanCount--;
                slot++;
                if (obj->active & 1) {
                    switch (obj->type) {
                    case 0x19:
                    case 0x25:
                    case 0x26:
                        info_SeparateOverlappingObjs(player, obj);
                        break;
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void info_PushOutOfCell(Obj *obj, s16 x, s16 y, s16 flags) {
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
    sp_ProjXY = nextX;
    sp_ProjZ = nextY;
}
