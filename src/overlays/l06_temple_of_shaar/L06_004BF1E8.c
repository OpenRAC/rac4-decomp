#include "common.h"
#include "names/levels.h"

extern void area_moby_contains_point(void);
void *D_00221E50[2] = {(void *)area_moby_contains_point, NULL};

/* For selector 21, stores 4 in out and returns the address of a two-entry handler table;
   otherwise returns 0. */
s32 func_L06_004BF1E8(s32 unused, s32 selector, u32 *out) {
    if (selector == 21) {
        *out = 4;
        return (u32)D_00221E50;
    }
    return 0;
}
