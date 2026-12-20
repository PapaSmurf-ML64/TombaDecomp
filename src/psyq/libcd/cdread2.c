#include "common.h"

extern u32 D_8009BC7C;
void func_80066D80(void);
void StCdInterrupt(void);
void StCdInterrupt2(u8 status, u8 *result);

/* Send the mode byte, optionally install stream callbacks and begin reading. */
s32 CdRead2(s32 mode) {
    u8 param = mode;

    CdControl(0xE, &param, 0);
    if (mode & 0x100) {
        if (mode & 0x20) {
            D_8009BC7C = 0;
        } else {
            D_8009BC7C = 1;
        }
        CdDataCallback(func_80066D80);
        CdReadyCallback(StCdInterrupt2);
    }
    return CdControl(0x1B, 0, 0);
}

/* Forward the CD ready notification to the stream handler. */
void StCdInterrupt2(u8 status, u8 *result) {
    StCdInterrupt();
}
