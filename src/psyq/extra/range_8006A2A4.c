#include "retail_pad.h"

extern void (*D_80097514)(PadState *);

/* Send the mode request or the six-byte alignment for the current stage. */
void func_8006A2A4(PadState *pad) {
    s32 stage = pad->stage;

    switch (stage) {
    case 2:
        pad->request.fields.command = 0x44;
        pad->args = &pad->mode;
        pad->request.fields.argCount = stage;
        break;
    case 3:
        pad->request.fields.command = 0x4D;
        pad->args = pad->alignment;
        pad->request.fields.argCount = 6;
        break;
    }
}

/* Continue the current mode after stage two, or invoke the mode change callback. */
s32 func_8006A2F8(PadState *pad) {
    if (pad->sameMode) {
        if (pad->stage == 2)
            return 1;
        pad->stage = 0xFE;
    } else {
        D_80097514(pad);
    }
    return 0;
}

/* Set the controller configuration command and its single argument. */
void func_8006A358(PadState *pad, u8 value) {
    pad->request.fields.command = 0x43;
    pad->args = &pad->argument;
    pad->argument = value;
    pad->request.fields.argCount = 1;
}

/* Prepare the controller information request. */
void func_8006A378(PadState *pad) {
    pad->request.fields.command = 0x45;
    pad->args = 0;
    pad->request.fields.argCount = 0;
}

/* Probably: Request a mode by index. */
void func_8006A38C(PadState *pad, u8 index) {
    pad->request.fields.command = 0x4C;
    pad->args = &pad->argument;
    pad->argument = index;
    pad->request.fields.argCount = 1;
}

/* Probably: Request an actuator by index. */
void func_8006A3AC(PadState *pad, u8 index) {
    pad->request.fields.command = 0x46;
    pad->args = &pad->argument;
    pad->argument = index;
    pad->request.fields.argCount = 1;
}

/* Probably: Request an actuator combination by index. */
void func_8006A3CC(PadState *pad, u8 index) {
    pad->request.fields.command = 0x47;
    pad->args = &pad->argument;
    pad->argument = index;
    pad->request.fields.argCount = 1;
}

/* Prepare command 0x4B without arguments. */
void func_8006A3EC(PadState *pad) {
    pad->request.fields.command = 0x4B;
    pad->args = 0;
    pad->request.fields.argCount = 0;
}
