#include "common.h"

typedef void (*DrawCallback)(void);
typedef void (*GpuCommand)(void *, u32);
typedef struct {
    u32 unk0[2];
    int (*queue)(GpuCommand, void *, int, u32);
    GpuCommand clear;
    void (*control)(u32);
    int (*draw)(u32 *, int);
    GpuCommand chain, store, load;
    u32 unk24;
    int (*getControl)(int);
    int (*clearTable)(u32 *, int);
    u32 unk30;
    int (*reset)(int);
    u32 (*status)(void);
    int (*sync)(int);
} GpuOps;

extern GpuOps *D_80090C94;
extern const char D_80015D90[], D_80015DC4[];
typedef struct {
    GpuCommand func;
    void *arg;
    u32 value;
} GpuLastCmd;
extern volatile GpuLastCmd D_80090D90;
/* The queue indices can change during polling. */
extern volatile int D_80090DA0, D_80090DA4;
typedef struct {
    GpuCommand func;
    void *arg;
    u32 value;
    u32 data[21];
} GpuQueueEntry;

extern u32 D_80090DA8, D_80090DAC, D_80090DB0;
extern int D_80090CA4;
extern volatile GpuQueueEntry D_8009FD88[64];
extern u32 SetIntrMask(u32);
extern int _exeque(void);
int _version(int);
/* The debug byte also serves as a base for the cached environments. */
extern u8 D_80090C9C, D_80090C9E[], D_80090C9F;
extern const char D_80015D44[], D_80015D5C[], D_80015D78[];
extern void SetDrawEnv2(void *, void *);
extern s16 D_80090CA0, D_80090CA2;
extern DrawCallback D_80090CA8;
extern u8 D_80090CAC[], D_8009B18C[];
extern volatile u32 *D_80090D6C, *D_80090D70;
extern volatile u32 *D_80090D74, *D_80090D78, *D_80090D7C;
extern volatile u32 *D_80090D80, *D_80090D84, *D_80090D88, *D_80090D8C;
extern int D_80090DB4, D_80090DB8;
extern const char D_80015C28[], D_80015C68[], D_80015C98[], D_80015CD0[];
extern const char D_80015CDC[], D_80015CE8[], D_80015D30[];
extern u8 D_80090C9D;
extern u32 D_80090D58;
extern const char D_80015C54[], D_80015C84[], D_80015CAC[], D_80015CB8[], D_80015CCC[];
extern const char D_80015D00[], D_80015D18[];
void set_alarm(void);
int get_alarm(void);
void func_800616FC(u8 *, int, u32);
extern int _addque2(GpuCommand, void *, int, u32);
u32 get_mode(int, int, u16);
u32 get_cs(s16, s16);
u32 get_ce(s16, s16);
u32 get_ofs(int, int);
u32 get_tw(TileRect *);
int get_dx(TileRect *);

extern const char D_80015BDC[], D_80015BFC[];
extern GpuOps D_80090C54;
extern int D_80090D1C[], D_80090D30[];
void GPU_cw(u32);
int _reset(int);

typedef struct {
    u8 type;
    u8 queue;
    u8 debug;
    u8 reverse;
    s16 max_x;
    s16 max_y;
    int pending;
    DrawCallback callback;
    u8 drawenv[0x5C];
    u8 dispenv[0x14];
} GpuSys;

/* Initialize or reset the GPU driver state, limits, and cached environments. */
int ResetGraph(int mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf(D_80015BDC, &D_80090C54, &D_80090C9C);
    case 5:
        func_800616FC(&D_80090C9C, 0, sizeof(GpuSys));
        ResetCallback();
        GPU_cw((u32)D_80090C94 & 0xFFFFFF);
        ((GpuSys *)&D_80090C9C)->type = _reset(mode);
        ((GpuSys *)&D_80090C9C)->queue = 1;
        ((GpuSys *)&D_80090C9C)->max_x = D_80090D1C[((GpuSys *)&D_80090C9C)->type];
        ((GpuSys *)&D_80090C9C)->max_y = D_80090D30[((GpuSys *)&D_80090C9C)->type];
        func_800616FC(((GpuSys *)&D_80090C9C)->drawenv, -1, 0x5C);
        func_800616FC(((GpuSys *)&D_80090C9C)->dispenv, -1, 0x14);
        return ((GpuSys *)&D_80090C9C)->type;
    default:
        if (D_80090C9E[0] >= 2)
            D_80090C98(D_80015BFC, mode);
        return D_80090C94->reset(1);
    }
}

extern const char D_80015C10[];

/* Change the horizontal display direction and return its previous setting. */
int SetGraphReverse(int reverse) {
    u8 *flag = &D_80090C9F;
    int old = *flag;
    u32 mode;

    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015C10, reverse);
    *flag = reverse;
    mode = D_80090C94->getControl(8);
    mode |= *flag ? 0x08000080 : 0x08000000;
    D_80090C94->control(mode);
    if (D_80090C9C == 2)
        D_80090C94->control(D_80090C9F ? 0x20000501 : 0x20000504);
    return old;
}

/* Change the GPU debug level and return its old value. */
int SetGraphDebug(int level) {
    u8 *debug = D_80090C9E;
    int old = *debug;

    *debug = level;
    if (*debug)
        D_80090C98(D_80015C28, *debug, D_80090C9C, D_80090C9F);
    return old;
}

/* Reset the driver and remove the DMA callback when changing queue mode. */
int SetGraphQueue(int mode) {
    u8 *queue = &D_80090C9D;
    int old = *queue;

    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015C54, mode);
    if (mode != *queue) {
        D_80090C94->reset(1);
        *queue = mode;
        DMACallback(2, 0);
    }
    return old;
}

/* Return the active GPU type. */
int GetGraphType(void) {
    return D_80090C9C;
}

/* Read the current debug level. */
int GetGraphDebug(void) {
    return D_80090C9E[0];
}

/* Replace the drawing completion callback and return its predecessor. */
DrawCallback DrawSyncCallback(DrawCallback callback) {
    DrawCallback old;

    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015C68, callback);
    old = D_80090CA8;
    D_80090CA8 = callback;
    return old;
}

/* Invalidate the cached display settings when switching the display off. */
void SetDispMask(int enabled) {
    u8 *debug = D_80090C9E;

    if (*debug >= 2)
        D_80090C98(D_80015C84, enabled);
    if (!enabled)
        func_800616FC(debug + 0x6A, -1, 20);
    D_80090C94->control(enabled ? 0x03000000 : 0x03000001);
}

/* Forward the sync mode to the active GPU driver. */
int DrawSync(int mode) {
    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015C98, mode);
    return D_80090C94->sync(mode);
}

/* Report invalid rectangles at level one or all rectangles at level two. */
void checkRECT(const char *name, TileRect *r) {
    switch (D_80090C9E[0]) {
    case 1:
        if (r->w > D_80090CA0 || r->w + r->x > D_80090CA0 ||
            r->y > D_80090CA2 || r->y + r->h > D_80090CA2 ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80090C98(D_80015CAC, name);
            D_80090C98(D_80015CB8, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80090C98(D_80015CCC, name);
        D_80090C98(D_80015CB8, r->x, r->y, r->w, r->h);
        break;
    }
}

/* Queue a rectangle clear with a packed RGB value. */
int ClearImage(TileRect *rect, u8 r, u8 g, u8 b) {
    checkRECT(D_80015CD0, rect);
    return D_80090C94->queue(D_80090C94->clear, rect, 8, (b << 16) | (g << 8) | r);
}

/* Queue the alternate clear command with its high flag set. */
int ClearImage2(TileRect *rect, u8 r, u8 g, u8 b) {
    checkRECT(D_80015CD0, rect);
    return D_80090C94->queue(D_80090C94->clear, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}

/* Queue an upload to video memory. */
void LoadImage(void *rect, void *data) {
    checkRECT(D_80015CDC, rect);
    D_80090C94->queue(D_80090C94->load, rect, 8, (u32)data);
}

/* Queue a read from video memory. */
void StoreImage(void *rect, void *data) {
    checkRECT(D_80015CE8, rect);
    D_80090C94->queue(D_80090C94->store, rect, 8, (u32)data);
}

typedef struct {
    unsigned next : 24;
    unsigned length : 8;
} GpuLink;

extern const char D_80015CF4[];
typedef struct {
    u32 src;
    u32 dst;
    u32 wh;
} MovePktBody;
extern MovePktBody D_80090D4C;

/* Queue a video-memory rectangle copy if both dimensions are nonzero. */
int MoveImage(TileRect *r, int x, int y) {
    MovePktBody *pkt;
    /* Keep the packed destination word live while loading the source coordinates. */
    u32 dst;

    checkRECT(D_80015CF4, r);
    if (!r->w || !r->h)
        return -1;
    dst = (y << 16) | (x & 0xFFFF);
    /* Start from the payload symbol so the packet base is formed as pkt - 2. */
    pkt = &D_80090D4C;
    pkt->src = ((u32 *)r)[0];
    D_80090D4C.dst = dst;
    D_80090D4C.wh = ((u32 *)r)[1];
    return D_80090C94->queue(D_80090C94->chain, (u32 *)pkt - 2, 0x14, 0);
}

/* Link empty packets in ascending order and return the final entry. */
void *ClearOTag(GpuLink *table, int count) {
    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015D00, table, count);
    while (--count) {
        table->length = 0;
        table->next = (u32)(table + 1);
        table++;
    }
    *(u32 *)table = (u32)&D_80090D58 & 0xFFFFFF;
    return table;
}

/* Clear the reverse ordering table and link its first slot to the terminator. */
void *ClearOTagR(void *table, int count) {
    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015D18, table, count);
    D_80090C94->clearTable(table, count);
    *(u32 *)table = (u32)&D_80090D58 & 0xFFFFFF;
    return table;
}

/* Wait for the GPU and submit the command words following the packet tag. */
void DrawPrim(u32 *packet) {
    int length = ((u8 *)packet)[3];
    D_80090C94->sync(0);
    D_80090C94->draw(packet + 1, length);
}

/* Queue an ordering table for drawing. */
void DrawOTag(void *table) {
    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015D30, table);
    D_80090C94->queue(D_80090C94->chain, table, 0, 0);
}

typedef struct {
    u32 fields[7];
    u32 packet[16];
} GpuDrawEnv;

/* Queue the drawing environment packet and cache the complete environment. */
void *PutDrawEnv(void *env) {
    u8 *debug = D_80090C9E;
    GpuDrawEnv *d = env;

    if (*debug >= 2)
        D_80090C98(D_80015D44, env);
    SetDrawEnv2(d->packet, d);
    d->packet[0] |= 0xFFFFFF;
    D_80090C94->queue(D_80090C94->chain, d->packet, 64, 0);
    *(GpuDrawEnv *)(debug + 14) = *d;
    return d;
}

/* Prepend drawing settings to an ordering table and cache those settings. */
void DrawOTagEnv(void *table, GpuDrawEnv *d) {
    u8 *debug = D_80090C9E;

    if (*debug >= 2)
        D_80090C98(D_80015D5C, table, d);
    SetDrawEnv2(d->packet, d);
    ((GpuLink *)d->packet)->next = (u32)table;
    D_80090C94->queue(D_80090C94->chain, d->packet, 64, 0);
    *(GpuDrawEnv *)(debug + 14) = *d;
}

/* Copy the cached drawing environment. */
void *GetDrawEnv(void *dest) {
    /* Keep this fixed-size copy as a call. */
    void *(*copy)(void *, const void *, u32) = memcpy;

    copy(dest, D_80090CAC, 0x5C);
    return dest;
}

typedef struct {
    TileRect disp;
    TileRect screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} GpuDispEnv;

extern volatile GpuDispEnv D_80090D08;

/* Apply changed display start, screen range, and mode settings, then cache them. */
void *PutDispEnv(void *env) {
    GpuDispEnv *d = env;
    u32 mode = 0x08000000;
    u32 cmd;
    int x0, x1, y0, y1;
    /* Keep this fixed-size copy as a call. */
    void *(*copy)(void *, const void *, u32) = memcpy;

    if (D_80090C9E[0] >= 2)
        D_80090C98(D_80015D78, d);
    if (D_80090C9C == 1 || D_80090C9C == 2)
        cmd = ((d->disp.y & 0xFFF) << 12) | (get_dx(&d->disp) & 0xFFF) | 0x05000000;
    else
        cmd = ((d->disp.y & 0x3FF) << 10) | (d->disp.x & 0x3FF) | 0x05000000;
    D_80090C94->control(cmd);
    if (D_80090D08.screen.x != d->screen.x || D_80090D08.screen.y != d->screen.y ||
        D_80090D08.screen.w != d->screen.w || D_80090D08.screen.h != d->screen.h) {
        d->pad0 = GsGetWorkBase();
        x0 = d->screen.x * 10 + 0x260;
        y0 = d->screen.y + (d->pad0 ? 19 : 16);
        x1 = x0 + (d->screen.w ? d->screen.w * 10 : 0xA00);
        y1 = y0 + (d->screen.h ? d->screen.h : 0xF0);
        x0 = x0 < 500 ? 500 : x0 > 3290 ? 3290 : x0;
        x1 = x1 < x0 + 80 ? x0 + 80 : x1 > 3290 ? 3290 : x1;
        y0 = y0 < 16 ? 16 : y0 > (d->pad0 ? 310 : 256) ? (d->pad0 ? 310 : 256) : y0;
        y1 = y1 < y0 + 2 ? y0 + 2 : y1 > (d->pad0 ? 312 : 258) ? (d->pad0 ? 312 : 258) : y1;
        D_80090C94->control(0x06000000 | ((x1 & 0xFFF) << 12) | (x0 & 0xFFF));
        D_80090C94->control(0x07000000 | ((y1 & 0x3FF) << 10) | (y0 & 0x3FF));
    }
    if (*(u32 *)&D_80090D08.isinter != *(u32 *)&d->isinter ||
        D_80090D08.disp.x != d->disp.x || D_80090D08.disp.y != d->disp.y ||
        D_80090D08.disp.w != d->disp.w || D_80090D08.disp.h != d->disp.h) {
        d->pad0 = GsGetWorkBase();
        if (d->pad0 == 1)
            mode |= 0x08;
        if (d->isrgb24)
            mode |= 0x10;
        if (d->isinter)
            mode |= 0x20;
        if (D_80090C9F)
            mode |= 0x80;
        if (d->disp.w <= 280)
            ;
        else if (d->disp.w <= 352)
            mode |= 0x01;
        else if (d->disp.w <= 400)
            mode |= 0x40;
        else if (d->disp.w <= 560)
            mode |= 0x02;
        else
            mode |= 0x03;
        {
            /* Keep the height-limit test materialized into one comparison result. */
            int fit = d->disp.h <= (d->pad0 ? 288 : 256);
            if (!fit)
                mode |= 0x24;
        }
        D_80090C94->control(mode);
    }
    copy((void *)&D_80090D08, d, 0x14);
    return d;
}

/* Copy the cached display environment. */
void *GetDispEnv(void *dest) {
    /* Keep this fixed-size copy as a call. */
    void *(*copy)(void *, const void *, u32) = memcpy;

    copy(dest, (const void *)&D_80090D08, 0x14);
    return dest;
}

/* Read the high bit of the driver status. */
int GetODE(void) {
    return D_80090C94->status() >> 31;
}

/* Build the texture window packet. */
void SetTexWindow(u32 *packet, TileRect *window) {
    ((u8 *)packet)[3] = 2;
    packet[1] = get_tw(window);
    packet[2] = 0;
}

/* Encode the inclusive upper and lower corners of the drawing area. */
void SetDrawArea(u32 *packet, TileRect *area) {
    ((u8 *)packet)[3] = 2;
    packet[1] = get_cs(area->x, area->y);
    packet[2] = get_ce(area->x + area->w - 1, area->y + area->h - 1);
}

/* Build the drawing offset packet. */
void SetDrawOffset(u32 *packet, s16 *xy) {
    ((u8 *)packet)[3] = 2;
    packet[1] = get_ofs(xy[0], xy[1]);
    packet[2] = 0;
}

/* Set the two flags of the priority command. */
void SetPriority(u32 *packet, int check, int set) {
    u32 command;

    ((u8 *)packet)[3] = 2;
    command = check ? 0xE6000002 : 0xE6000000;
    if (set)
        command |= 1;
    packet[1] = command;
    packet[2] = 0;
}

/* Build a combined drawing mode and texture window packet. */
void SetDrawMode(void *packet, int draw, int dither, int page, void *window) {
    ((u8 *)packet)[3] = 2;
    ((u32 *)packet)[1] = get_mode(draw, dither, page);
    ((u32 *)packet)[2] = get_tw(window);
}

typedef struct {
    TileRect clip;
    s16 x, y;
    TileRect window;
    u16 page;
    u8 dither, draw, clear, r, g, b;
} DrawSettings;

/* Build the environment commands and an optional background tile. */
void SetDrawEnv(void *packet, void *env) {
    DrawSettings *d = env;
    u32 *p = packet;
    TileRect r;
    int n;

    p[1] = get_cs(d->clip.x, d->clip.y);
    p[2] = get_ce(d->clip.w + d->clip.x - 1, d->clip.y + d->clip.h - 1);
    p[3] = get_ofs(d->x, d->y);
    p[4] = get_mode(d->draw, d->dither, d->page);
    p[5] = get_tw(&d->window);
    p[6] = 0xE6000000;
    n = 7;
    if (d->clear) {
        r.x = d->clip.x;
        r.y = d->clip.y;
        r.w = d->clip.w;
        r.h = d->clip.h;
        r.w = r.w < 0 ? 0 : r.w > D_80090CA0 - 1 ? D_80090CA0 - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > D_80090CA2 - 1 ? D_80090CA2 - 1 : r.h;
        r.x -= d->x;
        r.y -= d->y;
        p[n++] = 0x60000000 | (d->b << 16) | (d->g << 8) | d->r;
        p[n++] = ((u32 *)&r)[0];
        p[n++] = ((u32 *)&r)[1];
        r.x += d->x;
        r.y += d->y;
    }
    ((u8 *)p)[3] = n - 1;
}

/* Build the environment commands and an optional aligned fill or background tile. */
void SetDrawEnv2(void *packet, void *env) {
    DrawSettings *d = env;
    u32 *p = packet;
    TileRect r;
    int n;

    p[1] = get_cs(d->clip.x, d->clip.y);
    p[2] = get_ce(d->clip.w + d->clip.x - 1, d->clip.y + d->clip.h - 1);
    p[3] = get_ofs(d->x, d->y);
    p[4] = get_mode(d->draw, d->dither, d->page);
    p[5] = get_tw(&d->window);
    p[6] = 0xE6000000;
    n = 7;
    if (d->clear) {
        r.x = d->clip.x;
        r.y = d->clip.y;
        r.w = d->clip.w;
        r.h = d->clip.h;
        r.w = r.w < 0 ? 0 : r.w > D_80090CA0 - 1 ? D_80090CA0 - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > D_80090CA2 - 1 ? D_80090CA2 - 1 : r.h;
        if ((r.x & 63) || (r.w & 63)) {
            r.x -= d->x;
            r.y -= d->y;
            p[n++] = 0x60000000 | (d->b << 16) | (d->g << 8) | d->r;
            p[n++] = ((u32 *)&r)[0];
            p[n++] = ((u32 *)&r)[1];
            r.x += d->x;
            r.y += d->y;
        } else {
            p[n++] = 0x02000000 | (d->b << 16) | (d->g << 8) | d->r;
            p[n++] = ((u32 *)&r)[0];
            p[n++] = ((u32 *)&r)[1];
        }
    }
    ((u8 *)p)[3] = n - 1;
}

/* Pack the page and drawing flags using the active GPU format. */
u32 get_mode(int draw, int dither, u16 page) {
    if (D_80090C9C == 1 || D_80090C9C == 2)
        return (dither ? 0xE1000800 : 0xE1000000) | (draw ? 0x1000 : 0) | (page & 0x27FF);
    return (dither ? 0xE1000200 : 0xE1000000) | (draw ? 0x400 : 0) | (page & 0x9FF);
}

/* Clamp and encode the drawing area's first corner. */
u32 get_cs(s16 x, s16 y) {
    x = x < 0 ? 0 : x > D_80090CA0 - 1 ? D_80090CA0 - 1 : x;
    y = y < 0 ? 0 : y > D_80090CA2 - 1 ? D_80090CA2 - 1 : y;
    if (D_80090C9C == 1 || D_80090C9C == 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Clamp and encode the drawing area's last corner. */
u32 get_ce(s16 x, s16 y) {
    x = x < 0 ? 0 : x > D_80090CA0 - 1 ? D_80090CA0 - 1 : x;
    y = y < 0 ? 0 : y > D_80090CA2 - 1 ? D_80090CA2 - 1 : y;
    if (D_80090C9C == 1 || D_80090C9C == 2)
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Encode the drawing offset in 11 or 12 bits per coordinate. */
u32 get_ofs(int x, int y) {
    if (D_80090C9C == 1 || D_80090C9C == 2)
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

/* Encode a texture window in eight-pixel units. */
u32 get_tw(TileRect *r) {
    int fields[4];

    if (r) {
        fields[0] = (r->x & 255) >> 3;
        fields[2] = (-r->w & 255) >> 3;
        fields[1] = (r->y & 255) >> 3;
        fields[3] = (-r->h & 255) >> 3;
        return 0xE2000000 | (fields[1] << 15) | (fields[0] << 10) | (fields[3] << 5) | fields[2];
    }
    return 0;
}

/* Compute the horizontal display start adjusted for GPU type and reversal. */
int get_dx(TileRect *r) {
    switch (D_80090C9C) {
    case 1:
        return D_80090C9F ? 1024 - r->x - r->w : r->x;
    case 2:
        return D_80090C9F ? 1024 - r->x - r->w / 2 : r->x / 2;
    default:
        return r->x;
    }
}

/* Read the GPU status register. */
u32 _status(void) {
    return *D_80090D70;
}

/* Clear an ordering table using reverse DMA and report a timeout as -1. */
int _otc(u32 *table, int count) {
    *D_80090D8C |= 0x08000000;
    *D_80090D88 = 0;
    *D_80090D80 = (u32)&table[count - 1];
    *D_80090D84 = count;
    *D_80090D88 = 0x11000002;
    set_alarm();
    while (*D_80090D88 & 0x01000000) {
        if (get_alarm())
            return -1;
    }
    return count;
}

extern u32 D_8009B148[], D_8009B16C[];
void _cwc(void *chain);
u32 _param(u32 index);

/* Clear an aligned rectangle directly or draw a tile and restore the drawing area. */
int _clr(TileRect *r, u32 color) {
    r->w = r->w < 0 ? 0 : r->w > D_80090CA0 - 1 ? D_80090CA0 - 1 : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80090CA2 - 1 ? D_80090CA2 - 1 : r->h;
    if ((r->x & 63) || (r->w & 63)) {
        D_8009B148[0] = 0x08000000 | ((u32)D_8009B16C & 0xFFFFFF);
        D_8009B148[1] = 0xE3000000;
        D_8009B148[2] = 0xE4FFFFFF;
        D_8009B148[3] = 0xE5000000;
        D_8009B148[4] = 0xE6000000;
        D_8009B148[5] = 0xE1000000 | (*D_80090D70 & 0x7FF) | ((color >> 31) << 10);
        D_8009B148[6] = 0x60000000 | (color & 0xFFFFFF);
        D_8009B148[7] = ((u32 *)r)[0];
        D_8009B148[8] = ((u32 *)r)[1];
        D_8009B16C[0] = 0x03FFFFFF;
        D_8009B16C[1] = _param(3) | 0xE3000000;
        D_8009B16C[2] = _param(4) | 0xE4000000;
        D_8009B16C[3] = _param(5) | 0xE5000000;
    } else {
        D_8009B148[0] = 0x05FFFFFF;
        D_8009B148[1] = 0xE6000000;
        D_8009B148[2] = 0xE1000000 | (*D_80090D70 & 0x7FF) | ((color >> 31) << 10);
        D_8009B148[3] = 0x02000000 | (color & 0xFFFFFF);
        D_8009B148[4] = ((u32 *)r)[0];
        D_8009B148[5] = ((u32 *)r)[1];
    }
    _cwc(D_8009B148);
    return 0;
}

/* Upload the leading words directly and start DMA for the full blocks. */
int _dws(TileRect *r, u32 *data) {
    int words, blocks, extra, count;
    /* The retail upload retains the command selection with this flag cleared. */
    int alternate = 0;

    set_alarm();
    r->w = r->w < 0 ? 0 : r->w > D_80090CA0 ? D_80090CA0 : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80090CA2 ? D_80090CA2 : r->h;
    words = (r->w * r->h + 1) / 2;
    if (words <= 0)
        return -1;
    /* Keep the block count separate while the loop counter becomes the remainder. */
    extra = words >> 4;
    count = extra;
    extra = words - (count << 4);
    blocks = count;
    while (!(*D_80090D70 & 0x04000000)) {
        if (get_alarm())
            return -1;
    }
    *D_80090D70 = 0x04000000;
    *D_80090D6C = 0x01000000;
    *D_80090D6C = alternate ? 0xB0000000 : 0xA0000000;
    *D_80090D6C = ((u32 *)r)[0];
    *D_80090D6C = ((u32 *)r)[1];
    while (extra--)
        *D_80090D6C = *data++;
    if (blocks) {
        *D_80090D70 = 0x04000002;
        *D_80090D74 = (u32)data;
        *D_80090D78 = (blocks << 16) | 16;
        *D_80090D7C = 0x01000201;
    }
    return 0;
}

/* Read the leading words directly and start DMA for the full blocks. */
int _drs(TileRect *r, u32 *data) {
    int words, blocks, extra, count;

    set_alarm();
    r->w = r->w < 0 ? 0 : r->w > D_80090CA0 ? D_80090CA0 : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80090CA2 ? D_80090CA2 : r->h;
    words = (r->w * r->h + 1) / 2;
    if (words <= 0)
        return -1;
    /* Keep the block count separate while the loop counter becomes the remainder. */
    extra = words >> 4;
    count = extra;
    extra = words - (count << 4);
    blocks = count;
    while (!(*D_80090D70 & 0x04000000)) {
        if (get_alarm())
            return -1;
    }
    *D_80090D70 = 0x04000000;
    *D_80090D6C = 0x01000000;
    *D_80090D6C = 0xC0000000;
    *D_80090D6C = ((u32 *)r)[0];
    *D_80090D6C = ((u32 *)r)[1];
    while (!(*D_80090D70 & 0x08000000)) {
        if (get_alarm())
            return -1;
    }
    while (extra--)
        *data++ = *D_80090D6C;
    if (blocks) {
        *D_80090D70 = 0x04000003;
        *D_80090D74 = (u32)data;
        *D_80090D78 = (blocks << 16) | 16;
        *D_80090D7C = 0x01000200;
    }
    return 0;
}

/* Send a control command and cache its low byte by command number. */
void _ctl(u32 command) {
    *D_80090D70 = command;
    D_8009B18C[command >> 24] = command;
}

/* Return the cached control byte. */
int _getctl(int index) {
    return D_8009B18C[index];
}

/* Disable GPU DMA and send command words directly. */
int _cwb(u32 *words, int count) {
    *D_80090D70 = 0x04000000;
    while (count--)
        *D_80090D6C = *words++;
    return 0;
}

/* Start linked-list DMA at the supplied command chain. */
void _cwc(void *chain) {
    *D_80090D70 = 0x04000002;
    *D_80090D74 = (u32)chain;
    *D_80090D78 = 0;
    *D_80090D7C = 0x01000401;
}

/* Request a GPU parameter and return the low 24 bits of the response. */
u32 _param(u32 index) {
    *D_80090D70 = 0x10000000 | index;
    return *D_80090D6C & 0xFFFFFF;
}

/* Queue a command with no copied argument data. */
int _addque(GpuCommand command, void *arg, u32 value) {
    return _addque2(command, arg, 0, value);
}

/* Execute immediately when unqueued and idle, or append to the GPU command queue. */
int _addque2(GpuCommand func, void *arg, int size, u32 value) {
    int i;

    set_alarm();
    while (((D_80090DA0 + 1) & 63) == D_80090DA4) {
        if (get_alarm())
            return -1;
        _exeque();
    }
    D_80090DA8 = SetIntrMask(0);
    D_80090CA4 = 1;
    if (!D_80090C9D || (D_80090DA0 == D_80090DA4 && !(*D_80090D7C & 0x01000000) && !D_80090CA8)) {
        do {
        } while (!(*D_80090D70 & 0x04000000));
        func(arg, value);
        D_80090D90.func = func;
        D_80090D90.arg = arg;
        D_80090D90.value = value;
        SetIntrMask(D_80090DA8);
        return 0;
    }
    DMACallback(2, (DataCallback)_exeque);
    if (size) {
        for (i = 0; i < size / 4; i++)
            D_8009FD88[D_80090DA0].data[i] = ((u32 *)arg)[i];
        D_8009FD88[D_80090DA0].arg = (void *)D_8009FD88[D_80090DA0].data;
    } else {
        D_8009FD88[D_80090DA0].arg = arg;
    }
    D_8009FD88[D_80090DA0].value = value;
    D_8009FD88[D_80090DA0].func = func;
    D_80090DA0 = (D_80090DA0 + 1) & 63;
    SetIntrMask(D_80090DA8);
    _exeque();
    return (D_80090DA0 - D_80090DA4) & 63;
}

/* Drain queued GPU commands while DMA is idle and fire the draw callback when empty. */
int _exeque(void) {
    if (*D_80090D7C & 0x01000000)
        return 1;
    D_80090DAC = SetIntrMask(0);
    while (D_80090DA0 != D_80090DA4 && !(*D_80090D7C & 0x01000000)) {
        if (((D_80090DA4 + 1) & 63) == D_80090DA0 && !D_80090CA8)
            DMACallback(2, 0);
        while (!(*D_80090D70 & 0x04000000))
            ;
        D_8009FD88[D_80090DA4].func(D_8009FD88[D_80090DA4].arg, D_8009FD88[D_80090DA4].value);
        D_80090D90.func = D_8009FD88[D_80090DA4].func;
        D_80090D90.arg = D_8009FD88[D_80090DA4].arg;
        D_80090D90.value = D_8009FD88[D_80090DA4].value;
        D_80090DA4 = (D_80090DA4 + 1) & 63;
    }
    SetIntrMask(D_80090DAC);
    if (D_80090DA0 == D_80090DA4 && !(*D_80090D7C & 0x01000000)) {
        /* Keep the pending flag address in a register and clear it before the call. */
        volatile int *pending = &D_80090CA4;
        if (*pending && D_80090CA8) {
            *pending = 0;
            D_80090CA8();
        }
    }
    return (D_80090DA0 - D_80090DA4) & 63;
}

/* Reset the command queue and DMA channel, probing the GPU in mode zero. */
int _reset(int mode) {
    D_80090DB0 = SetIntrMask(0);
    D_80090DA0 = D_80090DA4 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_80090D7C = 0x401;
        *D_80090D8C |= 0x800;
        *D_80090D70 = 0;
        func_800616FC(D_8009B18C, 0, 256);
        func_800616FC((u8 *)D_8009FD88, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_80090D7C = 0x401;
        *D_80090D8C |= 0x800;
        *D_80090D70 = 0x02000000;
        *D_80090D70 = 0x01000000;
        break;
    }
    SetIntrMask(D_80090DB0);
    if (!(mode & 7))
        return _version(mode);
    return 0;
}

/* Wait for queued commands and GPU readiness, or poll the outstanding count. */
int _sync(int mode) {
    int count;

    if (!mode) {
        set_alarm();
        while (D_80090DA0 != D_80090DA4) {
            _exeque();
            if (get_alarm())
                return -1;
        }
        while ((*D_80090D7C & 0x01000000) || !(*D_80090D70 & 0x04000000)) {
            if (get_alarm())
                return -1;
        }
        return 0;
    }
    count = (D_80090DA0 - D_80090DA4) & 63;
    if (count)
        _exeque();
    if ((*D_80090D7C & 0x01000000) || !(*D_80090D70 & 0x04000000))
        return count ? count : 1;
    return count;
}

/* Start a 240-frame timeout and reset its counter. */
void set_alarm(void) {
    D_80090DB4 = VSync(-1) + 240;
    D_80090DB8 = 0;
}

/* Report a timeout, discard queued work and reset command processing. */
int get_alarm(void) {
    if (VSync(-1) > D_80090DB4 || D_80090DB8++ > 0xF0000) {
        (void)*D_80090D70;
        printf(D_80015D90, (D_80090DA0 - D_80090DA4) & 63,
               *D_80090D70, *D_80090D7C, *D_80090D74);
        printf(D_80015DC4, D_80090D90.func, D_80090D90.arg, D_80090D90.value);
        D_80090DB0 = SetIntrMask(0);
        D_80090DA0 = D_80090DA4 = 0;
        *D_80090D7C = 0x401;
        *D_80090D8C |= 0x800;
        *D_80090D70 = 0x02000000;
        *D_80090D70 = 0x01000000;
        SetIntrMask(D_80090DB0);
        return -1;
    }
    return 0;
}

/* Select a driver version from the GPU information and draw-mode probes. */
int _version(int flags) {
    *D_80090D70 = 0x10000007;
    if ((*D_80090D6C & 0xFFFFFF) != 2) {
        *D_80090D6C = 0xE1001000 | (*D_80090D70 & 0x3FFF);
        (void)*D_80090D6C;
        if (!(*D_80090D70 & 0x1000))
            return 0;
        if (!(flags & 8))
            return 1;
        *D_80090D70 = 0x20000504;
        return 2;
    }
    if (!(flags & 8))
        return 3;
    *D_80090D70 = 0x09000001;
    return 4;
}

/* Fill the requested number of bytes. */
void func_800616FC(u8 *out, int value, u32 count) {
    while (count--)
        *out++ = value;
}
