#include "common.h"

/* Returns byte field 0x30 of the object from func_004765F0, or -1. */
extern s32 func_004765F0(void *);

/* Returns byte +0x30 of a moby's motion data, or -1 without it. */
s32 func_00488828(void *moby) {
    u8 *motion = (u8 *)func_004765F0(moby);

    if (motion == 0) {
        return -1;
    }
    return motion[0x30];
}
