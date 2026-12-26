#include "common.h"
#include "names/pal/levels.h"

extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_get_position_level_pal(s32, f32 *, f32 *);

// Reads a position with `gui_element_get_position_level_pal` and moves it by (x, y) with `gui_element_set_position_mp_menu`.
void mp_gui_element_move_by(s32 arg0, f32 x, f32 y) {
    f32 pos[2];

    pos[1] = pos[0] = 0.0f;
    gui_element_get_position_level_pal(arg0, &pos[0], &pos[1]);
    pos[0] += x;
    pos[1] += y;
    gui_element_set_position_mp_menu(arg0, pos[0], pos[1]);
}
