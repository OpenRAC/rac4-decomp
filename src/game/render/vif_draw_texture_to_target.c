/* cflags: @stackargs -mno-split-addresses */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 vu1_rect_program_entry[];
extern void vif_add_textured_rect_strips(u64 **, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void vif_draw_texture_to_target(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height, s32 pages, s32 log_width, s32 log_height,
                   s32 target, s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0, s32 x1, s32 y1,
                   s32 u0, s32 v0, s32 u1, s32 v1) STACK_ARGS;

/* Draws a texture as a rectangle into another target: sets the target, its scissor and the texture, then appends the rectangle. */
void vif_draw_texture_to_target(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height, s32 pages, s32 log_width, s32 log_height,
                   s32 target, s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0, s32 x1, s32 y1,
                   s32 u0, s32 v0, s32 u1, s32 v1) {
    *(*cursor)++ = (u64)(*count | 0x64068000) << 32;
    *(*cursor)++ = 0x118B400000008005ULL;
    *(*cursor)++ = ((s64)(target_width - 1) << 16) | ((s64)(target_height - 1) << 48);
    *(*cursor)++ = (texture >> 8) | ((s64)pages << 14) | ((s64)log_width << 26) | ((s64)log_height << 30) | 0x400000000ULL;
    *(*cursor)++ = (target >> 13) | ((s64)target_pages << 16);
    *(*cursor)++ = 0x30802;
    *(*cursor)++ = 0x80808080;
    *(*cursor)++ = (u32)(*count | 0x72068000) | 0x4D07410E00000000ULL;
    *(*cursor)++ = ((u64)(((s32)vu1_rect_program_entry >> 3) | 0x14000000) << 32) | 0x148;
    *(*cursor)++ = 0;
    *count += 6;
    vif_add_textured_rect_strips(cursor, count, x0, y0, u0, v0, x1, y1, u1, v1, 0);
}
