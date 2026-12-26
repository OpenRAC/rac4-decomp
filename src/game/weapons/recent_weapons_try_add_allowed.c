/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 recent_weapons_try_add_forward(s32, s32, s32);
s32 weapon_is_selectable(s32);

/* Calls `recent_weapons_try_add_forward` with the same arguments only when `weapon_is_selectable` accepts the second. */
void recent_weapons_try_add_allowed(s32 a0, s32 a1, s32 a2) {
    if (weapon_is_selectable(a1) != 0) {
        recent_weapons_try_add_forward(a0, a1, a2);
    }
}
