#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void gif_add_textured_rect_strips(u64 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Blurs a buffer: draws it into a second buffer, then draws that back over it shifted by one
   texel. */
void gif_blur_buffer(u64 **cursor, s32 source, s32 width, s32 height, s32 work)
{
    s32 width_16 = width << 4;
    s32 height_16 = height << 4;
    s32 ex = width_16 + 0xA0;
    s32 ey = height_16 + 0xA0;
    s32 ex2 = (width + 1) << 4;
    s32 ey2 = (height + 1) << 4;
    s32 log_width;
    s32 log_height;

    if (width < 64) {
        width = 64;
    }
    if (height < 64) {
        height = 64;
    }

    if (width & (width - 1)) {
        log_width = 31 - plzcw_asm(width);
    } else {
        log_width = 30 - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log_height = 31 - plzcw_asm(height);
    } else {
        log_height = 30 - plzcw_asm(height);
    }
    *(*cursor)++ = 0x1000000000000005;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (u64)(source >> 8) | ((u64)(width >> 6) << 14) | ((u64)log_width << 26) | ((u64)log_height << 30) | ((u64)1 << 34);
    *(*cursor)++ = 0x7;
    *(*cursor)++ = (u64)(work >> 13) | ((u64)(width >> 6) << 16);
    *(*cursor)++ = 0x4D;
    *(*cursor)++ = 0x60;
    *(*cursor)++ = 0x15;
    *(*cursor)++ = 0x5;
    *(*cursor)++ = 0x9;
    *(*cursor)++ = 0x2400000000000001;
    *(*cursor)++ = 0x1;
    *(*cursor)++ = 0x80808080;
    *(*cursor)++ = 0x316;
    gif_add_textured_rect_strips(cursor, 0xA0, 0xA0, 0, 0, ex, ey, width_16, height_16, 0);
    *(*cursor)++ = 0x1000000000000001;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
    *(*cursor)++ = 0x1000000000000002;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = (u64)(work >> 8) | ((u64)(width >> 6) << 14) | ((u64)log_width << 26) | ((u64)log_height << 30) | ((u64)1 << 34);
    *(*cursor)++ = 0x7;
    *(*cursor)++ = (u64)(source >> 13) | ((u64)(width >> 6) << 16);
    *(*cursor)++ = 0x4D;
    *(*cursor)++ = 0x2400000000000001;
    *(*cursor)++ = 0x1;
    *(*cursor)++ = 0x80808080;
    *(*cursor)++ = 0x316;
    gif_add_textured_rect_strips(cursor, 0xA0, 0xA0, 0x10, 0x10, ex, ey, ex2, ey2, 0);
    *(*cursor)++ = 0x1000000000008001;
    *(*cursor)++ = 0xE;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3F;
}
