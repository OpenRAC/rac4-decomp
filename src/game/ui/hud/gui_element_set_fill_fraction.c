/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"

extern s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 gui_element_get_rect(u32 id, f32 *a, f32 *b, f32 *c, f32 *d);

/* Sizes the target GUI element to a fraction `fraction` (0 to 1) of the source element's rectangle, inset
   by a margin. The mode picks the side it grows from (0 to 3) or centers it horizontally or
   vertically (4, 5). */
void gui_element_set_fill_fraction(u32 source_id, u32 target_id, u32 fill_mode, f32 fraction, f32 margin) {
    f32 x0, y0, x1, y1;
    f32 k;

    gui_element_get_rect(source_id, &x0, &y0, &x1, &y1);
    fraction = fraction > 1.0f ? 1.0f : fraction;
    fraction = fraction < 0.0f ? 0.0f : fraction;
    k = margin * 1.33333003520965576171875f;
    x0 += margin;
    x1 -= margin;
    y0 += k;
    y1 -= k;
    switch (fill_mode) {
    case 0:
        x1 = x0 + (x1 - x0) * fraction;
        break;
    case 1:
        x0 = x1 - (x1 - x0) * fraction;
        break;
    case 2:
        y0 = y1 - (y1 - y0) * fraction;
        break;
    case 3:
        y1 = y0 + (y1 - y0) * fraction;
        break;
    case 4:
        fraction = (x1 - x0) * (1.0f - fraction) * 0.5f;
        x0 += fraction;
        x1 -= fraction;
        break;
    case 5:
        fraction = (y1 - y0) * (1.0f - fraction) * 0.5f;
        y0 += fraction;
        y1 -= fraction;
        break;
    }
    gui_element_set_rect_corners(target_id, x0, y0, x1, y1);
}
