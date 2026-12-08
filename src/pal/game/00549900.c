#include "weapon_scale.h"

extern s32 D_0021EE54;

/* Scales a per-kind table entry and applies a bonus above level 9. */
f32 func_00549900(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    f32 result;
    const WeaponStatSlot *entry;

    if (D_0021EE54 == 1) {
        if (arg2 == 0) {
            arg2 = 2;
        } else if (arg2 == 1) {
            arg2 = 3;
        }
    }
    entry = func_00548D68(arg0, arg1);
    result = entry->f10[arg2] * (f32)arg3;
    if (func_0045CB50() != 0 && arg1 >= 10) {
        result += (f32)(arg1 - 9) * D_003DE168[arg0].f4;
    }
    return result;
}
