#include "common.h"
#include "names/game.h"

extern s32 gui_layout_get_screen(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3);
extern s32 gui_layout_load_children(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);

/* Loads screen arg2 of the layout as a root element with id element_id in root slot arg1 and makes it
   visible; returns 1 on success or when the screen is missing. */
s32 gui_layout_build_screen(s32 layout, s32 root_slot, s32 screen_index, s32 arg3, s32 arg4, s32 element_id) {
    s32 sp0;
    s32 sp4;
    s32 result;
    s32 screen;

    sp0 = 0;
    sp4 = 0;
    result = 1;
    screen = gui_layout_get_screen(layout, screen_index, &sp0, &sp4);
    if (screen != 0) {
        s32 a = gui_layout_load_children(screen, 1, 1, element_id, root_slot, sp0, 0) != 0;
        s32 b = gui_element_set_visible(element_id, 1) != 0;
        result = a & b;
    }
    return result;
}
