#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void font_select(s32);
extern void font_draw_wrapped_text(f32, f32, void *, s32, void *, s32, u64);
extern s32 font_current;
/* Calls `font_draw_wrapped_text` at scale 1 with font 0 selected, then restores the previous font. */
void font_draw_wrapped_default_font(void *a, s32 b, void *c, s32 d)
{
    s32 previous_font = font_current;
    font_select(0);
    font_draw_wrapped_text(1.0f, 1.0f, a, b, c, d, 0x80000000ULL);
    font_select(previous_font);
}
