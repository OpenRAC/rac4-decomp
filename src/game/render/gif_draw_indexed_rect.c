/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 vram_layout[];
extern void gif_add_textured_rect_strips(u64 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void gif_draw_indexed_rect(u64 **cursor, s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette) STACK_ARGS;

/* Emit the packet for a textured rectangle and restore the target state. */
void gif_draw_indexed_rect(u64 **cursor, s32 texture, s32 width, s32 height, s32 x0,
                   s32 y0, s32 x1, s32 y1, s32 z, s32 palette)
{
    s32 logWidth, logHeight;
    s32 u0 = x0 + 8, v0 = y0 + 8, u1 = x1 + 8, v1 = y1 + 8;

    *(*cursor)++ = 0x1000000000000009ULL;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x19;

    if (width & (width - 1))
        logWidth = 31 - plzcw_asm(width);
    else
        logWidth = 30 - plzcw_asm(width);
    if (height & (height - 1))
        logHeight = 31 - plzcw_asm(height);
    else
        logHeight = 30 - plzcw_asm(height);

    *(*cursor)++ = (s64)(texture >> 8) | ((s64)(width >> 6) << 14) | ((s64)0x1B << 20) |
        ((s64)logWidth << 26) | ((s64)logHeight << 30) |
        ((s64)1 << 34) | ((s64)1 << 35) | ((s64)(palette >> 8) << 37) | ((s64)1 << 61);
    *(*cursor)++ = 7;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x15;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (u64)(texture >> 13) | ((u64)(width >> 6) << 16) | 0xFFFFFF00000000ULL;
    *(*cursor)++ = 0x4D;
    *(*cursor)++ = 0x50802;
    *(*cursor)++ = 0x48;
    *(*cursor)++ = (u64)((vram_layout[2] >> 13) | 0x31000000) | (1ULL << 32);
    *(*cursor)++ = 0x4F;
    *(*cursor)++ = 5;
    *(*cursor)++ = 9;
    *(*cursor)++ = 0x2400000000000001ULL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080;
    *(*cursor)++ = 0x316;
    gif_add_textured_rect_strips(cursor, x0, y0, u0, v0, x1, y1, u1, v1, z);
    *(*cursor)++ = 0x1000000000000003ULL;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
    *(*cursor)++ = (vram_layout[2] >> 13) | 0x31000000;
    *(*cursor)++ = 0x4F;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
}
