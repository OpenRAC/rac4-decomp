#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
s32 gui_context_current_pal(void);
void gui_layout_instantiate(s32 *arg0, s32 arg1, s32 arg2);
s32 gui_set_page_root(s32 arg0, s32 arg1);
s32 ui_player_get_anim_frame(s32 arg0);
s32 gui_context_set_anim_frame(s32 *arg0, s32 arg1, f32 arg2);
s32 ui_id_offset_pal(s32 *arg0, s32 arg1);
const char *text_get(s32 arg0);
s32 gui_element_set_text(s32 arg0, const char *arg1);
s32 gui_text_box_set_options(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
s32 gui_element_set_shadow(s32 arg0, s32 arg1);
s32 gui_text_box_set_scroll_pal(s32 arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 help_log_gui;
/* Creates the widget group of the current player's help log, sets its heading texts and starts
   the scrolling on the message widget. */
void help_log_init_widgets(void)
{
    s32 index;
    s32 handle;
    index = gui_context_current_pal();
    gui_layout_instantiate(&help_log_gui, 0x23, -1);
    gui_set_page_root(0xF, help_log_gui);
    gui_context_set_anim_frame(&help_log_gui, -1, (f32)ui_player_get_anim_frame(index));
    handle = ui_id_offset_pal(&help_log_gui, 0xB);
    gui_element_set_text(handle, text_get(0x2350));
    handle = ui_id_offset_pal(&help_log_gui, 0xC);
    gui_element_set_text(handle, text_get(0x237D));
    handle = ui_id_offset_pal(&help_log_gui, 0xD);
    gui_text_box_set_options(handle, 1, 1, 1, 0, 0, 0, 0, 0);
    handle = ui_id_offset_pal(&help_log_gui, 0xD);
    gui_element_set_shadow(handle, 1);
    handle = ui_id_offset_pal(&help_log_gui, 0xD);
    gui_text_box_set_scroll_pal(handle, 0xB4, 0xA, 0.00031f);
}
