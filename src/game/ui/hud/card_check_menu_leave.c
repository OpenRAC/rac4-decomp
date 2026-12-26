/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void ui_menu_enter_pending_page(s32);

/* Forwards its argument to `ui_menu_enter_pending_page`. */
void card_check_menu_leave(s32 arg0) {
    ui_menu_enter_pending_page(arg0);
}
