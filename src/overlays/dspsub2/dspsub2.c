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

/* Text draw request at 0x800F5D48 used by func_800EB0DC. */
typedef struct DspText {
    s16 x;
    s16 y;
    s16 kind;
    u16 clut;
    u8 pad8[0x10 - 0x8];
    void *data;  /* 0x10 */
    void *font;  /* 0x14 */
} DspText;
extern DspText D_800F5D48;
extern void **D_800F5C10[];
extern u8 D_800ECD90[];


INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E738C);

typedef struct {
    char names[15][20];
    u8 pad12C[0x142 - 0x12C];
    s16 unk142;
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
        card->unk142 = -2;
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
        card->unk142 = -2;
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

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E8C84);

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E8EB8);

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

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800E9CDC);

extern s16 D_800F5700[];
extern s16 D_800F5760[];
extern void func_800EA524(s16 *text, s16 x, s16 y);
extern void func_800EA6B8(s16 x, s16 y);

/* Window rectangle passed to func_8004C258. */
typedef struct DspWin {
    u8 pad0[8];
    s16 x, y, w, h;
    s16 unk10;
} DspWin;

/* Probably a yes/no prompt: draws the two option labels (if enabled), the
   cursor on option `sel` (1 or 2) and the window frame. */
void func_800EA448(s32 opt1, s32 opt2, s32 sel) {
    DspWin w;

    if (sel != 0) {
        if (opt1 != 0) {
            func_800EA524(D_800F5700, 0x68, 0x78);
        }
        if (opt2 != 0) {
            func_800EA524(D_800F5760, 0xA8, 0x78);
        }
        if (sel == 1) {
            func_800EA6B8(0x68, 0x70);
        } else if (sel == 2) {
            func_800EA6B8(0xA8, 0x70);
        }
        D_800F5D48.kind = 1;
        func_8004F24C(1, 1);
        w.unk10 = -1;
        w.x = 0x60;
        w.y = 0x68;
        w.w = 0x80;
        w.h = 0x20;
        func_8004C258(&w, 0, 0x14);
    }
}

typedef struct {
    u32 tag : 24;
    u32 len : 8;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} CardSprite;

/* Each list loop binds cursor to v0 to read the next entry before advancing
   the primitive buffer. Keeping a local sprite pointer shares the base address. */
#define CARD_SPRITE ((CardSprite *)0x1F800000)

/* Draw the sprite list for a menu option. */
void func_800EA524(s16 *p, s16 x, s16 y) {
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;

    do {
        sprite->len = 4;
        sprite->code = 0x64;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = x + p[0];
        sprite->y = y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        sprite->clut = GetClut(p[6], p[7]);
        prim = (u32 *)D_1F800164;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)D_1F8001E0;
        ((CardSprite *)prim)->tag = ot[1];
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = D_1F800164;
        p += 8;
        next = *p;
        D_1F800164 = cursor + sizeof(CardSprite);
    } while (next != -1);
}

/* Draws a 0x30 x 0x10 green tile at (x, y) (probably a cursor). */
void func_800EA6B8(s16 x, s16 y) {
    u32 *prim;

    SCR->x0 = x;
    prim = (u32 *)D_1F800164;
    SCR->len = 3;
    SCR->code = 0x60;
    SCR->r0 = 0;
    SCR->g0 = 0xFF;
    SCR->b0 = 0;
    SCR->code = 0x60;
    SCR->y0 = y;
    SCR->w = 0x30;
    SCR->h = 0x10;
    *(STile *)prim = *SCR;
    {
        u32 *ot = (u32 *)D_1F8001E0;
        *prim = (*prim & 0xFF000000) | (ot[1] & 0xFFFFFF);
        D_1F800164 += 0x10;
        ot[1] = (ot[1] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }
}

extern s16 D_800F57C0[], D_800F5810[];
extern void *D_800F566C;

/* Draw either menu list, with an inset message for the second list. */
void func_800EA7A4(s32 kind, s32 depth, s32 palette, s32 bright) {
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;
    s16 *p;
    s16 x, y;

    if (!kind) {
        p = D_800F57C0;
    } else {
        s16 *pos = &D_800F5D48.x;

        D_800F5D48.kind = 4;
        x = *pos;
        y = D_800F5D48.y;
        *pos += 16;
        D_800F5D48.y += 16;
        D_800F5D48.clut = GetClut(336, 496);
        p = D_800F5810;
        D_800F5D48.font = D_800ECD90;
        D_800F5D48.data = D_800F566C;
        func_800EB0DC(6, 0);
        *pos = x;
        D_800F5D48.y = y;
    }

    do {
        sprite->len = 4;
        sprite->code = 0x64;
        if (bright) {
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
        } else {
            sprite->r = 80;
            sprite->g = 80;
            sprite->b = 80;
        }
        sprite->code &= ~2;
        sprite->x = D_800F5D48.x + p[0];
        sprite->y = D_800F5D48.y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        if ((u32)p >= (u32)D_800F5810) {
            sprite->clut = GetClut(320, palette + 496);
        } else {
            sprite->clut = GetClut(p[6], p[7]);
        }
        prim = (u32 *)D_1F800164;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)D_1F8001E0;
        ((CardSprite *)prim)->tag = ot[depth + 4];
        ot[depth + 4] = (ot[depth + 4] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = D_1F800164;
        p += 8;
        next = *p;
        D_1F800164 = cursor + sizeof(CardSprite);
    } while (next != -1);
    D_800F5D48.kind = 1;
    func_8004F24C(1, depth + 4);
}

extern s16 D_800F5850[];

/* Draw the fixed menu sprite list at the requested depth. */
void func_800EAA50(s32 depth, s16 x, s16 y) {
    register u8 *cursor asm("v0");
    s32 next;
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;
    s16 *p = D_800F5850;

    do {
        sprite->len = 4;
        sprite->code = 0x65;
        sprite->r = 128;
        sprite->g = 128;
        sprite->b = 128;
        sprite->code &= ~2;
        sprite->x = x + p[0];
        sprite->y = y + p[1];
        sprite->u = p[2];
        sprite->v = p[3];
        sprite->w = p[4];
        sprite->h = p[5];
        sprite->clut = GetClut(304, 498);
        prim = (u32 *)D_1F800164;
        *(CardSprite *)prim = *sprite;
        ot = (u32 *)D_1F8001E0;
        ((CardSprite *)prim)->tag = ot[depth];
        ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        cursor = D_1F800164;
        p += 8;
        next = *p;
        D_1F800164 = cursor + sizeof(CardSprite);
    } while (next != -1);
    func_8004F24C(D_800F5D48.kind, depth);
}

/* Draw either of the two texture rows at the requested depth. */
void func_800EAC00(s32 row, s32 depth, s16 x, s16 y) {
    /* Reuse v0 for both command writes and a3 for the low 24 bits of each link. */
    register s32 value asm("v0");
    register u32 mask asm("a3");
    u32 *prim;
    u32 *ot;
    CardSprite *sprite = CARD_SPRITE;

    value = 4;
    sprite->len = value;
    value = 0x65;
    sprite->code = value;
    value = 128;
    sprite->r = value;
    sprite->g = value;
    sprite->b = value;
    value = 0x65;
    sprite->code = value;
    sprite->x = x;
    sprite->y = y;
    if (row) {
        sprite->u = 168;
        sprite->v = 120;
    } else {
        sprite->u = 168;
        sprite->v = 136;
    }
    sprite->w = 40;
    sprite->h = 16;
    sprite->clut = GetClut(304, 499);
    mask = 0xFFFFFF;
    prim = (u32 *)D_1F800164;
    *(CardSprite *)prim = *sprite;
    ot = (u32 *)D_1F8001E0;
    *prim = (*prim & 0xFF000000) | (ot[depth] & mask);
    ot[depth] = (ot[depth] & 0xFF000000) | ((u32)prim & mask);
    D_1F800164 += sizeof(CardSprite);
    func_8004F24C(D_800F5D48.kind, depth);
}

extern s16 D_800F5880[][4];
extern s16 D_800F5920[][2], D_800F5928[][2], D_800F5930[][2];
extern s32 D_800F5DB8;
extern void *D_800F5630[], *D_800F5678;

/* Draw the card prompt, its optional selection marker and the footer. */
void func_800EAD70(s32 index) {
    DspWin w;
    s16 *rect = D_800F5880[index];
    s16 x = rect[0] - (s16)(rect[2] / 2 - 160);
    s16 y = rect[1] - (s16)(rect[3] / 2 - 112);
    STile *tile = SCR;
    STile *prim;

    D_800F5D48.x = x + 8;
    D_800F5D48.y = y + 8;
    D_800F5D48.kind = 4;
    D_800F5D48.clut = GetClut(336, 496);
    D_800F5D48.data = D_800F5630[index];
    D_800F5D48.font = D_800ECD90;
    func_800EB0DC(1, 1);
    if (index == 7 || index == 12 || index == 16) {
        tile->len = 3;
        tile->code = 0x60;
        tile->r0 = 0;
        tile->g0 = 255;
        tile->b0 = 0;
        tile->code &= ~2;
        switch (index) {
        case 7:
            tile->x0 = x + D_800F5920[D_800F5DB8][0];
            tile->y0 = y + D_800F5920[D_800F5DB8][1];
            break;
        case 12:
            tile->x0 = x + D_800F5928[D_800F5DB8][0];
            tile->y0 = y + D_800F5928[D_800F5DB8][1];
            break;
        case 16:
            tile->x0 = x + D_800F5930[D_800F5DB8][0];
            tile->y0 = y + D_800F5930[D_800F5DB8][1];
            break;
        }
        tile->w = 24;
        tile->h = 12;
        prim = (STile *)D_1F800164;
        *prim = *tile;
        prim->addr = ((STile *)(D_1F8001E0 + 4))->addr;
        ((STile *)(D_1F8001E0 + 4))->addr = (u32)prim;
        D_1F800164 += sizeof(*prim);
    }
    w.unk10 = -1;
    w.x = x;
    w.y = y;
    w.w = rect[2];
    w.h = rect[3];
    func_8004C258(&w, 0, 20);
    D_800F5D48.x = 40;
    D_800F5D48.y = 196;
    D_800F5D48.kind = 4;
    D_800F5D48.clut = GetClut(336, 496);
    D_800F5D48.data = D_800F5678;
    D_800F5D48.font = D_800ECD90;
    func_800EB0DC(1, 1);
}

INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB0DC);

/* NONMATCHING: label offset and digit loop registers differ, 204/329 words. */
INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB358);

/* NONMATCHING: digit extraction scheduling and brightness registers differ, 40/242 words. */
INCLUDE_ASM("asm/overlays/dspsub2/nonmatchings/dspsub2", func_800EB87C);

extern u16 D_800F5954[], D_800F5956[], D_800F5958[], D_800F595A[];

/* Draw two decimal digits, optionally suppressing the leading zero. */
void func_800EBC44(s32 n, s16 x, s16 y, s32 leadingZero) {
    u8 digits[2];
    u8 *digit;
    s32 i;
    /* Keep the column separate from the sprite tag mask across the loop. */
    register s32 column __asm__("s4");
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    FrameBuffer *page;
    u32 *mode;
    /* Keep the mode packet address mask separate from its length mask. */
    register u32 mask __asm__("$5");

    digits[1] = n % 10;
    digits[0] = n / 10 % 10;
    digit = digits;
    column = 0;
    for (i = 0; i < 2; i++, digit++) {
        if (i || *digit || leadingZero) {
            s32 command = 0x65;
            sprite->len = 4;
            sprite->code = command;
            sprite->r = 128;
            sprite->g = 128;
            sprite->b = 128;
            sprite->x = x + column * 8;
            sprite->y = y;
            column++;
            sprite->u = D_800F5954[*digit * 8];
            sprite->v = D_800F5956[*digit * 8];
            sprite->w = D_800F5958[*digit * 8];
            sprite->h = D_800F595A[*digit * 8];
            sprite->clut = GetClut(304, 496);
            prim = (u32 *)D_1F800164;
            *(CardSprite *)prim = *sprite;
            ot = (u32 *)D_1F8001E0;
            ((CardSprite *)prim)->tag = ot[6];
            ((CardSprite *)&ot[6])->tag = (u32)prim;
            D_1F800164 += sizeof(CardSprite);
        }
    }
    mode = (u32 *)D_1F800164;
    SetDrawMode(mode, 0, 0, (u16)GetTPage(0, 0, 64, 0), NULL);
    mask = 0xFFFFFF;
    page = (FrameBuffer *)D_1F8001E0;
    *mode = (*mode & 0xFF000000) | (page->ot[6] & mask);
    D_1F800164 += 12;
    page->ot[6] = (page->ot[6] & 0xFF000000) | ((u32)mode & mask);
}

/* Draws text `idx` of message table `table` at (x, y). */
void func_800EBF1C(s32 table, s32 idx, s16 x, s16 y) {
    D_800F5D48.x = x;
    D_800F5D48.y = y;
    D_800F5D48.kind = 4;
    D_800F5D48.clut = GetClut(0x150, 0x1F0);
    D_800F5D48.data = D_800F5C10[table][idx];
    D_800F5D48.font = D_800ECD90;
    func_800EB0DC(5, 0);
}

extern u16 D_800F5C60[], D_800F5C62[];

/* Submit a 16 by 16 sprite and set its texture page in ordering table entry 2. */
void func_800EBFBC(s32 index, s16 x, s16 y) {
    /* A separate command temporary keeps the X store before the packet header. */
    s32 value;
    CardSprite *sprite = CARD_SPRITE;
    u32 *prim;
    u32 *ot;
    u32 *page;

    sprite->x = x;
    sprite->len = 4;
    value = 0x65;
    sprite->code = value;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->y = y;
    sprite->u = D_800F5C60[index * 2];
    sprite->v = D_800F5C62[index * 2];
    sprite->w = 16;
    sprite->h = 16;
    sprite->clut = GetClut(304, 496);
    prim = (u32 *)D_1F800164;
    *(CardSprite *)prim = *sprite;
    ot = (u32 *)D_1F8001E0;
    ((CardSprite *)prim)->tag = ot[2];
    ((CardSprite *)&ot[2])->tag = (u32)prim;
    D_1F800164 += sizeof(CardSprite);
    prim = (u32 *)D_1F800164;
    SetDrawMode(prim, 0, 0, (u16)GetTPage(0, 0, 64, 0), NULL);
    page = (u32 *)D_1F8001E0;
    ((CardSprite *)prim)->tag = page[2];
    ((CardSprite *)&page[2])->tag = (u32)prim;
    D_1F800164 += 12;
}
