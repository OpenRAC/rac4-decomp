#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern u8 *func_L00_00700690(s32, s32);

// Replaces the u16 at value with new_value minus the record's s16 at +0x20 when that is positive and either below the old value or within half of it.
void weapon_override_value(s32 weapon, u16 *value, s16 new_value) {
    s16 current;
    s32 difference;
    s32 half;
    s32 t;

    t = new_value - *(s16 *)(func_L00_00700690(weapon, 0) + 0x20);
    new_value = t;
    current = *value;
    half = current / 2;
    difference = abs_asm(current - new_value);
    if (new_value > 0) {
        if (new_value < current) {
            *value = new_value;
        } else if (difference < half) {
            *value = new_value;
        }
    }
}
