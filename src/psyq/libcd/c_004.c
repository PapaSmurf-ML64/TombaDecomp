#include "common.h"

typedef struct {
    u8 minute, second, sector, unk3;
} CdPosition;

extern CdPosition D_8009B2D0;
extern s32 D_8009B2D4;

u8 *CdIntToPos(s32 sector, u8 *pos);

/* Mark the frame ready, save its location and advance the write index. */
void func_80066D80(void) {
    u32 *header = D_800A326C + D_800A15D0 * 8;

    *(u16 *)header = 2;
    D_8009B2D0 = *(CdPosition *)&header[7];
    D_8009B2D4 = header[2];
    D_800A15D0 = D_800A15CC;
    if (D_8009C85C) {
        D_8009C85C();
    }
    D_8009CA08 = 0;
}

/* Return the saved frame number and the following sector's location when available. */
s32 StGetBackloc(u8 *pos) {
    s32 result;

    if (!D_8009BC7C) {
        CdIntToPos(CdPosToInt((u8 *)&D_8009B2D0) + 1, pos);
        result = D_8009B2D4;
    } else {
        result = -1;
    }
    return result;
}
