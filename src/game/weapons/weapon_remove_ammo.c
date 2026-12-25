#include "common.h"
#include "names/game.h"

extern void weapon_add_ammo();

/* Takes the given amount of ammo from a weapon. */
void weapon_remove_ammo(void *inventory, s32 weapon, s32 amount) {
    weapon_add_ammo(inventory, weapon, -amount);
}
