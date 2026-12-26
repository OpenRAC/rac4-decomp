#include "common.h"
#include "names/game.h"

extern u8 *weapon_def_get(void *, s32);

/* Returns the speed of a weapon's shots per frame, the value at +0x48 of its definition divided by 60. */
f32 weapon_get_shot_speed(void *weapon) {
    return *(f32 *)(weapon_def_get(weapon, 0) + 0x48) * (1.0f / 60.0f);
}
