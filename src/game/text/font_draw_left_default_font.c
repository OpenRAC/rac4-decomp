#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern s32 font_current;
extern void font_select(s32);
extern void font_draw_string(f32, f32, f32, f32, s32, void *, s32, s32, s32, u64, f32, f32);
/* Draws a string starting at x in font 0, then restores the previous font. */
void font_draw_left_default_font(s32 x, s32 y, s32 color, void *text, s32 length)
{
    s32 previous_font = font_current;
    font_select(0);
    font_draw_string((f32)x, (f32)y, 1.0f, 1.0f, color, text, length, 0, 0, 0x80000000UL, 0.0f, 0.0f);
    font_select(previous_font);
}
