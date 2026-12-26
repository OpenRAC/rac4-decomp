#include "common.h"
#include "names/game.h"

extern s16 weapon_get_level(s32, s32);
extern f32 func_00548398(s32, s32, s32, s32);

/* Looks up the weapon's level in the inventory and forwards the weapon, the level and two more
   values to func_00548398. */
f32 weapon_get_level_value(s32 inventory, s32 weapon, s32 p2, s32 p3) {
    return func_00548398(weapon, weapon_get_level(inventory, weapon), p2, p3);
}
