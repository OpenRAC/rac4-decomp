/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);

/* Goes back to the previous menu page. */
void model_viewer_menu_back(void) {
    ui_menu_back(0);
}
