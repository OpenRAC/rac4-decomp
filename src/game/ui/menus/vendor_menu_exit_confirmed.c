/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_switch_page(s32, s32);
s32 ui_menu_back(s32);

/* With a nonzero argument calls `ui_menu_switch_page`(0, 4); otherwise calls `ui_menu_back`(0). */
void vendor_menu_exit_confirmed(void *confirmed) {
    if (confirmed != NULL) {
        ui_menu_switch_page(0, 4);
        return;
    }
    ui_menu_back(0);
}
