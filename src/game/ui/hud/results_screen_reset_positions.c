#include "common.h"
#include "names/game.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 D_00221748;

/* Moves the results panels to their starting positions, most of them off screen. */
void results_screen_reset_positions(void) {
    gui_element_set_position(ui_id_offset(&D_00221748, 1), 0.5f, 0.7f);
    gui_element_set_position(ui_id_offset(&D_00221748, 7), -0.5f, 0.15f);
    gui_element_set_position(ui_id_offset(&D_00221748, 0xF), 1.35f, 0.5f);
    gui_element_set_position(ui_id_offset(&D_00221748, 0x2E), -0.25f, 0.5f);
    gui_element_set_position(ui_id_offset(&D_00221748, 0x36), 1.25f, 0.5f);
}
