#include "common.h"
#include "names/game.h"

extern u8 *weapon_def_get(void *, s32);

/* Returns the float at +0x48 of a weapon's definition divided by 60, probably frames turned into
   seconds. */
f32 func_00548550(void *weapon) {
    return *(f32 *)(weapon_def_get(weapon, 0) + 0x48) * (1.0f / 60.0f);
}
