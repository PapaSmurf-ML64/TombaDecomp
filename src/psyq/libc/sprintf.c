#include "common.h"

typedef struct {
    u32 left : 1;
    u32 plus : 1;
    u32 alt : 1;
    u32 zero : 1;
    u32 has_prec : 1;
    u32 is_short : 1;
    u32 is_long : 1;
    u32 is_ldbl : 1;
    u8 sign;
    s32 width;
    s32 prec;
} FmtSpec;

extern const FmtSpec D_8007FAF4;
extern const char D_80015950[];
extern const char D_80015964[];

extern void *memchr(const void *, int, int);
extern void *memmove(void *dest, const void *src, u32 size);

/* Advance va_list in its stack slot via address-taken pointer update. */
#define NEXT(ap, type) (*(type *)((*(char **)&(ap) += 4) - 4))

/* Format arguments into dest according to fmt and return the written length. */
s32 sprintf(char *dest, const char *fmt, ...) {
    char buf[512];
    FmtSpec spec;
    char *ap;
    s32 count;
    s32 len;
    char *p;
    u32 val;
    s32 ch;
    const char *digits;

    ap = (char *)&fmt + 4;
    count = 0;
    /* Cast away const on format reads to preserve the original store/load order. */
    while ((ch = *(u8 *)fmt) != 0) {
        if (ch != '%') {
            dest[count++] = ch;
        } else {
            spec = D_8007FAF4;
            for (;;) {
                ch = *(u8 *)++fmt;
                if (ch == '-') {
                    spec.left = 1;
                } else if (ch == '+') {
                    spec.plus = 1;
                } else if (ch == ' ') {
                    spec.sign = ch;
                } else if (ch == '#') {
                    spec.alt = 1;
                } else if (ch == '0') {
                    spec.zero = 1;
                } else {
                    break;
                }
            }
            if (ch == '*') {
                spec.width = NEXT(ap, s32);
                if (spec.width < 0) {
                    spec.width = -spec.width;
                    spec.left = 1;
                }
                ch = *(u8 *)++fmt;
            } else {
                while (ch >= '0' && ch <= '9') {
                    spec.width = spec.width * 10 + (ch - '0');
                    ch = *(u8 *)++fmt;
                }
            }
            if (ch == '.') {
                ch = *(u8 *)++fmt;
                if (ch == '*') {
                    spec.prec = NEXT(ap, s32);
                    ch = *(u8 *)++fmt;
                } else {
                    while (ch >= '0' && ch <= '9') {
                        spec.prec = spec.prec * 10 + (ch - '0');
                        ch = *(u8 *)++fmt;
                    }
                }
                if (spec.prec >= 0) {
                    spec.has_prec = 1;
                }
            }
            p = buf + sizeof(buf);
            if (spec.left) {
                spec.zero = 0;
            }
        reswitch:
            switch (ch) {
            case 'h':
                spec.is_short = 1;
                ch = *(u8 *)++fmt;
                goto reswitch;
            case 'l':
                spec.is_long = 1;
                ch = *(u8 *)++fmt;
                goto reswitch;
            case 'L':
                spec.is_ldbl = 1;
                ch = *(u8 *)++fmt;
                goto reswitch;
            case 'd':
            case 'i':
                val = spec.is_long ? NEXT(ap, long) : NEXT(ap, int);
                if (spec.is_short) {
                    val = (s16)val;
                }
                if ((s32)val < 0) {
                    val = -val;
                    spec.sign = '-';
                } else if (spec.plus) {
                    spec.sign = '+';
                }
                goto decimal;
            case 'u':
                val = spec.is_long ? NEXT(ap, unsigned long) : NEXT(ap, unsigned int);
                if (spec.is_short) {
                    val = (u16)val;
                }
                spec.sign = 0;
            decimal:
                if (!spec.has_prec) {
                    if (spec.zero) {
                        spec.prec = spec.width;
                        if (spec.sign) {
                            spec.prec--;
                        }
                    }
                    if (spec.prec <= 0) {
                        spec.prec = 1;
                    }
                }
                len = 0;
                while (val != 0) {
                    *--p = val % 10 + '0';
                    val /= 10;
                    len++;
                }
                while (len < spec.prec) {
                    *--p = '0';
                    len++;
                }
                if (spec.sign) {
                    *--p = spec.sign;
                    len++;
                }
                break;
            case 'o':
                val = spec.is_long ? NEXT(ap, unsigned long) : NEXT(ap, unsigned int);
                if (spec.is_short) {
                    val = (u16)val;
                }
                if (!spec.has_prec) {
                    if (spec.zero) {
                        spec.prec = spec.width;
                    }
                    if (spec.prec <= 0) {
                        spec.prec = 1;
                    }
                }
                len = 0;
                while (val != 0) {
                    *--p = (val & 7) + '0';
                    val >>= 3;
                    len++;
                }
                if (spec.alt && len != 0 && *p != '0') {
                    *--p = '0';
                    len++;
                }
                while (len < spec.prec) {
                    *--p = '0';
                    len++;
                }
                break;
            case 'p':
                spec.prec = 8;
                spec.has_prec = 1;
                spec.is_long = 1;
                /* fallthrough */
            case 'X':
                digits = D_80015950;
                goto hex;
            case 'x':
                digits = D_80015964;
            hex:
                val = spec.is_long ? NEXT(ap, unsigned long) : NEXT(ap, unsigned int);
                if (spec.is_short) {
                    val = (u16)val;
                }
                if (!spec.has_prec) {
                    if (spec.zero) {
                        spec.prec = spec.width;
                        if (spec.alt) {
                            spec.prec -= 2;
                        }
                    }
                    if (spec.prec <= 0) {
                        spec.prec = 1;
                    }
                }
                len = 0;
                while (val != 0) {
                    *--p = digits[val & 0xF];
                    val >>= 4;
                    len++;
                }
                while (len < spec.prec) {
                    *--p = '0';
                    len++;
                }
                if (spec.alt) {
                    *--p = ch;
                    *--p = '0';
                    len += 2;
                }
                break;
            case 'c':
                *--p = NEXT(ap, s32);
                len = 1;
                break;
            case 's':
                p = NEXT(ap, char *);
                if (spec.alt) {
                    len = (u8)*p++;
                    if (spec.has_prec && spec.prec < len) {
                        len = spec.prec;
                    }
                } else if (!spec.has_prec) {
                    len = strlen(p);
                } else {
                    char *end = memchr(p, 0, spec.prec);
                    len = end ? end - p : spec.prec;
                }
                break;
            case 'n':
                p = NEXT(ap, char *);
                if (spec.is_short) {
                    *(s16 *)p = count;
                } else if (spec.is_long) {
                    *(long *)p = count;
                } else {
                    *(int *)p = count;
                }
                goto next;
            default:
                if (ch != '%') {
                    goto done;
                }
                dest[count++] = ch;
                goto next;
            }
            if (len < spec.width && !spec.left) {
                while (len < spec.width) {
                    dest[count++] = ' ';
                    spec.width--;
                }
            }
            memmove(dest + count, p, len);
            count += len;
            while (len < spec.width) {
                dest[count++] = ' ';
                len++;
            }
        }
    next:
        fmt++;
    }
done:
    dest[count] = '\0';
    return count;
}
