/* cflags: -fno-opt-stack */
/* Matching reconstruction; public algorithm reference: newlib/libc/stdio/wsetup.c
 * newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc.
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

extern s32 libc_fflush(void *);
extern void libc_sinit(u8 *);
extern s32 libc_glue_write(s32, char *, s32);
extern char str_ungetc_error_static_buffer_overflow_char[];
extern s32 libc_impure_ptr_view[];

s32 libc_ungetc(s32 c, FILE_ *fp) {
    if (c == -1) {
        return -1;
    }
    if (fp->data == 0) {
        fp->data = (u8 *)libc_impure_ptr_view[0];
    }
    do {
        if (*(s32 *)(fp->data + 0x38) == 0) {
            libc_sinit(fp->data);
        }
    } while (0);
    fp->flags &= ~0x20;
    if ((fp->flags & 4) == 0) {
        if ((fp->flags & 0x10) == 0) {
            return -1;
        }
        if (fp->flags & 8) {
            if (libc_fflush(fp)) {
                return -1;
            }
            fp->flags &= ~8;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= 4;
    }
    c = (u8)c;
    if (fp->ubbase != 0) {
        if (fp->r >= fp->ubsize) {
            libc_glue_write(1, str_ungetc_error_static_buffer_overflow_char, 0x44);
            return -1;
        }
        *--fp->p = c;
        fp->r++;
        return c;
    }
    if (fp->bfbase != 0 && fp->p > fp->bfbase && fp->p[-1] == c) {
        fp->p--;
        fp->r++;
        return c;
    }
    fp->ur = fp->r;
    fp->up = fp->p;
    fp->ubbase = fp->ubuf;
    fp->ubsize = 3;
    fp->p = fp->ubuf + 2;
    fp->ubuf[2] = c;
    fp->r = 1;
    return c;
}
