#include "common.h"
#include "names/game.h"

s32 weapon_get_max_ammo(s32, s32);
s32 weapon_get_ammo(s32, s32);
void weapon_set_ammo(s32, s32, s32);
/* Adds ammo to a weapon, capped at its maximum, and returns how far the previous ammo was above
   the maximum (0 if not). Does nothing for weapons without ammo. */
s32 weapon_add_ammo(s32 inventory, s32 weapon, s32 amount) {
    s32 max_ammo, ammo, excess;
    max_ammo = weapon_get_max_ammo(inventory, weapon);
    if (max_ammo == 0) {
        return 0;
    }
    ammo = weapon_get_ammo(inventory, weapon);
    weapon_set_ammo(inventory, weapon, max_ammo < ammo + amount ? max_ammo : ammo + amount);
    excess = ammo - max_ammo;
    if (excess > 0) {
        weapon_set_ammo(inventory, weapon, max_ammo);
    } else {
        excess = 0;
    }
    return excess;
}
