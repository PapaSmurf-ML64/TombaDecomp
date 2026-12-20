#include "common.h"

extern u32 D_8009B138;

/* Advance the generator and return bits 16 through 30 of the new state. */
int rand(void) {
    D_8009B138 = D_8009B138 * 1103515245 + 12345;
    return (D_8009B138 >> 16) & 32767;
}

/* Set the generator state for the next draw. */
void srand(u32 seed) {
    D_8009B138 = seed;
}
