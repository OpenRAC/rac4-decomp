#include "common.h"
f32 func_00548398(s32 a, s32 b, s32 c, s32 d);
s32 func_004332B0(s32 a);
/* For weapon 8 returns func_004332B0 of the second argument; otherwise ten times func_00548398
   for the weapon and level. */
s32 func_005484C8(s32 weapon, s32 level) {
    if (weapon == 8) return func_004332B0(level);
    return func_00548398(weapon, level, 0, 1) * 10.0f;
}
