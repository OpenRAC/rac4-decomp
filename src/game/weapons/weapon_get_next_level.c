#include "common.h"
#include "names/game.h"

extern s16 weapon_get_level(s32, s32);

/* Returns the next upgrade level of a weapon while it stays below 10, else the current one. */
s32 weapon_get_next_level(s32 inventory, s32 weapon) {
    s32 level = weapon_get_level(inventory, weapon);
    s32 next = level + 1;
    s32 temp_v1 = (next < 0xA);
    return temp_v1 ? next : level;
}
