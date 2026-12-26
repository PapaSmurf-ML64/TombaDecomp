#include "common.h"
#ifdef VERSION_JP
#define dspsub2_cardFileCount D_800F5DAC_arr
#include "dspsub2.h"
#undef dspsub2_cardFileCount
extern s16 dspsub2_cardFileCount;
#else
#include "dspsub2.h"
#endif

char *strcpy(char *, const char *);
char *strncat(char *, const char *, s32);
char *strncpy(char *, const char *, s32);

s32 dspsub2_CardPoll(CardState *card, s32 slot);
s32 dspsub2_CardScanFiles(CardState *card, s32 channel);
s32 dspsub2_CardReadFile(char *, void *, s32, s32);
s32 dspsub2_CardWriteFile(char *name, void *buf, s32 size, s32 blocks);

typedef struct { u8 bytes[0x988]; } CardData;
extern u8 g_CardIoBuf[];
void dspsub2_BuildSaveBlock(s32 slot);
s32 dspsub2_VerifyChecksum(u8 *p, s32 n);

extern char *dspsub2_cardDevicePaths[];
extern char dspsub2_cardPathBuf[], dspsub2_cardFileNameBuf[], dspsub2_cardSaveSuffix[], dspsub2_cardSlotFmt[];
#ifdef VERSION_EU
extern s16 sp_CardSlotIdx;
extern char *dspsub2_euCardPathSuffixes[];
#endif
extern u8 g_LastSaveSlot;
s32 erase(char *);

#define CARD_INDEX(i) dspsub2_cardBlockIndices[menu->slot][i]
#define CARD_SELECTION CARD_INDEX(menu->selection)

/* Build the file list, handle selection and confirm save or load operations. */
s32 dspsub2_SaveLoadConfirm(CardMenu *menu, CardState *card) {
#ifdef VERSION_JP
    s32 i, j, n;
    s32 retries;

    switch (menu->prompt) {
    case 0:
        if (card->status == 1) {
            menu->message = 1;
            menu->timer = 3;
            menu->prompt++;
        } else {
            menu->prompt = 2;
        }
        break;
    case 1:
        if (--menu->timer == 0) {
            card->blocks = dspsub2_CardScanFiles(card, menu->slot);
            card->status = 2;
            n = 0;
            if (menu->saving) {
                for (i = 0; i < 15; i++) {
                    if ((s8)card->slots[i] >= 0) {
                        dspsub2_cardBlockIndices[0][n++] = i;
                    }
                }
            } else {
                for (i = 0; i < 15; i++) {
                    if ((s8)card->slots[i] >= 0 && dspsub2_cardSlotSummaries[0][i].stage != -1) {
                        dspsub2_cardBlockIndices[0][n++] = i;
                    }
                }
            }
            dspsub2_cardFileCount = n;
            for (i = 0; i < dspsub2_cardFileCount - 1; i++) {
                for (j = i + 1; j < dspsub2_cardFileCount; j++) {
                    if (card->slots[dspsub2_cardBlockIndices[0][i]] > card->slots[dspsub2_cardBlockIndices[0][j]]) {
                        s32 temp = dspsub2_cardBlockIndices[0][i];
                        dspsub2_cardBlockIndices[0][i] = dspsub2_cardBlockIndices[0][j];
                        dspsub2_cardBlockIndices[0][j] = temp;
                    }
                }
            }
            {
                struct { u8 x; } *last = (void *)&g_LastSaveSlot;

                if (last->x == 255) {
                    if (menu->saving) {
                        menu->selection = 0;
                        for (i = 0; i < dspsub2_cardFileCount; i++) {
                            if (dspsub2_cardSlotSummaries[0][dspsub2_cardBlockIndices[0][i]].stage == -1) {
                                menu->selection = i;
                                break;
                            }
                        }
                    } else {
                        menu->selection = 0;
                    }
                } else {
                    menu->selection = 0;
                    for (i = 0; i < dspsub2_cardFileCount; i++) {
                        if (card->slots[dspsub2_cardBlockIndices[0][i]] == last->x) {
                            menu->selection = i;
                            break;
                        }
                    }
                }
            }
            dspsub2_scrollTargetY = (menu->selection >> 1) * 56;
            dspsub2_scrollCurY = dspsub2_scrollTargetY;
            dspsub2_scrollTopY = dspsub2_scrollTargetY - 56;
            if (dspsub2_scrollTopY < 0) {
                dspsub2_scrollTopY = 0;
            }
            g_LastSaveSlot = card->slots[dspsub2_cardBlockIndices[0][menu->selection]];
            menu->prompt++;
        }
        break;
    case 2:
        if (card->blocks == 15) {
            if (card->saves == 0) {
                menu->message = 5;
                if (sp_PadPressed & 0x40) {
                    Sound_Play(27, 28);
                    return -1;
                }
                break;
            }
            if (menu->saving) {
                menu->message = 7;
            } else {
                menu->message = 3;
            }
        } else {
            menu->message = 3;
            if (!menu->saving && card->saves == 0) {
                if (sp_PadPressed & 0x40) {
                    Sound_Play(27, 28);
                    return -1;
                }
                break;
            }
        }
        if (sp_PadPressed & 0x1000) {
            if (menu->selection >= 2) {
                menu->selection -= 2;
                dspsub2_scrollTargetY -= 56;
                Sound_PlayGetChannel(8);
                menu->phase++;
            }
        } else if (sp_PadPressed & 0x4000) {
            /* Match the register assignment for the lower-bound check. */
            register s32 limit asm("v1") = dspsub2_cardFileCount - 2;
            if (menu->selection < limit) {
                menu->selection += 2;
                dspsub2_scrollTargetY += 56;
                Sound_PlayGetChannel(8);
                menu->phase++;
            }
        } else if (sp_PadPressed & 0x8000) {
            if (menu->selection & 1) {
                menu->selection--;
                Sound_PlayGetChannel(8);
            }
        } else if (sp_PadPressed & 0x2000) {
            /* Match the register assignment for the right-column check. */
            register s32 count asm("v0") = dspsub2_cardFileCount;
            register s32 limit asm("v1") = count - 1;
            if (!(menu->selection & 1) && menu->selection < limit) {
                menu->selection++;
                Sound_PlayGetChannel(8);
            }
        } else {
            g_LastSaveSlot = card->slots[dspsub2_cardBlockIndices[0][menu->selection]];
            if (sp_PadPressed & 0x40) {
                Sound_Play(27, 28);
                return -1;
            }
            if (sp_PadPressed & 0x30) {
                Sound_Play(10, 10);
                if (menu->saving) {
                    if (dspsub2_cardSlotSummaries[0][dspsub2_cardBlockIndices[0][menu->selection]].stage >= 0) {
                        menu->prompt = 4;
                    } else {
                        menu->prompt = 14;
                    }
                } else {
                    menu->prompt = 12;
                }
            }
        }
        break;
    case 4:
        menu->message = 9;
        menu->prompt++;
        break;
    case 5:
        if (sp_PadPressed & 0x40) {
            Sound_Play(27, 28);
            menu->prompt = 2;
        } else if (sp_PadPressed & 0x10) {
            Sound_Play(10, 10);
            menu->message = 6;
            menu->prompt++;
        }
        break;
    case 6:
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
        strncat(dspsub2_cardPathBuf, card->names[dspsub2_cardBlockIndices[0][menu->selection]], 20);
        strncpy(dspsub2_cardFileNameBuf, card->names[dspsub2_cardBlockIndices[0][menu->selection]] + 12, 8);
        if (erase(dspsub2_cardPathBuf)) {
            menu->timer = 1;
            menu->prompt++;
        } else {
            card->status = 0;
            menu->prompt = 1;
            menu->timer = 1;
        }
        break;
    case 7:
        if (--menu->timer == 0) {
            menu->prompt++;
        }
        break;
    case 8:
        dspsub2_BuildSaveBlock(card->slots[dspsub2_cardBlockIndices[0][menu->selection]]);
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
        strncat(dspsub2_cardPathBuf, dspsub2_cardSaveSuffix, 12);
        strncat(dspsub2_cardPathBuf, dspsub2_cardFileNameBuf, 8);
        if (dspsub2_CardPoll(card, menu->slot) == 0 &&
            dspsub2_CardWriteFile(dspsub2_cardPathBuf, g_CardIoBuf, 0xC00, 1) != 0) {
            menu->message = 0;
            menu->prompt = 11;
        } else {
            card->status = 0;
            menu->prompt = 0;
            menu->pollTimer = 1;
            menu->timer = 1;
        }
        break;
    case 9:
        if (--menu->timer == 0) {
            menu->prompt++;
        }
        break;
    case 10:
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
        strncat(dspsub2_cardPathBuf, card->names[dspsub2_cardBlockIndices[0][menu->selection]], 20);
        retries = 3;
        do {
            if (dspsub2_CardReadFile(dspsub2_cardPathBuf, g_CardIoBuf, 0, 0xC00) == 0 &&
                (u8)dspsub2_VerifyChecksum(g_CardIoBuf + 0x200, 0xA00)) {
                *(CardData *)&g_Stage = *(CardData *)(g_CardIoBuf + 0x200);
                card->status = 0;
                menu->prompt = 0;
                menu->timer = 1;
                return 1;
            }
        } while (--retries > 0);
        menu->message = 0;
        menu->prompt = 11;
        break;
    case 11:
        if (sp_PadPressed & 0x50) {
            Sound_Play(27, 28);
            card->status = 0;
            menu->prompt = 1;
            menu->timer = 1;
        }
        break;
    case 12:
        menu->message = 14;
        menu->prompt++;
        break;
    case 13:
        if (sp_PadPressed & 0x40) {
            Sound_Play(27, 28);
            menu->prompt = 2;
        } else if (sp_PadPressed & 0x10) {
            menu->message = 10;
            menu->timer = 4;
            Sound_Play(10, 10);
            menu->prompt = 9;
        }
        break;
    case 14:
        menu->message = 14;
        menu->prompt++;
        break;
    case 15:
        if (sp_PadPressed & 0x40) {
            Sound_Play(27, 28);
            menu->prompt = 2;
        } else if (sp_PadPressed & 0x10) {
            sprintf(dspsub2_cardFileNameBuf, dspsub2_cardSlotFmt, card->slots[dspsub2_cardBlockIndices[0][menu->selection]]);
            menu->message = 6;
            menu->timer = 4;
            Sound_Play(10, 10);
            menu->prompt = 7;
        }
        break;
    case 3:
        break;
    }
    return 0;
#else
    s32 i, j, n;
    s32 retries;

    switch (menu->prompt) {
    case 0:
        if (card->status == 1) {
            menu->message = 1;
            menu->timer = 3;
            menu->prompt++;
        } else {
            if (menu->selection >= dspsub2_cardFileCount[menu->slot]) {
                menu->selection = dspsub2_cardFileCount[menu->slot] - 1;
            }
            dspsub2_scrollTargetY = menu->selection * 40;
            dspsub2_scrollCurY = dspsub2_scrollTargetY;
            dspsub2_scrollTopY = dspsub2_scrollTargetY - 40;
            if (dspsub2_scrollTopY < 0) {
                dspsub2_scrollTopY = 0;
            }
            g_LastSaveSlot = card->slots[CARD_SELECTION];
            menu->prompt = 2;
        }
        break;
    case 1:
        if (--menu->timer == 0) {
            card->blocks = dspsub2_CardScanFiles(card, menu->slot);
            card->status = 2;
            n = 0;
            if (menu->saving) {
                for (i = 0; i < 15; i++) {
                    if ((s8)card->slots[i] >= 0) {
                        CARD_INDEX(n++) = i;
                    }
                }
            } else {
                for (i = 0; i < 15; i++) {
                    if ((s8)card->slots[i] >= 0 && dspsub2_cardSlotSummaries[menu->slot][i].stage != -1) {
                        CARD_INDEX(n++) = i;
                    }
                }
            }
            dspsub2_cardFileCount[menu->slot] = n;
            for (i = 0; i < dspsub2_cardFileCount[menu->slot] - 1; i++) {
                for (j = i + 1; j < dspsub2_cardFileCount[menu->slot]; j++) {
                    if (card->slots[CARD_INDEX(i)] > card->slots[CARD_INDEX(j)]) {
                        s32 temp = CARD_INDEX(i);
                        CARD_INDEX(i) = CARD_INDEX(j);
                        CARD_INDEX(j) = temp;
                    }
                }
            }
            {
                /* Keep the slot address in a1 and the first read in v1.
                 * Volatile preserves the second read when searching the list. */
                register u8 *address asm("a1");
                u8 *last;
                register u32 selected asm("v1");

                address = &g_LastSaveSlot;
                last = address;
                selected = *(volatile u8 *)last;
                if (selected == 255) {
                    if (menu->saving) {
                        menu->selection = 0;
                        for (i = 0; i < dspsub2_cardFileCount[menu->slot]; i++) {
                            if (dspsub2_cardSlotSummaries[menu->slot][CARD_INDEX(i)].stage == -1) {
                                menu->selection = i;
                                break;
                            }
                        }
                    } else {
                        menu->selection = 0;
                    }
                } else {
                    menu->selection = 0;
                    for (i = 0; i < dspsub2_cardFileCount[menu->slot]; i++) {
                        if (card->slots[CARD_INDEX(i)] == *last) {
                            menu->selection = i;
                            break;
                        }
                    }
                }
            }
            dspsub2_scrollTargetY = menu->selection * 40;
            dspsub2_scrollCurY = dspsub2_scrollTargetY;
            dspsub2_scrollTopY = dspsub2_scrollTargetY - 40;
            if (dspsub2_scrollTopY < 0) {
                dspsub2_scrollTopY = 0;
            }
            g_LastSaveSlot = card->slots[CARD_SELECTION];
            menu->prompt++;
        }
        break;
    case 2:
        if (card->blocks == 15) {
            if (!card->saves) {
                menu->message = 5;
                if (sp_PadPressed & 0x2000) {
                    Sound_Play(27, 28);
                    return -1;
                }
                break;
            }
            if (menu->saving) {
                menu->message = 7;
            } else {
                menu->message = 3;
            }
        } else {
            menu->message = 3;
            if (!menu->saving && !card->saves) {
                if (sp_PadPressed & 0x2000) {
                    Sound_Play(27, 28);
                    return -1;
                }
                break;
            }
        }
        if (sp_PadPressed & 0x10) {
            if (menu->selection > 0) {
                menu->selection--;
                dspsub2_scrollTargetY -= 40;
                Sound_PlayGetChannel(8);
                menu->phase++;
            }
        } else if (sp_PadPressed & 0x40) {
            if (menu->selection < dspsub2_cardFileCount[menu->slot] - 1) {
                menu->selection++;
                dspsub2_scrollTargetY += 40;
                Sound_PlayGetChannel(8);
                menu->phase++;
            }
        } else {
            g_LastSaveSlot = card->slots[CARD_SELECTION];
            if (sp_PadPressed & 0x2000) {
                Sound_Play(27, 28);
                return -1;
            } else if (sp_PadPressed & 0x4000) {
                Sound_Play(10, 10);
                dspsub2_confirmChoice = 1;
                if (menu->saving) {
#ifdef VERSION_EU
                    if (dspsub2_cardSlotSummaries[menu->slot][CARD_SELECTION].stage >= 0) {
                        menu->prompt = 4;
                    } else {
                        menu->prompt = 14;
                    }
#else
                    if (dspsub2_cardSlotSummaries[menu->slot][CARD_SELECTION].stage < 0) {
                        menu->prompt = 14;
                    } else {
                        menu->prompt = 4;
                    }
#endif
                } else {
                    menu->prompt = 12;
                }
            }
        }
        break;
    case 4:
        menu->message = 9;
        menu->prompt++;
        break;
    case 5:
        if (dspsub2_confirmChoice == 0) {
            if (sp_PadPressed & 0x20) {
                dspsub2_confirmChoice = 1;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x2000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            } else if (sp_PadPressed & 0x4000) {
                Sound_Play(10, 10);
                menu->message = 6;
                menu->prompt++;
            }
        } else {
            if (sp_PadPressed & 0x80) {
                dspsub2_confirmChoice = 0;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x6000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            }
        }
        break;
    case 6:
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
        strncat(dspsub2_cardPathBuf, card->names[CARD_SELECTION], 20);
        strncpy(dspsub2_cardFileNameBuf, card->names[CARD_SELECTION] + 12, 8);
        if (erase(dspsub2_cardPathBuf)) {
            menu->timer = 1;
            menu->prompt++;
        } else {
            card->status = 0;
            menu->prompt = 1;
            menu->timer = 1;
        }
        break;
    case 7:
        if (--menu->timer == 0) {
            menu->prompt++;
        }
        break;
    case 8:
        dspsub2_BuildSaveBlock(card->slots[CARD_SELECTION]);
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
#ifdef VERSION_EU
        strncat(dspsub2_cardPathBuf, dspsub2_euCardPathSuffixes[sp_CardSlotIdx], 12);
#else
        strncat(dspsub2_cardPathBuf, dspsub2_cardSaveSuffix, 12);
#endif
        strncat(dspsub2_cardPathBuf, dspsub2_cardFileNameBuf, 8);
        if (!dspsub2_CardPoll(card, menu->slot)) {
            if (dspsub2_CardWriteFile(dspsub2_cardPathBuf, g_CardIoBuf, 0xC00, 1)) {
                menu->message = 0;
                menu->prompt = 11;
                break;
            }
#ifdef VERSION_EU
            menu->message = 15;
            menu->prompt = 16;
            menu->timer = 40;
            break;
#endif
        }
        card->status = 0;
        menu->prompt = 0;
        menu->pollTimer = 1;
        menu->timer = 1;
        break;
    case 9:
        if (--menu->timer == 0) {
            Game_InitStateDefaults();
            menu->prompt++;
        }
        break;
    case 10:
        strcpy(dspsub2_cardPathBuf, dspsub2_cardDevicePaths[menu->slot]);
        strncat(dspsub2_cardPathBuf, card->names[CARD_SELECTION], 20);
        retries = 3;
        do {
            if (!dspsub2_CardReadFile(dspsub2_cardPathBuf, g_CardIoBuf, 0, 0xC00) &&
                (u8)dspsub2_VerifyChecksum(g_CardIoBuf + 0x200, 0xA00)) {
                *(CardData *)&g_Stage = *(CardData *)(g_CardIoBuf + 0x200);
                {
                    u8 *state;
                    /* A single pass keeps the base of all three fields
                     * outside the retries. Copy g_MaxHealth to g_HudHealth. */
                    do { state = &g_FlagInitState; } while (0);
                    *state = g_ControlScheme;
                    *(u8 *)((u32)state - 0x5AC) = *(u8 *)((u32)state - 0x5AB);
                }
#ifdef VERSION_EU
                menu->message = 15;
                menu->prompt = 17;
                menu->timer = 40;
                return 0;
#else
                card->status = 0;
                menu->prompt = 0;
                menu->timer = 1;
                return 1;
#endif
            }
        } while (--retries > 0);
        menu->message = 0;
        menu->prompt = 11;
        break;
    case 11:
        if (sp_PadPressed & 0x6000) {
            Sound_Play(27, 28);
            card->status = 0;
            menu->prompt = 1;
            menu->timer = 1;
        }
        break;
    case 12:
        menu->message = 14;
        menu->prompt++;
        break;
    case 13:
        if (dspsub2_confirmChoice == 0) {
            if (sp_PadPressed & 0x20) {
                dspsub2_confirmChoice = 1;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x2000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            } else if (sp_PadPressed & 0x4000) {
                menu->message = 10;
                menu->timer = 4;
                Sound_Play(10, 10);
                menu->prompt = 9;
            }
        } else {
            if (sp_PadPressed & 0x80) {
                dspsub2_confirmChoice = 0;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x6000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            }
        }
        break;
    case 14:
        menu->message = 14;
        menu->prompt++;
        break;
    case 15:
        if (dspsub2_confirmChoice == 0) {
            if (sp_PadPressed & 0x20) {
                dspsub2_confirmChoice = 1;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x2000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            } else if (sp_PadPressed & 0x4000) {
                sprintf(dspsub2_cardFileNameBuf, dspsub2_cardSlotFmt, card->slots[CARD_SELECTION]);
                menu->message = 6;
                menu->timer = 4;
                Sound_Play(10, 10);
                menu->prompt = 7;
            }
        } else {
            if (sp_PadPressed & 0x80) {
                dspsub2_confirmChoice = 0;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x6000) {
                Sound_Play(27, 28);
                menu->prompt = 2;
            }
        }
        break;
#ifdef VERSION_EU
    case 16:
        if (--menu->timer == 0) {
            card->status = 0;
            menu->prompt = 0;
            menu->pollTimer = 1;
            menu->timer = 1;
        }
        break;
    case 17:
        if (--menu->timer == 0) {
            card->status = 0;
            menu->prompt = 0;
            menu->timer = 1;
            return 1;
        }
        break;
#endif
    }
    return 0;
#endif
}

#undef CARD_SELECTION
#undef CARD_INDEX

s32 format(char *device);

/* Confirm card formatting, retry up to three times and show the result. */
s32 dspsub2_CardFormatConfirm(CardMenu *menu, CardState *card) {
    s32 retries;

    switch (menu->prompt) {
    case 0:
#ifndef VERSION_JP
        dspsub2_confirmChoice = 1;
#endif
        menu->message = 13;
        menu->prompt++;
        break;
    case 1:
#ifdef VERSION_JP
        if (sp_PadPressed & 0x40) {
            Sound_Play(27, 28);
            return -1;
        }
        if (sp_PadPressed & 0x10) {
            menu->message = 11;
            menu->timer = 4;
            Sound_Play(10, 10);
            menu->prompt++;
        }
#else
        if (dspsub2_confirmChoice == 0) {
            if (sp_PadPressed & 0x20) {
                dspsub2_confirmChoice = 1;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x2000) {
                Sound_Play(27, 28);
                return -1;
            } else if (sp_PadPressed & 0x4000) {
                menu->message = 11;
                menu->timer = 4;
                Sound_Play(10, 10);
                menu->prompt++;
            }
        } else {
            if (sp_PadPressed & 0x80) {
                dspsub2_confirmChoice = 0;
                Sound_PlayGetChannel(8);
            } else if (sp_PadPressed & 0x6000) {
                Sound_Play(27, 28);
                return -1;
            }
        }
#endif
        break;
    case 2:
        if (--menu->timer == 0) {
            menu->prompt++;
        }
        break;
    case 3:
        retries = 3;
        menu->message = 8;
        menu->prompt = 5;
        do {
            if (format(dspsub2_cardDevicePaths[menu->slot]) == 1) {
                retries = 0;
                menu->message = 12;
                menu->prompt = 4;
            }
        } while (--retries > 0);
        break;
    case 4:
#ifdef VERSION_JP
        if (sp_PadPressed & 0x50) {
#else
        if (sp_PadPressed & 0x6000) {
#endif
            card->status = 0;
            menu->prompt = 0;
            menu->pollTimer = 1;
            return 1;
        }
        break;
    case 5:
#ifdef VERSION_JP
        if (sp_PadPressed & 0x50) {
#else
        if (sp_PadPressed & 0x6000) {
#endif
            return -1;
        }
        break;
    }
    return 0;
}

/* Poll both slots, select a card and run its file list or format prompt. */
s32 dspsub2_CardSlotDispatch(void) {
#ifdef VERSION_JP
    CardMenu *menu = (CardMenu *)g_CardMenuState;
    CardState *card;
    s32 ret;

    switch (menu->phase) {
    case 0:
        dspsub2_cardStates[0].poll = -3;
        dspsub2_cardStates[0].lastPoll = -3;
        dspsub2_cardFileCount = 0;
        dspsub2_cardStates[0].status = 0;
        menu->slot = 0;
        menu->message = 1;
        menu->pollTimer = 4;
        menu->timer = 1;
        menu->prompt = 0;
        menu->phase++;
        break;
    case 1:
        card = &dspsub2_cardStates[menu->slot];
        if (--menu->pollTimer == 0) {
            menu->pollTimer = 90;
            card->poll = dspsub2_CardPoll(card, menu->slot);
            if (card->poll != card->lastPoll) {
                card->lastPoll = card->poll;
                menu->prompt = 0;
            }
        }
        switch (card->poll) {
        case 0:
            ret = dspsub2_SaveLoadConfirm(menu, card);
            if (ret != 0) {
                return ret;
            }
            break;
        case 1:
            if (menu->saving) {
                if (dspsub2_CardFormatConfirm(menu, card) == -1) {
                    return 1;
                }
            } else {
                menu->message = 4;
                if (sp_PadPressed & 0x40) {
                    return -1;
                }
            }
            break;
        case -1:
            menu->message = 2;
            if (sp_PadPressed & 0x40) {
                return -1;
            }
            break;
        case -2:
            menu->message = 0;
            if (sp_PadPressed & 0x40) {
                return -1;
            }
            break;
        }
        break;
    case 2:
        if (dspsub2_scrollTargetY - dspsub2_scrollTopY > 56) {
            menu->phase++;
        } else if (dspsub2_scrollTargetY - dspsub2_scrollTopY < 0) {
            menu->phase++;
        } else {
            dspsub2_scrollCurY = dspsub2_scrollTargetY;
            menu->phase--;
        }
        break;
    case 3:
        if (dspsub2_scrollTargetY != dspsub2_scrollCurY) {
            if (dspsub2_scrollTargetY - dspsub2_scrollCurY > 0) {
                dspsub2_scrollCurY += 8;
            } else {
                dspsub2_scrollCurY -= 8;
            }
            if (dspsub2_scrollCurY - dspsub2_scrollTopY > 56) {
                dspsub2_scrollTopY += 8;
            }
            if (dspsub2_scrollCurY - dspsub2_scrollTopY < 0) {
                dspsub2_scrollTopY -= 8;
            }
        } else {
            menu->phase = 1;
        }
        break;
    }
    return 0;
#else
    CardMenu *menu = (CardMenu *)g_CardMenuState;
    CardState *card;
    s32 i;

    switch (menu->phase) {
    case 0:
        menu->slot = 0;
        for (i = 0; i < 2; i++) {
            card = &dspsub2_cardStates[i];
            card->status = 0;
            card->poll = -3;
            card->lastPoll = -3;
            dspsub2_cardFileCount[i] = 0;
        }
        dspsub2_cardActiveSlot = 0;
        dspsub2_cardOpStatus = 0;
        menu->message = 1;
        menu->pollTimer = 4;
        menu->timer = 1;
        menu->prompt = 0;
        menu->phase++;
        break;
    case 1:
        if (--menu->pollTimer == 0) {
            dspsub2_cardOpStatus = 1;
            menu->pollTimer = 30;
            for (i = 1; i >= 0; i--) {
                card = &dspsub2_cardStates[i];
                card->poll = dspsub2_CardPoll(card, i);
                if (card->poll != card->lastPoll) {
                    card->lastPoll = card->poll;
                    if (card->status == 1 || card->status == -1) {
                        dspsub2_cardSlotPresent[i] = 1;
                        dspsub2_cardActiveSlot = i + 1;
                    } else {
                        dspsub2_cardSlotPresent[i] = 0;
                    }
                }
            }
        }
        if (dspsub2_cardSlotPresent[0]) {
            if (dspsub2_cardSlotPresent[1]) {
                if ((sp_PadPressed & 0x80) && dspsub2_cardActiveSlot == 2) {
                    dspsub2_cardActiveSlot = 1;
                    Sound_PlayGetChannel(8);
                } else if ((sp_PadPressed & 0x20) && dspsub2_cardActiveSlot == 1) {
                    dspsub2_cardActiveSlot = 2;
                    Sound_PlayGetChannel(8);
                }
            } else {
                dspsub2_cardActiveSlot = 1;
            }
        } else if (dspsub2_cardSlotPresent[1]) {
            dspsub2_cardActiveSlot = 2;
        } else {
            dspsub2_cardActiveSlot = 0;
        }
        if ((sp_PadPressed & 0x4000) && dspsub2_cardActiveSlot) {
            menu->slot = dspsub2_cardActiveSlot - 1;
            Sound_Play(10, 10);
            menu->message = 1;
            menu->pollTimer = 1;
            menu->prompt = 0;
            menu->phase++;
        } else if (sp_PadPressed & 0x2000) {
            Sound_Play(27, 28);
            return -1;
        }
        break;
    case 2:
        card = &dspsub2_cardStates[menu->slot];
        if (--menu->pollTimer == 0) {
            menu->pollTimer = 90;
            card->poll = dspsub2_CardPoll(card, menu->slot);
            if (card->poll != card->lastPoll) {
                card->lastPoll = card->poll;
                menu->prompt = 0;
            }
        }
        switch (card->poll) {
        case 0:
            switch (dspsub2_SaveLoadConfirm(menu, card)) {
            case -1:
                menu->phase--;
                break;
            case 1:
                return 1;
            }
            break;
        case 1:
            if (menu->saving) {
                if (dspsub2_CardFormatConfirm(menu, card) == -1) {
                    menu->phase--;
                }
            } else {
#ifdef VERSION_EU
                menu->message = 3;
#else
                menu->message = 4;
#endif
                if (sp_PadPressed & 0x2000) {
                    menu->phase--;
                }
            }
            break;
        case -1:
            card->lastPoll = 0;
            menu->pollTimer = 1;
            menu->phase--;
            break;
        case -2:
            menu->message = 0;
            if (sp_PadPressed & 0x2000) {
                card->lastPoll = 0;
                menu->pollTimer = 1;
                menu->phase--;
            }
            break;
        }
        break;
    case 3:
        if (dspsub2_scrollTargetY - dspsub2_scrollTopY > 80) {
            menu->phase++;
        } else if (dspsub2_scrollTargetY - dspsub2_scrollTopY < 0) {
            menu->phase++;
        } else {
            dspsub2_scrollCurY = dspsub2_scrollTargetY;
            menu->phase--;
        }
        break;
    case 4:
        if (dspsub2_scrollTargetY != dspsub2_scrollCurY) {
            if (dspsub2_scrollTargetY - dspsub2_scrollCurY > 0) {
                dspsub2_scrollCurY += 8;
            } else {
                dspsub2_scrollCurY -= 8;
            }
            if (dspsub2_scrollCurY - dspsub2_scrollTopY > 40) {
                dspsub2_scrollTopY += 8;
            }
            if (dspsub2_scrollCurY - dspsub2_scrollTopY < 0) {
                dspsub2_scrollTopY -= 8;
            }
        } else {
            menu->phase = 2;
        }
        break;
    }
    return 0;
#endif
}

extern s32 dspsub2_padRepeatHeld, dspsub2_padRepeatTimer;
#ifdef VERSION_JP
extern volatile u16 g_JpPad1RawHeld[];
#endif

/* Apply directional repeat and update the save or load menu. */
s32 dspsub2_SaveLoadInput(void) {
    CardMenu *menu = (CardMenu *)g_CardMenuState;
    s32 held;
    s32 result;

    switch (menu->state) {
    case 0:
        menu->state++;
        menu->phase = 0;
        menu->prompt = 0;
        menu->pad3 = 0;
        /* Fall through. */
    case 1:
#ifdef VERSION_JP
        held = g_JpPad1RawHeld[0] & 0xF000;
#else
        held = g_PadHeld[0] & 0xF0;
#endif
        if (held != dspsub2_padRepeatHeld) {
            dspsub2_padRepeatHeld = held;
            dspsub2_padRepeatTimer = 32;
        } else if (--dspsub2_padRepeatTimer == 0) {
            dspsub2_padRepeatTimer = 4;
            sp_PadPressed |= held;
        }
        switch (menu->mode) {
        case 4:
            menu->saving = 1;
            result = dspsub2_CardSlotDispatch();
            break;
        case 5:
            menu->saving = 0;
            result = dspsub2_CardSlotDispatch();
            break;
        }
        break;
    }
    /* Only states 0 and 1 with mode 4 or 5 produce a result. */
    return result;
}

extern u8 g_SaveHeaderMarker, g_SavePlayFlag, g_SaveRumbleEnabled;
extern u8 g_SaveTextSpeed, g_SaveSoundMode, g_SaveControlScheme;
extern u8 dspsub2_saveHeaderMagic1, dspsub2_saveHeaderType, dspsub2_saveHeaderBlocks, dspsub2_saveDataBuf[];
typedef struct { s8 bytes[2]; } CardGlyph;
typedef struct { u8 bytes[64]; } CardTitle;
typedef struct { u8 bytes[32]; } CardPalette;
typedef struct { u8 bytes[384]; } CardIcons;
#ifdef VERSION_JP
typedef struct { s8 bytes[22]; } CardStageName;
extern CardStageName **dspsub2_cardTitleGlyphs[];
extern CardGlyph *dspsub2_jpCardDigitGlyphs[];
extern CardTitle dspsub2_cardTitleData;
extern CardPalette dspsub2_cardPaletteData;
extern CardIcons dspsub2_cardIconData;
#else
extern CardGlyph *dspsub2_cardTitleGlyphs[];
#ifdef VERSION_EU
extern CardTitle *dspsub2_euCardTitleTables[];
extern CardPalette *dspsub2_euCardPaletteTables[];
extern CardIcons *dspsub2_euCardIconTables[];
#else
extern CardTitle dspsub2_cardTitleData;
extern CardPalette dspsub2_cardPaletteData;
extern CardIcons dspsub2_cardIconData;
#endif
#endif
u8 dspsub2_WriteChecksum(u8 *p, s32 n);

/* Prepare a card block with a title, icons and the checksummed save data. */
void dspsub2_BuildSaveBlock(s32 slot) {
#ifdef VERSION_JP
    /* Preserve the destination in s0 across both memset calls. */
    register u8 *block asm("s0") = g_CardIoBuf;
    u8 digits[5];
    u8 *digit, *base;
    s32 i;
    u32 totalHours;
    s32 hours, minutes;

    memset(block, 0, 8192);
    g_SavedPlayerPos = *(PlayerPosition *)&g_Player.x;
    g_AreaEntry = 0;
    g_SaveHeaderMarker = 1;
    *block = 'S';
    dspsub2_saveHeaderMagic1 = 'C';
    dspsub2_saveHeaderType = 0x13;
    dspsub2_saveHeaderBlocks = 1;
    g_SaveControlScheme = g_ControlScheme;
    g_SaveTextSpeed = g_TextSpeed;
    g_SaveSoundMode = g_SoundMode;
    *(CardTitle *)(block + 4) = dspsub2_cardTitleData;

    totalHours = g_PlayTimeFrames / 216000;
    hours = totalHours % 1000;
    minutes = g_PlayTimeFrames / 3600 - totalHours * 60;
    digit = (u8 *)dspsub2_cardTitleGlyphs[g_Stage][g_Area];
    *(CardStageName *)(block + 0x2E) = *(CardStageName *)digit;
    digit = digits;
    *digit++ = hours / 100 % 10;
    *digit++ = hours / 10 % 10;
    *digit++ = hours % 10;
    *digit++ = minutes / 10 % 10;
    *digit = minutes % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 6; i++) {
        if (i != 3) {
            *(CardGlyph *)(base + i * 2 + 0x20) = *dspsub2_jpCardDigitGlyphs[*digit++];
        }
    }

    digits[0] = slot / 10 % 10;
    digits[1] = slot % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 2; i++) {
        *(CardGlyph *)(base + i * 2 + 0x16) = *dspsub2_jpCardDigitGlyphs[*digit++];
    }

    memset(block + 0x44, 0, 28);
    *(CardPalette *)(block + 0x60) = dspsub2_cardPaletteData;
    *(CardIcons *)(block + 0x80) = dspsub2_cardIconData;
    *(CardData *)dspsub2_saveDataBuf = *(CardData *)&g_Stage;
    dspsub2_WriteChecksum(dspsub2_saveDataBuf, 0xA00);
#else
    /* Preserve the destination in s0 across both memset calls. */
    register u8 *block asm("s0") = g_CardIoBuf;
    u8 digits[5];
    u8 *digit, *base;
    s32 i;
#ifdef VERSION_EU
    u32 totalHours;
#endif
    s32 hours, minutes;
    u8 v, t;

    memset(block, 0, 8192);
    g_SavedPlayerPos = *(PlayerPosition *)&g_Player.x;
#ifdef VERSION_EU
    /* Struct-field writes set MEM_IN_STRUCT_P so sched1 keeps the table
     * pointer load after the save-header stores. */
    (*(struct { u16 x; } *)&g_AreaEntry).x = 0;
    (*(struct { u8 x; } *)&g_SaveHeaderMarker).x = 1;
    *block = 'S';
    (*(struct { u8 x; } *)&dspsub2_saveHeaderMagic1).x = 'C';
    (*(struct { u8 x; } *)&dspsub2_saveHeaderType).x = 0x11;
    (*(struct { u8 x; } *)&dspsub2_saveHeaderBlocks).x = 1;
    (*(struct { u8 x; } *)&g_SaveControlScheme).x = g_ControlScheme;
    (*(struct { u8 x; } *)&g_SaveTextSpeed).x = g_TextSpeed;
    (*(struct { u8 x; } *)&g_SaveSoundMode).x = g_SoundMode;
    (*(struct { u8 x; } *)&g_SaveRumbleEnabled).x = g_RumbleEnabled;
    *(CardTitle *)(block + 4) = *dspsub2_euCardTitleTables[sp_CardSlotIdx];
#else
    g_AreaEntry = 0;
    g_SaveHeaderMarker = 1;
    *block = 'S';
    dspsub2_saveHeaderMagic1 = 'C';
    dspsub2_saveHeaderType = 0x13;
    dspsub2_saveHeaderBlocks = 1;
    g_SaveControlScheme = g_ControlScheme;
    g_SaveTextSpeed = g_TextSpeed;
    g_SaveSoundMode = g_SoundMode;
    g_SaveRumbleEnabled = g_RumbleEnabled;
    *(CardTitle *)(block + 4) = dspsub2_cardTitleData;
#endif

    /* Advancing the digit pointer preserves the division order.
     * Reload the base for each loop to keep its own glyph cursor. */
    digit = digits;
    *digit++ = slot / 10 % 10;
    *digit++ = slot % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 2; i++) {
#ifdef VERSION_EU
        *(CardGlyph *)(base + i * 2 + 0x16) = *dspsub2_cardTitleGlyphs[*digit++];
#else
        *(CardGlyph *)(base + i * 2 + 0x14) = *dspsub2_cardTitleGlyphs[*digit++];
#endif
    }

#ifdef VERSION_EU
    totalHours = g_PlayTimeFrames / 180000;
    hours = totalHours % 1000;
    minutes = g_PlayTimeFrames / 3000 - totalHours * 60;
#else
    hours = g_PlayTimeFrames / 216000 % 1000;
    minutes = g_PlayTimeFrames / 3600 % 60;
#endif
    digit = digits;
    *digit++ = hours / 100 % 10;
    *digit++ = hours / 10 % 10;
    *digit++ = hours % 10;
    *digit++ = minutes / 10 % 10;
    *digit = minutes % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 6; i++) {
        if (i != 3) {
#ifdef VERSION_EU
            *(CardGlyph *)(base + i * 2 + 0x1E) = *dspsub2_cardTitleGlyphs[*digit++];
#else
            *(CardGlyph *)(base + i * 2 + 0x1C) = *dspsub2_cardTitleGlyphs[*digit++];
#endif
        }
    }

    v = g_PlayerLives;
    t = v / 10;
    digit = digits;
    *digit++ = t % 10;
    *digit++ = v % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 2; i++) {
#ifdef VERSION_EU
        *(CardGlyph *)(base + i * 2 + 0x30) = *dspsub2_cardTitleGlyphs[*digit++];
#else
        *(CardGlyph *)(base + i * 2 + 0x2E) = *dspsub2_cardTitleGlyphs[*digit++];
#endif
    }

    v = g_SavePlayFlag;
    t = v / 10;
    digit = digits;
    *digit++ = t % 10;
    *digit++ = v % 10;
    digit = digits;
    base = block;
    for (i = 0; i < 2; i++) {
#ifdef VERSION_EU
        *(CardGlyph *)(base + i * 2 + 0x40) = *dspsub2_cardTitleGlyphs[*digit++];
#else
        *(CardGlyph *)(base + i * 2 + 0x3E) = *dspsub2_cardTitleGlyphs[*digit++];
#endif
    }

    memset(block + 0x44, 0, 28);
#ifdef VERSION_EU
    {
        s32 idx1;
        s32 idx2;

        /* Identical-arm merge barrier splits the two sp_CardSlotIdx reads across
         * cse1 while jump2 collapses the branch to zero extra instructions. */
        if (block) {
            idx1 = sp_CardSlotIdx;
        } else {
            idx1 = sp_CardSlotIdx;
        }
        {
            CardPalette *pal = dspsub2_euCardPaletteTables[idx1];

            idx2 = sp_CardSlotIdx;
            *(CardPalette *)(block + 0x60) = *pal;
            *(CardIcons *)(block + 0x80) = *dspsub2_euCardIconTables[idx2];
        }
    }
#else
    *(CardPalette *)(block + 0x60) = dspsub2_cardPaletteData;
    *(CardIcons *)(block + 0x80) = dspsub2_cardIconData;
#endif
    *(CardData *)dspsub2_saveDataBuf = *(CardData *)&g_Stage;
    dspsub2_WriteChecksum(dspsub2_saveDataBuf, 0xA00);
#endif
}

/* Stores the XOR checksum of the first n-1 bytes in the last byte. */
u8 dspsub2_WriteChecksum(u8 *p, s32 n) {
    s32 unused;
    u8 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        sum ^= *p++;
    }
    *p = sum;
    return sum;
}

/* Returns 1 if the last byte is the XOR checksum of the first n-1. */
s32 dspsub2_VerifyChecksum(u8 *p, s32 n) {
    s32 unused;
    u8 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        sum ^= *p++;
    }
    return *p == sum;
}
