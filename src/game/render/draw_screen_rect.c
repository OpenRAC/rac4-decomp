#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* C adapted from rac3-decomp func_0038B310 (src/boot_elf/text/389978.c, commit d1b82739587f). */
typedef int Quad __attribute__((mode(TI)));
extern u8 *display_list_cursor;
extern u8 screen_rect_color_gif_tag[], screen_rect_vertex_gif_tag[];
extern s32 screen_info[];

/* Queues an alpha-blended flat rectangle from x0, y0 to x1, y1 in screen pixels with the given
   color. */
void draw_screen_rect(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long color) {
    u8 *r;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 *t;
    u8 *q0;
    *(s32 *)(display_list_cursor + 0) = 0x10000005;
    *(s32 *)(display_list_cursor + 4) = 0;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 0xC) = 0x50000005;
    r = display_list_cursor;
    display_list_cursor = r + 0x10;
    *(Quad *)(r + 0x10) = *(Quad *)screen_rect_color_gif_tag;
    *(s16 *)display_list_cursor = -0x7FFF;
    p = display_list_cursor;
    q0 = p + 0x10;
    display_list_cursor = q0;
    *(long *)(p + 0x10) = 0x144;
    *(unsigned long *)(q0 + 8) = color;
    s = display_list_cursor;
    display_list_cursor = s + 0x10;
    *(Quad *)(s + 0x10) = *(Quad *)screen_rect_vertex_gif_tag;
    *(s16 *)display_list_cursor = -0x7FFC;
    t = display_list_cursor;
    q = t + 0x10;
    display_list_cursor = q;
    *(long *)(t + 0x10) = ((x0 << 4) + screen_info[4] - 8) | ((long)((y0 << 4) + screen_info[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 8) = ((x1 << 4) + screen_info[4] - 8) | ((long)((y0 << 4) + screen_info[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x10) = ((x0 << 4) + screen_info[4] - 8) | ((long)((y1 << 4) + screen_info[5] - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x18) = ((x1 << 4) + screen_info[4] - 8) | ((long)((y1 << 4) + screen_info[5] - 8) << 16) | 0xFFFFF000000000UL;
    display_list_cursor = display_list_cursor + 0x20;
}
