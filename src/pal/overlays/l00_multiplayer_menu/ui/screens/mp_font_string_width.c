#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_font_measure_in_default_font(s32 first, s32 second, f32 scale);
extern f32 D_L00_00220494;
extern f32 mp_layout_to_pixel_x_l00;

/* Convert and scale the result for a complete input pair. */
f32 mp_font_string_width(s32 arg0, s32 arg1, s32 first, s32 second)
{
    f32 result;
    if (first != 0 && second != 0) {
        result = (f32)mp_font_measure_in_default_font(first, second, D_L00_00220494) / mp_layout_to_pixel_x_l00;
    } else {
        result = 0.0f;
    }
    return result * 512.0f;
}
