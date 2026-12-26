#include "common.h"
#include "dspsub2.h"

/* Memory card event handles (software and hardware sets). */
extern s32 g_CardHwEvEnd, g_CardHwEvError, g_CardHwEvTimeout, g_CardHwEvNew;
extern s32 g_CardSwEvEnd, g_CardSwEvError, g_CardSwEvTimeout, g_CardSwEvNew;
extern s32 TestEvent(s32 ev);
extern s32 open(char *name, s32 mode);
extern s32 lseek(s32 fd, s32 off, s32 whence);
extern s32 read(s32 fd, void *buf, s32 n);
extern s32 write(s32 fd, void *buf, s32 n);
extern s32 close(s32 fd);

s32 _card_info(s32 channel);
s32 _card_clear(s32 channel);
s32 _card_load(s32 channel);
s32 dspsub2_CardOpenEvents(void);
s32 dspsub2_CardWaitEvent(void);
void dspsub2_CardClearEvents(void);
void dspsub2_CardClearSwEvents(void);

/* Poll the selected card and load it if the saved status needs refreshing. */
s32 dspsub2_CardPoll(CardState *card, s32 slot) {
    s32 channel = slot ? 16 : 0;

    _card_info(channel);
    switch (dspsub2_CardOpenEvents()) {
    case 0:
        if (card->status > 0) {
            return 0;
        }
        if (card->status == -1) {
            return 1;
        }
        break;
    case 3:
        if (card->status == -1) {
            return 1;
        }
        dspsub2_CardClearSwEvents();
        _card_clear(channel);
        dspsub2_CardWaitEvent();
        break;
    case 2:
        card->status = 0;
        return -1;
    case 1:
    default:
        card->status = 0;
        return -2;
    }
    dspsub2_CardClearEvents();
    _card_load(channel);
    switch (dspsub2_CardOpenEvents()) {
    case 0:
#ifndef VERSION_JP
        card->lastPoll = -2;
#endif
        card->status = 1;
        return 0;
    case 2:
        card->status = 0;
        return -1;
    case 3:
        card->status = -1;
        return 1;
    case 1:
    default:
#ifndef VERSION_JP
        card->lastPoll = -2;
#endif
        card->status = 0;
        return -2;
    }
}

typedef struct {
    char name[20];
    s32 attr, size;
    u8 tail[12];
} CardEntry;

extern char *dspsub2_cardDevPrefixes[], *dspsub2_cardSlotSuffixes[];
extern char dspsub2_cardScanPattern[], dspsub2_cardWildcardSuffix[], dspsub2_cardSavePrefix[];
#ifdef VERSION_JP
extern char dspsub2_jpCardAltPrefix[];
#elif defined(VERSION_EU)
extern s16 sp_CardSlotIdx;
extern char *dspsub2_euCardScanPrefixes[];
#endif
extern u16 dspsub2_cardReadBuf[], dspsub2_readAreaId;
extern u8 dspsub2_readEventsCleared, dspsub2_readLives;
extern s32 dspsub2_readScore, dspsub2_readPlayFrames;
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strncat(char *, const char *, s32);
char *strncpy(char *, const char *, s32);
char *strstr(const char *, const char *);
CardEntry *func_8005B4CC(char *, CardEntry *);
CardEntry *nextfile(CardEntry *);
s32 dspsub2_CardReadFile(char *, void *, s32, s32);

/* Scan card files, collect save summaries and assign unused save numbers. */
s32 dspsub2_CardScanFiles(CardState *card, s32 channel) {
    struct {
        CardEntry entry;
        s16 used[15];
    } scan;
    s32 block = 0;
    s32 bytes = 0;
    s32 i, j;
    CardSummary *summary;

    card->saves = 0;
    for (i = 0; i < 15; i++) {
        card->slots[i] = 255;
#ifdef VERSION_JP
        dspsub2_cardSlotSummaries[0][i].slot = -1;
#else
        dspsub2_cardSlotSummaries[channel][i].slot = -1;
#endif
        scan.used[i] = 0;
    }
    strcpy(dspsub2_cardScanPattern, dspsub2_cardDevPrefixes[channel]);
    strcat(dspsub2_cardScanPattern, dspsub2_cardWildcardSuffix);
    if (func_8005B4CC(dspsub2_cardScanPattern, &scan.entry) == &scan.entry) {
        do {
#ifdef VERSION_JP
            if (strstr(scan.entry.name, dspsub2_cardSavePrefix) || strstr(scan.entry.name, dspsub2_jpCardAltPrefix)) {
#elif defined(VERSION_EU)
            if (strstr(scan.entry.name, dspsub2_euCardScanPrefixes[sp_CardSlotIdx])) {
#else
            if (strstr(scan.entry.name, dspsub2_cardSavePrefix)) {
#endif
                strcpy(dspsub2_cardScanPattern, dspsub2_cardDevPrefixes[channel]);
                strncat(dspsub2_cardScanPattern, scan.entry.name, 20);
                card->slots[block] = 1;
                strncpy(card->names[block], scan.entry.name, 20);
                dspsub2_CardReadFile(dspsub2_cardScanPattern, dspsub2_cardReadBuf, 512, 128);
#ifdef VERSION_JP
                summary = &dspsub2_cardSlotSummaries[0][block];
#else
                summary = &dspsub2_cardSlotSummaries[channel][block];
#endif
                /* Scalar stores keep the reads interleaved with the summary writes. */
                *(s16 *)((u8 *)summary + 2) = dspsub2_cardReadBuf[0];
                *(s16 *)((u8 *)summary + 4) = dspsub2_readAreaId;
                *(s16 *)((u8 *)summary + 18) = dspsub2_readEventsCleared;
                *(s32 *)((u8 *)summary + 8) = dspsub2_readScore;
                *(s16 *)((u8 *)summary + 6) = dspsub2_readLives;
                *(s32 *)((u8 *)summary + 12) = dspsub2_readPlayFrames;
                for (i = 0; i < 15; i++) {
                    if (strstr(dspsub2_cardScanPattern, dspsub2_cardSlotSuffixes[i])) {
                        card->slots[block] = i;
                        summary->slot = i;
                        scan.used[i] = 1;
                        break;
                    }
                }
                card->saves++;
            } else {
                for (i = 0; i < scan.entry.size / 8192; i++) {
                    card->slots[block + i] = 255;
#ifdef VERSION_JP
                    dspsub2_cardSlotSummaries[0][block + i].slot = -2;
#else
                    dspsub2_cardSlotSummaries[channel][block + i].slot = -2;
#endif
                }
            }
            bytes += scan.entry.size;
            block += scan.entry.size / 8192;
        } while (nextfile(&scan.entry) == &scan.entry);
    }
    card->blocks = bytes / 8192;
    /* The outer check keeps the initial block count separate from the loop index. */
    if (card->blocks < 15) {
        for (i = card->blocks; i < 15; i++) {
#ifdef VERSION_JP
            summary = &dspsub2_cardSlotSummaries[0][i];
#else
            summary = &dspsub2_cardSlotSummaries[channel][i];
#endif
            summary->stage = -1;
            for (j = 0; j < 15; j++) {
                if (!scan.used[j]) {
                    card->slots[i] = j;
                    summary->slot = j;
                    scan.used[j] = 1;
                    break;
                }
            }
        }
    }
    return block;
}

/* Reads `size` bytes at `offset` of a memory card file, 3 attempts.
   Returns 0 on success, -1 on failure. */
s32 dspsub2_CardReadFile(char *name, void *buf, s32 offset, s32 size) {
    s32 tries;
    s32 fd;

    for (tries = 3; tries > 0; tries--) {
        fd = open(name, 1);
        if (fd != -1) {
            if (lseek(fd, offset, 0) != -1 && read(fd, buf, size) != -1) {
                close(fd);
                return 0;
            }
            close(fd);
        }
    }
    return -1;
}

/* Try creating or writing a memory card file up to three times. */
s32 dspsub2_CardWriteFile(char *name, void *buf, s32 size, s32 blocks) {
    /* Keep the block count intact so GCC builds the mode on each retry. */
    register s32 count asm("s6") = blocks;
    s32 tries;
    s32 fd;
    s32 failed;

    for (tries = 3; tries > 0; tries--) {
        /* Keep the comparison constant local to the create attempt. */
        register s32 error asm("v0");

        fd = open(name, (count << 16) | 0x200);
        failed = fd;
        error = -1;
        if (fd == error) {
            fd = open(name, 2);
            if (fd == failed) {
                continue;
            }
            if (write(fd, buf, size) != failed) {
                close(fd);
                return 0;
            }
        }
        close(fd);
    }
    return -1;
}

/* Waits for one of the four card events; returns 0 = done, 1 = error,
   2 = timeout, 3 = new card (probably). */
s32 dspsub2_CardOpenEvents(void) {
    while (1) {
        if (TestEvent(g_CardSwEvEnd) == 1) {
            return 0;
        }
        if (TestEvent(g_CardSwEvError) == 1) {
            return 1;
        }
        if (TestEvent(g_CardSwEvTimeout) == 1) {
            return 2;
        }
        if (TestEvent(g_CardSwEvNew) == 1) {
            return 3;
        }
    }
}

/* Waits for one of the four card events; returns 0 = done, 1 = error,
   2 = timeout, 3 = new card (probably). */
s32 dspsub2_CardWaitEvent(void) {
    while (1) {
        if (TestEvent(g_CardHwEvEnd) == 1) {
            return 0;
        }
        if (TestEvent(g_CardHwEvError) == 1) {
            return 1;
        }
        if (TestEvent(g_CardHwEvTimeout) == 1) {
            return 2;
        }
        if (TestEvent(g_CardHwEvNew) == 1) {
            return 3;
        }
    }
}

/* Clears the four hardware card events. */
void dspsub2_CardClearEvents(void) {
    TestEvent(g_CardSwEvEnd);
    TestEvent(g_CardSwEvError);
    TestEvent(g_CardSwEvTimeout);
    TestEvent(g_CardSwEvNew);
}

/* Clear the four software card events. */
void dspsub2_CardClearSwEvents(void) {
    TestEvent(g_CardHwEvEnd);
    TestEvent(g_CardHwEvError);
    TestEvent(g_CardHwEvTimeout);
    TestEvent(g_CardHwEvNew);
}

extern s32 CloseEvent(s32 ev);

/* Close both card event sets in a single critical section. */
void dspsub2_CardCloseEvents(void) {
    EnterCriticalSection();
    CloseEvent(g_CardSwEvEnd);
    CloseEvent(g_CardSwEvError);
    CloseEvent(g_CardSwEvTimeout);
    CloseEvent(g_CardSwEvNew);
    CloseEvent(g_CardHwEvEnd);
    CloseEvent(g_CardHwEvError);
    CloseEvent(g_CardHwEvTimeout);
    CloseEvent(g_CardHwEvNew);
    ExitCriticalSection();
}
