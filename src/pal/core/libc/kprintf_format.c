/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00127D98. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef s32 (*Out)(s32, s32 *, s32);
extern s32 printf_float_exponent(Out out, s32 a1, s32 *a2, double value);
extern char kprintf_hex_digits_lower[];
extern char kprintf_hex_digits_upper[];

/* Minimal printf engine: formats fmt with the arguments at ap, sending each character (and a
   final 0) to the put callback. Handles flags, width, precision and d i u o x X e f s c p.
   Returns the number of characters counted. */
s32 kprintf_format(Out put, s32 cookie, s32 remaining, const char *fmt, char *ap) {
    char buf[32];
    char prefix[32];
    char *ep = &buf[31];
    s32 flags, width, precision, prefix_length;
    s32 count = 0;
    s32 len, i;
    s32 pad_char;
    u64 n;
    s64 sn;
    char *cp, *start, *tab;
    float f;

    while (*fmt) {
        flags = 0;
        width = 0;
        precision = 0;
        prefix_length = 0;
        if (*fmt == '%') {
        reswitch:
            switch (*++fmt) {
            case '-':
                flags |= 1;
                goto reswitch;
            case '+':
                flags |= 2;
                goto reswitch;
            case '0':
                flags |= 4;
                goto reswitch;
            case '1': case '2': case '3': case '4': case '5':
            case '6': case '7': case '8': case '9':
                i = 0;
                do {
                    i = i * 10 + (*fmt - '0');
                    fmt++;
                } while (*fmt >= '0' && *fmt <= '9');
                width = i;
                if (*fmt == 0) goto next;
                fmt--;
                goto reswitch;
            case '.':
                fmt++;
                flags |= 0x20;
                if (*fmt == '*') {
                    i = (ap += 8, *(s32 *)(ap - 8));
                    precision = i >= -1 ? i : -1;
                    goto reswitch;
                }
                i = 0;
                if (*fmt >= '0' && *fmt <= '9') {
                    do {
                        i = i * 10 + (*fmt - '0');
                        fmt++;
                    } while (*fmt >= '0' && *fmt <= '9');
                }
                precision = i >= -1 ? i : -1;
                if (*fmt == 0) goto next;
                fmt--;
                goto reswitch;
            case ' ':
                flags |= 8;
                goto reswitch;
            case '#':
                flags |= 0x10;
                goto reswitch;
            case 'l':
                flags |= 0x40;
                goto reswitch;
            case 'h':
                flags |= 0x80;
                goto reswitch;
            case 'o':
                if (flags & 0x40) {
                    n = (ap += 8, *(u64 *)(ap - 8));
                } else if (flags & 0x80) {
                    n = (u16)(ap += 8, *(u32 *)(ap - 8));
                } else {
                    n = (ap += 8, *(u32 *)(ap - 8));
                }
                cp = ep;
                if (n == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = (n & 7) + '0';
                        n >>= 3;
                    } while (n);
                    if (flags & 0x10) {
                        *cp-- = '0';
                    }
                }
                start = cp + 1;
                len = ep - cp;
                break;
            case 'x':
                tab = kprintf_hex_digits_lower;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'x';
                    prefix_length = 2;
                }
                goto hex;
            case 'X':
                tab = kprintf_hex_digits_upper;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'X';
                    prefix_length = 2;
                }
            hex:
                if (flags & 0x40) {
                    n = (ap += 8, *(u64 *)(ap - 8));
                } else if (flags & 0x80) {
                    n = (u16)(ap += 8, *(u32 *)(ap - 8));
                } else {
                    n = (ap += 8, *(u32 *)(ap - 8));
                }
                cp = ep;
                if (n == 0) {
                    prefix_length = 0;
                    if (!(flags & 0x20) || precision != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = tab[(s32)(n & 0xF)];
                        n >>= 4;
                    } while (n);
                }
                start = cp + 1;
                len = ep - cp;
                break;
            case 'd':
            case 'i':
                if (flags & 0x40) {
                    sn = (ap += 8, *(s64 *)(ap - 8));
                } else if (flags & 0x80) {
                    sn = (s16)(ap += 8, *(s32 *)(ap - 8));
                } else {
                    sn = (ap += 8, *(s32 *)(ap - 8));
                }
                cp = ep;
                if (sn >= 0) {
                    if (flags & 2) {
                        prefix[0] = '+';
                        prefix_length = 1;
                    } else if (flags & 8) {
                        prefix[0] = ' ';
                        prefix_length = 1;
                    }
                } else {
                    prefix[0] = '-';
                    prefix_length = 1;
                }
                if (sn == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cp-- = '0';
                    }
                } else {
                    if (sn < 0) {
                        sn = -sn;
                    }
                    while (sn) {
                        *cp-- = sn % 10 + '0';
                        sn = sn / 10;
                    }
                }
                start = cp + 1;
                len = ep - cp;
                break;
            case 'u':
                if (flags & 0x40) {
                    n = (ap += 8, *(u64 *)(ap - 8));
                } else if (flags & 0x80) {
                    n = (u16)(ap += 8, *(u32 *)(ap - 8));
                } else {
                    n = (ap += 8, *(u32 *)(ap - 8));
                }
                cp = ep;
                if (n == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = n % 10 + '0';
                        n = n / 10;
                    } while (n);
                }
                start = cp + 1;
                len = ep - cp;
                break;
            case 'e':
            case 'f':
                f = (ap += 8, *(double *)(ap - 8));
                if (f == 0.0f) {
                    count += put(cookie, &remaining, '0');
                } else {
                    count += printf_float_exponent(put, cookie, &remaining, f);
                }
                goto next;
            case 's': {
                char *str = (ap += 8, *(char **)(ap - 8));

                if (str == 0) {
                    put(cookie, &remaining, '(');
                    put(cookie, &remaining, 'n');
                    put(cookie, &remaining, 'u');
                    put(cookie, &remaining, 'l');
                    put(cookie, &remaining, 'l');
                    put(cookie, &remaining, ')');
                    goto next;
                }
                cp = str;
                if (flags & 0x20) {
                    for (i = 0; i < precision && *cp++; i++) {
                    }
                    len = i;
                } else {
                    len = 0;
                    while (*cp) {
                        cp++;
                        len++;
                    }
                }
                start = str;
                break;
            }
            case 'c':
                cp = ep;
                n = (char)(ap += 8, *(s32 *)(ap - 8));
                flags |= 0x100;
                precision = 1;
                *cp-- = n;
                start = cp + 1;
                len = ep - cp;
                break;
            case 'p':
                n = (ap += 8, *(u32 *)(ap - 8));
                tab = kprintf_hex_digits_lower;
                cp = ep;
                if (n == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = tab[(s32)(n & 0xF)];
                        n >>= 4;
                    } while (n);
                }
                prefix[0] = '0';
                prefix[1] = 'x';
                start = cp + 1;
                len = ep - cp;
                prefix_length = 2;
                break;
            default:
                if (*fmt == 0) goto next;
                cp = ep;
                flags |= 0x100;
                precision = 1;
                *cp-- = *fmt;
                start = cp + 1;
                len = ep - cp;
                break;
            }

            if (len < precision) {
                precision -= len;
            } else {
                precision = 0;
            }
            width = width - len - prefix_length - precision;
            cp = start + len;
            if (flags & 0x100) {
                pad_char = ((flags & 4) && width > 0) ? '0' : ' ';
            } else {
                pad_char = ((flags & 0x24) == 4 && width > 0) ? '0' : ' ';
            }
            if (flags & 1) {
                for (i = 0; i < prefix_length; i++) count += put(cookie, &remaining, prefix[i]);
                for (i = 0; i < precision; i++) count += put(cookie, &remaining, '0');
                while (start < cp) count += put(cookie, &remaining, *start++);
                for (i = 0; i < width; i++) count += put(cookie, &remaining, ' ');
            } else if (flags & 4) {
                if (pad_char == '0') {
                    for (i = 0; i < prefix_length; i++) count += put(cookie, &remaining, prefix[i]);
                    for (i = 0; i < width; i++) count += put(cookie, &remaining, pad_char);
                } else {
                    for (i = 0; i < width; i++) count += put(cookie, &remaining, pad_char);
                    for (i = 0; i < prefix_length; i++) count += put(cookie, &remaining, prefix[i]);
                }
                for (i = 0; i < precision; i++) count += put(cookie, &remaining, '0');
                while (start < cp) count += put(cookie, &remaining, *start++);
            } else {
                for (i = 0; i < width; i++) count += put(cookie, &remaining, pad_char);
                for (i = 0; i < prefix_length; i++) count += put(cookie, &remaining, prefix[i]);
                for (i = 0; i < precision; i++) count += put(cookie, &remaining, '0');
                while (start < cp) count += put(cookie, &remaining, *start++);
            }
        } else if (*fmt != 0) {
            count += put(cookie, &remaining, *fmt);
        }
    next:
        if (*fmt) fmt++;
    }
    put(cookie, &remaining, 0);
    return count;
}
