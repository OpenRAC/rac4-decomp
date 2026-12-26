/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 recent_weapons_try_add();

/* Calls `recent_weapons_try_add` and does nothing else. */
void recent_weapons_try_add_forward(void) {
    recent_weapons_try_add();
}
