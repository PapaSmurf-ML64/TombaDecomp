#include "common.h"

extern const char D_8001573C[], D_80015750[], D_80015758[];
extern void *memchr(const void *, int, int);

enum {
    LONG = 1, LONG_DOUBLE = 2, SHORT = 4, ALT = 8, LEFT = 16, ZERO = 32, PREFIX = 64
};

/* Each argument occupies one word, including values read as signed halfwords. */
#define NEXT(type) (*(type *)((args += 4) - 4))
#define NUMBER ((flags & LONG) ? NEXT(int) : (flags & SHORT) ? NEXT(s16) : NEXT(int))
#define DIGIT(c) ((c) < 128 && (D_8007FA71[c] & 4))

/* Parse formatting directives, write characters and track the converted field widths. */
int prnt(int stream, const char *format, char *args) {
    const u8 *fmt;
    int ch, total;
    int precision, printed;
    int flags;
    int length, field, padded;
    int i;
    /* The retail formatter keeps the trailing-zero loop even with no float conversion. */
    int minimum, trailing;
    u8 sign;
    char buffer[40];
    char *text;
    unsigned value, base;
    int width;
    const char *digits;

    if (!format)
        return 0;
    fmt = (const u8 *)format;
    digits = D_8001573C;
    total = 0;
    for (;;) {
        ch = *fmt;
        if (!ch)
            return total;
        if (ch != '%')
            goto literal;
        flags = 0;
        precision = -1;
        sign = 0;
        minimum = 0;
        trailing = 0;
        width = 0;
    parse:
        switch (*++fmt) {
        case 0:
            return total;
        case ' ':
            if (!sign)
                sign = ' ';
            goto parse;
        case '#':
            flags |= ALT;
            goto parse;
        case '*':
            width = NEXT(int);
            if (width >= 0)
                goto parse;
            width = -width;
        case '-':
            flags |= LEFT;
            goto parse;
        case '+':
            sign = '+';
            goto parse;
        case '.':
            if (*++fmt == '*') {
                i = NEXT(int);
            } else {
                i = 0;
                while (DIGIT(*fmt))
                    i = i * 10 + (*fmt++ - '0');
                fmt--;
            }
            precision = i < 0 ? -1 : i;
            goto parse;
        case '0':
            flags |= ZERO;
            goto parse;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            i = 0;
            do {
                i = i * 10 + (*fmt++ - '0');
            } while (DIGIT(*fmt));
            width = i;
            fmt--;
            goto parse;
        case 'L':
            flags |= LONG_DOUBLE;
            goto parse;
        case 'h':
            flags |= SHORT;
            goto parse;
        case 'l':
            flags |= LONG;
            goto parse;
        case 'c':
            text = buffer;
            *text = NEXT(int);
            length = 1;
            sign = 0;
            break;
        case 'D':
            flags |= LONG;
        case 'd':
        case 'i':
            value = NUMBER;
            base = 10;
            if ((int)value < 0) {
                value = -value;
                sign = '-';
            }
            goto number;
        case 'n':
            if (flags & LONG)
                *(int *)NEXT(int) = total;
            else if (flags & SHORT)
                *(s16 *)NEXT(int) = total;
            else
                *(int *)NEXT(int) = total;
            goto next;
        case 'O':
            flags |= LONG;
        case 'o':
            value = NUMBER;
            base = 8;
            goto unsigned_number;
        case 'p':
            value = NEXT(int);
            base = 16;
            goto unsigned_number;
        case 's':
            text = (char *)NEXT(int);
            if (!text)
                text = (char *)D_80015750;
            if (precision >= 0) {
                char *end = memchr(text, 0, precision);
                if (!end || (length = end - text) > precision)
                    length = precision;
            } else {
                length = strlen(text);
            }
            sign = 0;
            break;
        case 'U':
            flags |= LONG;
        case 'u':
            value = NUMBER;
            base = 10;
            goto unsigned_number;
        case 'X':
            digits = D_80015758;
        case 'x':
            value = NUMBER;
            base = 16;
            if ((flags & ALT) && value)
                flags |= PREFIX;
        unsigned_number:
            sign = 0;
        number:
            minimum = precision;
            if (minimum >= 0)
                flags &= ~ZERO;
            text = buffer + sizeof(buffer);
            if (value || minimum) {
                do {
                    *--text = digits[value % base];
                    value /= base;
                } while (value);
                digits = D_8001573C;
                if ((flags & ALT) && base == 8 && *text != '0')
                    *--text = '0';
            }
            length = buffer + sizeof(buffer) - text;
            break;
        default:
            goto unknown;
        }
        field = length + trailing;
        if (sign)
            field++;
        if (flags & PREFIX)
            field += 2;
        padded = minimum;
        if (padded < field)
            padded = field;
        if (!(flags & (LEFT | ZERO)) && width)
            for (i = padded; i < width; i++)
                putchar(' ');
        if (sign)
            putchar(sign);
        if (flags & PREFIX) {
            putchar('0');
            putchar(*fmt);
        }
        if ((flags & (LEFT | ZERO)) == ZERO)
            for (i = padded; i < width; i++)
                putchar('0');
        for (i = field; i < minimum; i++)
            putchar('0');
        for (i = length; --i >= 0;)
            putchar((u8)*text++);
        while (--trailing >= 0)
            putchar('0');
        if (flags & LEFT)
            for (i = padded; i < width; i++)
                putchar(' ');
        /* A separate result keeps width in its original stack slot. */
        printed = width;
        if (printed < padded)
            printed = padded;
        total += printed;
        goto next;
    unknown:
        total++;
        ch = *fmt;
    literal:
        /* Ordinary literal characters bypass the field count. */
        putchar(ch);
    next:
        fmt++;
    }
}
