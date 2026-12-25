#include "common.h"

extern void func_L06_0049B380(void);
void *D_00221AC8[2] = {(void *)func_L06_0049B380, NULL};

/* For selector 21, returns a table holding one callback and stores 4 as the count; otherwise
   returns 0. */
s32 func_L06_0049AFC8(s32 unused, s32 selector, u32 *count) {
    if (selector == 21) {
        *count = 4;
        return (u32)D_00221AC8;
    }
    return 0;
}
