/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 *ptr;
    s32 read;
    s32 left;
    union {
        struct { u16 flags; s16 file; } f;
        s32 both;
    } stream;
} Output;

typedef union {
    f64 d;
    s32 i;
    u32 u;
    s64 l;
    u64 ul;
    u8 *s;
    s32 *ip;
    s16 *hp;
    s64 *lp;
} Argument;

extern void *libc_impure_ptr[];
extern u32 libc_mb_cur_max[];
extern u8 libc_printf_blank_padding[], libc_printf_zero_padding[], libc_printf_hex_digits_lower[], str_null[], libc_printf_hex_digits_upper[], str_bug_in_vfprintf_bad_base[];
extern s32 libc_mbtowc_r(void *, s32 *, u8 *, u32, s32 *);
extern void *memcpy(void *, const void *, u32);
extern s32 tty_buffered_write(s32, u8 *, u32, s32);
extern u8 *libc_memchr(u8 *, s32, s32);
extern u32 libc_strlen(char *);
extern u32 insert_thousands_separators(u32, u32, u32, s32 *);
extern void libc_localeconv(void);
extern u8 *libc_format_float(f64, s32, s8, s32, s8 *);
extern f64 libm_log10(f64);
extern s32 func_001313B8(f64, f64);
extern f64 func_00130E28(f64, f64);
extern f64 func_00131408(s32);

enum {
    ALT = 1, PREFIX = 2, LEFT = 4, LONG = 16, QUAD = 32, SHORT = 64,
    ZERO = 128, GROUP = 512, STRING = 512
};

#define PUT(DATA, LEN, COPY) { \
    if (out->stream.f.flags & STRING) { \
        if (out->left > (LEN)) { \
            COPY(out->ptr, (u8 *)(DATA), (LEN)); \
            out->ptr += (LEN); \
            out->left -= (LEN); \
        } else { \
            memcpy(out->ptr, (u8 *)(DATA), out->left); \
            out->ptr += out->left; \
            out->left = 0; \
        } \
    } else { \
        if (!out->stream.both) out->stream.f.file = 1; \
        func_00122920(out->stream.f.file, (u8 *)(DATA), (LEN), 0); \
    } \
}

#define PAD(DATA, LEN) { \
    s32 remaining = (LEN); \
    if (remaining > 0) { \
        while (remaining > 16) { \
            PUT(DATA, 16, memcpy); \
            remaining -= 16; \
        } \
        PUT(DATA, remaining, memcpy); \
    } \
}

#define NEXT_UNSIGNED() ((flags & QUAD) ? (++args)[-1].ul : \
    (flags & LONG) ? (++args)[-1].ul : (flags & SHORT) ? *(u16 *)(++args - 1) : (++args)[-1].u)
#define NEXT_SIGNED() ((flags & QUAD) ? (++args)[-1].l : \
    (flags & LONG) ? (++args)[-1].l : (flags & SHORT) ? *(s16 *)(++args - 1) : (++args)[-1].i)

/* Formats integer, string, float and pointer fields into a bounded buffer or stream (printf).
 * spare is never used, on the disc either: the lowest 16 bytes of the frame (sp+0 to sp+0xF) are
 * reserved in front of buf (sp+0x10) and no instruction touches them. */
s32 libc_vfprintf_r(s32 context, Output *out, s8 *format, void *ap)
{
    u8 spare[7];
    u8 buf[348];
    s8 prefix[2];
    s8 sign;
    s32 wc, state;
    s32 size, total, width, digits, field;
    u8 *alphabet;
    Argument *args = ap;
    s8 *fmt;
    u8 *text;
    s32 ch, precision, n;
    u32 base;
    s32 flags;
    u64 value;
    f64 fvalue;
    f64 exponent;
    s32 dot;

    libc_localeconv();
    state = 0;
    fmt = format;
    total = 0;
    for (;;) {
        text = (u8 *)fmt;
        while ((n = libc_mbtowc_r(libc_impure_ptr[0], &wc, (u8 *)fmt, libc_mb_cur_max[0], &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                --fmt;
                break;
            }
        }
        {
            s32 run;
            run = fmt - (s8 *)text;
            if (run) {
                PUT(text, run, memcpy);
                total += run;
            }
        }
        if (n <= 0)
            break;
        if (out->left <= 0 && (out->stream.f.flags & STRING))
            goto complete;
        ++fmt;
        sign = 0;
        digits = 0;
        flags = 0;
        width = 0;
        precision = -1;
next:
        ch = *fmt++;
dispatch:
        switch (ch) {
        case ' ':
            if (!sign) sign = ' ';
            goto next;
        case '#': flags |= ALT; goto next;
        case 39: flags |= GROUP; goto next;
        case '*':
            width = (++args)[-1].i;
            if (width >= 0) goto next;
            width = -width;
            /* fall through */
        case '-': flags |= LEFT; goto next;
        case '+': sign = '+'; goto next;
        case '.':
            ch = *fmt++;
            if (ch == '*') {
                n = (++args)[-1].i;
                if (n < -1) n = -1;
                precision = n;
                goto next;
            }
            n = 0;
            while ((u32)(ch - '0') < 10) {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            }
            if (n < -1) n = -1;
            precision = n;
            goto dispatch;
        case '0': flags |= ZERO; goto next;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            } while ((u32)(ch - '0') < 10);
            width = n;
            goto dispatch;
        case 'L': flags |= 8; goto next;
        case 'h': flags |= SHORT; goto next;
        case 'l':
            if (*fmt == 'l') {
                ++fmt;
                flags |= QUAD;
            } else {
                flags |= LONG;
            }
            goto next;
        case 'q': flags |= QUAD; goto next;
        case 'c':
            buf[0] = (++args)[-1].i;
            text = buf;
            size = 1;
            sign = 0;
            break;
        case 'D': flags |= LONG;
        case 'd': case 'i':
            value = NEXT_SIGNED();
            if ((s64)value < 0) {
                value = -value;
                sign = '-';
            }
            base = 1;
            goto number;
        case 'E': case 'G': case 'e': case 'f': case 'g':
            dot = 0;
            if (precision == -1)
                precision = 6;
            fvalue = (++args)[-1].d;
            if (ch == 'g' || ch == 'G') {
                if (fvalue != 0.0) {
                    f64 magnitude = fvalue;
                    if (fvalue < 0.0)
                        magnitude = -fvalue;
                    exponent = libm_log10(magnitude);
                } else {
                    exponent = 1.0;
                }
                if (exponent < -4.0 || exponent >= precision)
                    ch = ch == 'g' ? 'e' : 'E';
                else
                    ch = 'f';
                dot = 1;
            }
            if (flags & ALT) {
                dot = 0;
                if (precision == 0)
                    precision = 1;
            }
            text = libc_format_float(fvalue, precision, ch, dot, &sign);
            size = libc_strlen((char *)text);
            if (flags & GROUP)
                text = (u8 *)insert_thousands_separators((u32)text, (u32)text, (u32)(text + size), &size);
            break;
        case 'n':
            if (flags & QUAD) *(++args)[-1].lp = total;
            else if (flags & LONG) *(++args)[-1].lp = total;
            else if (flags & SHORT) *(++args)[-1].hp = total;
            else *(++args)[-1].ip = total;
            continue;
        case 'O': flags |= LONG;
        case 'o':
            value = NEXT_UNSIGNED();
            base = 0;
            goto unsigned_number;
        case 'p':
            value = (s32)(++args)[-1].s;
            alphabet = libc_printf_hex_digits_lower;
            base = 2;
            flags |= PREFIX;
            ch = 'x';
            goto unsigned_number;
        case 's':
            text = (++args)[-1].s;
            if (!text) text = str_null;
            if (precision >= 0) {
                u8 *end = libc_memchr(text, 0, precision);
                if (end) {
                    size = end - text;
                    if (size > precision) size = precision;
                } else {
                    size = precision;
                }
            } else {
                size = libc_strlen((char *)text);
            }
            sign = 0;
            break;
        case 'U': flags |= LONG;
        case 'u':
            value = NEXT_UNSIGNED();
            base = 1;
            goto unsigned_number;
        case 'X':
            alphabet = libc_printf_hex_digits_upper;
            goto hexadecimal;
        case 'x':
            alphabet = libc_printf_hex_digits_lower;
hexadecimal:
            value = NEXT_UNSIGNED();
            base = 2;
            if ((flags & ALT) && value)
                flags |= PREFIX;
unsigned_number:
            sign = 0;
number:
            digits = precision;
            if (digits >= 0)
                flags &= ~ZERO;
            text = buf + sizeof(buf);
            if (value || digits) {
                switch (base) {
                case 0:
                    do {
                        *--text = '0' + (value & 7);
                        value >>= 3;
                    } while (value);
                    if ((flags & ALT) && *text != '0') *--text = '0';
                    break;
                case 1:
                    while (value >= 10) {
                        *--text = '0' + value % 10;
                        value /= 10;
                    }
                    *--text = '0' + value;
                    break;
                case 2:
                    do {
                        *--text = alphabet[(s32)(value & 15)];
                        value >>= 4;
                    } while (value);
                    break;
                default:
                    text = str_bug_in_vfprintf_bad_base;
                    size = libc_strlen((char *)text);
                    goto output;
                }
            }
            if (base == 1 && (flags & GROUP))
                text = (u8 *)insert_thousands_separators((u32)buf, (u32)text, (u32)(buf + sizeof(buf)), &size);
            else
                size = buf + sizeof(buf) - text;
            break;
        default:
            if (!ch) goto finish;
            buf[0] = ch;
            text = buf;
            size = 1;
            sign = 0;
            break;
        }
output:
        field = size < digits ? digits : size;
        if (sign)
            ++field;
        else if (flags & PREFIX)
            field += 2;
        if (!(flags & (LEFT | ZERO)))
            PAD(libc_printf_blank_padding, width - field);
        if (sign) {
            PUT(&sign, 1, memcpy);
        } else if (flags & PREFIX) {
            prefix[0] = '0';
            prefix[1] = ch;
            PUT(prefix, 2, memcpy);
        }
        if ((flags & (LEFT | ZERO)) == ZERO)
            PAD(libc_printf_zero_padding, width - field);
        PAD(libc_printf_zero_padding, digits - size);
        PUT(text, size, memcpy);
        if (flags & LEFT)
            PAD(libc_printf_blank_padding, width - field);
        total += field < width ? width : field;
    }
finish:
    if (!(out->stream.f.flags & STRING))
        tty_buffered_write(out->stream.f.file, NULL, 0, 1);
complete:
    return total;
}
