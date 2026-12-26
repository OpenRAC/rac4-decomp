#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 fifth_page_selection;
    u8 pad[0x1E4];
} PauseMenuState;

extern PauseMenuState pause_menu_states_short[];

extern s32 text_get(s32);
extern void ui_list_set_selection(s32 arg0, s32 arg1);
extern void pause_menu_clear_items(s32 arg0);
extern void pause_menu_add_item(s32 arg0, s32 arg1, void (*arg2)(), s32 arg3);
extern void pause_menu_show_list(s32 arg0, void (*arg1)(), s32 arg2);
extern void pause_menu_fifth_page_back();
extern void pause_menu_open_help_log();
extern void pause_menu_open_picture_list();

/* Fills and opens the fifth pause menu page with two entries and a return entry. */
void pause_menu_build_fifth_page(s32 player) {
    ui_list_set_selection(player, pause_menu_states_short[player].fifth_page_selection);
    pause_menu_clear_items(player);
    pause_menu_add_item(player, text_get(0x1CF), pause_menu_open_help_log, 1);
    pause_menu_add_item(player, text_get(0x2387), pause_menu_open_picture_list, 1);
    pause_menu_add_item(player, text_get(0x362D), pause_menu_fifth_page_back, 1);
    pause_menu_show_list(player, pause_menu_fifth_page_back, text_get(0x106));
}
