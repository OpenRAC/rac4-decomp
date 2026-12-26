#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern f32 mp_font_scale_x;
extern f32 mp_font_scale_y;
extern f32 mp_layout_to_pixel_x;
extern f32 mp_layout_to_pixel_y;
extern f32 mp_font_baseline_offset;

extern s32 mp_text_is_hidden(s32);
extern s32 mp_font_measure_in_default_font(void *, s32, f32);
extern void font_draw_string(
    f32, f32, f32, unsigned long, s32, s32,
    f32, s32, s32, unsigned long, f32, f32
);

typedef struct {
    f32 x0;
    f32 scale;
} MpFont;

/* Draws a string at screen coordinates given in pixels of a 512 by 416 screen, shifting it by
   half its width for alignment 0 or 2. The color bytes are swapped from RGB to BGR order. */
void mp_font_draw_string(MpFont *font, f32 x, f32 y, s32 unused, u32 color, void *text, s32 length, s32 arg7, s32 align, s32 clip)
{
    f32 width;
    f32 s;

    if (mp_text_is_hidden(clip) != 0) {
        return;
    }
    x *= 0.001953125f;
    y *= 0.002232142857f;
    if (align == 0 || align == 2) {
        if (text != NULL && length != 0) {
            width = (f32)mp_font_measure_in_default_font(text, length, mp_font_scale_x) / mp_layout_to_pixel_x;
        } else {
            width = 0.0f;
        }
        width *= 0.5f;
        if (align != 0) {
            x -= width;
        } else {
            x += width;
        }
    }
    s = font->scale;
    y *= s;
    x *= s;
    font_draw_string((f32)(s32)(x * mp_layout_to_pixel_x), (f32)(s32)((y - mp_font_baseline_offset * 0.8f) * mp_layout_to_pixel_y),
                  mp_font_scale_x * 0.8f,
                  ((color >> 24) << 24) | ((color & 0xFF) << 16) | (color & 0xFF00) | ((color >> 16) & 0xFF),
                  (s32)text, length, mp_font_scale_y * 0.8f, 1, 0, 0, 0.0f, 0.0f);
}
