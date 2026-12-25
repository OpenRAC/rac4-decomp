#include "common.h"

extern void func_L01_004DE878(void);
extern void func_L01_004DE8B0(void);
void *D_002222F8[2] = {(void *)func_L01_004DE878, (void *)func_L01_004DE8B0};

/* For interface id 17, stores 12 in the size output and returns this class's table of functions;
   returns 0 otherwise. */
s32 func_L01_004DDF08(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 17) {
        *size_out = 12;
        return (u32)D_002222F8;
    }
    return 0;
}
