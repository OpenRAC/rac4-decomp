/* cflags: @divpad */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_font_measure_in_default_font(s32, s32, f32);
extern f32 mp_layout_to_pixel_x;
f32 D_gp_f = 0.0f;

/* Returns the width of a string in pixels of a 512 wide screen, or 0 if there is no string or
   length. */
f32 mp_font_string_width(s32 arg0, s32 arg1, s32 text, s32 length) {
    f32 width;

    if (text != 0 && length != 0) {
        width = (f32)mp_font_measure_in_default_font(text, length, D_gp_f);
        width = width / mp_layout_to_pixel_x;
    } else {
        width = 0.0f;
    }
    return width * 512.0f;
}
