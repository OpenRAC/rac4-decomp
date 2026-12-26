/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_push_page(s32, s32);

/* Calls `ui_menu_push_page` with entry 7. */
void title_start_menu_choose_second(void) {
    ui_menu_push_page(0, 7);
}
