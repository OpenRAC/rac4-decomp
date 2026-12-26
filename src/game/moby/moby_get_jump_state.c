#include "common.h"
#include "names/game.h"

/* Returns byte field 0x32 of the object from `moby_get_motion_vars`, or 0. */
extern s32 moby_get_motion_vars(void *);

/* Returns the jump state byte (+0x32) of a moby's motion data, or 0 without it. */
u8 moby_get_jump_state(void *moby) {
    u8 *motion = (u8 *)moby_get_motion_vars(moby);

    if (motion == 0) {
        return 0;
    }
    return motion[0x32];
}
