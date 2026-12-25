/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s16 weapon_get_level(s32, s32);

/* Returns 1 if the weapon's level is above 0. */
s32 weapon_is_upgraded(s32 inventory, s32 weapon) {
    return weapon_get_level(inventory, weapon) > 0;
}
