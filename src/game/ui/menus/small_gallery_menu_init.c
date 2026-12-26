#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u8 small_gallery_menus_short[];
extern s32 small_gallery_menu_gui_short;
s32 gui_context_current(void);
void small_gallery_menu_init_gui(void);
void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
s32 ui_id_offset(void *, s32);
void ui_window_set_rect_from_element(s32, s32, s32);
void ui_windows_set_count(s32, s32);
void ui_box_hide(s32, s32);
void ui_list_clear_rows(void *);
/* Builds the current player's 7-entry picture screen: widgets, list and window. */
void small_gallery_menu_init(void) {
    s32 player = gui_context_current();
    u8 *page = small_gallery_menus_short + player * 0x124;
    u8 *list = page + 0xB4;
    small_gallery_menu_init_gui();
    *(s32 *)(page + 4) = 0;
    *(s32 *)page = 0;
    ui_list_init_with_callback(list, page + 0xC, 7, 0, 0, 0);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&small_gallery_menu_gui_short, 6));
    ui_windows_set_count(player, 1);
    ui_box_hide(player, 0);
    ui_list_clear_rows(list);
    *(s32 *)(page + 8) = 7;
}
