#include "common.h"

extern void func_L01_004E4EB8(void);
extern void func_L01_004E51F0(void);
void *D_002223F0[2] = {(void *)func_L01_004E4EB8, (void *)func_L01_004E51F0};

/* For interface id 11, stores 16 in the size output and returns the picker's function table;
   returns 0 otherwise. */
s32 func_L01_004E50E8(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 11) {
        *size_out = 16;
        return (u32)D_002223F0;
    }
    return 0;
}
