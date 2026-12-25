/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"

void gif_add_textured_rect_strips(long **packet, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1, s32 z) STACK_ARGS;

/* Appends a textured rectangle from (x0, y0) to (x1, y1) with texture coordinates (u0, v0) to
   (u1, v1), cut into strips about 32 pixels wide, at depth z. */
void gif_add_textured_rect_strips(long **cursor, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1, s32 z) {
    s32 strips, strip_width, strip_u_width, i;
    unsigned long *p, *q;
    s32 x, u, nu, nx;
    strip_width = x1 - x0;
    strip_u_width = u1 - u0;
    x = x0;
    u = u0;
    strips = strip_width >> 9;
    strip_width = strip_width / strips;
    strip_u_width = strip_u_width / strips;
    p = (unsigned long *)*cursor;
    *p = (unsigned long)(strips | 0x8000) | 0x4400000000000000UL;
    p += 1;
    *cursor = (long *)p;
    *p = 0x5353;
    *cursor = (long *)(p + 1);
    for (i = 0; i < strips; i++) {
        q = (unsigned long *)*cursor;
        *q = (unsigned long)u | ((long)v0 << 16);
        q += 1;
        *cursor = (long *)q;
        *q = (unsigned long)x | ((long)y0 << 16) | ((long)z << 32);
        *cursor = (long *)(q + 1);
        nu = u + strip_u_width;
        *(q + 1) = (unsigned long)nu | ((long)v1 << 16);
        *cursor = (long *)(q + 2);
        nx = x + strip_width;
        *(q + 2) = (unsigned long)nx | ((long)y1 << 16) | ((long)z << 32);
        *cursor = (long *)(q + 3);
        u = nu;
        x = nx;
    }
}
