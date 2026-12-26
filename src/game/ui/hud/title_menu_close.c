/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_enter_pending_page(s32);
s32 ui_list_close();
s32 title_menu_screen_get();
s32 gui_id_base_clear(s32);

/* Calls `ui_list_close` and `ui_menu_enter_pending_page`, then closes the screen from `title_menu_screen_get`. */
void title_menu_close(s32 screen) {
    ui_list_close();
    ui_menu_enter_pending_page(screen);
    gui_id_base_clear(title_menu_screen_get());
}
