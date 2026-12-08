#include "common.h"

extern s32 D_00171948[];
extern s32 D_0021DAE4;
extern void func_00464AF8(s32);

/* Clear the pending-state fields and resume state 6. */
void func_00464E08(void)
{
    s32 *state = D_00171948;
    D_0021DAE4 &= ~0x4000;
    state[0x1CC / 4] = -1;
    state[0x1D0 / 4] = -1;
    func_00464AF8(6);
}
