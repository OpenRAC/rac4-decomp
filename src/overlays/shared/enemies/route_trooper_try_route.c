#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void moby_set_state(void *object, s32 state, s32 animation);

s32 route_trooper_is_across_route(void *);

/* Unless the trooper is in mode 6, starts a route state when `route_trooper_is_across_route` allows it: state
   12 if flag 4 of vars+0x3D0 is set, else state 14 if flag 1 is set. */
void route_trooper_try_route(void *moby) {
    s32 flags;
    void *vars;

    vars = *(void **)((u8 *)moby + 0xAC);
    if ((*(u8 *)((s8 *)(moby) + (0x69))) != 6) {
        flags = (*(s32 *)((s8 *)(vars) + (0x3D0)));
        if (flags & 4) {
            if (route_trooper_is_across_route(moby) != 0) {
                moby_set_state(moby, 0xC, 6);
            }
        } else if ((flags & 1) && (route_trooper_is_across_route(moby) != 0)) {
            moby_set_state(moby, 0xE, 6);
        }
    }
}
