#include "common.h"

extern void func_L01_004E4500(void);
extern void func_L01_004E4548(void);
void *D_002223C8[2] = {(void *)func_L01_004E4500, (void *)func_L01_004E4548};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 otherwise. */
s32 func_L01_004E3F40(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)D_002223C8;
    }
    return 0;
}
