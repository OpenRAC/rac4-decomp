#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    f32 bonus_per_level;
    s32 f8;
    s32 fC;
} WeaponLevelBonus;

extern s32 is_multiplayer;
extern WeaponLevelBonus weapon_high_level_stat_increments[];
s32 func_L00_005C88C0();
typedef struct {
    s32 f0[4];
    f32 stat_values[4];
} WeaponLevelStats;

WeaponLevelStats *func_L00_007006D0(s32, s32);

// Look up a scaled float from a per-kind table, with a bonus above level 9.
f32 weapon_level_stat(s32 weapon, s32 level, s32 column, s32 scale) {
    f32 result;

    if (is_multiplayer == 1) {
        if (column == 0) {
            column = 2;
        } else if (column == 1) {
            column = 3;
        }
    }
    result = func_L00_007006D0(weapon, level)->stat_values[column] * (f32)scale;
    if (func_L00_005C88C0() != 0 && level >= 10) {
        result += (f32)(level - 9) * weapon_high_level_stat_increments[weapon].bonus_per_level;
    }
    return result;
}
