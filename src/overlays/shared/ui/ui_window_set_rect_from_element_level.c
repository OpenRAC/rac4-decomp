#include "common.h"
#include "names/levels.h"

void gui_element_get_position_level(s32, void *, f32 *);
void gui_element_get_size_level(s32, f32 *, f32 *);
void func_006248F0(s32, s32, f32, f32, f32, f32);

/* Gets a GUI element's position and size and passes them, with the first two arguments, to
   func_006248F0. */
void ui_window_set_rect_from_element_level(s32 param_a, s32 param_b, s32 element_id) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    gui_element_get_position_level(element_id, &x, &y);
    gui_element_get_size_level(element_id, &width, &height);
    func_006248F0(param_a, param_b, x, y, width, height);
}
