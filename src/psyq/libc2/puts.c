#include "common.h"

extern const u8 D_80016184[];
extern void putchar(int);

/* Write each byte through putchar, using the fallback string for null input. */
void puts(const u8 *s) {
    int ch;

    if (!s)
        s = D_80016184;
    while ((ch = *s++) != 0)
        putchar(ch);
}
