/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);
s32 sound_play_by_index(s32, s32, s32);

/* Menu callback that runs command 8 and calls `ui_menu_back`. */
void ui_menu_back_with_sound(void *a0) {
    sound_play_by_index(8, 0, 0);
    ui_menu_back(0);
}
