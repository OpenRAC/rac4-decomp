#include "common.h"

extern s32 D_00171948[];
extern s32 D_0021DAE4;
extern u32 D_0021EDD4;
extern void func_00464AF8(s32);

/* Dispatch according to the current mode, flags and pending state. */
void func_00464C70(void)
{
    s32 *state = D_00171948;
    if (state[2] != 2) {
        if (D_0021EDD4 == 1 || state[0x1E4 / 4] == 0) {
            func_00464AF8(4);
        } else {
            state[0x1E4 / 4] = 0;
            func_00464AF8(3);
        }
    } else {
        s32 flags = D_0021DAE4;
        if (flags & 4) {
            func_00464AF8(30);
        } else if (flags & 2) {
            func_00464AF8(29);
        } else if (!D_0021EDD4) {
            if (!state[0x1E4 / 4] || state[4]) {
                func_00464AF8(5);
            } else if (flags & 0x200) {
                func_00464AF8(28);
            }
        }
    }
}

