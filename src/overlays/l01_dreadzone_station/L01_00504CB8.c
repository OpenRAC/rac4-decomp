#include "common.h"

extern u8 D_003ABFE8[];
u32 D_00222708 = 0;
extern u32 D_00223D90;
u64 D_00222710 = 0;

/* Return the data and size associated with a selector. */
void *func_L01_00504CB8(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 14:
        *size = 28;
        return D_003ABFE8;
    case 13:
        *size = 4;
        return &D_00222708;
    case 15:
        *size = 16;
        return &D_00223D90;
    case 20:
        *size = 8;
        return &D_00222710;
    default:
        return 0;
    }
}
