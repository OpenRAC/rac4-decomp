#include "common.h"
#include "names/pal/levels.h"

extern void target_list_update(void *);

/* Calls `target_list_update` on the object, then reports whether its state's +0x334 word is negative when inverted. */
s32 route_trooper_update_has_target(u8 *arg0) {
    u8 *obj;
    u8 *state;
    s32 zero;

    obj = arg0;
    state = *(u8 **)(obj + 0xAC);
    target_list_update(obj);
    zero = 0;
    return ~*(s32 *)(state + 0x334) < zero;
}
