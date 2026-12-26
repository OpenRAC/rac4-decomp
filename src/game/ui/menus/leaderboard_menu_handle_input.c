/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_take_menu_button(s32);
s32 leaderboard_menu_back();
s32 leaderboard_menu_exit();
s32 leaderboard_menu_open_next_page();

/* Reads the menu button and runs the back, confirm or exit action of the leaderboard screen. */
void leaderboard_menu_handle_input(void) {
    s32 temp_v0;

    temp_v0 = ui_take_menu_button(6);
    switch (temp_v0) {
    case 2:
        leaderboard_menu_back();
        return;
    case 4:
        leaderboard_menu_open_next_page();
        break;
    case 13:
        leaderboard_menu_exit();
        break;
    }
}
