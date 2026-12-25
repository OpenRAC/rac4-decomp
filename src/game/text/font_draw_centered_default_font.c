#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern void func_00454A70(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern s32 func_00454780(const char *, s32, f32);
extern s32 font_current;
extern void func_00454350(s32);
/* Draws a string centered on x in font 0, restores the previous font, and returns the x of its
   left edge. */
s32 font_draw_centered_default_font(s32 x, s32 y, u64 color, const char *text, s32 length)
{
    s32 previous_font = font_current;
    s32 result;
    func_00454350(0);
    func_00454A70(x, y, 1.0f, 1.0f, color, text, length, 1, 0, 0x80000000UL, 0.0f, 0.0f);
    result = (s32)((u32)x - (u32)(func_00454780(text, length, 1.0f) >> 1));
    func_00454350(previous_font);
    return result;
}
