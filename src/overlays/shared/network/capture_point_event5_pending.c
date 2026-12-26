#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 5 waiting. */
s32 capture_point_event5_pending(s32 moby) {
    return moby_guber_event_find(moby, 5, 0) != 0;
}
