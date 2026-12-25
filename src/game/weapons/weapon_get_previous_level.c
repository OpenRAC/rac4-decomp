#include "common.h"
#include "names/game.h"

extern s16 weapon_get_level(s32, s32);

/* Returns a weapon's level less one, or the level itself when that would go below 0. */
s32 weapon_get_previous_level(s32 inventory, s32 weapon) {
    s32 level = weapon_get_level(inventory, weapon);
    s32 previous = level - 1;
    s32 limit = -1;
    return (limit < previous) ? previous : level;
}
