#include "common.h"

extern int write(int, void *, int);
extern int D_8009B140;

/* Expand tabs to eight-column stops and insert a carriage return before line feeds. */
void putchar(int value) {
    u8 ch = value;

    switch (ch) {
    case '\n':
        putchar('\r');
        D_8009B140 = 0;
        break;
    case '\t':
        do {
            putchar(' ');
        } while (D_8009B140 & 7);
        return;
    default:
        if (D_8007FA71[ch] & 0x97)
            D_8009B140++;
        break;
    }
    write(1, &ch, 1);
}
