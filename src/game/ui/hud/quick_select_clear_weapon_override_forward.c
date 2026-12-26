/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 quick_select_clear_weapon_override();

/* Calls `quick_select_clear_weapon_override` and does nothing else. */
void quick_select_clear_weapon_override_forward(void) {
    quick_select_clear_weapon_override();
}
