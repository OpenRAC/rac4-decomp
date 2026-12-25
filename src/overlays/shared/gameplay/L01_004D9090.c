#include "common.h"

extern void func_L01_004D91E0(void);
extern void func_L01_004D9280(void);
void *D_00222230[2] = {(void *)func_L01_004D91E0, (void *)func_L01_004D9280};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 for any other id. */
s32 func_L01_004D9090(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)D_00222230;
    }
    return 0;
}
