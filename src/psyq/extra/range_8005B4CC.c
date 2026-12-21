#include "common.h"

typedef struct {
    char *name;
    u8 unk04[0x30];
    void *(*firstfile)(s32 *, char *, void *);
    u8 unk38[0x18];
} BiosDcb;

/* BIOS kernel device control block table pointer and byte size. */
#define BIOS_DCB_TABLE (*(BiosDcb **)0x150)
#define BIOS_DCB_SIZE  (*(u32 *)0x154)

extern void *(*D_8009B108)(s32 *, char *, void *);
extern char D_8009B110[];

extern s32 strcmp(const char *, const char *);
extern void *firstfile(char *, void *);

void *func_8005B668(s32 *fcb, char *name, void *dir);

/* Temporarily hook the matching device's firstfile handler and invoke firstfile. */
void *func_8005B4CC(s8 *name, void *dir) {
    s8 *src;
    s8 *dst;
    BiosDcb *dcb;
    BiosDcb *base;
    u32 count;
    s32 found;

    src = name;
    dst = (s8 *)D_8009B110;
    while (*src >= ';') {
        *dst++ = *src++;
    }
    *dst = '\0';

    count = BIOS_DCB_SIZE / sizeof(BiosDcb);
    base = BIOS_DCB_TABLE;
    for (dcb = base; dcb < base + count; dcb++) {
        if (dcb->name != NULL && strcmp(dcb->name, D_8009B110) == 0) {
            D_8009B108 = dcb->firstfile;
            found = 1;
            goto check_found;
        }
    }
    found = 0;
check_found:
    if (!found) {
        return NULL;
    }

    count = BIOS_DCB_SIZE / sizeof(BiosDcb);
    base = BIOS_DCB_TABLE;
    for (dcb = base; dcb < base + count; dcb++) {
        if (dcb->name != NULL && strcmp(dcb->name, D_8009B110) == 0) {
            dcb->firstfile = func_8005B668;
            break;
        }
    }

    return firstfile((char *)name, dir);
}

/* Force a non-zero initial FCB field, restore the original firstfile handler, and chain to it. */
void *func_8005B668(s32 *fcb, char *name, void *dir) {
    BiosDcb *dcb;
    BiosDcb *base;
    u32 count;
    void *(*orig)(s32 *, char *, void *);

    if (*fcb == 0) {
        *fcb = 1;
    }

    count = BIOS_DCB_SIZE / sizeof(BiosDcb);
    base = BIOS_DCB_TABLE;
    orig = D_8009B108;
    for (dcb = base; dcb < base + count; dcb++) {
        if (dcb->name != NULL && strcmp(dcb->name, D_8009B110) == 0) {
            dcb->firstfile = orig;
            break;
        }
    }

    return D_8009B108(fcb, name, dir);
}
