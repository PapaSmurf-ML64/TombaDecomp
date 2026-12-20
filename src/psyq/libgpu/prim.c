#include "common.h"

extern int (*D_80090C98)(const char *, ...);
extern const char D_80015AD8[], D_80015AF0[];
extern const char D_80015B00[], D_80015B18[], D_80015B28[], D_80015B40[], D_80015B4C[];
extern const char D_80015B58[], D_80015B74[], D_80015B90[], D_80015B9C[];

/* Pack the texture depth, blend mode and page coordinates for the active GPU. */
int GetTPage(int depth, int blend, int x, int y) {
    int page;

    if (GetGraphType() == 1 || GetGraphType() == 2)
        page = ((depth & 3) << 9) | ((blend & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3FF) >> 6);
    else
        page = (u16)(((depth & 3) << 7) | ((blend & 3) << 5) | ((y & 0x100) >> 4) |
                     ((x & 0x3FF) >> 6) | ((y & 0x200) << 2));
    return page;
}

/* Encode the palette position in units of 16 pixels. */
u16 GetClut(int x, int y) {
    return ((u32)y << 6) | ((x >> 4) & 63);
}

/* Report the texture page using the GPU-specific field positions. */
void DumpTPage(u16 page) {
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        D_80090C98(D_80015AD8, (page >> 9) & 3, (page >> 7) & 3,
                   (page << 6) & 0x7C0, (page << 3) & 0x300);
    } else {
        D_80090C98(D_80015AD8, (page >> 7) & 3, (page >> 5) & 3,
                   (page << 6) & 0x7C0, ((page << 4) & 0x100) + ((page >> 2) & 0x200));
    }
}

/* Report the palette coordinates. */
void DumpClut(u16 clut) {
    D_80090C98(D_80015AF0, (clut & 63) << 4, clut >> 6);
}

typedef struct { unsigned next : 24; unsigned size : 8; } PacketTag;
#define LINK_MASK 0xFFFFFF

/* Restore the cached address prefix of the next packet. */
void *NextPrim(void *p) {
    return (void *)((*(u32 *)p & LINK_MASK) | 0x80000000);
}

/* Test the end marker in the link field. */
int IsEndPrim(void *p) {
    return (*(u32 *)p & LINK_MASK) == LINK_MASK;
}

/* Insert a packet at the head of an ordering table entry. */
void AddPrim(void *head, void *p) {
    ((PacketTag *)p)->next = ((PacketTag *)head)->next;
    ((PacketTag *)head)->next = (u32)p;
}

/* Insert a chain at the head of an ordering table entry. */
void AddPrims(void *head, void *first, void *last) {
    ((PacketTag *)last)->next = ((PacketTag *)head)->next;
    ((PacketTag *)head)->next = (u32)first;
}

/* Link two packets without changing the length. */
void CatPrim(void *p, void *next) {
    ((PacketTag *)p)->next = (u32)next;
}

/* End a packet chain. */
void TermPrim(void *p) {
    *(u32 *)p |= LINK_MASK;
}

/* Set or clear the semi-transparency flag. */
void SetSemiTrans(void *p, int enabled) {
    if (enabled)
        ((u8 *)p)[7] |= 2;
    else
        ((u8 *)p)[7] &= ~2;
}

/* Set or clear bit zero of the texture command. */
void SetShadeTex(void *p, int enabled) {
    if (enabled)
        ((u8 *)p)[7] |= 1;
    else
        ((u8 *)p)[7] &= ~1;
}

/* Set the DMA length and GPU command for a fixed-size packet. */
#define SET_PACKET(name, length, code)  \
    void name(void *p) {                \
        ((u8 *)p)[3] = length;          \
        ((u8 *)p)[7] = code;            \
    }

SET_PACKET(SetPolyF3, 4, 0x20)
SET_PACKET(SetPolyFT3, 7, 0x24)
SET_PACKET(SetPolyG3, 6, 0x30)
SET_PACKET(SetPolyGT3, 9, 0x34)
SET_PACKET(SetPolyF4, 5, 0x28)
SET_PACKET(SetPolyFT4, 9, 0x2C)
SET_PACKET(SetPolyG4, 8, 0x38)
SET_PACKET(SetPolyGT4, 12, 0x3C)
SET_PACKET(SetSprt8, 3, 0x74)
SET_PACKET(SetSprt16, 3, 0x7C)
SET_PACKET(SetSprt, 4, 0x64)
SET_PACKET(SetTile1, 2, 0x68)
SET_PACKET(SetTile8, 2, 0x70)
SET_PACKET(SetTile16, 2, 0x78)
SET_PACKET(SetTile, 3, 0x60)
SET_PACKET(SetLineF2, 3, 0x40)
SET_PACKET(SetLineG2, 4, 0x50)

/* Polylines also need a terminator after the last vertex. */
#define SET_POLYLINE(name, length, code)   \
    void name(void *p) {                   \
        ((u8 *)p)[3] = length;             \
        ((u8 *)p)[7] = code;               \
        ((u32 *)p)[length] = 0x55555555;   \
    }

SET_POLYLINE(SetLineF3, 5, 0x48)
SET_POLYLINE(SetLineG3, 7, 0x58)
SET_POLYLINE(SetLineF4, 6, 0x4C)
SET_POLYLINE(SetLineG4, 9, 0x5C)

/* Form the draw-mode command using the active GPU's page and flag layout. */
void SetDrawTPage(void *packet, int draw, int dither, int page) {
    u32 command;

    ((u8 *)packet)[3] = 1;
    if (GetGraphType() == 1 || GetGraphType() == 2)
        command = (dither ? 0xE1000800 : 0xE1000000) | (draw ? 0x1000 : 0) | (page & 0x27FF);
    else
        command = (dither ? 0xE1000200 : 0xE1000000) | (draw ? 0x400 : 0) | (page & 0x9FF);
    ((u32 *)packet)[1] = command;
}

/* Build a VRAM copy packet, disabling it when either dimension is zero. */
void SetDrawMove(u32 *p, TileRect *rect, int x, int y) {
    int length = 5;

    if (!rect->w || !rect->h)
        length = 0;
    ((u8 *)p)[3] = length;
    p[1] = 0x01000000;
    p[2] = 0x80000000;
    p[3] = *(u32 *)&rect->x;
    p[4] = ((u32)y << 16) | (x & 0xFFFF);
    p[5] = *(u32 *)&rect->w;
}

/* Build an image upload packet for up to twelve words of pixel data. */
void SetDrawLoad(void *packet, TileRect *rect) {
    u32 *p = packet;
    int length = (rect->w * rect->h + 1) / 2 + 4;

    if (length < 4 || length > 16)
        length = 0;
    ((u8 *)p)[3] = length;
    p[1] = 0xA0000000;
    p[2] = *(u32 *)&rect->x;
    p[3] = *(u32 *)&rect->w;
    *(u32 *)((u8 *)packet + (length << 2)) = 0x01000000;
}

/* Combine adjacent packets if their combined length fits the command limit. */
int MargePrim(void *first, void *second) {
    int length = ((u8 *)first)[3] + ((u8 *)second)[3] + 1;

    if (length > 16)
        return -1;
    ((u8 *)first)[3] = length;
    *(u32 *)second = 0;
    return 0;
}

/* Report the drawing clip, offset, texture window, mode flags and page. */
void DumpDrawEnv(void *env) {
    s16 *d = env;
    u8 *flags = env;

    D_80090C98(D_80015B00, d[0], d[1], d[2], d[3]);
    D_80090C98(D_80015B18, d[4], d[5]);
    D_80090C98(D_80015B28, d[6], d[7], d[8], d[9]);
    D_80090C98(D_80015B40, flags[22]);
    D_80090C98(D_80015B4C, flags[23]);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        u32 page = (u16)d[10];
        D_80090C98(D_80015AD8, (page >> 9) & 3, (page >> 7) & 3,
                   (page << 6) & 0x7C0, (page << 3) & 0x300);
    } else {
        u32 page = (u16)d[10];
        D_80090C98(D_80015AD8, (page >> 7) & 3, (page >> 5) & 3,
                   (page << 6) & 0x7C0, ((page << 4) & 0x100) + ((page >> 2) & 0x200));
    }
}

/* Report the display and screen rectangles and the first two mode flags. */
void DumpDispEnv(void *env) {
    TileRect *r = env;
    u8 *flags = env;

    D_80090C98(D_80015B58, r[0].x, r[0].y, r[0].w, r[0].h);
    D_80090C98(D_80015B74, r[1].x, r[1].y, r[1].w, r[1].h);
    D_80090C98(D_80015B90, flags[16]);
    D_80090C98(D_80015B9C, flags[17]);
}
