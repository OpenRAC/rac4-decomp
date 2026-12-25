#include "common.h"

extern void func_L01_004AE578(void);
extern void func_L01_004AE5F8(void);
void *D_00221D90[2] = {(void *)func_L01_004AE578, (void *)func_L01_004AE5F8};

/* For selector 17, stores 12 in *size and returns the address of the function table at
   D_00221D90; otherwise returns 0. */
s32 func_L01_004AE4C0(s32 unused, s32 selector, u32 *size) {
    if (selector == 17) {
        *size = 12;
        return (u32)D_00221D90;
    }
    return 0;
}
