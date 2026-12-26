#include "common.h"
#include "names/levels.h"

extern void gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_get_position_level(s32 handle, float *a, float *b);

/* moves an object's handle by the offset between a point and its anchor */
void mp_keyboard_set_position(u8 *arg0, f32 x, f32 y) {
    f32 v[4];

    gui_element_get_position_level(*(s32 *)(arg0 + 0x240) | 0xA3, &v[0], &v[1]);
    x -= v[0];
    y -= v[1];
    gui_element_get_position_level(*(s32 *)(arg0 + 0x240), &v[2], &v[3]);
    v[2] += x;
    v[3] += y;
    gui_element_set_position_mp_menu(*(s32 *)(arg0 + 0x240), v[2], v[3]);
}
