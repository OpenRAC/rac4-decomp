#include "common.h"
#include "names/game.h"
extern s32 omega_mod_is_unlocked(void *, s32);
extern s32 weapon_get_omega_mod(void *, s32);
/* Returns 1 if the omega mod (1 to 8) is unlocked or is fitted to any weapon from 1 to 19. */
s32 omega_mod_is_owned(void *inventory, s32 mod)
{
    s32 weapon;
    if (((u32)mod - 1) >= 8)
        return 0;
    if (omega_mod_is_unlocked(inventory, mod))
        return 1;
    for (weapon = 1; weapon < 20; ++weapon) {
        if (weapon_get_omega_mod(inventory, weapon) == mod)
            return 1;
    }
    return 0;
}
