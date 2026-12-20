#include "retail_pad.h"

/* Save the completed command and clear the current command. */
void func_8006ACA8(PadState *pad) {
    pad->request.fields.lastCommand = pad->request.fields.command;
    pad->request.fields.command = 0;
}

/* Read the next outgoing byte according to the command and enabled slots. */
s32 func_8006ACB8(PadState *pad) {
    s32 index = pad->txIndex - 3;

    switch (pad->request.fields.command) {
    case 0:
        if (index < 6 && !pad->enabled[index]) {
            return 0;
        }
        return index < pad->request.fields.outputSize ? pad->output[index] : 0;
    case 0x4D:
        return index < pad->request.fields.argCount ? pad->args[index] : 255;
    default:
        return index < pad->request.fields.argCount ? pad->args[index] : 0;
    }
}
