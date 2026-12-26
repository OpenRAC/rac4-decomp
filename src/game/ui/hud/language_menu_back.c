/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);

/* Menu callback that calls `ui_menu_back` with zero. */
void language_menu_back(void) {
    ui_menu_back(0);
}
