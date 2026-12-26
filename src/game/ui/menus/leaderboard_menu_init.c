#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void ui_boxes_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_anim_set_visible(void *, s32);
extern void ui_anim_set_rect_from_element(void *, s32, s32);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void leaderboard_menu_init_gui(void);
extern s32 gui_context_current(void);
extern void gui_group_append_element(s32, s32);
extern void leaderboard_menu_draw_row(void);
extern s32 leaderboard_menu_gui_short;
extern u8 leaderboard_menus_short[];
/* Builds the leaderboard screen of the current player: the widgets, the list with its row
   callback and the window rectangles. */
void leaderboard_menu_init(void) {
    s32 gui;
    s32 player = gui_context_current();
    u8 *page = player * 0x528 + leaderboard_menus_short;
    u8 *list;
    leaderboard_menu_init_gui();
    list = page + 0x4BC;
    ui_list_init_with_callback(list, page + 0xC, 0x32, leaderboard_menu_draw_row, 0x36, 1);
    gui_group_append_element(leaderboard_menu_gui_short, *(s32 *)(list + 0x2C));
    ui_anim_set_rect_from_element(list, ui_id_offset(&leaderboard_menu_gui_short, 1), 1);
    ui_anim_set_visible(list, 1);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&leaderboard_menu_gui_short, 7));
    ui_windows_set_count(player, 1);
    gui = leaderboard_menu_gui_short;
    ui_box_attach_before(player, 0, gui, ui_id_offset(&leaderboard_menu_gui_short, 7), 0);
    ui_boxes_set_count(player, 1);
    *(s32 *)page = 0;
    *(s32 *)(page + 4) = 7;
}
