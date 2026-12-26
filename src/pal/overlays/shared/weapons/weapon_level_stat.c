#include "weapon_scale.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

extern s32 is_multiplayer;

/* Scales a per-kind table entry and applies a bonus above level 9. */
f32 weapon_level_stat(s32 weapon, s32 level, s32 column, s32 scale)
{
    f32 result;
    const WeaponStatSlot *entry;

    if (is_multiplayer == 1) {
        if (column == 0) {
            column = 2;
        } else if (column == 1) {
            column = 3;
        }
    }
    entry = weapon_level_stats_get(weapon, level);
    result = entry->f10[column] * (f32)scale;
    if (game_is_challenge_mode_ntsc() != 0 && level >= 10) {
        result += (f32)(level - 9) * weapon_high_level_stat_increments[weapon].f4;
    }
    return result;
}
