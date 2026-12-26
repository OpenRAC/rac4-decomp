#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ItemSelectMenu {
    s32 state;
    s32 selected;
    s32 flags;
    u8 _pC[0x58];
} ItemSelectMenu;

extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32 player, s32 count);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void item_select_fill_icons(void);
extern void item_select_highlight_item(s32 selection);
extern void item_select_build_widgets(void);
extern void item_select_load_setting(void);
extern s32 gui_context_current(void);
extern s32 item_select_gui;
extern ItemSelectMenu item_select_screens[];

/* Opens the item select screen for the current player: resets the selection, builds the widgets
   and the entries, and shows the first available one. */
void item_select_open(void) {
    s32 id = gui_context_current();
    ItemSelectMenu *e = &item_select_screens[id];
    s32 v;
    e->selected = -1;
    e->state = 1;
    item_select_build_widgets();
    item_select_load_setting();
    item_select_fill_icons();
    ui_window_set_rect_from_element(id, 0, ui_id_offset(&item_select_gui, 0x22));
    ui_windows_set_count(id, 1);
    v = item_select_gui;
    ui_box_attach_before(id, 0, v, ui_id_offset(&item_select_gui, 0x22), 0);
    if (e->selected >= 0) {
        ui_boxes_set_count(id, 1);
    }
    item_select_highlight_item(e->selected);
    e->flags = 1;
}
