#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 controls_page_records;
extern s32 controls_page;
extern s32 D_001CDAA0;
extern s32 gui_context_current(void);
extern void controls_page_build(void);
extern void controls_page_set_texts(void);
extern s32 asset_cache_request(s32, s32);
extern s32 ui_id_offset(const s32 *, s32);
extern void gui_element_set_image_index(s32, s32);
extern void gui_image_set_source(s32, s32);
extern void ui_window_attach(s32, s32, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_boxes_set_count(s32, s32);

/* Builds the controls page for the current player, sets its state to 1, loads its image and sets
   up the page's selector and buttons. */
void controls_page_enter(void) {
    s32 player = gui_context_current();
    s32 *record = (s32 *)((player << 4) + (s32)&controls_page_records);
    controls_page_build();
    controls_page_set_texts();
    record[0] = 1;
    record[3] = asset_cache_request((s32)&D_001CDAA0, -1);
    gui_element_set_image_index(ui_id_offset(&controls_page, 1), 1);
    gui_image_set_source(ui_id_offset(&controls_page, 1), record[3]);
    ui_window_attach(player, 0, controls_page);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&controls_page, 1));
    ui_windows_set_count(player, 1);
    ui_boxes_set_count(player, 0);
}
