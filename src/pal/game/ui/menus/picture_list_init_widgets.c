#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 picture_list_gui;
extern s32 gui_context_current_pal(void);
extern s32 gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_set_page_root(s32, s32);
extern s32 ui_player_get_anim_frame(s32);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text(s32, const char *);
extern s32 gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_text_box_set_scroll_pal(s32, s32, s32, f32);

/* Creates the widget group of the current player's picture list, sets its heading texts and
   starts the scrolling on the text widget. */
void picture_list_init_widgets(void)
{
    s32 index = gui_context_current_pal();
    s32 handle;

    gui_layout_instantiate(&picture_list_gui, 0x33, -1);
    gui_set_page_root(0xF, picture_list_gui);
    gui_context_set_anim_frame(&picture_list_gui, -1, (f32)ui_player_get_anim_frame(index));
    handle = ui_id_offset_pal(&picture_list_gui, 0xE);
    gui_element_set_text(handle, text_get(0x2350));
    handle = ui_id_offset_pal(&picture_list_gui, 0xF);
    gui_element_set_text(handle, text_get(0x2387));
    gui_text_box_set_options(ui_id_offset_pal(&picture_list_gui, 0x10), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&picture_list_gui, 0x10), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&picture_list_gui, 0x10), 0xB4, 10, 0.00031f);
}
