#include "common.h"
#include "names/game.h"

extern void draw_screen_quad(const f32 *vertices, const u32 *colors, u64 texture);

/* Draw four vertices with one color, preserving the caller's texture argument. */
void draw_screen_quad_solid(const f32 *vertices, u32 color, u64 texture)
{
    u32 colors[4] = {color, color, color, color};
    draw_screen_quad(vertices, colors, texture);
}
