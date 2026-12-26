#include "common.h"
#include "names/game.h"

extern void omega_mod_unlock(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 weapon_get_omega_mod(s32, s32);

/* Takes the omega mod off a weapon and, when asked, unlocks it again. Returns 0 if the weapon
   has none. */
s32 omega_mod_remove(s32 inventory, s32 weapon, s32 return_mod) {
    s32 mod;

    mod = weapon_get_omega_mod(inventory, weapon);
    if ((u32)(mod - 1) >= 8U) {
        return 0;
    }
    *(u8 *)((u32)inventory + (weapon * 0x44) + 0xA3C) = 0;
    if (return_mod != 0) {
        omega_mod_unlock(inventory, mod, -1, 0);
    }
    return 1;
}
