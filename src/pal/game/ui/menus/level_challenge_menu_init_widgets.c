#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 challenge_menu_gui;
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_player_get_anim_frame(s32);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_shadow(s32, s32);
extern void gui_text_box_set_scroll_pal(s32, f32, s32, s32);

/* Creates the widget group of the current player's challenge list, sets its heading texts and
   starts the scrolling on the description widget. */
void level_challenge_menu_init_widgets(void) {
    s32 index = gui_context_current_pal();
    s32 other;

    gui_layout_instantiate(&challenge_menu_gui, 0x26, -1);
    gui_set_page_root(0xF, challenge_menu_gui);
    gui_context_set_anim_frame(&challenge_menu_gui, -1, (f32)ui_player_get_anim_frame(index));
    other = ui_id_offset_pal(&challenge_menu_gui, 0xE);
    gui_element_set_text(other, text_get(0x2350));
    other = ui_id_offset_pal(&challenge_menu_gui, 0xF);
    gui_element_set_text(other, text_get(0x2383));
    other = ui_id_offset_pal(&challenge_menu_gui, 0x10);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = ui_id_offset_pal(&challenge_menu_gui, 0x10);
    gui_element_set_shadow(other, 1);
    other = ui_id_offset_pal(&challenge_menu_gui, 0x10);
    gui_text_box_set_scroll_pal(other, 0.00031f, 0xB4, 0xA);
}
