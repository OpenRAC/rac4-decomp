/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00512EC0. */
#include "common.h"

typedef struct {
    s32 capacity;
    s32 length;
    const u64 *limbs;
} LargeInteger;

extern u64 func_0012FE48(u64, u64);

s32 func_00410A40__pal(const LargeInteger *number, u64 *inverse)
{
    u64 low = number->limbs[0];
    u64 bit;
    u64 mask;
    u64 value;
    s32 i;

    if (!(low & 1)) {
        return 0x107;
    }

    mask = 3;
    bit = 2;
    value = 1;
    if ((low & mask) > bit) {
        value += bit;
    }
    for (i = 61; i >= 0; i--) {
        bit <<= 1;
        mask |= bit;
        if ((func_0012FE48(low, value) & mask) > bit) {
            value += bit;
        }
    }
    *inverse = ~value + 1;
    return 0;
}
