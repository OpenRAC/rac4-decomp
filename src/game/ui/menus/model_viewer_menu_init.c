#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_box_hide(s32, s32);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32, s32);
extern void ui_list_init_with_callback(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void ui_list_clear_rows(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void model_viewer_menu_init_gui(void);
extern s32 gui_context_current(void);

extern s32 model_viewer_menu_gui_short;
extern u8 model_viewer_menus_short[];

/* Builds the current player's model viewer screen: widgets, 9-row list, spin step and window. */
void model_viewer_menu_init(void) {
    s32 player;
    u8 *page;
    u8 *list;

    player = gui_context_current();
    page = model_viewer_menus_short + player * 0x168;
    model_viewer_menu_init_gui();
    list = page + 0xE4;
    *(s32 *)page = 0;
    ui_list_init_with_callback(list, page + 0xC, 9, 0, 0, 0);
    *(f32 *)(page + 0x160) = 0.024543693f;
    ui_box_hide(player, 0);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&model_viewer_menu_gui_short, 0x12));
    ui_windows_set_count(player, 1);
    ui_list_clear_rows(list);
    *(s32 *)(page + 4) = 7;
}
