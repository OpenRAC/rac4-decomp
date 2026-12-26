#include "common.h"
#include "names/levels.h"

extern void bot_update_target_points(void *);

/* Calls `bot_update_target_points` on the object, then reports whether its state's +0x334 word is negative when inverted. */
s32 bot_refresh_has_target(u8 *arg0) {
    u8 *obj;
    u8 *state;
    s32 zero;

    obj = arg0;
    state = *(u8 **)(obj + 0xAC);
    bot_update_target_points(obj);
    zero = 0;
    return ~*(s32 *)(state + 0x334) < zero;
}
