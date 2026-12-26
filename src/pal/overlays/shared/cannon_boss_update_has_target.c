#include "common.h"
#include "names/pal/levels.h"

extern void cannon_boss_update_targeting(void *);

/* Calls `cannon_boss_update_targeting` on the object, then reports whether its state's +0x334 word is negative when inverted. */
s32 cannon_boss_update_has_target(u8 *arg0) {
    u8 *obj;
    u8 *state;
    s32 zero;

    obj = arg0;
    state = *(u8 **)(obj + 0xAC);
    cannon_boss_update_targeting(obj);
    zero = 0;
    return ~*(s32 *)(state + 0x334) < zero;
}
