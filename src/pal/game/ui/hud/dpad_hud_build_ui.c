/* cflags: -O2 -G8 -Wa,-G0 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern s32 gui_context_current_pal(void);
extern s32 ui_player_get_layout(u32);
extern s32 gui_layout_instantiate(void *, s32, s32);
extern s32 gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(void *, s32);
extern u32 ui_player_get_color_pal(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_page_add_text(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_element_set_alignment_by_id_pal(s32, u32, s32);
extern s32 gui_element_set_alpha_pal(u32, f32);
extern s32 gui_group_append_element(s32, s32);
extern s32 dpad_hud_widgets;
#include "pal/record_003093A0.h"
/* Configures two entries for the selected player and attaches the second. */
s32 dpad_hud_build_ui(void) {
    s32 player = gui_context_current_pal();
    s32 item;
    s32 parent;
    switch (ui_player_get_layout(gui_context_current_pal())) {
    case 0: case 2:
        gui_layout_instantiate(&dpad_hud_widgets, 13, -1);
        dpad_hud_states[player].word_58 = 2;
        break;
    case 1: case 3: case 4:
        gui_layout_instantiate(&dpad_hud_widgets, 14, -1);
        dpad_hud_states[player].word_58 = 0;
        break;
    }
    gui_set_page_root(6, dpad_hud_widgets);
    item = ui_id_offset_pal(&dpad_hud_widgets, 6);
    gui_element_set_color(item, ui_player_get_color_pal(player, 1));
    gui_page_add_text(ui_id_offset_pal(&dpad_hud_widgets, 100));
    gui_element_set_position(ui_id_offset_pal(&dpad_hud_widgets, 100), 0.128f, 0.74f);
    gui_element_set_size(ui_id_offset_pal(&dpad_hud_widgets, 100), 1.0f, 1.0f);
    gui_element_set_color(ui_id_offset_pal(&dpad_hud_widgets, 100), 0x80D0D0D0u);
    gui_element_set_shadow(ui_id_offset_pal(&dpad_hud_widgets, 100), 1);
    gui_element_set_alignment_by_id_pal(ui_id_offset_pal(&dpad_hud_widgets, 100), 3, 2);
    gui_element_set_alpha_pal(ui_id_offset_pal(&dpad_hud_widgets, 100), 0.0f);
    parent = dpad_hud_widgets;
    return gui_group_append_element(parent, ui_id_offset_pal(&dpad_hud_widgets, 100));
}
