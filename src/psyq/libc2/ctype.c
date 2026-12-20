#include "common.h"

/* Convert lowercase bytes using the character class table. */
int toupper(int value) {
    u8 ch = value;

    if (D_8007FA71[ch] & 2)
        ch -= 32;
    return ch;
}

/* Convert uppercase bytes using the character class table. */
int tolower(int value) {
    u8 ch = value;

    if (D_8007FA71[ch] & 1)
        ch += 32;
    return ch;
}
