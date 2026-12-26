#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 8 waiting. */
s32 capture_point_event8_pending(s32 moby) {
    return moby_guber_event_find(moby, 8, 0) != 0;
}
