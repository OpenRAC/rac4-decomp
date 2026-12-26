/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 pause_menu_memory_setup();
s32 gui_id_base_set(s32, s32);

/* Sets up the pause menu memory, then calls `gui_id_base_set` with the argument and 1. */
void pause_menu_start(s32 arg0) {
    pause_menu_memory_setup();
    gui_id_base_set(arg0, 1);
}
