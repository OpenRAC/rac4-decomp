#include "common.h"

extern void func_L01_004CA158(void);
extern void func_L01_004CA240(void);
void *D_00221FE0[2] = {(void *)func_L01_004CA158, (void *)func_L01_004CA240};

/* Returns the two-method progress table for interface 20 and stores its size of 8; otherwise 0. */
s32 func_L01_004CA138(s32 unused, s32 interface_id, u32 *size) {
    if (interface_id == 20) {
        *size = 8;
        return (u32)D_00221FE0;
    }
    return 0;
}
