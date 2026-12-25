#include "common.h"

extern void func_L01_004BCD18(void);
extern void func_L01_004BCD20(void);
void *D_00221F20[2] = {(void *)func_L01_004BCD18, (void *)func_L01_004BCD20};

/* For selector 19, stores 12 to the output and returns the two-function table D_00221F20; else
   returns 0. */
s32 func_L01_004BC198(s32 unused, s32 selector, u32 *out_value) {
    if (selector == 19) {
        *out_value = 12;
        return (u32)D_00221F20;
    }
    return 0;
}
