#include "weapon_scale.h"
#include "names/game.h"

extern int func_00547BB0(int a, int b);

/* Returns the stat record of a weapon at a level, with the level capped at 9. */
const WeaponStatSlot *weapon_level_stats_get(s32 weapon, s32 level)
{
    if (level >= 0xA) {
        level = 9;
        return &D_003DE2A8[func_00547BB0(weapon, level)];
    }
    return &D_003DE2A8[func_00547BB0(weapon, level)];
}
