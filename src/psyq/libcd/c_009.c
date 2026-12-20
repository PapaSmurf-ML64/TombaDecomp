#include "common.h"

typedef struct {
    u8 pad0[8];
    u32 frame;
    u8 padC[4];
    u16 width, height;
} MovieFrameHeader;

/* Handle a wrap marker and claim the next ready frame and its header. */
s32 StGetNext(u32 **data, MovieFrameHeader **header) {
    /* Read the status again after checking for a wrap marker. */
    volatile u16 *status;

    status = (u16 *)(D_800A326C + D_800A188C * 8);
    if (*status == 1) {
        D_800A188C = 0;
        if (D_800A302C) {
            *status = 0;
        }
        status = (u16 *)(D_800A326C + D_800A188C * 8);
    }
    if (*status != 2) {
        return 1;
    }
    *status = 4;
    *data = D_800A326C + D_800A3340 * 8 + D_800A188C * 504;
    *header = (MovieFrameHeader *)status;
    return 0;
}
