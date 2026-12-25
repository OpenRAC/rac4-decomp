#include "common.h"
/* Returns 1 when the object is in state 2 or 4, else 0. */
s32 func_L08_004CCC40(void *moby) {
    s32 result;
    u8 state;

    state = (*(u8 *)((u8 *)(moby) + 0x20));
    result = 0;
    if ((state == 2) || (state == 4)) {
        result = 1;
    }
    return result;
}
