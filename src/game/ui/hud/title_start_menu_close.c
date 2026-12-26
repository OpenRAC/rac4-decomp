/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_enter_pending_page(s32);
extern void ui_list_close(s32);

/* Calls `ui_list_close` on the screen, then `ui_menu_enter_pending_page` with zero. */
void title_start_menu_close(s32 screen) {
    ui_list_close(screen);
    ui_menu_enter_pending_page(0);
}
