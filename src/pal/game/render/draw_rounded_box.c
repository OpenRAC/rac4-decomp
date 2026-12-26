/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/382380.c func_0038C3B0.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"

extern void draw_screen_rect_pal(s32, s32, s32, s32, u64);
/* Draws a box with rounded sides as a middle rectangle and three narrowing strips on the left
   and on the right, all in one color made of alpha and rgb. */
void draw_rounded_box(s32 top, s32 bottom, s32 left, s32 right, s32 alpha, s32 rgb)
{
    s32 color = (s32)(((u32)alpha << 24) | (u32)rgb);
    draw_screen_rect_pal(top, bottom, left, right, color);
    draw_screen_rect_pal(top + 1, bottom - 1, left - 2, left, color);
    draw_screen_rect_pal(top + 2, bottom - 2, left - 3, left - 2, color);
    draw_screen_rect_pal(top + 4, bottom - 4, left - 4, left - 3, color);
    draw_screen_rect_pal(top + 1, bottom - 1, right, right + 2, color);
    draw_screen_rect_pal(top + 2, bottom - 2, right + 2, right + 3, color);
    draw_screen_rect_pal(top + 4, bottom - 4, right + 3, right + 4, color);
}
