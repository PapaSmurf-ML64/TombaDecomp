#include "common.h"

/* Upload a texture, converting pixel width to words for the selected depth. */
u16 LoadTPage(void *image, int depth, int blend, int x, int y, int w, int h) {
    TileRect rect;

    rect.x = x;
    rect.y = y;
    rect.h = h;
    /* Other depths leave the width unset in the retail routine. */
    switch (depth) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, image);
    return GetTPage(depth, blend, x, y);
}

/* Upload a 256-entry palette and return its identifier. */
u16 LoadClut(void *clut, int x, int y) {
    TileRect rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

/* Upload a 16-entry palette and return its identifier. */
u16 LoadClut2(void *clut, int x, int y) {
    TileRect rect;

    rect.x = x;
    rect.y = y;
    rect.w = 16;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

typedef struct DrawDefaults {
    TileRect clip;
    s16 x, y;
    TileRect window;
    s16 page;
    u8 dither, draw, clear, red, green, blue;
} DrawDefaults;
/* Access the fields directly so env remains the return value across the mode calls. */
#define DRAW(env) ((DrawDefaults *)(env))

/* Reset drawing offsets, texture window, page and background settings. */
void *SetDefDrawEnv(void *env, int x, int y, int w, int h) {
    int mode = GsGetWorkBase();

    DRAW(env)->clip.x = x;
    DRAW(env)->clip.y = y;
    DRAW(env)->clip.w = w;
    DRAW(env)->clip.h = h;
    DRAW(env)->window.x = 0;
    DRAW(env)->window.y = 0;
    DRAW(env)->window.w = 0;
    DRAW(env)->window.h = 0;
    DRAW(env)->red = 0;
    DRAW(env)->green = 0;
    DRAW(env)->blue = 0;
    DRAW(env)->dither = 1;
    DRAW(env)->draw = mode ? h <= 288 : h <= 256;
    DRAW(env)->x = x;
    DRAW(env)->y = y;
    if (GetGraphType() != 1)
        GetGraphType();
    DRAW(env)->page = 10;
    DRAW(env)->clear = 0;
    return env;
}

/* Set the display rectangle, clearing the screen adjustment and mode flags. */
void *SetDefDispEnv(void *env, int x, int y, int w, int h) {
    TileRect *d = env;
    u8 *flags = (u8 *)(d + 2);

    d[0].x = x;
    d[0].y = y;
    d[0].w = w;
    d[0].h = h;
    d[1].x = 0;
    d[1].y = 0;
    d[1].w = 0;
    d[1].h = 0;
    flags[1] = 0;
    flags[0] = 0;
    flags[3] = 0;
    flags[2] = 0;
    return env;
}
