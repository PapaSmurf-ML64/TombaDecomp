#include "common.h"

typedef struct {
    u32 form;
    s32 ver;
    s32 id;
    u32 fsize;
    u16 reserved0;
    u16 ps;
    u16 ts;
    u8 vs;
    u8 mvol;
    u8 pan;
    u8 attr1;
    u8 attr2;
    u8 pad1B;
    u32 reserved1;
} VabHeader;

typedef struct {
    u8 tones;
    u8 mvol;
    u8 prior;
    u8 mode;
    u8 mpan;
    s8 reserved0;
    s16 attr;
    u32 reserved1;
    u16 wag0;
    u16 wag1;
} VabProgAttr;

extern u8 (*D_8009C900[])[32];
extern u32 D_800A3270[];
extern u32 D_800A32B8[];

s32 _spu_getInTransfer(void);
s32 SpuMalloc(s32 size);

s16 SsVabOpenHeadWithMode(u8 *header, s16 bank, s16 mode, u32 address);

/* Open a bank header with automatic placement. */
s16 SsVabOpenHead(void *header, s16 bank) {
    return SsVabOpenHeadWithMode(header, bank, 0, 0);
}

/* Use the caller's sound RAM address. */
s16 SsVabOpenHeadSticky(void *header, s16 bank, u32 address) {
    return SsVabOpenHeadWithMode(header, bank, 1, address);
}

/* Open a placeholder bank at the supplied address. */
s16 SsVabFakeHead(void *header, s16 bank, u32 address) {
    return SsVabOpenHeadWithMode(header, bank, 1, address);
}

/* Validate a VAB header, allocate a bank slot and SPU RAM, and record VAG offsets. */
s16 SsVabOpenHeadWithMode(u8 *header, s16 bank, s16 mode, u32 address) {
    u32 vag_sizes[256];
    s16 id = 16;
    VabHeader *hdr;
    VabProgAttr *prog;
    u8 *ptr;
    u16 *vag_table;
    u8 num_vags;
    u32 total_size;
    u32 spu_addr;
    s32 i;

    if (_spu_getInTransfer() == 1) {
        return -1;
    }
    _spu_setInTransfer(1);
    if (bank >= 16) {
        _spu_setInTransfer(0);
        return -1;
    }
    if (bank == -1) {
        for (i = 0; i < 16; i++) {
            if (D_8009E4A8[i] == 0) {
                D_8009E4A8[i] = 1;
                id = i;
                D_800A32B0++;
                break;
            }
        }
    } else if (D_8009E4A8[bank] == 0) {
        D_8009E4A8[bank] = 1;
        id = bank;
        D_800A32B0++;
    }
    if (id >= 16) {
        _spu_setInTransfer(0);
        return -1;
    }

    ptr = header;
    D_8009C8B8[id] = ptr;
    ptr += sizeof(VabHeader);
    hdr = (VabHeader *)header;
    if ((hdr->form >> 8) != 0x564142) {
        D_8009E4A8[id] = 0;
        _spu_setInTransfer(0);
        D_800A32B0--;
        return -1;
    }
    if ((hdr->form & 0xFF) == 'p' && hdr->ver >= 5) {
        D_8009C990 = 128;
    } else {
        D_8009C990 = 64;
    }
    if (hdr->ps > D_8009C990) {
        D_8009E4A8[id] = 0;
        _spu_setInTransfer(0);
        D_800A32B0--;
        return -1;
    }

    D_8009C868[id] = (u8 (*)[16])ptr;
    prog = (VabProgAttr *)ptr;
    ptr += D_8009C990 * sizeof(VabProgAttr);
    total_size = 0;
    for (i = 0; i < D_8009C990; i++) {
        prog[i].reserved1 = total_size;
        if (prog[i].tones != 0) {
            total_size++;
        }
    }

    total_size = 0;
    D_8009C900[id] = (u8 (*)[32])ptr;
    ptr += hdr->ps * 512;
    num_vags = hdr->vs;
    vag_table = (u16 *)ptr;
    for (i = 0; i < 256; i++) {
        if (i <= num_vags) {
            u32 sz = *vag_table;
            if (hdr->ver >= 5) {
                vag_sizes[i] = sz << 3;
            } else {
                vag_sizes[i] = sz << 2;
            }
            total_size += vag_sizes[i];
        }
        vag_table++;
    }

    if (mode == 0) {
        spu_addr = SpuMalloc(total_size);
        if (spu_addr == (u32)-1) {
            D_8009E4A8[id] = 0;
            _spu_setInTransfer(0);
            D_800A32B0--;
            return -1;
        }
    } else {
        spu_addr = address;
    }
    if (spu_addr + total_size > 0x80000) {
        D_8009E4A8[id] = 0;
        _spu_setInTransfer(0);
        D_800A32B0--;
        return -1;
    }

    D_800A32B8[id] = spu_addr;
    total_size = 0;
    for (i = 0; i <= num_vags; i++) {
        total_size += vag_sizes[i];
        if ((i & 1) == 0) {
            prog[i / 2].wag0 = (spu_addr + total_size) >> 3;
        } else {
            prog[i / 2].wag1 = (spu_addr + total_size) >> 3;
        }
    }
    D_800A3270[id] = total_size;
    D_8009E4A8[id] = 2;
    return id;
}
