#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 results_menus[];
extern s32 results_menu_gui;
extern u8 D_001CDB70[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(const s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 asset_cache_request_pal(s32, s32);
extern void gui_element_set_image_index(s32, s32);
extern void gui_image_set_source_pal(s32, s32);

/* Instantiates layout 0x29 for the current player's results screen, sets its texts and requests
   its picture. */
void results_menu_init_gui(void) {
    s32 *page = (s32 *)(gui_context_current_pal() * 0x528 + (s32)results_menus);
    gui_layout_instantiate((s32)&results_menu_gui, 0x29, -1);
    gui_set_page_root(0xF, results_menu_gui);
    gui_element_set_text(ui_id_offset_pal(&results_menu_gui, 0xA), text_get(0x2350));
    gui_element_set_text(ui_id_offset_pal(&results_menu_gui, 9), text_get(0x31CE));
    gui_element_set_text(ui_id_offset_pal(&results_menu_gui, 0xB), text_get(0x2F0B));
    page[2] = asset_cache_request_pal((s32)D_001CDB70, -1);
    gui_element_set_image_index(ui_id_offset_pal(&results_menu_gui, 4), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&results_menu_gui, 4), page[2]);
}
