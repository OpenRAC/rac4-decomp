#include "common.h"
#include "names/game.h"

/* Returns byte field 0x33 of the object from `moby_get_motion_vars`, or 0. */
extern s32 moby_get_motion_vars(void *);

/* Returns the current action of a moby, or 0 without motion data. */
u8 moby_get_action(void *moby) {
    u8 *motion = (u8 *)moby_get_motion_vars(moby);

    if (motion == 0) {
        return 0;
    }
    return motion[0x33];
}
