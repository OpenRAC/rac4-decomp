#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u8 picture_gallery_menus_short[];
extern s32 picture_gallery_menu_gui_short;
s32 gui_context_current(void);
void picture_gallery_menu_init_gui(void);
void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
s32 ui_id_offset(void *, s32);
void ui_window_set_rect_from_element(s32, s32, s32);
void ui_windows_set_count(s32, s32);
void ui_box_hide(s32, s32);
void ui_list_clear_rows(void *);
/* Builds the current player's 34-entry picture screen: widgets, list and window, and marks
   everything dirty. */
void picture_gallery_menu_init(void) {
    s32 player = gui_context_current();
    u8 *page = picture_gallery_menus_short + player * 0x3AC;
    u8 *list = page + 0x340;
    picture_gallery_menu_init_gui();
    *(s32 *)(page + 4) = 0;
    *(s32 *)page = 0;
    ui_list_init_with_callback(list, page + 0x10, 0x22, 0, 0, 0);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&picture_gallery_menu_gui_short, 6));
    ui_windows_set_count(player, 1);
    ui_box_hide(player, 0);
    ui_list_clear_rows(list);
    *(s32 *)(page + 8) = 7;
}
