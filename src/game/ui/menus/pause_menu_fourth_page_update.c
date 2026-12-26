/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 ui_take_menu_button(s32);
s32 pause_menu_request_open_sound();
s32 ui_menu_enter_pending_page(s32);
s32 ui_list_close(s32);

/* When menu button query 6 returns 0xD, leaves through `pause_menu_request_open_sound` with UI sound 6; in all
   cases closes the player's list and calls `ui_menu_enter_pending_page`. */
void pause_menu_fourth_page_update(s32 player) {
    if (ui_take_menu_button(6) == 0xD) {
        pause_menu_request_open_sound();
        ui_play_sound(6);
    }
    ui_list_close(player);
    ui_menu_enter_pending_page(player);
}
