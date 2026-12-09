#include "common.h"

#include "vu0.h"

extern u8 *func_L00_00700690(s32, s32);

// Replaces the u16 at a1 with a2 minus the record's s16 at +0x20 when that is positive and either below the old value or within half of it.
void func_L00_006FEF10(s32 a0, u16 *a1, s16 a2) {
    s16 cur;
    s32 d;
    s32 half;
    s32 t;

    t = a2 - *(s16 *)(func_L00_00700690(a0, 0) + 0x20);
    a2 = t;
    cur = *a1;
    half = cur / 2;
    d = abs_asm(cur - a2);
    if (a2 > 0) {
        if (a2 < cur) {
            *a1 = a2;
        } else if (d < half) {
            *a1 = a2;
        }
    }
}
