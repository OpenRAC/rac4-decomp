/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"

s32 weapon_get_display_damage(s32 kind, s32 level);
s32 homing_device_get_duration_seconds(s32 level);
f32 weapon_level_stat(s32 kind, s32 level, s32 index, s32 scale);

s32 weapon_get_display_damage(s32 kind, s32 level) {
    if (kind == 8) {
        return homing_device_get_duration_seconds(level);
    }
    return (s32)(weapon_level_stat(kind, level, 0, 1) * 10.0f);
}
