#include "common.h"

extern void func_L01_004D94B0(void);
extern void func_L01_004D9AA8(void);
void *D_00222240[2] = {(void *)func_L01_004D94B0, (void *)func_L01_004D9AA8};

/* For interface id 20, stores 8 in the size output and returns the progress mover's function
   table (progress and is-complete); returns 0 otherwise. */
s32 func_L01_004D9838(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 20) {
        *size_out = 8;
        return (u32)D_00222240;
    }
    return 0;
}
