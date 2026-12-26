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
} FpOutput;

typedef union {
    s32 i;
    u32 u;
    s64 l;
    u64 ul;
    u8 *s;
    s32 *ip;
    s16 *hp;
    s64 *lp;
} FpArgument;

extern void *libc_impure_ptr[];
extern u32 libc_mb_cur_max[];
extern u8 libc_iprintf_blank_padding[], libc_iprintf_zero_padding[], libc_iprintf_hex_digits_lower[], str_null_2[], libc_iprintf_hex_digits_upper[], str_bug_in_vfprintf_bad_base_2[];
extern s32 libc_mbtowc_r(void *, s32 *, u8 *, u32, s32 *);
extern void *memcpy(void *, const void *, u32);
extern s32 tty_buffered_write_iprintf(s32, u8 *, u32, s32);
extern u8 *libc_memchr(u8 *, s32, s32);
extern u32 libc_strlen(char *);
extern u32 insert_thousands_separators(u32, u32, u32, s32 *);

enum {
    F_ALT = 1, F_PREFIX = 2, F_LEFT = 4, F_LONG = 16, F_QUAD = 32, F_SHORT = 64,
    F_ZERO = 128, F_GROUP = 512, F_STRING = 512
};

#define I_PUT(DATA, LEN, COPY) { \
    if (out->stream.f.flags & F_STRING) { \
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
        func_00123CF0(out->stream.f.file, (u8 *)(DATA), (LEN), 0); \
    } \
}

#define I_PAD(DATA, LEN) { \
    s32 remaining = (LEN); \
    if (remaining > 0) { \
        while (remaining > 16) { \
            I_PUT(DATA, 16, memcpy); \
            remaining -= 16; \
        } \
        I_PUT(DATA, remaining, memcpy); \
    } \
}

#define I_NEXT_UNSIGNED() ((flags & F_QUAD) ? (++args)[-1].ul : \
    (flags & F_LONG) ? (++args)[-1].ul : (flags & F_SHORT) ? (u16)(++args)[-1].u : (++args)[-1].u)
#define I_NEXT_SIGNED() ((flags & F_QUAD) ? (++args)[-1].l : \
    (flags & F_LONG) ? (++args)[-1].l : (flags & F_SHORT) ? (s16)(++args)[-1].i : (++args)[-1].i)

/* Format integer, string and pointer fields into a bounded buffer or stream. */
s32 libc_vfiprintf_r(s32 context, FpOutput *out, s8 *format, void *ap)
{
    u8 buf[40];
    s8 prefix[2];
    s8 sign;
    s32 wc, state = 0;
    s32 size, total = 0, width, digits, field;
    u8 *alphabet;
    FpArgument *args = ap;
    s8 *fmt = format;
    u8 *text;
    s32 ch, precision, n;
    u32 base;
    s32 flags;
    u64 value;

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
                I_PUT(text, run, memcpy);
                total += run;
            }
        }
        if (n <= 0)
            break;
        if (out->left <= 0 && (out->stream.f.flags & F_STRING))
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
        case '#': flags |= F_ALT; goto next;
        case 39: flags |= F_GROUP; goto next;
        case '*':
            width = (++args)[-1].i;
            if (width >= 0) goto next;
            width = -width;
            /* fall through */
        case '-': flags |= F_LEFT; goto next;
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
        case '0': flags |= F_ZERO; goto next;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            } while ((u32)(ch - '0') < 10);
            width = n;
            goto dispatch;
        case 'h': flags |= F_SHORT; goto next;
        case 'l':
            if (*fmt == 'l') {
                ++fmt;
                flags |= F_QUAD;
            } else {
                flags |= F_LONG;
            }
            goto next;
        case 'q': flags |= F_QUAD; goto next;
        case 'c':
            buf[0] = (++args)[-1].i;
            text = buf;
            size = 1;
            sign = 0;
            break;
        case 'D': flags |= F_LONG;
        case 'd': case 'i':
            value = I_NEXT_SIGNED();
            if ((s64)value < 0) {
                value = -value;
                sign = '-';
            }
            base = 1;
            goto number;
        case 'n':
            if (flags & F_QUAD) *(++args)[-1].lp = total;
            else if (flags & F_LONG) *(++args)[-1].lp = total;
            else if (flags & F_SHORT) *(++args)[-1].hp = total;
            else *(++args)[-1].ip = total;
            continue;
        case 'O': flags |= F_LONG;
        case 'o':
            value = I_NEXT_UNSIGNED();
            base = 0;
            goto unsigned_number;
        case 'p':
            value = (s32)(++args)[-1].s;
            alphabet = libc_iprintf_hex_digits_lower;
            base = 2;
            flags |= F_PREFIX;
            ch = 'x';
            goto unsigned_number;
        case 's':
            text = (++args)[-1].s;
            if (!text) text = str_null_2;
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
        case 'U': flags |= F_LONG;
        case 'u':
            value = I_NEXT_UNSIGNED();
            base = 1;
            goto unsigned_number;
        case 'X':
            alphabet = libc_iprintf_hex_digits_upper;
            goto hexadecimal;
        case 'x':
            alphabet = libc_iprintf_hex_digits_lower;
hexadecimal:
            value = I_NEXT_UNSIGNED();
            base = 2;
            if ((flags & F_ALT) && value)
                flags |= F_PREFIX;
unsigned_number:
            sign = 0;
number:
            digits = precision;
            if (digits >= 0)
                flags &= ~F_ZERO;
            text = buf + sizeof(buf);
            if (value || digits) {
                switch (base) {
                case 0:
                    do {
                        *--text = '0' + (value & 7);
                        value >>= 3;
                    } while (value);
                    if ((flags & F_ALT) && *text != '0') *--text = '0';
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
                    text = str_bug_in_vfprintf_bad_base_2;
                    size = libc_strlen((char *)text);
                    goto output;
                }
            }
            if (base == 1 && (flags & F_GROUP))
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
        else if (flags & F_PREFIX)
            field += 2;
        if (!(flags & (F_LEFT | F_ZERO)))
            I_PAD(libc_iprintf_blank_padding, width - field);
        if (sign) {
            I_PUT(&sign, 1, memcpy);
        } else if (flags & F_PREFIX) {
            prefix[0] = '0';
            prefix[1] = ch;
            I_PUT(prefix, 2, memcpy);
        }
        if ((flags & (F_LEFT | F_ZERO)) == F_ZERO)
            I_PAD(libc_iprintf_zero_padding, width - field);
        I_PAD(libc_iprintf_zero_padding, digits - size);
        I_PUT(text, size, memcpy);
        if (flags & F_LEFT)
            I_PAD(libc_iprintf_blank_padding, width - field);
        total += field < width ? width : field;
    }
finish:
    if (!(out->stream.f.flags & F_STRING))
        tty_buffered_write_iprintf(out->stream.f.file, NULL, 0, 1);
complete:
    return total;
}
