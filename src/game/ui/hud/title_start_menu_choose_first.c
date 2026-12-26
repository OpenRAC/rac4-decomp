/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_push_page(s32, s32);

/* Calls `ui_menu_push_page` with entry 8. */
void title_start_menu_choose_first(void) {
    ui_menu_push_page(0, 8);
}
