#include "retail_sound.h"

/* Release the selected voice and cancel pending key-on requests for released voices. */
void _SsVmKeyOffNow(u8 unused) {
    u16 voice = D_8009E488.voice;
    u16 low, high;

    if (voice < 16) {
        low = 1 << voice;
        high = 0;
    } else {
        low = 0;
        high = 1 << (voice - 16);
    }
    D_8009B748[voice].state = 0;
    D_8009B748[voice].pitch = 0;
    D_8009B748[voice].unk0 = 0;
    D_800A3344 |= low;
    D_800A3346 |= high;
    D_8009B690 &= ~D_800A3344;
    D_8009B692 &= ~D_800A3346;
}
