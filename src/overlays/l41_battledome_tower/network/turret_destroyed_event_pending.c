#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a pending network event of type 1. */
s32 turret_destroyed_event_pending(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
