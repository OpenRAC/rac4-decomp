/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 weapon_set_current();

/* Calls `weapon_set_current` and does nothing else. */
void weapon_set_current_forward(void) {
    weapon_set_current();
}
