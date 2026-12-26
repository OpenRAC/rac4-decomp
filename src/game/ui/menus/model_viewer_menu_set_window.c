/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 hud_moby_delete_all();
s32 hud_moby_set_window(s32, s32, s32, s32);

/* Clears the menu view and sets the window the models are drawn in. */
void model_viewer_menu_set_window(void) {
    hud_moby_delete_all();
    hud_moby_set_window(0x1D, 0x104, 0x1E, 0x122);
}
