#include "common.h"

extern void func_L01_00453820(void);
extern void func_L01_00453930(void);
static void *D_00221688[2] = {(void *)func_L01_00453820, (void *)func_L01_00453930};

/* For callback kind 20, writes 8 through out and returns the two-function table (progress and
   completion); returns 0 otherwise. */
s32 func_L01_004536F8(s32 unused, s32 kind, u32 *size) {
    if (kind == 20) {
        *size = 8;
        return (u32)D_00221688;
    }
    return 0;
}
