#include "common.h"

typedef void (*IntrCallback)(void);
typedef IntrCallback (*IntrSetter)(s32 index, IntrCallback callback);

typedef struct {
    u16 active;
    u16 inCallback;
    IntrCallback callbacks[11];
    u16 enabled;
    u16 savedMask;
    u32 savedControl;
    u32 context[1036]; /* Saved registers and interrupt stack space. */
} IntrState;

typedef struct {
    u32 unk0;
    IntrSetter dma;
    IntrSetter interrupt;
    IntrState *(*start)(void);
    IntrState *(*stop)(void);
    IntrSetter vblank;
    IntrState *(*restart)(void);
} IntrTable;

extern IntrState D_80096418;
extern IntrTable *D_800974A0;
extern volatile u16 *D_800974A4;
extern volatile u16 *D_800974A8;
extern volatile u32 *D_800974AC;
extern s32 D_800974B0;
extern const char D_8001622C[], D_80016248[];

void memclr(u32 *words, s32 count);
s32 setjmp(u32 *context);
void trapIntr(void);
void HookEntryInt(u32 *context);
IntrSetter startIntrVSync(void);
IntrSetter startIntrDMA(void);
void func_8006853C(IntrTable *table);
void ReturnFromException(void);
void ResetEntryInt(void);

/* Start interrupt handling through the active callback table. */
void ResetCallback(void) {
    D_800974A0->start();
}

/* Set an interrupt callback through the active table. */
IntrCallback InterruptCallback(s32 index, IntrCallback callback) {
    return D_800974A0->interrupt(index, callback);
}

/* Set a DMA channel callback. */
IntrCallback DMACallback(s32 index, IntrCallback callback) {
    return D_800974A0->dma(index, callback);
}

/* Use vertical blank callback slot four. */
IntrCallback VSyncCallback(IntrCallback callback) {
    return D_800974A0->vblank(4, callback);
}

/* Set a numbered vertical blank callback. */
IntrCallback VSyncCallbacks(s32 index, IntrCallback callback) {
    return D_800974A0->vblank(index, callback);
}

/* Suspend interrupt callbacks. */
IntrState *StopCallback(void) {
    return D_800974A0->stop();
}

/* Resume interrupt callbacks. */
IntrState *RestartCallback(void) {
    return D_800974A0->restart();
}

/* Report whether the interrupt dispatcher is running. */
s32 CheckCallback(void) {
    return D_80096418.inCallback;
}

/* Read the hardware interrupt mask. */
u32 GetIntrMask(void) {
    return *D_800974A8;
}

/* Write the interrupt mask and return the old mask. */
u32 SetIntrMask(u32 mask) {
    u32 old = *D_800974A8;

    *D_800974A8 = mask;
    return old;
}

/* Initialize the interrupt state, entry context and callback setters once. */
IntrState *startIntr(void) {
    if (D_80096418.active) {
        return 0;
    }
    *D_800974A4 = *D_800974A8 = 0;
    *D_800974AC = 0x33333333;
    memclr((u32 *)&D_80096418, sizeof(D_80096418) / sizeof(u32));
    if (setjmp(D_80096418.context)) {
        trapIntr();
    }
    /* Replace the saved stack pointer before installing the context. */
    D_80096418.context[1] = (u32)&D_80096418.context[1016];
    HookEntryInt(D_80096418.context);
    D_80096418.active = 1;
    D_800974A0->vblank = startIntrVSync();
    D_800974A0->dma = startIntrDMA();
    func_8006853C(D_800974A0);
    ExitCriticalSection();
    return &D_80096418;
}

/* Acknowledge pending interrupts and report a persistently unhandled interrupt. */
void trapIntr(void) {
    s32 i;
    u16 pending;

    if (!D_80096418.active) {
        printf(D_8001622C, *D_800974A4);
        ReturnFromException();
    }
    D_80096418.inCallback = 1;
    while ((pending = D_80096418.enabled & *D_800974A4 & *D_800974A8)) {
        for (i = 0; pending && i < 11; i++, pending >>= 1) {
            if (pending & 1) {
                *D_800974A4 = ~(1 << i);
                if (D_80096418.callbacks[i]) {
                    D_80096418.callbacks[i]();
                }
            }
        }
    }
    if (*D_800974A4 & *D_800974A8) {
        if (D_800974B0++ > 2048) {
            printf(D_80016248, *D_800974A4, *D_800974A8);
            D_800974B0 = 0;
            *D_800974A4 = 0;
        }
    } else {
        D_800974B0 = 0;
    }
    D_80096418.inCallback = 0;
    ReturnFromException();
}

/* Swap one handler and update interrupt and counter settings while masked. */
IntrCallback setIntr(s32 index, IntrCallback callback) {
    IntrCallback old = D_80096418.callbacks[index];
    u32 mask;

    if (callback != old && D_80096418.active) {
        mask = *D_800974A8;
        *D_800974A8 = 0;
        if (callback) {
            D_80096418.callbacks[index] = callback;
            mask |= 1 << index;
            D_80096418.enabled |= 1 << index;
        } else {
            D_80096418.callbacks[index] = 0;
            mask &= ~(1 << index);
            D_80096418.enabled &= ~(1 << index);
        }
        if (!index) {
            ChangeClearPAD(!callback);
            ChangeClearRCnt(3, !callback);
        }
        if (index == 4) {
            ChangeClearRCnt(0, !callback);
        }
        if (index == 5) {
            ChangeClearRCnt(1, !callback);
        }
        if (index == 6) {
            ChangeClearRCnt(2, !callback);
        }
        *D_800974A8 = mask;
    }
    return old;
}

/* Save the current interrupt mask and control register before unhooking. */
IntrState *stopIntr(void) {
    IntrState *state = &D_80096418;

    if (!state->active) {
        return 0;
    }
    EnterCriticalSection();
    state->savedMask = *D_800974A8;
    state->savedControl = *D_800974AC;
    *D_800974A4 = *D_800974A8 = 0;
    *D_800974AC &= 0x77777777;
    ResetEntryInt();
    state->active = 0;
    return state;
}

/* Reinstall the saved context and restore interrupt settings. */
IntrState *restartIntr(void) {
    IntrState *result;

    if (!D_80096418.active) {
        HookEntryInt(D_80096418.context);
        D_80096418.active = 1;
        *D_800974A8 = D_80096418.savedMask;
        *D_800974AC = D_80096418.savedControl;
        ExitCriticalSection();
        result = &D_80096418;
    } else {
        result = 0;
    }
    return result;
}

/* Clear count words of interrupt state. */
void memclr(u32 *words, s32 count) {
    u8 unused[8]; /* Preserve the original stack frame. */
    s32 i = count - 1;

    if (count) {
        do {
            *words++ = 0;
        } while (--i != -1);
    }
}
