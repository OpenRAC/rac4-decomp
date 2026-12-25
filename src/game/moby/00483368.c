#include "common.h"

/* Returns byte field 0x32 of the object from func_004765F0, or 0. */
extern s32 func_004765F0(void *);

/* Returns the jump state byte (+0x32) of a moby's motion data, or 0 without it. */
u8 func_00483368(void *moby) {
    u8 *motion = (u8 *)func_004765F0(moby);

    if (motion == 0) {
        return 0;
    }
    return motion[0x32];
}
