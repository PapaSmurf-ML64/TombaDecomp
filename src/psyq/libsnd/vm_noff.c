#include "common.h"

/* Reset the voice and clear both SPU noise enable registers. */
void vmNoiseOff(u8 voice) {
    D_8009B763[voice][0] = 0;
    D_8009B74C[voice * 26] = 0;
    D_8009764C[0x194 / 2] = 0;
    D_8009764C[0x196 / 2] = 0;
}
