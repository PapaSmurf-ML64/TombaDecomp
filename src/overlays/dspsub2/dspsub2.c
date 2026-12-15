#include "common.h"
#include "agentS_obj.h"

/* Memory card event handles (software and hardware sets). */
extern s32 D_8009E45C, D_8009E460, D_8009E464, D_8009E468;
extern s32 D_8009E474, D_8009E478, D_8009E47C, D_8009E480;
extern s32 TestEvent(s32 ev);
extern s32 open(char *name, s32 mode);
extern s32 lseek(s32 fd, s32 off, s32 whence);
extern s32 read(s32 fd, void *buf, s32 n);
extern s32 write(s32 fd, void *buf, s32 n);
extern s32 close(s32 fd);

typedef struct {
    char names[15][20];
    u8 pad12C[0x140 - 0x12C];
    s16 poll;
    s16 lastPoll;
    s16 blocks;
    s16 status;
    u8 slots[16];
    s16 saves;
} CardState;

s32 _card_info(s32 channel);
s32 _card_clear(s32 channel);
s32 _card_load(s32 channel);
s32 func_800E7C6C(void);
s32 func_800E7CF0(void);
void func_800E7D74(void);
void func_800E7DCC(void);

/* Poll the selected card and load it if the saved status needs refreshing. */
s32 func_800E7594(CardState *card, s32 slot) {
    s32 channel = slot ? 16 : 0;

    _card_info(channel);
    switch (func_800E7C6C()) {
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
        func_800E7DCC();
        _card_clear(channel);
        func_800E7CF0();
        break;
    case 2:
        card->status = 0;
        return -1;
    case 1:
    default:
        card->status = 0;
        return -2;
    }
    func_800E7D74();
    _card_load(channel);
    switch (func_800E7C6C()) {
    case 0:
        card->lastPoll = -2;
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
        card->lastPoll = -2;
        card->status = 0;
        return -2;
    }
}

typedef struct {
    char name[20];
    s32 attr, size;
    u8 tail[12];
} CardEntry;

typedef struct {
    s16 slot, unk2, unk4, unk6;
    s32 unk8, unkC;
    s16 unk10, unk12;
} CardSummary;

extern char *D_800EC1D4[], *D_800EC194[];
extern char D_800F5C68[], D_800E741C[], D_800E7420[];
extern CardSummary D_800F6088[][15];
extern u16 D_800F5C88[], D_800F5C8A;
extern u8 D_800F5CA8, D_800F5C9B;
extern s32 D_800F5C94, D_800F5C90;
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strncat(char *, const char *, s32);
char *strncpy(char *, const char *, s32);
char *strstr(const char *, const char *);
CardEntry *func_8005B4CC(char *, CardEntry *);
CardEntry *nextfile(CardEntry *);
s32 func_800E7ACC(char *, void *, s32, s32);

/* Scan card files, collect save summaries and assign unused save numbers. */
s32 func_800E7714(CardState *card, s32 channel) {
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
        D_800F6088[channel][i].slot = -1;
        scan.used[i] = 0;
    }
    strcpy(D_800F5C68, D_800EC1D4[channel]);
    strcat(D_800F5C68, D_800E741C);
    if (func_8005B4CC(D_800F5C68, &scan.entry) == &scan.entry) {
        do {
            if (strstr(scan.entry.name, D_800E7420)) {
                strcpy(D_800F5C68, D_800EC1D4[channel]);
                strncat(D_800F5C68, scan.entry.name, 20);
                card->slots[block] = 1;
                strncpy(card->names[block], scan.entry.name, 20);
                func_800E7ACC(D_800F5C68, D_800F5C88, 512, 128);
                summary = &D_800F6088[channel][block];
                /* Scalar stores keep the reads interleaved with the summary writes. */
                *(s16 *)((u8 *)summary + 2) = D_800F5C88[0];
                *(s16 *)((u8 *)summary + 4) = D_800F5C8A;
                *(s16 *)((u8 *)summary + 18) = D_800F5CA8;
                *(s32 *)((u8 *)summary + 8) = D_800F5C94;
                *(s16 *)((u8 *)summary + 6) = D_800F5C9B;
                *(s32 *)((u8 *)summary + 12) = D_800F5C90;
                for (i = 0; i < 15; i++) {
                    if (strstr(D_800F5C68, D_800EC194[i])) {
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
                    D_800F6088[channel][block + i].slot = -2;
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
            summary = &D_800F6088[channel][i];
            summary->unk2 = -1;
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
s32 func_800E7ACC(char *name, void *buf, s32 offset, s32 size) {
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
s32 func_800E7B98(char *name, void *buf, s32 size, s32 blocks) {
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
s32 func_800E7C6C(void) {
    while (1) {
        if (TestEvent(D_8009E474) == 1) {
            return 0;
        }
        if (TestEvent(D_8009E478) == 1) {
            return 1;
        }
        if (TestEvent(D_8009E47C) == 1) {
            return 2;
        }
        if (TestEvent(D_8009E480) == 1) {
            return 3;
        }
    }
}

/* Waits for one of the four card events; returns 0 = done, 1 = error,
   2 = timeout, 3 = new card (probably). */
s32 func_800E7CF0(void) {
    while (1) {
        if (TestEvent(D_8009E45C) == 1) {
            return 0;
        }
        if (TestEvent(D_8009E460) == 1) {
            return 1;
        }
        if (TestEvent(D_8009E464) == 1) {
            return 2;
        }
        if (TestEvent(D_8009E468) == 1) {
            return 3;
        }
    }
}

/* Clears the four hardware card events. */
void func_800E7D74(void) {
    TestEvent(D_8009E474);
    TestEvent(D_8009E478);
    TestEvent(D_8009E47C);
    TestEvent(D_8009E480);
}

/* Clear the four software card events. */
void func_800E7DCC(void) {
    TestEvent(D_8009E45C);
    TestEvent(D_8009E460);
    TestEvent(D_8009E464);
    TestEvent(D_8009E468);
}

extern s32 CloseEvent(s32 ev);

/* Close both card event sets in a single critical section. */
void func_800E7E24(void) {
    EnterCriticalSection();
    CloseEvent(D_8009E474);
    CloseEvent(D_8009E478);
    CloseEvent(D_8009E47C);
    CloseEvent(D_8009E480);
    CloseEvent(D_8009E45C);
    CloseEvent(D_8009E460);
    CloseEvent(D_8009E464);
    CloseEvent(D_8009E468);
    ExitCriticalSection();
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E7ECC);

typedef struct {
    u8 state, phase, prompt, unk3;
    s16 pollTimer, timer;
    u8 pad8[0x12 - 8];
    s16 mode;
    s16 unk14, unk16, slot, message, saving;
} CardMenu;

extern s32 D_800F5DB8;
extern char *D_800F55EC[];
s32 format(char *device);

/* Confirm card formatting, retry up to three times and show the result. */
s32 func_800E8C84(CardMenu *menu, CardState *card) {
    s32 retries;

    switch (menu->prompt) {
    case 0:
        D_800F5DB8 = 1;
        menu->message = 13;
        menu->prompt++;
        break;
    case 1:
        if (D_800F5DB8 == 0) {
            if (D_1F8001FC & 0x20) {
                D_800F5DB8 = 1;
                func_8001FFE8(8);
            } else if (D_1F8001FC & 0x2000) {
                func_80020058(27, 28);
                return -1;
            } else if (D_1F8001FC & 0x4000) {
                menu->message = 11;
                menu->timer = 4;
                func_80020058(10, 10);
                menu->prompt++;
            }
        } else {
            if (D_1F8001FC & 0x80) {
                D_800F5DB8 = 0;
                func_8001FFE8(8);
            } else if (D_1F8001FC & 0x6000) {
                func_80020058(27, 28);
                return -1;
            }
        }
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
            if (format(D_800F55EC[menu->slot]) == 1) {
                retries = 0;
                menu->message = 12;
                menu->prompt = 4;
            }
        } while (--retries > 0);
        break;
    case 4:
        if (D_1F8001FC & 0x6000) {
            card->status = 0;
            menu->prompt = 0;
            menu->pollTimer = 1;
            return 1;
        }
        break;
    case 5:
        if (D_1F8001FC & 0x6000) {
            return -1;
        }
        break;
    }
    return 0;
}

extern CardState D_800F5DD0[];
extern s16 D_800F5DAC[];
extern s32 D_800F5DBC[], D_800F5DC4, D_800F5DC8;
extern s16 D_800F5D60, D_800F5D64, D_800F5D68;
s32 func_800E7ECC(CardMenu *, CardState *);

/* Poll both slots, select a card and run its file list or format prompt. */
s32 func_800E8EB8(void) {
    CardMenu *menu = (CardMenu *)D_800A3940;
    CardState *card;
    s32 i;

    switch (menu->phase) {
    case 0:
        menu->slot = 0;
        for (i = 0; i < 2; i++) {
            card = &D_800F5DD0[i];
            card->status = 0;
            card->poll = -3;
            card->lastPoll = -3;
            D_800F5DAC[i] = 0;
        }
        D_800F5DC4 = 0;
        D_800F5DC8 = 0;
        menu->message = 1;
        menu->pollTimer = 4;
        menu->timer = 1;
        menu->prompt = 0;
        menu->phase++;
        break;
    case 1:
        if (--menu->pollTimer == 0) {
            D_800F5DC8 = 1;
            menu->pollTimer = 30;
            for (i = 1; i >= 0; i--) {
                card = &D_800F5DD0[i];
                card->poll = func_800E7594(card, i);
                if (card->poll != card->lastPoll) {
                    card->lastPoll = card->poll;
                    if (card->status == 1 || card->status == -1) {
                        D_800F5DBC[i] = 1;
                        D_800F5DC4 = i + 1;
                    } else {
                        D_800F5DBC[i] = 0;
                    }
                }
            }
        }
        if (D_800F5DBC[0]) {
            if (D_800F5DBC[1]) {
                if ((D_1F8001FC & 0x80) && D_800F5DC4 == 2) {
                    D_800F5DC4 = 1;
                    func_8001FFE8(8);
                } else if ((D_1F8001FC & 0x20) && D_800F5DC4 == 1) {
                    D_800F5DC4 = 2;
                    func_8001FFE8(8);
                }
            } else {
                D_800F5DC4 = 1;
            }
        } else if (D_800F5DBC[1]) {
            D_800F5DC4 = 2;
        } else {
            D_800F5DC4 = 0;
        }
        if ((D_1F8001FC & 0x4000) && D_800F5DC4) {
            menu->slot = D_800F5DC4 - 1;
            func_80020058(10, 10);
            menu->message = 1;
            menu->pollTimer = 1;
            menu->prompt = 0;
            menu->phase++;
        } else if (D_1F8001FC & 0x2000) {
            func_80020058(27, 28);
            return -1;
        }
        break;
    case 2:
        card = &D_800F5DD0[menu->slot];
        if (--menu->pollTimer == 0) {
            menu->pollTimer = 90;
            card->poll = func_800E7594(card, menu->slot);
            if (card->poll != card->lastPoll) {
                card->lastPoll = card->poll;
                menu->prompt = 0;
            }
        }
        switch (card->poll) {
        case 0:
            switch (func_800E7ECC(menu, card)) {
            case -1:
                menu->phase--;
                break;
            case 1:
                return 1;
            }
            break;
        case 1:
            if (menu->saving) {
                if (func_800E8C84(menu, card) == -1) {
                    menu->phase--;
                }
            } else {
                menu->message = 4;
                if (D_1F8001FC & 0x2000) {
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
            if (D_1F8001FC & 0x2000) {
                card->lastPoll = 0;
                menu->pollTimer = 1;
                menu->phase--;
            }
            break;
        }
        break;
    case 3:
        if (D_800F5D60 - D_800F5D68 > 80) {
            menu->phase++;
        } else if (D_800F5D60 - D_800F5D68 < 0) {
            menu->phase++;
        } else {
            D_800F5D64 = D_800F5D60;
            menu->phase--;
        }
        break;
    case 4:
        if (D_800F5D60 != D_800F5D64) {
            if (D_800F5D60 - D_800F5D64 > 0) {
                D_800F5D64 += 8;
            } else {
                D_800F5D64 -= 8;
            }
            if (D_800F5D64 - D_800F5D68 > 40) {
                D_800F5D68 += 8;
            }
            if (D_800F5D64 - D_800F5D68 < 0) {
                D_800F5D68 -= 8;
            }
        } else {
            menu->phase = 2;
        }
        break;
    }
    return 0;
}

extern s32 D_800F5DB0, D_800F5DB4;

/* Apply directional repeat and update the save or load menu. */
s32 func_800E9438(void) {
    CardMenu *menu = (CardMenu *)D_800A3940;
    s32 held;
    s32 result;

    switch (menu->state) {
    case 0:
        menu->state++;
        menu->phase = 0;
        menu->prompt = 0;
        menu->unk3 = 0;
        /* Fall through. */
    case 1:
        held = D_8009C9D8[0] & 0xF0;
        if (held != D_800F5DB0) {
            D_800F5DB0 = held;
            D_800F5DB4 = 32;
        } else if (--D_800F5DB4 == 0) {
            D_800F5DB4 = 4;
            D_1F8001FC |= held;
        }
        switch (menu->mode) {
        case 4:
            menu->saving = 1;
            result = func_800E8EB8();
            break;
        case 5:
            menu->saving = 0;
            result = func_800E8EB8();
            break;
        }
        break;
    }
    /* Only states 0 and 1 with mode 4 or 5 produce a result. */
    return result;
}

/* NONMATCHING: 111/450 words differ, all register choice: save-block pointer vs slot (s0/s1, fixable by binding), glyph loop temporaries and the mfhi temporaries. */
INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E954C);

/* Stores the XOR checksum of the first n-1 bytes in the last byte. */
u8 func_800E9C54(u8 *p, s32 n) {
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
s32 func_800E9C94(u8 *p, s32 n) {
    s32 unused;
    u8 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        sum ^= *p++;
    }
    return *p == sum;
}
