#include "common.h"
#include "names/game.h"
f32 func_00548398(s32 a, s32 b, s32 c, s32 d);
s32 homing_device_get_duration_seconds(s32 a);
/* For weapon 8 returns `homing_device_get_duration_seconds` of the second argument; otherwise ten times func_00548398
   for the weapon and level. */
s32 weapon_get_display_damage(s32 weapon, s32 level) {
    if (weapon == 8) return homing_device_get_duration_seconds(level);
    return func_00548398(weapon, level, 0, 1) * 10.0f;
}
