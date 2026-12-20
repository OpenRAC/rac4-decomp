#include "common.h"

extern u8 D_003AC048[];
u32 D_00222740 = 0;
extern u32 D_00223DC8;
u64 D_00222748 = 0;

/* Return the data and size associated with a selector. */
void *func_L01_005071D0(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 14:
        *size = 28;
        return D_003AC048;
    case 13:
        *size = 4;
        return &D_00222740;
    case 15:
        *size = 16;
        return &D_00223DC8;
    case 20:
        *size = 8;
        return &D_00222748;
    default:
        return 0;
    }
}
