#include "common.h"

extern u8 D_8009B763[];
extern s16 D_8009B74C[];
extern u16 *D_8009764C;

/* Reset the voice and clear both SPU noise enable registers. */
void vmNoiseOff(u8 voice) {
    D_8009B763[voice * 52] = 0;
    D_8009B74C[voice * 26] = 0;
    D_8009764C[0x194 / 2] = 0;
    D_8009764C[0x196 / 2] = 0;
}
