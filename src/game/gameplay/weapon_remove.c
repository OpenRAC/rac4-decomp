#include "common.h"
#include "names/game.h"

// Run three state updates, with an additional update when the record and callback state allow it.
extern void weapon_set_level(s32, s32, s32);
extern void weapon_set_ammo(s32, s32, s32);
extern s32 weapon_get_ammo(s32, s32);
extern void weapon_set_experience(s32, s32, s32);
extern void *weapon_def_get(s32, s32);
extern s32 weapon_is_owned(void);
/* Takes away an owned weapon: empties its ammo, clears its experience and sets its level to -1.
   Weapon 0 is left alone. */
void weapon_remove(s32 inventory, s32 weapon) {
    if (weapon != 0 && weapon_is_owned() != 0) {
        if (*(u8 *)((u8 *)weapon_def_get(weapon, 0) + 0x28) != 0 &&
            weapon_get_ammo(inventory, weapon) > 0) {
            weapon_set_ammo(inventory, weapon, 0);
        }
        weapon_set_experience(inventory, weapon, 0);
        weapon_set_level(inventory, weapon, -1);
    }
}
