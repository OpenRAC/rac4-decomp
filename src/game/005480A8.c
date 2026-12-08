#include "weapon_scale.h"

s32 func_005480A8(s32 kind, s32 level)
{
    s32 low = level < 9;
    const WeaponStatSlot *entry = func_00548D68(kind, low ? level : 8);
    WeaponStatSlot data = *entry;
    s32 value = data.value;
    if (func_0045CB50() && !low) {
        s32 excess = level - 8;
        s32 triangle = excess * (level - 7) / 2;
        f32 coefficient = *(f32 *)((u32)kind * 16 + (u32)D_003DE168);
        s32 step = *(s32 *)((u32)D_003DE168 + (u32)kind * 16 + 8);
        value += step * excess + (s32)(coefficient * (f32)triangle);
    }
    return value;
}
