#include "common.h"

typedef void (*DmaHandler)(void);
DmaHandler DMACallback(s32 channel, DmaHandler handler);

/* Install the sound transfer callback on DMA channel four. */
DmaHandler _SpuDataCallback(DmaHandler handler) {
    return DMACallback(4, handler);
}
