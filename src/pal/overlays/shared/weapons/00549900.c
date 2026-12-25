#include "weapon_scale.h"
#include "names/pal/level_00.h"

extern s32 is_multiplayer;

/* Scales a per-kind table entry and applies a bonus above level 9. */
f32 func_00549900(s32 weapon, s32 level, s32 column, s32 scale)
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
    entry = func_00548D68(weapon, level);
    result = entry->f10[column] * (f32)scale;
    if (func_0045CB50() != 0 && level >= 10) {
        result += (f32)(level - 9) * D_003DE168[weapon].f4;
    }
    return result;
}
