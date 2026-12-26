#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    u8 unknown0[0x28];
    u8 has_amount;
} Descriptor;
extern s32 is_online_game;
extern s32 weapon_is_owned(void *inventory, s32 item);
extern void weapon_set_level_pal(void *inventory, s32 item, s32 level);
extern Descriptor *weapon_def_get_pal(s32 item, s32 retained_selector);
extern s32 weapon_get_level_mod(s32 item, s32 slot);
extern s32 alpha_mod_installed_count(void *inventory, s32 item, s32 weapon);
extern s32 alpha_mod_spare_count(void *inventory, s32 weapon);
extern s32 alpha_mod_install(void *inventory, s32 item, s32 weapon);
extern void alpha_mod_add_pal(void *inventory, s32 weapon, s32 amount, s32 item);
extern s32 weapon_get_ammo_pal(void *inventory, s32 item);
extern s32 weapon_get_max_ammo_pal(void *inventory, s32 item);
extern void weapon_set_ammo_pal(void *inventory, s32 item, s32 amount);
/* Gives a weapon that is not yet owned at the given level. At level 0 outside mode 1 it may also
   install or grant the level's reward alpha mod, and it fills the ammo of a weapon that uses
   ammo unless it already holds some and refill is 0. */
void weapon_give(void *inventory, s32 item, s32 level, s32 force, s32 skip_existing)
{
    Descriptor *descriptor;
    s32 weapon;
    if (weapon_is_owned(inventory, item))
        return;
    weapon_set_level_pal(inventory, item, level);
    descriptor = weapon_def_get_pal(item, 0);
    weapon = weapon_get_level_mod(item, 0);
    if (is_online_game != 1 && level == 0 &&
        alpha_mod_installed_count(inventory, item, weapon) == 0) {
        if (skip_existing == 0 && alpha_mod_spare_count(inventory, weapon)) {
            alpha_mod_install(inventory, item, weapon);
        } else {
            alpha_mod_add_pal(inventory, weapon, -1, item);
        }
    }
    if (descriptor->has_amount) {
        if (weapon_get_ammo_pal(inventory, item) == 0 || force) {
            weapon_set_ammo_pal(inventory, item, weapon_get_max_ammo_pal(inventory, item));
        }
    }
}
