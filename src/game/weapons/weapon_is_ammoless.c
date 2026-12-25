#include "common.h"
#include "names/game.h"

extern void *weapon_def_get(s32, s32);

/* Returns whether the weapon's definition has no maximum ammo. */
s32 weapon_is_ammoless(s32 weapon) {
    return *(s16 *)((u8 *)weapon_def_get(weapon, 0) + 0x42) < 1;
}
