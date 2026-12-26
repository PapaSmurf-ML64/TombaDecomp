#ifndef DSPSUB_CTX_H
#define DSPSUB_CTX_H

/* Menu context (partial), shared by the dspsub and dspsub3 overlays. */
typedef struct D3Ctx {
    u8 pad0[0x10];
    s16 page;
    s16 cursorCol;      /* 0x12: cursor column / mode */
    s16 pad14;
    s16 cursorRow;      /* 0x16: cursor row */
    u8 pad18[0x1E - 0x18];
    s16 selectedIndex;
    u8 pad20[0x48 - 0x20];
    void *handlers[8];  /* 0x48: handler / data pointers */
} D3Ctx;

#endif
