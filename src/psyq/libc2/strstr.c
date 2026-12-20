#include "common.h"

/* Scan forward without retrying mismatches. A single-byte match returns the initial pointer. */
char *strstr(const char *text, const char *pattern) {
    int ch;
    int matching = 0;
    const char *next = pattern;
    const char *start = text;

    while ((ch = (u8)*text) != 0) {
        if (ch == (u8)*next++) {
            if (!*next)
                return (char *)start;
            if (!matching) {
                start = text;
                matching = 1;
            }
        } else {
            next = pattern;
            matching = 0;
        }
        text++;
    }
    return 0;
}
