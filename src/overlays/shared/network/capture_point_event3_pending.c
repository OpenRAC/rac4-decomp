#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 3 waiting. */
s32 capture_point_event3_pending(s32 moby) {
    return moby_guber_event_find(moby, 3, 0) != 0;
}
