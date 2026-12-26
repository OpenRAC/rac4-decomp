#include "common.h"
#include "names/game.h"
extern void font_draw_string(f32, f32, f32, f32, s32, const void *, s32, s32, s32, u64, f32, f32);
extern s32 font_string_width(const char *, s32, f32);
/* Draws a string centered on x with a shadow color of 0x80000000 and returns the x of its left
   edge. */
s32 font_draw_centered(s32 x, s32 y, s32 color, const char *text, s32 length)
{
    font_draw_string(x, y, 1.0f, 1.0f, color, text, length, 1, 0, 0x80000000UL, 0.0f, 0.0f);
    return (s32)((u32)x - (u32)(font_string_width(text, length, 1.0f) >> 1));
}
