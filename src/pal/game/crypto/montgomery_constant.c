/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00512EC0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 length;
    const u64 *limbs;
} LargeInteger;

extern u64 func_0012FE48(u64, u64);

/* Computes the Montgomery constant of an odd modulus, the negated inverse of its lowest word
   modulo 2^64, one bit at a time. Returns 0x107 for an even modulus. */
s32 montgomery_constant(const LargeInteger *modulus, u64 *constant)
{
    u64 low = modulus->limbs[0];
    u64 bit;
    u64 mask;
    u64 inv;
    s32 i;

    if (!(low & 1)) {
        return 0x107;
    }

    mask = 3;
    bit = 2;
    inv = 1;
    if ((low & mask) > bit) {
        inv += bit;
    }
    for (i = 61; i >= 0; i--) {
        bit <<= 1;
        mask |= bit;
        if ((func_0012FE48(low, inv) & mask) > bit) {
            inv += bit;
        }
    }
    *constant = ~inv + 1;
    return 0;
}
