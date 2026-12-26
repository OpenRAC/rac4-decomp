#include "common.h"
#include "names/game.h"

void omega_mod_remove(char *, s32, s32);
s32 omega_mod_is_unlocked(char *, s32);
/* Fits an omega mod to a weapon after returning the one already there. Mod 0 just clears the
   slot; returns 0 for a mod that is not unlocked. */
s32 omega_mod_equip(char *inventory, s32 weapon, s32 mod) {
    if ((u32)(mod - 1) >= 8) {
        return 0;
    }
    omega_mod_remove(inventory, weapon, 1);
    if (omega_mod_is_unlocked(inventory, mod) != 0 || mod == 0) {
        ((u8 *)(weapon * 0x44 + (s32)inventory))[0xA3C] = mod;
        return 1;
    }
    return 0;
}
