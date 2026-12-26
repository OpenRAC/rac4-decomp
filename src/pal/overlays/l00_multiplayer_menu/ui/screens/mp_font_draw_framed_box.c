#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern f32 mp_layout_to_pixel_x;
extern f32 mp_layout_to_pixel_y;
extern s32 mp_text_is_hidden(s32);
extern void draw_gradient_rect(s32 x1, s32 y1, s32 x2, s32 y2, u32 upper, const s32 *colors);

typedef struct {
    f32 x0;
    f32 scale;
} MpFont;

/* Draws a filled box with a one pixel frame: x, y, width and height in screen units, scaled by the font. */
void mp_font_draw_framed_box(MpFont *font, s32 unused1, u32 edge, u32 fill, f32 x, f32 y, f32 w, f32 h, f32 z, s32 unused2, s32 unused3, s32 unused4, s32 hidden)
{
    s32 colors[2];
    f32 s;
    f32 right;
    f32 bottom;
    s32 layer;

    if (mp_text_is_hidden(hidden) != 0) {
        return;
    }
    x *= 0.001953125f;
    y *= 0.002232143f;
    w *= 0.001953125f;
    h *= 0.002232143f;
    s = font->scale;
    x *= s;
    y *= s;
    w *= s;
    h *= s;
    colors[0] = colors[1] = ((fill >> 24) << 24) | ((fill & 0xFF) << 16) | (fill & 0xFF00) | ((fill & 0xFF0000) >> 16);
    bottom = y + h;
    right = x + w;
    layer = z;
    draw_gradient_rect(x * mp_layout_to_pixel_x, y * mp_layout_to_pixel_y, right * mp_layout_to_pixel_x, bottom * mp_layout_to_pixel_y, layer, colors);
    colors[0] = colors[1] = ((edge >> 24) << 24) | ((edge & 0xFF) << 16) | (edge & 0xFF00) | ((edge & 0xFF0000) >> 16);
    draw_gradient_rect(x * mp_layout_to_pixel_x, y * mp_layout_to_pixel_y, right * mp_layout_to_pixel_x, (y + 0.00390625f) * mp_layout_to_pixel_y, layer, colors);
    draw_gradient_rect(x * mp_layout_to_pixel_x, (bottom - 0.00390625f) * mp_layout_to_pixel_y, right * mp_layout_to_pixel_x, bottom * mp_layout_to_pixel_y, layer, colors);
    draw_gradient_rect(x * mp_layout_to_pixel_x, y * mp_layout_to_pixel_y, (x + 0.004464286f) * mp_layout_to_pixel_x, bottom * mp_layout_to_pixel_y, layer, colors);
    draw_gradient_rect((right - 0.004464286f) * mp_layout_to_pixel_x, y * mp_layout_to_pixel_y, right * mp_layout_to_pixel_x, bottom * mp_layout_to_pixel_y, layer, colors);
}
