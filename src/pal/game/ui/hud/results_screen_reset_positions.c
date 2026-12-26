#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 results_screen_widgets;
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Position the five resources used by this menu. */
void results_screen_reset_positions(void)
{
    gui_element_set_position(ui_id_offset_pal(&results_screen_widgets, 1), 0.5f, 0.7f);
    gui_element_set_position(ui_id_offset_pal(&results_screen_widgets, 7), -0.5f, 0.15f);
    gui_element_set_position(ui_id_offset_pal(&results_screen_widgets, 15), 1.35f, 0.5f);
    gui_element_set_position(ui_id_offset_pal(&results_screen_widgets, 46), -0.25f, 0.5f);
    gui_element_set_position(ui_id_offset_pal(&results_screen_widgets, 54), 1.25f, 0.5f);
}
