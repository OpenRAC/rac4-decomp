#include "common.h"
#include "names/game.h"

void gui_element_get_position(s32, void *, f32 *);
void gui_element_get_size(s32, f32 *, f32 *);
void ui_window_set_rect(s32, s32, f32, f32, f32, f32);

/* Sets a window's rectangle to the position and size of a GUI element. */
void ui_window_set_rect_from_element(s32 context, s32 window_index, s32 element_id) {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    gui_element_get_position(element_id, &x0, &y0);
    gui_element_get_size(element_id, &x1, &y1);
    ui_window_set_rect(context, window_index, x0, y0, x1, y1);
}
