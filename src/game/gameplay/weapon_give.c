#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void weapon_set_level(s32 arg0, s32 arg1, s32 arg2);
extern void weapon_set_ammo(s32, s32, s32);
extern s32 weapon_get_ammo(s32, s32);
extern s16 weapon_get_max_ammo(s32 arg0, s32 arg1);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 weapon_is_owned();
extern u32 alpha_mod_spare_count(s32 p, s32 idx);
extern void alpha_mod_add(s32, s32, s32, s32);
extern s32 weapon_get_level_mod(s32 arg0, s32 arg1);
extern s32 alpha_mod_install(s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 is_online_game;

/* Gives a weapon that is not yet owned at the given level. At level 0 outside mode 1 it may also
   install or grant the level's reward alpha mod, and it fills the ammo of a weapon that uses
   ammo unless it already holds some and refill is 0. */
void weapon_give(s32 inventory, s32 weapon, s32 level, s32 refill, s32 grant_new_mod) {
    s32 mod;
    void *weapon_def;

    if (weapon_is_owned() != 0) {
        return;
    }
    weapon_set_level(inventory, weapon, level);
    weapon_def = weapon_def_get(weapon, 0);
    mod = weapon_get_level_mod(weapon, 0);
    if (is_online_game != 1 && level == 0 && alpha_mod_installed_count(inventory, weapon, mod) == 0) {
        if (grant_new_mod == 0 && alpha_mod_spare_count(inventory, mod) != 0) {
            alpha_mod_install(inventory, weapon, mod);
        } else {
            alpha_mod_add(inventory, mod, -1, weapon);
        }
    }
    if (*((u8 *)weapon_def + 0x28) != 0) {
        if (weapon_get_ammo(inventory, weapon) != 0 && refill == 0) {
            return;
        }
        weapon_set_ammo(inventory, weapon, weapon_get_max_ammo(inventory, weapon));
    }
}
