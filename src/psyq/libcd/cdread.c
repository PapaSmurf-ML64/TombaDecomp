#include "common.h"

extern ReadyCallback D_80096300;
/* The read interrupt and the polling path both use the saved callbacks and transfer state. */
extern ReadyCallback volatile D_80096328, D_8009632C;
extern u8 D_8001618C[], D_800161A4[], D_800161BC[];
extern volatile struct {
    s32 sectors;
    u32 *buffer;
    u32 *dest;
    s32 mode;
    s32 words;
    s32 remaining;
    s32 last;
    s32 start;
    s32 sector;
} D_80096304;

s32 CdStatus(void);
s32 CdMode(void);
u8 *CdLastPos(void);
s32 CdGetSector(void *dest, s32 words);
s32 CdReady(s32 mode, void *result);
void CdFlush(void);
s32 cd_read_retry(s32 retry);

/* Receive one sector and restore the previous callbacks on completion or timeout. */
void cb_read(u8 status, u8 *result) {
    u8 header[12];

    if (status == 1) {
        if (D_80096304.remaining > 0) {
            if (D_80096304.words == 512) {
                CdGetSector(header, 3);
                if (CdPosToInt(header) != D_80096304.sector) {
                    puts(D_8001618C);
                    D_80096304.remaining = -1;
                }
            }
            CdGetSector(D_80096304.dest, D_80096304.words);
            D_80096304.dest += D_80096304.words;
            D_80096304.remaining--;
            D_80096304.sector++;
        }
    } else {
        D_80096304.remaining = -1;
    }
    D_80096304.last = VSync(-1);
    if (D_80096304.remaining < 0) {
        cd_read_retry(1);
    }
    if (VSync(-1) > D_80096304.start + 1200) {
        D_80096304.remaining = -1;
    }
    if (D_80096304.remaining == 0 || VSync(-1) > D_80096304.start + 1200) {
        CdSyncCallback(D_80096328);
        CdReadyCallback(D_8009632C);
        CdControl(9, 0, 0);
        if (D_80096300) {
            D_80096300(D_80096304.remaining == 0 ? 2 : 5, result);
        }
    }
}

/* Start or retry the read, resetting the destination and the sector counter. */
s32 cd_read_retry(s32 retry) {
    u8 mode;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if (!(VSync(-1) & 63)) {
            puts(D_800161A4);
        }
        CdControlF(1, 0);
        D_80096304.start = VSync(-1);
        D_80096304.remaining = -1;
        return D_80096304.remaining;
    }
    if (retry) {
        puts(D_800161BC);
        CdControl(9, 0, 0);
        if (!CdControl(2, CdLastPos(), 0)) {
            D_80096304.remaining = -1;
            return D_80096304.remaining;
        }
    }
    CdFlush();
    mode = D_80096304.mode;
    if (mode != CdMode() || retry) {
        if (!CdControl(14, &mode, 0)) {
            D_80096304.remaining = -1;
            return D_80096304.remaining;
        }
    }
    D_80096304.sector = CdPosToInt(CdLastPos());
    CdReadyCallback(cb_read);
    D_80096304.dest = D_80096304.buffer;
    CdControlF(6, 0);
    D_80096304.remaining = D_80096304.sectors;
    D_80096304.last = VSync(-1);
    return D_80096304.remaining;
}

/* Stop the read and restore the previous callbacks. */
void CdReadBreak(void) {
    D_80096304.remaining = 0;
    CdSyncCallback(D_80096328);
    CdReadyCallback(D_8009632C);
    CdControl(9, 0, 0);
}

/* Configure the sector transfer and start reading. */
s32 CdRead(s32 sectors, void *buffer, s32 mode) {
    D_80096304.mode = mode;
    switch (D_80096304.mode & 0x30) {
    case 0:
        D_80096304.words = 512;
        break;
    case 0x20:
        D_80096304.words = 585;
        break;
    default:
        D_80096304.words = 582;
        break;
    }
    D_80096304.mode |= 0x20;
    D_80096304.buffer = buffer;
    D_80096304.sectors = sectors;
    D_80096328 = CdSyncCallback(0);
    D_8009632C = CdReadyCallback(0);
    D_80096304.start = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return cd_read_retry(0) > 0;
}

/* Poll or wait for completion and retry stalled transfers. */
s32 CdReadSync(s32 mode, void *result) {
    s32 remaining;

    do {
        if (VSync(-1) > D_80096304.start + 1200) {
            remaining = -1;
        } else if (D_80096304.remaining < 0 || VSync(-1) > D_80096304.last + 60) {
            cd_read_retry(1);
            remaining = D_80096304.sectors;
        } else {
            remaining = D_80096304.remaining;
        }
    } while (!mode && remaining > 0);
    CdReady(1, result);
    return remaining;
}

/* Replace the read callback and return its predecessor. */
ReadyCallback CdReadCallback(ReadyCallback callback) {
    ReadyCallback old = D_80096300;

    D_80096300 = callback;
    return old;
}
