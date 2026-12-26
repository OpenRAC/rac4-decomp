/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/game_data.h"

extern u32 *display_list_cursor;
void gif_draw_indexed_rect(u32 **cursor, s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette);

void draw_indexed_rect_add(s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 flags, s32 palette) STACK_ARGS;

/* Appends a textured rectangle (`gif_draw_indexed_rect`) behind a 16-byte packet header, then fills in the header with its size. */
void draw_indexed_rect_add(s32 texture, s32 width, s32 height, s32 x0, s32 y0, s32 x1, s32 y1, s32 z, s32 palette) {
    u32 *start;
    u32 *cursor;
    u32 qword_count;

    start = display_list_cursor + 4;
    cursor = start;
    gif_draw_indexed_rect(&cursor, texture, width, height, x0, y0, x1, y1, z, palette);
    qword_count = ((u32)cursor - (u32)start) >> 4;
    display_list_cursor[0] = qword_count | 0x10000000;
    display_list_cursor[1] = 0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = qword_count | 0x50000000;
    display_list_cursor += (qword_count << 2) + 4;
}
