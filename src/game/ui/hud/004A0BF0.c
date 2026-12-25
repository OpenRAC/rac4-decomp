#include "common.h"
#include "names/game.h"

void gui_element_get_position(s32, void *, f32 *);
void gui_element_get_size(s32, f32 *, f32 *);
void func_004A0C68(s32, s32, f32, f32, f32, f32);

/* Sets an animated widget's rectangle to the position and size of a GUI element. */
void func_004A0BF0(s32 anim, s32 element_id, s32 snap) {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    gui_element_get_position(element_id, &x0, &y0);
    gui_element_get_size(element_id, &x1, &y1);
    func_004A0C68(anim, snap, x0, y0, x1, y1);
}
