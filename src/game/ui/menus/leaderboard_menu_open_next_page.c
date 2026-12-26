/* Set the gp-relative byte flag to 1, then pass the helper result and 23 to another helper. */
#include "common.h"
#include "names/game.h"

void ui_menu_push_page(s32, s32);
s32 gui_context_current();
extern s8 D_0021FC11;

/* Sets a byte flag and calls `ui_menu_push_page` with page 0x17 for the current player. */
void leaderboard_menu_open_next_page(void) {
    D_0021FC11 = 1;
    ui_menu_push_page(gui_context_current(), 0x17);
}
