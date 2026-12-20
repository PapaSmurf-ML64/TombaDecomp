#include "retail_sound.h"

typedef struct {
    u8 unk0[8];
    u32 group, unkC;
} Program;

extern s16 D_8009C990;
extern u8 (*D_8009C900[])[32];

/* Select the active bank tables and the program's tone group. */
s32 _SsVmVSetUp(s16 bank, s16 program) {
    if (bank < 0 || bank >= 16 || D_8009E4A8[bank] != 1 ||
        program >= D_8009C990)
        return -1;
    D_8009C9EC = D_8009C8B8[bank];
    D_8009C9E0 = D_8009C868[bank];
    D_8009C9F4 = D_8009C900[bank];
    D_8009E488.bank = bank;
    D_8009E488.program = program;
    D_8009E488.group = ((Program *)D_8009C9E0)[program].group;
    return 0;
}
