/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern u64 func_0012FE48(u64 left, u64 right);
u64 D_0049E688 = 1;
u64 D_004A8250 = 1;

static inline s32 advance_random_state(u64 *state)
{
    u64 next = func_0012FE48(*state, 0x5851F42D4C957F2DUL) + 1;

    *state = next;
    return (s32)((next >> 32) & 0x7FFFFFFFUL);
}

/* Advances the 64-bit linear congruential generator and returns a nonnegative 31-bit value. */
s32 func_L00_0050CF78(void)
{
    return advance_random_state(&D_0049E688);
}

/* Advances the 64-bit linear congruential generator and returns a 31-bit value from its upper
   half. */
s32 dnas_random_mp(void)
{
    return advance_random_state(&D_004A8250);
}
