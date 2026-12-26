/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 vram_layout[];
extern u8 vu1_rect_program_entry[8];
extern void vif_add_textured_rect_strips(u64 **, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void vif_draw_indexed_rect(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette) STACK_ARGS;

/* Emit texture and palette setup, draw the rectangle, and restore the target. */
void vif_draw_indexed_rect(u64 **cursor, s32 *packet_count, s32 texture, s32 width, s32 height,
                   s32 x0, s32 y0, s32 x1, s32 y1, s32 z, s32 palette)
{
    s32 logWidth, logHeight;
    u32 payload;

    *(*cursor)++ = (u64)(*packet_count | 0x640A8000) << 32;
    *(*cursor)++ = 0x118B40000000800AULL;
    *(*cursor)++ = 0;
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
    *(*cursor)++ = 0;
    *(*cursor)++ = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
    *(*cursor)++ = (u64)(texture >> 13) | ((u64)(width >> 6) << 16) | 0x00FFFFFF00000000ULL;
    *(*cursor)++ = 0x50802;
    *(*cursor)++ = (u64)((vram_layout[2] >> 13) | 0x31000000) | (1ULL << 32);
    *(*cursor)++ = 5;
    *(*cursor)++ = 0x80808080;
    payload = ((s32)vu1_rect_program_entry >> 3) | 0x14000000;
    *(*cursor)++ = (u32)(*packet_count | 0x720B8000) | 0x1507190E00000000ULL;
    *(*cursor)++ = 0x3F01094F484D41ULL;
    *(*cursor)++ = payload;
    *packet_count += 11;
    vif_add_textured_rect_strips(cursor, packet_count, x0, y0, x0 + 8, y0 + 8, x1, y1, x1 + 8, y1 + 8, z);
    *(*cursor)++ = (u64)(*packet_count | 0x64028000) << 32;
    *(*cursor)++ = 0x1000000000008001ULL;
    *(*cursor)++ = (vram_layout[2] >> 13) | 0x31000000;
    *(*cursor)++ = (u32)(*packet_count | 0x72028000) | 0x4F0E00000000ULL;
    *(*cursor)++ = payload;
    *(*cursor)++ = 0;
    *packet_count += 2;
}
