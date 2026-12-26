#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_new();

/* Creates a network event of kind 6 for the moby and returns it. */
s32 capture_point_new_event6(s32 moby) {
    return moby_guber_event_new(moby, 6, 0, 250);
}
