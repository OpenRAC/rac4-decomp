#include "common.h"

void *D_00221DD0[2] = {NULL, NULL};

/* For selector 17, stores 12 in *size and returns the address of the empty function table at
   D_00221DD0; otherwise returns 0. */
s32 func_L01_004AF1D0(s32 unused, s32 selector, u32 *size) {
    if (selector == 17) {
        *size = 12;
        return (u32)D_00221DD0;
    }
    return 0;
}
