/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_element_set_position(u32 a0, f32 a1, f32 a2);

s32 gui_element_set_size(u32, f32, f32);

/* Positions an element at the center of the rectangle from (a1, a2) to (right, bottom) and, if that
   worked, sets its size; returns 0. */
s32 gui_element_set_rect_corners(u32 element_id, f32 left, f32 top, f32 right, f32 bottom) {
    f32 height;
    f32 width;

    width = right - left;
    height = bottom - top;
    if (gui_element_set_position(element_id, left + (width * 0.5f), top + (height * 0.5f)) != 0) {
        gui_element_set_size(element_id, width, height);
    }
    return 0;
}
