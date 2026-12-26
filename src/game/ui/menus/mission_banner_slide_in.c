#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 mission_banner_gui;
extern s32 ui_id_offset(s32 *, s32), gui_element_set_x(s32, f32);
extern f32 gui_element_get_x(s32);
/* Slides the two halves of the banner toward the center by 0.02 per frame. */
void mission_banner_slide_in(void)
{
    s32 element = ui_id_offset(&mission_banner_gui, 1);
    if (gui_element_get_x(element) < 0.5f)
        gui_element_set_x(element, gui_element_get_x(element) + 0.02f);
    element = ui_id_offset(&mission_banner_gui, 11);
    if (gui_element_get_x(element) > 0.5f)
        gui_element_set_x(element, gui_element_get_x(element) - 0.02f);
}
