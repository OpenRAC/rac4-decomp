#include "weapon_scale.h"
#include "names/game.h"
#include "names/game_data.h"

extern int weapon_get_level_entry_id(int a, int b);

/* Returns the stat record of a weapon at a level, with the level capped at 9. */
const WeaponStatSlot *weapon_level_stats_get(s32 weapon, s32 level)
{
    if (level >= 0xA) {
        level = 9;
        return &weapon_level_stats[weapon_get_level_entry_id(weapon, level)];
    }
    return &weapon_level_stats[weapon_get_level_entry_id(weapon, level)];
}
