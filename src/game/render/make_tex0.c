#include "common.h"
#include "names/game.h"

/* Packs a GS TEX0 register value from the texture block, palette block, log2 width and height
   and pixel format. */
u64 make_tex0(s32 texture_block, s32 palette_block, s32 width_log2, s32 height_log2, s32 pixel_format) {
    s32 buffer_width = width_log2 - 6;
    if (buffer_width < 0) {
        buffer_width = 0;
    }
    buffer_width = 1 << buffer_width;
    return (u64)texture_block | ((u64)buffer_width << 14) | ((u64)pixel_format << 20) | ((u64)width_log2 << 26) | ((u64)height_log2 << 30) | ((u64)1 << 34) | ((u64)palette_block << 37) | ((u64)1 << 63);
}
