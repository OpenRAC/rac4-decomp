#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a pending network event of type 0. */
s32 turret_event_pending_target(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
