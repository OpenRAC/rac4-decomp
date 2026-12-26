#include "common.h"
#include "names/game.h"

/* Returns byte field 0x30 of the object from `moby_get_motion_vars`, or -1. */
extern s32 moby_get_motion_vars(void *);

/* Returns byte +0x30 of a moby's motion data, or -1 without it. */
s32 func_00488828(void *moby) {
    u8 *motion = (u8 *)moby_get_motion_vars(moby);

    if (motion == 0) {
        return -1;
    }
    return motion[0x30];
}
