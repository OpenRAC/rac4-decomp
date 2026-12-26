#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_menu_back(s32);                               /* extern */
s32 gui_context_current();                                /* extern */

/* Goes back one menu page for the current GUI context. */
void leaderboard_menu_back_level(void) {
    ui_menu_back(gui_context_current());
}
