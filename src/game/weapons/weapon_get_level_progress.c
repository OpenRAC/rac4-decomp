#include "common.h"
#include "names/game.h"

extern s32 weapon_get_max_level(s32);
extern s32 weapon_get_level(s32, s32);
extern s32 weapon_get_previous_level(s32, s32);
extern s32 weapon_get_experience(s32, s32);
extern s32 weapon_get_level_experience(s32, s32);
extern u8 *weapon_def_get(s32, s32);

/* Returns the progress toward a weapon's next level from 0 to 1; 1 at the last level and 0 for
   weapons that cannot upgrade. */
f32 weapon_get_level_progress(s32 inventory, s32 weapon) {
    s32 level;
    s32 previous;
    s32 span;
    s32 *new_var;

    if (weapon == 0) {
        goto zero;
    }
    if (weapon >= 0x20) {
        weapon = 0x1F;
    }
    new_var = &weapon;
    if ((*new_var) < 0) {
        weapon = 0;
    }
    if (weapon_def_get(weapon, 0)[0x28] == 0) {
zero:
        return 0.0f;
    }
    level = weapon_get_level(inventory, weapon);
    previous = weapon_get_previous_level(inventory, weapon);
    if (level == weapon_get_max_level(weapon) || level == 9) {
        return 1.0f;
    }
    if (level != 0) {
        previous = weapon_get_level_experience(weapon, previous);
    } else {
        previous = 0;
    }
    span = weapon_get_level_experience(weapon, level) - previous;
    return (f32)(weapon_get_experience(inventory, weapon) - previous) / (f32)span;
}
