/* cflags: @stackargs -mno-split-addresses */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 vu1_rect_program_entry[8];
extern void vif_add_textured_rect_strips(u64 **, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void vif_blur_four_samples(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height, s32 pages, s32 log_width, s32 log_height,
                   s32 target, s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0, s32 x1, s32 y1,
                   s32 u0_a, s32 v0_a, s32 u1_a, s32 v1_a, s32 u0_b, s32 v0_b, s32 u1_b, s32 v1_b,
                   s32 u0_c, s32 v0_c, s32 u1_c, s32 v1_c, s32 u0_d, s32 v0_d, s32 u1_d, s32 v1_d) STACK_ARGS;

/* Draws a texture four times into another target, each time with other texture coordinates and a weight of 50/128, and adds the copies up: a blur of four samples. */
void vif_blur_four_samples(u64 **cursor, s32 *count, s32 texture, s32 width, s32 height, s32 pages, s32 log_width, s32 log_height,
                   s32 target, s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0, s32 x1, s32 y1,
                   s32 u0_a, s32 v0_a, s32 u1_a, s32 v1_a, s32 u0_b, s32 v0_b, s32 u1_b, s32 v1_b,
                   s32 u0_c, s32 v0_c, s32 u1_c, s32 v1_c, s32 u0_d, s32 v0_d, s32 u1_d, s32 v1_d) {
    u32 payload;

    *(*cursor)++ = (u64)(*count | 0x64068000) << 32;
    *(*cursor)++ = 0x11AB400000008005ULL;
    *(*cursor)++ = ((s64)(target_width - 1) << 16) | ((s64)(target_height - 1) << 48);
    *(*cursor)++ = (texture >> 8) | ((s64)pages << 14) | ((s64)log_width << 26) | ((s64)log_height << 30) | 0x400000000ULL;
    *(*cursor)++ = (target >> 13) | ((s64)target_pages << 16);
    *(*cursor)++ = 0x32000000A8ULL;
    *(*cursor)++ = 0x80808080;
    payload = ((s32)vu1_rect_program_entry >> 3) | 0x14000000;
    *(*cursor)++ = (u32)(*count | 0x72068000) | 0x4D07410E00000000ULL;
    *(*cursor)++ = ((u64)payload << 32) | 0x143;
    *(*cursor)++ = 0;
    *count += 6;
    vif_add_textured_rect_strips(cursor, count, x0, y0, u0_a, v0_a, x1, y1, u1_a, v1_a, 0);
    *(*cursor)++ = (u64)(*count | 0x64028000) << 32;
    *(*cursor)++ = 0x1000000000008001ULL;
    *(*cursor)++ = 0x3200000068ULL;
    *(*cursor)++ = (u32)(*count | 0x72028000) | 0x430E00000000ULL;
    *(*cursor)++ = payload;
    *count += 2;
    vif_add_textured_rect_strips(cursor, count, x0, y0, u0_b, v0_b, x1, y1, u1_b, v1_b, 0);
    vif_add_textured_rect_strips(cursor, count, x0, y0, u0_c, v0_c, x1, y1, u1_c, v1_c, 0);
    vif_add_textured_rect_strips(cursor, count, x0, y0, u0_d, v0_d, x1, y1, u1_d, v1_d, 0);
}
