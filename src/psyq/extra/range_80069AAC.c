#include "retail_pad.h"

void func_8006A378(PadState *pad);

/* Set the output buffer and its size. */
void func_80069AAC(PadState *pad, u8 *output, u8 size) {
    pad->output = output;
    pad->request.fields.outputSize = size;
}

/* Set a command and its argument buffer. */
void func_80069AB8(PadState *pad, u8 command, u8 *args, u8 count) {
    pad->request.fields.command = command;
    pad->args = args;
    pad->request.fields.argCount = count;
}

/* Issue the command for the current stage. */
void func_80069AC8(PadState *pad) {
    switch (pad->stage) {
    case 2:
        func_8006A378(pad);
        break;
    case 3:
        func_8006A38C(pad, pad->unkE4);
        break;
    case 4:
        func_8006A3CC(pad, pad->index);
        break;
    }
}
