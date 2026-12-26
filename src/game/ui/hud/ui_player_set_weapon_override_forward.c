/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_player_set_weapon_override();

/* Calls `ui_player_set_weapon_override` and does nothing else. */
void ui_player_set_weapon_override_forward(void) {
    ui_player_set_weapon_override();
}
