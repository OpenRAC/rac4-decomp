#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game, D_0021EDD8;
extern s32 item_select_gui;
extern s32 item_select_highlight_elements[], item_select_icon_widgets[];
extern s32 ui_id_offset(s32 *, s32);
extern void item_select_set_highlight_alpha(s32);
extern s32 gui_context_current(void);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
extern s32 gui_element_set_color(s32, u32);

/* Set the selection's alpha and resource color for the current slot. */
void item_select_highlight_item(s32 selection)
{
    s32 active = 1;
    s32 index;
    if (is_online_game || D_0021EDD8 != 1)
        active = selection >= 8;
    item_select_set_highlight_alpha(active);
    index = gui_context_current();
    ui_box_set_rect_from_element(index, 0, ui_id_offset(&item_select_gui, item_select_highlight_elements[selection]), 0);
    gui_element_set_color(ui_id_offset(&item_select_gui, item_select_icon_widgets[selection]), 0x80D0D0D0u);
}
