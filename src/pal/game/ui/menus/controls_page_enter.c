#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_001CDB20;
extern void controls_page_build(void);
extern void controls_page_set_texts(void);
extern s32 asset_cache_request_pal(s32, s32);
extern void gui_element_set_image_index(s32, s32);
extern void gui_image_set_source_pal(s32, s32);
extern void ui_window_attach_pal(s32, s32, s32);
extern void ui_window_set_rect_from_element_pal(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_boxes_set_count(s32, s32);

/* Builds the controls page for the current player, sets its state to 1, loads its image and sets
   up the page's selector and buttons. */
void controls_page_enter(void) {
    s32 player = gui_context_current();
    MenuContext *record = menu_context(player);
    controls_page_build();
    controls_page_set_texts();
    record->mode = 1;
    record->resource = asset_cache_request_pal((s32)&D_001CDB20, -1);
    gui_element_set_image_index(ui_id_offset(&controls_page, 1), 1);
    gui_image_set_source_pal(ui_id_offset(&controls_page, 1), record->resource);
    ui_window_attach_pal(player, 0, controls_page);
    ui_window_set_rect_from_element_pal(player, 0, ui_id_offset(&controls_page, 1));
    ui_windows_set_count(player, 1);
    ui_boxes_set_count(player, 0);
}
