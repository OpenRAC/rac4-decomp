#include "common.h"
#include "names/game.h"

extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void weapon_set_experience(u8 *a0, s32 a1, s32 a2);
extern s32 weapon_get_experience(u8 *a0, s32 a1);
extern s32 weapon_get_level_experience(s32 kind, s32 level);
extern void *weapon_def_get(s32 arg0, s32 arg1);

/* Adds experience to a weapon and returns whether it has reached the current level's threshold;
   0 for weapons that cannot upgrade or are at the last level. */
s32 weapon_add_experience(u8 *inventory, s32 weapon, s32 amount) {
    s32 *new_var;
    s32 level;
    s32 experience;

    if (weapon >= 0x20) {
        weapon = 0x1F;
    }
    new_var = &weapon;
    if ((*new_var) < 0) {
        weapon = 0;
    }
    if (weapon_get_level((s32)inventory, weapon) < 0) {
        return 0;
    }
    if (*((u8 *)weapon_def_get(weapon, 0) + 0x28) == 0) {
        return 0;
    }
    level = weapon_get_level((s32)inventory, weapon);
    if (level == 0x62 || level == 9) {
        return 0;
    }
    experience = weapon_get_experience(inventory, weapon) + amount;
    weapon_set_experience(inventory, weapon, experience);
    return experience >= weapon_get_level_experience(weapon, level);
}
