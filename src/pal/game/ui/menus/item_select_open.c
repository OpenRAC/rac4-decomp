#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 gui_context_current_pal(void);
extern void item_select_build_widgets(void);
extern void item_select_load_setting(void);
extern void item_select_fill_icons(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void ui_window_set_rect_from_element_pal(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_boxes_set_count(s32, s32);
extern void item_select_highlight_item(s32);
extern u8 item_select_screens[];
extern s32 item_select_gui;

/* Opens the item select screen for the current player: resets the selection, builds the widgets
   and the entries, and shows the first available one. */
void item_select_open(void)
{
    s32 index = gui_context_current_pal();
    s32 *record = (s32 *)(item_select_screens + index * 100);
    s32 value;
    s32 other;

    record[1] = -1;
    record[0] = 1;
    item_select_build_widgets();
    item_select_load_setting();
    item_select_fill_icons();
    value = ui_id_offset_pal(&item_select_gui, 0x22);
    ui_window_set_rect_from_element_pal(index, 0, value);
    ui_windows_set_count(index, 1);
    other = item_select_gui;
    value = ui_id_offset_pal(&item_select_gui, 0x22);
    ui_box_attach_before(index, 0, other, value, 0);
    if (record[1] >= 0) {
        ui_boxes_set_count(index, 1);
    }
    item_select_highlight_item(record[1]);
    record[2] = 1;
}
