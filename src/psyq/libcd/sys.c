#include "common.h"

extern u8 D_80095FFC, D_8009600C, D_8009600D, D_80096008[];
extern s32 D_80095FF8, D_80095F64[];
extern char *D_80096010[], *D_80096090[], D_80015F2C[];
extern ReadyCallback D_80095FEC, D_80095FF0;

void CD_initintr(void);
s32 CD_init(void);
s32 CD_initvol(void);
void CD_flush(void);
s32 CD_sync(s32 mode, void *result);
s32 CD_ready(s32 mode, void *result);
s32 CD_cw(u8 command, void *param, void *result, s32 mode);
void CD_vol(void *mix);
s32 CD_getsector(void *dest, s32 words);
s32 CD_datasync(s32 mode);

/* Return the last drive status byte. */
s32 CdStatus(void) {
    return D_80095FFC;
}

/* Return the current read mode. */
s32 CdMode(void) {
    return D_8009600C;
}

/* Return the last command. */
s32 CdLastCom(void) {
    return D_8009600D;
}

/* Return the last recorded disc position. */
u8 *CdLastPos(void) {
    return D_80096008;
}

/* Reinstall the interrupts or initialize the drive and optionally the volume. */
s32 CdReset(s32 mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init()) {
        return 0;
    }
    if (mode == 1 && CD_initvol()) {
        return 0;
    }
    return 1;
}

/* Flush the drive response state. */
void CdFlush(void) {
    CD_flush();
}

/* Swap the debug level. */
s32 CdSetDebug(s32 level) {
    s32 old = D_80095FF8;

    D_80095FF8 = level;
    return old;
}

/* Look up a command name. */
char *CdComstr(u8 command) {
    return command < 28 ? D_80096010[command] : D_80015F2C;
}

/* Look up an interrupt name. */
char *CdIntstr(u8 interrupt) {
    return interrupt < 7 ? D_80096090[interrupt] : D_80015F2C;
}

/* Check for command completion. */
s32 CdSync(s32 mode, void *result) {
    return CD_sync(mode, result);
}

/* Check whether data is ready. */
s32 CdReady(s32 mode, void *result) {
    return CD_ready(mode, result);
}

/* Exchange the command completion callback. */
ReadyCallback CdSyncCallback(ReadyCallback callback) {
    ReadyCallback old = D_80095FEC;

    D_80095FEC = callback;
    return old;
}

/* Exchange the data ready callback. */
ReadyCallback CdReadyCallback(ReadyCallback callback) {
    ReadyCallback old = D_80095FF0;

    D_80095FF0 = callback;
    return old;
}

/* Issue a drive command with up to three retries. */
static inline s32 issueCommand(u8 command, void *param, void *result, s32 fast) {
    ReadyCallback sync = D_80095FEC;
    s32 retries = 4;

    while (--retries != -1) {
        D_80095FEC = 0;
        if (command != 1 && (D_80095FFC & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param && D_80095F64[command] && CD_cw(2, param, result, 0)) {
            continue;
        }
        D_80095FEC = sync;
        if (!CD_cw(command, param, result, fast)) {
            return 0;
        }
    }
    D_80095FEC = sync;
    return -1;
}

/* Submit a command and report success. */
s32 CdControl(u8 command, void *param, void *result) {
    return issueCommand(command, param, result, 0) + 1;
}

/* Submit a command without waiting for a result. */
s32 CdControlF(u8 command, void *param) {
    return issueCommand(command, param, 0, 1) + 1;
}

/* Wait for completion after submitting the command. */
s32 CdControlB(u8 command, void *param, void *result) {
    return issueCommand(command, param, result, 0) == 0 ? CD_sync(0, result) == 2 : 0;
}

/* Update the CD audio mixer. */
s32 CdMix(void *mix) {
    CD_vol(mix);
    return 1;
}

/* Transfer sector data and report success. */
s32 CdGetSector(void *dest, s32 words) {
    return !CD_getsector(dest, words);
}

/* Exchange the CD transfer callback on DMA channel three. */
DataCallback CdDataCallback(DataCallback callback) {
    return DMACallback(3, callback);
}

/* Check the current transfer. */
s32 CdDataSync(s32 mode) {
    return CD_datasync(mode);
}

/* Convert a sector index to a packed decimal minute, second and sector. */
u8 *CdIntToPos(s32 sector, u8 *pos) {
    s32 seconds, minutes;

    sector += 150;
    seconds = sector / 75;
    minutes = seconds / 60;
    sector %= 75;
    seconds %= 60;
    pos[2] = (sector / 10) * 16 + sector % 10;
    pos[1] = (seconds / 10) * 16 + seconds % 10;
    pos[0] = (minutes / 10) * 16 + minutes % 10;
    return pos;
}

/* Decode a packed decimal location and subtract the lead-in. */
s32 CdPosToInt(u8 *pos) {
    return (((pos[0] >> 4) * 10 + (pos[0] & 15)) * 60 +
            ((pos[1] >> 4) * 10 + (pos[1] & 15))) * 75 +
           ((pos[2] >> 4) * 10 + (pos[2] & 15)) - 150;
}
