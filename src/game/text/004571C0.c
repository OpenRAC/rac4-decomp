#include "common.h"
#include "names/game.h"

extern s32 font_get_line_metrics(f32 *, f32 *, s32);

/* Passes the two output pointers and the mode on to the font line metrics query. */
void func_004571C0(f32 *width, f32 *height, s32 mode) {
    font_get_line_metrics(width, height, mode);
}
