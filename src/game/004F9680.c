/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern u32 *D_00221E20;
void func_004F8F30(u32 **cursor, s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette);

void func_004F9680(s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette) STACK_ARGS;

/* Appends a textured rectangle (func_004F8F30) behind a 16-byte packet header, then fills in the header with its size. */
void func_004F9680(s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette) {
    u32 *start;
    u32 *cur;
    u32 n;

    start = D_00221E20 + 4;
    cur = start;
    func_004F8F30(&cur, texture, width, height, x0, y0, x1, y1, flags, palette);
    n = ((u32)cur - (u32)start) >> 4;
    D_00221E20[0] = n | 0x10000000;
    D_00221E20[1] = 0;
    D_00221E20[2] = 0;
    D_00221E20[3] = n | 0x50000000;
    D_00221E20 += (n << 2) + 4;
}
