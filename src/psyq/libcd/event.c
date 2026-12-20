#include "common.h"

extern char D_80015F14[];

s32 CdReset(s32 mode);
ReadyCallback CdReadCallback(ReadyCallback callback);
void DeliverEvent(u32 event, s32 spec);
void def_cbsync(u8 status, u8 *result);
void def_cbready(u8 status, u8 *result);
void def_cbread(u8 status, u8 *result);

/* Try resetting the drive up to five times and install the event callbacks. */
s32 CdInit(void) {
    s32 retries = 4;
    s32 result;

retry:
    if (CdReset(1) == 1) {
        CdSyncCallback(def_cbsync);
        CdReadyCallback(def_cbready);
        CdReadCallback(def_cbread);
        result = 1;
        goto done;
    }
    if (--retries != -1) {
        goto retry;
    }
    printf(D_80015F14);
    result = 0;
done:
    return result;
}

/* Deliver the command completion event. */
void def_cbsync(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x20);
}

/* Signal data availability to event listeners. */
void def_cbready(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x40);
}

/* Deliver the same event on read completion. */
void def_cbread(u8 status, u8 *result) {
    DeliverEvent(0xF0000003, 0x40);
}
