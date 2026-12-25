#include "common.h"

/* Address-only markers: retail reaches both through $gp. */
s32 D_00221E50 = 0;
s32 D_00221E60 = 0;

/* Returns a moby class's function table for a selector: selector 17 gives D_00221E50 (size 12),
   18 gives D_00221E60 (size 8); the size is stored in *a2. Returns 0 for any other selector. From rac3-decomp's func_L04_00313D88. */
void *func_L01_004B02C8(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 17:
        *arg2 = 12;
        return &D_00221E50;
    case 18:
        *arg2 = 8;
        return &D_00221E60;
    default:
        return 0;
    }
}
