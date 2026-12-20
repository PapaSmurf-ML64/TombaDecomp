#include "common.h"

typedef void (*DmaHandler)(void);

/* Install the sound transfer callback on DMA channel four. */
DmaHandler _SpuDataCallback(DmaHandler handler) {
    return DMACallback(4, handler);
}
