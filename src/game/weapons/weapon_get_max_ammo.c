#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Select a record halfword and add a scaled table value.
extern void *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 is_online_game;
extern s32 weapon_ammo_bonus[];
/* Returns a weapon's maximum ammo: the definition's value (a separate one in multiplayer) plus a
   bonus per count from `alpha_mod_installed_count`. */
s16 weapon_get_max_ammo(s32 inventory, s32 weapon) {
    s32 base_ammo = *(s16 *)((u8 *)weapon_def_get(weapon, 0) + 0x42);
    if (is_online_game == 1) {
        base_ammo = *(s16 *)((u8 *)weapon_def_get(weapon, 0) + 0x44);
    }
    return (s16)(alpha_mod_installed_count(inventory, weapon, 2) * weapon_ammo_bonus[weapon] + base_ammo);
}
