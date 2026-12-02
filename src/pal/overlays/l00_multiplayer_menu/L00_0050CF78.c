/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u64 func_0012FE48(u64 left, u64 right);
u64 D_0049E688 = 1;
u64 D_004A8250 = 1;

static inline s32 advance_random_state(u64 *state)
{
    u64 next = func_0012FE48(*state, 0x5851F42D4C957F2DUL) + 1;

    *state = next;
    return (s32)((next >> 32) & 0x7FFFFFFFUL);
}

s32 func_L00_0050CF78(void)
{
    return advance_random_state(&D_0049E688);
}

s32 func_L00_00559D68(void)
{
    return advance_random_state(&D_004A8250);
}
