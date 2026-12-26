/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 ui_menu_enter_pending_page(s32);
s32 ui_list_close();

/* Calls `ui_list_close` and `ui_menu_enter_pending_page` on the screen, then plays sound 0xC. */
void language_menu_close(s32 screen) {
    ui_list_close();
    ui_menu_enter_pending_page(screen);
    ui_play_sound(0xC);
}
