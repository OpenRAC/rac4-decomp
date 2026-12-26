#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern s32 ui_player_get_anim_frame(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern void gui_context_set_anim_frame(s32 *group, s32 owner, f32 value);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern void gui_text_box_set_options(s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern s32 gui_text_box_set_scroll(u32 id, s32 a, s32 b, f32 value);
extern s32 help_log_gui;

/* Creates the widget group of the current player's help log, sets its heading texts and starts
   the scrolling on the message widget. */
void help_log_init_widgets(void) {
    s32 player = gui_context_current();
    gui_layout_instantiate(&help_log_gui, 0x23, -1);
    gui_set_page_root(0xF, help_log_gui);
    gui_context_set_anim_frame(&help_log_gui, -1, (f32)ui_player_get_anim_frame(player));
    gui_element_set_text(ui_id_offset(&help_log_gui, 0xB), (const char *)text_get(0x2350));
    gui_element_set_text(ui_id_offset(&help_log_gui, 0xC), (const char *)text_get(0x237D));
    gui_text_box_set_options(ui_id_offset(&help_log_gui, 0xD), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&help_log_gui, 0xD), 1);
    gui_text_box_set_scroll(ui_id_offset(&help_log_gui, 0xD), 0xB4, 0xA, 0.00031f);
}
