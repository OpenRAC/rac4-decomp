#include "common.h"
#include "names/game.h"

extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern void gui_context_select(s32);
extern s32 gui_context_current(void);

// Read two float pairs for the source, run `ui_box_set_rect` with them under a
// temporarily switched owner (param_a, or 4 when mode is nonzero), then restore
// the owner.
void ui_box_set_rect_from_element(s32 param_a, s32 param_b, s32 source, s32 mode) {
    f32 coords[4];
    s32 saved_owner = gui_context_current();
    gui_context_select(mode == 0 ? param_a : 4);
    gui_element_get_position(source, coords, &coords[1]);
    gui_element_get_size(source, &coords[2], &coords[3]);
    ui_box_set_rect(param_a, param_b, mode, coords[0], coords[1], coords[2], coords[3]);
    gui_context_select(saved_owner);
}
