/* cflags: -fno-opt-stack */
/* Matching reconstruction; public algorithm reference: newlib/libc/stdio/vfscanf.c.
 * Original notice retained below; this is not an unchanged vendor file. */
/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *bfbase;
    s32 bfsize;
    s32 lbfsize;
    s32 cookie;
    s32 (*read)(s32, u8 *, s32);
    s32 (*write)();
    long (*seek)(s32, long, s32);
    s32 (*close)();
    u8 *ubbase;
    s32 ubsize;
    u8 *up;
    s32 ur;
    u8 ubuf[3];
    u8 nbuf[1];
    u8 pad[0x8];
    s32 blksize;
    s32 offset;
    u8 *data;
} FILE_;

/* Flags of one conversion. */
#define LONG 0x01
#define LONGDBL 0x02
#define SHORT 0x04
#define SUPPRESS 0x08
#define POINTER 0x10
#define NOSKIP 0x20
#define SIGNOK 0x40
#define NDIGITS 0x80
#define DPTOK 0x100
#define EXPOK 0x200
#define PFXOK 0x100
#define NZDIGITS 0x200

/* Kinds of conversion. */
#define CT_CHAR 0
#define CT_CCL 1
#define CT_STRING 2
#define CT_INT 3
#define CT_FLOAT 4

#define BUF 350

#define VA_ARG(ap, type) (((type *)((ap) += 8))[-(s32)(8 / sizeof(type))])
#define ISSPACE(c) (D_00191F01[c] & 8)
#define ISUPPER(c) (D_00191F01[c] & 1)
#define BUFFER_EMPTY (fp->r <= 0 && func_0011D710(fp))

extern s32 libc_srefill(FILE_ *);
extern s32 libc_ungetc(s32, FILE_ *);
extern u32 libc_fread(char *, u32, u32, FILE_ *);
extern char *func_0011E858(char *, char *);
extern double func_0011EB70(char *);
extern s32 libc_mbtowc_r(s32, s32 *, char *, s32, s32 *);
extern s64 libc_strtoul(char *, char **, s32);
extern s64 libc_strtol(char *, char **, s32);
extern s32 D_00163B80[];
extern s32 libc_impure_ptr[];
extern u8 libc_ctype_table[];
/* Base to use once a digit follows: 10 for an undecided base. */
extern s16 libc_basefix[];

/* Reads values from a stream as the format says and stores them through the argument list. */
s32 libc_svfscanf(FILE_ *fp, char *fmt, char *ap) {
    s32 c;
    u32 width;
    char *p;
    s32 n;
    s32 flags;
    char *p0;
    s32 nassigned;
    s32 nread;
    s32 base = 0;
    s64 (*convert)(char *, char **, s32) = 0;
    char table[256];
    char buf[BUF];
    s32 wc;
    s32 nbytes;
    s32 state = 0;
    s16 *shorts;
    s32 *words;
    f32 *floats;

    nassigned = 0;
    nread = 0;
    for (;;) {
        nbytes = libc_mbtowc_r(libc_impure_ptr[0], &wc, fmt, D_00163B80[0], &state);
        fmt += nbytes;
        if (wc == 0) {
            return nassigned;
        }
        if (nbytes == 1 && ISSPACE(wc)) {
            for (;;) {
                if (BUFFER_EMPTY) {
                    return nassigned;
                }
                if (!ISSPACE(*fp->p)) {
                    break;
                }
                nread++;
                fp->r--;
                fp->p++;
            }
            continue;
        }
        if (wc != '%') {
            goto literal;
        }
        width = 0;
        flags = 0;

    again:
        c = *fmt++;
        switch (c) {
        case '%':
        literal:
            p = fmt - nbytes;
            for (n = 0; n < nbytes; ++n) {
                if (BUFFER_EMPTY) {
                    goto input_failure;
                }
                if (*fp->p != *p) {
                    goto match_failure;
                }
                fp->r--;
                fp->p++;
                nread++;
                ++p;
            }
            continue;

        case '*':
            flags |= SUPPRESS;
            goto again;
        case 'l':
            flags |= LONG;
            goto again;
        case 'L':
            flags |= LONGDBL;
            goto again;
        case 'h':
            flags |= SHORT;
            goto again;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = width * 10 + c - '0';
            goto again;

        case 'D':
            flags |= LONG;
        case 'd':
            c = CT_INT;
            convert = libc_strtol;
            base = 10;
            break;

        case 'i':
            c = CT_INT;
            convert = libc_strtol;
            base = 0;
            break;

        case 'O':
            flags |= LONG;
        case 'o':
            c = CT_INT;
            convert = libc_strtoul;
            base = 8;
            break;

        case 'u':
            c = CT_INT;
            convert = libc_strtoul;
            base = 10;
            break;

        case 'X':
        case 'x':
            flags |= PFXOK;
            c = CT_INT;
            convert = libc_strtoul;
            base = 16;
            break;

        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            c = CT_FLOAT;
            break;

        case 's':
            c = CT_STRING;
            break;

        case '[':
            fmt = func_0011E858(table, fmt);
            flags |= NOSKIP;
            c = CT_CCL;
            break;

        case 'c':
            flags |= NOSKIP;
            c = CT_CHAR;
            break;

        case 'p':
            flags |= POINTER | PFXOK;
            c = CT_INT;
            convert = libc_strtoul;
            base = 16;
            break;

        case 'n':
            if (flags & SUPPRESS) {
                continue;
            }
            if (flags & SHORT) {
                shorts = VA_ARG(ap, s16 *);
                *shorts = nread;
            } else if (flags & LONG) {
                *VA_ARG(ap, s64 *) = nread;
            } else {
                words = VA_ARG(ap, s32 *);
                *words = nread;
            }
            continue;

        case '\0':
            return -1;

        default:
            if (ISUPPER(c)) {
                flags |= LONG;
            }
            c = CT_INT;
            convert = libc_strtol;
            base = 10;
            break;
        }

        if (BUFFER_EMPTY) {
            goto input_failure;
        }

        if ((flags & NOSKIP) == 0) {
            while (ISSPACE(*fp->p)) {
                nread++;
                if (--fp->r > 0) {
                    fp->p++;
                } else if (libc_srefill(fp)) {
                    goto input_failure;
                }
            }
        }

        switch (c) {
        case CT_CHAR:
            if (width == 0) {
                width = 1;
            }
            if (flags & SUPPRESS) {
                u32 sum = 0;

                for (;;) {
                    if ((n = fp->r) < width) {
                        sum += n;
                        width -= n;
                        fp->p += n;
                        if (libc_srefill(fp)) {
                            if (sum == 0) {
                                goto input_failure;
                            }
                            break;
                        }
                    } else {
                        sum += width;
                        fp->r -= width;
                        fp->p += width;
                        break;
                    }
                }
                nread += sum;
            } else {
                u32 r = libc_fread(VA_ARG(ap, char *), 1, width, fp);

                if (r == 0) {
                    goto input_failure;
                }
                nread += r;
                nassigned++;
            }
            break;

        case CT_CCL:
            if (width == 0) {
                width = ~0;
            }
            if (flags & SUPPRESS) {
                n = 0;
                while (table[*fp->p]) {
                    n++;
                    fp->r--;
                    fp->p++;
                    if (--width == 0) {
                        break;
                    }
                    if (BUFFER_EMPTY) {
                        if (n == 0) {
                            goto input_failure;
                        }
                        break;
                    }
                }
                if (n == 0) {
                    goto match_failure;
                }
            } else {
                p0 = p = VA_ARG(ap, char *);
                while (table[*fp->p]) {
                    fp->r--;
                    *p++ = *fp->p++;
                    if (--width == 0) {
                        break;
                    }
                    if (BUFFER_EMPTY) {
                        if (p == p0) {
                            goto input_failure;
                        }
                        break;
                    }
                }
                n = p - p0;
                if (n == 0) {
                    goto match_failure;
                }
                *p = 0;
                nassigned++;
            }
            nread += n;
            break;

        case CT_STRING:
            if (width == 0) {
                width = ~0;
            }
            if (flags & SUPPRESS) {
                n = 0;
                while (!ISSPACE(*fp->p)) {
                    n++;
                    fp->r--;
                    fp->p++;
                    if (--width == 0) {
                        break;
                    }
                    if (BUFFER_EMPTY) {
                        break;
                    }
                }
                nread += n;
            } else {
                p0 = p = VA_ARG(ap, char *);
                while (!ISSPACE(*fp->p)) {
                    fp->r--;
                    *p++ = *fp->p++;
                    if (--width == 0) {
                        break;
                    }
                    if (BUFFER_EMPTY) {
                        break;
                    }
                }
                *p = 0;
                nread += p - p0;
                nassigned++;
            }
            continue;

        case CT_INT:
            if (--width > sizeof(buf) - 2) {
                width = sizeof(buf) - 2;
            }
            width++;
            flags |= SIGNOK | NDIGITS | NZDIGITS;
            for (p = buf; width; width--) {
                c = *fp->p;
                switch (c) {
                case '0':
                    if (base == 0) {
                        base = 8;
                        flags |= PFXOK;
                    }
                    if (flags & NZDIGITS) {
                        flags &= ~(SIGNOK | NZDIGITS | NDIGITS);
                    } else {
                        flags &= ~(SIGNOK | PFXOK | NDIGITS);
                    }
                    goto ok;

                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    base = libc_basefix[base];
                    flags &= ~(SIGNOK | PFXOK | NDIGITS);
                    goto ok;

                case '8':
                case '9':
                    base = libc_basefix[base];
                    if (base <= 8) {
                        break;
                    }
                    flags &= ~(SIGNOK | PFXOK | NDIGITS);
                    goto ok;

                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                    if (base <= 10) {
                        break;
                    }
                    flags &= ~(SIGNOK | PFXOK | NDIGITS);
                    goto ok;

                case '+':
                case '-':
                    if (flags & SIGNOK) {
                        flags &= ~SIGNOK;
                        goto ok;
                    }
                    break;

                case 'x':
                case 'X':
                    if (flags & PFXOK && p == buf + 1) {
                        base = 16;
                        flags &= ~PFXOK;
                        goto ok;
                    }
                    break;
                }
                break;
            ok:
                *p++ = c;
                if (--fp->r > 0) {
                    fp->p++;
                } else if (libc_srefill(fp)) {
                    break;
                }
            }
            if (flags & NDIGITS) {
                if (p > buf) {
                    libc_ungetc(*--p, fp);
                }
                goto match_failure;
            }
            c = p[-1];
            if (c == 'x' || c == 'X') {
                --p;
                libc_ungetc(c, fp);
            }
            if ((flags & SUPPRESS) == 0) {
                s64 value;

                *p = 0;
                value = convert(buf, NULL, base);
                if (flags & POINTER) {
                    *VA_ARG(ap, void **) = (void *)(s32)value;
                } else if (flags & SHORT) {
                    shorts = VA_ARG(ap, s16 *);
                    *shorts = value;
                } else if (flags & LONG) {
                    *VA_ARG(ap, s64 *) = value;
                } else {
                    words = VA_ARG(ap, s32 *);
                    *words = value;
                }
                nassigned++;
            }
            nread += p - buf;
            break;

        case CT_FLOAT:
            if (--width > sizeof(buf) - 2) {
                width = sizeof(buf) - 2;
            }
            width++;
            flags |= SIGNOK | NDIGITS | DPTOK | EXPOK;
            for (p = buf; width; width--) {
                c = *fp->p;
                switch (c) {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    flags &= ~(SIGNOK | NDIGITS);
                    goto fok;
                case '+':
                case '-':
                    if (flags & SIGNOK) {
                        flags &= ~SIGNOK;
                        goto fok;
                    }
                    break;
                case '.':
                    if (flags & DPTOK) {
                        flags &= ~(SIGNOK | DPTOK);
                        goto fok;
                    }
                    break;
                case 'e':
                case 'E':
                    if ((flags & (NDIGITS | EXPOK)) == EXPOK) {
                        flags = (flags & ~(EXPOK | DPTOK)) | SIGNOK | NDIGITS;
                        goto fok;
                    }
                    break;
                }
                break;
            fok:
                *p++ = c;
                if (--fp->r > 0) {
                    fp->p++;
                } else if (libc_srefill(fp)) {
                    break;
                }
            }
            if (flags & NDIGITS) {
                if (flags & EXPOK) {
                    while (p > buf) {
                        libc_ungetc(*--p, fp);
                    }
                    goto match_failure;
                }
                c = *--p;
                if (c != 'e' && c != 'E') {
                    libc_ungetc(c, fp);
                    c = *--p;
                }
                libc_ungetc(c, fp);
            }
            if ((flags & SUPPRESS) == 0) {
                double value;

                *p = 0;
                value = func_0011EB70(buf);
                if (flags & LONG) {
                    *VA_ARG(ap, double *) = value;
                } else if (flags & LONGDBL) {
                    *VA_ARG(ap, double *) = value;
                } else {
                    floats = VA_ARG(ap, f32 *);
                    *floats = value;
                }
                nassigned++;
            }
            nread += p - buf;
            break;
        }
    }

input_failure:
    return nassigned ? nassigned : -1;
match_failure:
    return nassigned;
}
