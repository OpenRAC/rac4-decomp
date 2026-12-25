#include "weapon_scale.h"
#include "names/game.h"

/* Returns the experience a weapon needs at a level, from its stat table; above level 8, when
   func_0045CB50 is true, extrapolated with a linear and a triangular term. */
s32 weapon_get_level_experience(s32 weapon, s32 level)
{
    s32 low = level < 9;
    const WeaponStatSlot *entry = weapon_level_stats_get(weapon, low ? level : 8);
    WeaponStatSlot data = *entry;
    s32 experience = data.value;
    if (func_0045CB50() && !low) {
        s32 excess = level - 8;
        s32 triangle = excess * (level - 7) / 2;
        f32 coefficient = *(f32 *)((u32)weapon * 16 + (u32)D_003DE168);
        s32 step = *(s32 *)((u32)D_003DE168 + (u32)weapon * 16 + 8);
        experience += step * excess + (s32)(coefficient * (f32)triangle);
    }
    return experience;
}
