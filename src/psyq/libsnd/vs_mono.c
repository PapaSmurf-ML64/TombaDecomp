#include "common.h"

extern s16 D_8009C964;

/* Enable mono mixing. */
void SsSetMono(void) {
    D_8009C964 = 1;
}

/* Restore stereo mixing. */
void SsSetStereo(void) {
    D_8009C964 = 0;
}
