/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"

s32 func_00549A30(s32 kind, s32 level);
s32 func_00433788(s32 level);
f32 weapon_level_stat(s32 kind, s32 level, s32 index, s32 scale);

s32 func_00549A30(s32 kind, s32 level) {
    if (kind == 8) {
        return func_00433788(level);
    }
    return (s32)(weapon_level_stat(kind, level, 0, 1) * 10.0f);
}
