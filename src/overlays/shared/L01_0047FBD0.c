#include "common.h"

extern void func_L01_00481780(void);
extern void func_L01_00481790(void);
void *D_00221A98[2] = {(void *)func_L01_00481780, (void *)func_L01_00481790};

/* For selector 5, writes 16 to the output and returns the address of the two-function table
   D_00221A98; otherwise returns 0. */
s32 func_L01_0047FBD0(s32 unused, s32 selector, u32 *size_out) {
    if (selector == 5) {
        *size_out = 16;
        return (u32)D_00221A98;
    }
    return 0;
}
