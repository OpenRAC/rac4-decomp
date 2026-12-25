#include "common.h"
#include "names/game.h"

/* Returns byte field 0x33 of the object from func_004765F0, or 0. */
extern s32 func_004765F0(void *);

/* Returns the current action of a moby, or 0 without motion data. */
u8 moby_get_action(void *moby) {
    u8 *motion = (u8 *)func_004765F0(moby);

    if (motion == 0) {
        return 0;
    }
    return motion[0x33];
}
