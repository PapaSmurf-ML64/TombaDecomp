#include "common.h"

s16 SsVabOpenHeadWithMode(void *header, s16 bank, s32 mode, u32 address);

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

INCLUDE_ASM("asm/nonmatchings/psyq/libsnd/vs_vh", SsVabOpenHeadWithMode);
